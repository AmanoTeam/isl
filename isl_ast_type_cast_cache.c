#include <isl/ctx.h>

#include "isl_ast_private.h"
#include "isl_ast_type_cast_cache.h"
#include "isl_id_to_id_to_ast_expr.h"

/* A cache of casts of identifier expressions.
 *
 * The first key is the identifier being cast.
 * The second key is the target type of the cast.
 * The value is the expression casting the identifier to the target type.
 *
 * The extra indirection of using an isl_ast_type_cast_cache instead
 * of using an isl_id_to_id_to_ast_expr directly is needed
 * to allow all references to the isl_ast_type_cast_cache
 * to be modified when an entry gets added or removed.
 */
struct isl_ast_type_cast_cache {
	int ref;

	isl_id_to_id_to_ast_expr *cache;
};

#undef TYPE
#define TYPE	isl_ast_type_cast_cache
#include "isl_ref_copy_templ.c"

/* Free a reference to "cache" and return NULL.
 * Free all memory allocated to "cache" when the reference count
 * drops down to zero.
 */
__isl_null isl_ast_type_cast_cache *isl_ast_type_cast_cache_free(
	__isl_take isl_ast_type_cast_cache *cache)
{
	if (!cache)
		return NULL;

	if (--cache->ref > 0)
		return NULL;

	isl_id_to_id_to_ast_expr_free(cache->cache);

	free(cache);

	return NULL;
}

/* Return a new cache of identifier expression casts.
 */
__isl_give isl_ast_type_cast_cache *isl_ast_type_cast_cache_alloc(isl_ctx *ctx)
{
	isl_ast_type_cast_cache *cache;

	cache = isl_alloc_type(ctx, struct isl_ast_type_cast_cache);
	if (!cache)
		return NULL;

	cache->ref = 1;
	cache->cache = isl_id_to_id_to_ast_expr_alloc(ctx, 1);
	if (!cache->cache)
		return isl_ast_type_cast_cache_free(cache);

	return cache;
}

/* Return the expression for casting the identifier "id" in "expr" to "type".
 *
 * If this expression already appears in the cache, then simply return it.
 * Otherwise, first create the cast expression and store it in the cache
 * for later reuse through any reference to "cache".
 *
 * If the identifier is found in the outer table,
 * but the target type is not found in the inner table
 * then the inner table is removed from the outer table
 * so that it can be modified in-place before being added back
 * to the outer table.
 */
static __isl_give isl_ast_expr *get(__isl_keep isl_ast_type_cast_cache *cache,
	__isl_take isl_id *type, __isl_take isl_ast_expr *expr,
	__isl_take isl_id *id)
{
	isl_maybe_isl_id_to_ast_expr type2expr;
	isl_ast_expr *cast;

	if (!cache)
		goto error;
	type2expr = isl_id_to_id_to_ast_expr_try_get(cache->cache, id);
	if (type2expr.valid < 0)
		goto error;
	if (type2expr.valid) {
		isl_maybe_isl_ast_expr cast;

		cast = isl_id_to_ast_expr_try_get(type2expr.value, type);
		if (cast.valid >= 0 && cast.valid) {
			isl_id_to_ast_expr_free(type2expr.value);
			isl_id_free(id);
			isl_id_free(type);
			isl_ast_expr_free(expr);
			return cast.value;
		}
		if (cast.valid < 0)
			expr = isl_ast_expr_free(expr);
		cache->cache = isl_id_to_id_to_ast_expr_drop(cache->cache,
							    isl_id_copy(id));
	} else {
		isl_ctx *ctx;

		ctx = isl_id_get_ctx(type);
		type2expr.value = isl_id_to_ast_expr_alloc(ctx, 1);
	}
	cast = isl_ast_expr_cast(expr, isl_id_copy(type));
	type2expr.value = isl_id_to_ast_expr_set(type2expr.value, type,
						isl_ast_expr_copy(cast));
	cache->cache = isl_id_to_id_to_ast_expr_set(cache->cache, id,
							type2expr.value);

	return cast;
error:
	isl_id_free(id);
	isl_id_free(type);
	isl_ast_expr_free(expr);
	return NULL;
}

/* Return the expression for casting the identifier expression "expr" to "type".
 *
 * This is a small wrapper around get() that first extracts
 * the identifier from the expression.
 */
__isl_give isl_ast_expr *isl_ast_type_cast_cache_get(
	__isl_keep isl_ast_type_cast_cache *cache, __isl_take isl_id *type,
	__isl_take isl_ast_expr *expr)
{
	isl_id *id;

	id = isl_ast_expr_id_get_id(expr);
	return get(cache, type, expr, id);
}

/* Internal data structure for isl_ast_type_cast_cache_foreach.
 *
 * "fn" is the user-specified callback function.
 * "user" is the user-specified argument for the callback.
 */
struct isl_ast_type_cast_cache_foreach_data {
	isl_stat (*fn)(__isl_take isl_id *type,
		__isl_take isl_ast_expr *cast_expr, void *user);
	void *user;
};

/* isl_id_to_ast_expr_foreach callback that calls data->fn.
 */
static isl_stat foreach_cast(__isl_take isl_id *type,
	__isl_take isl_ast_expr *expr, void *user)
{
	struct isl_ast_type_cast_cache_foreach_data *data = user;

	return data->fn(type, expr, data->user);
}

/* Call "fn" on each cast of "id" in "cache",
 * calling it with the target type of the cast and the cast expression itself.
 */
isl_stat isl_ast_type_cast_cache_foreach(
	__isl_keep isl_ast_type_cast_cache *cache, __isl_take isl_id *id,
	isl_stat (*fn)(__isl_take isl_id *type,
		__isl_take isl_ast_expr *cast_expr, void *user),
	void *user)
{
	struct isl_ast_type_cast_cache_foreach_data data = { fn, user };
	isl_stat res;
	isl_maybe_isl_id_to_ast_expr type2expr;

	if (!cache)
		goto error;
	type2expr = isl_id_to_id_to_ast_expr_try_get(cache->cache, id);
	isl_id_free(id);

	if (type2expr.valid < 0)
		return isl_stat_error;
	if (!type2expr.valid)
		return isl_stat_ok;

	res = isl_id_to_ast_expr_foreach(type2expr.value, &foreach_cast, &data);
	isl_id_to_ast_expr_free(type2expr.value);

	return res;
error:
	isl_id_free(id);
	return isl_stat_error;
}

/* Remove all casts of "id" from "cache".
 *
 * The cache is modified in-place to ensure all references to "cache"
 * are updated.
 */
isl_stat isl_ast_type_cast_cache_drop(__isl_keep isl_ast_type_cast_cache *cache,
	__isl_take isl_id *id)
{
	if (!cache)
		goto error;
	cache->cache = isl_id_to_id_to_ast_expr_drop(cache->cache, id);
	return isl_stat_ok;
error:
	isl_id_free(id);
	return isl_stat_error;
}
