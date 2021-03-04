#ifndef ISL_AST_TYPE_CAST_CACHE_H
#define ISL_AST_TYPE_CAST_CACHE_H

#include <isl/ast_type.h>
#include <isl/ctx.h>
#include <isl/id.h>

struct isl_ast_type_cast_cache;
typedef struct isl_ast_type_cast_cache isl_ast_type_cast_cache;

__isl_give isl_ast_type_cast_cache *isl_ast_type_cast_cache_alloc(isl_ctx *ctx);
__isl_give isl_ast_type_cast_cache *isl_ast_type_cast_cache_copy(
	__isl_keep isl_ast_type_cast_cache *cache);
__isl_null isl_ast_type_cast_cache *isl_ast_type_cast_cache_free(
	__isl_take isl_ast_type_cast_cache *cache);

__isl_give isl_ast_expr *isl_ast_type_cast_cache_get(
	__isl_keep isl_ast_type_cast_cache *cache, __isl_take isl_id *type,
	__isl_take isl_ast_expr *expr);
isl_stat isl_ast_type_cast_cache_foreach(
	__isl_keep isl_ast_type_cast_cache *cache, __isl_take isl_id *id,
	isl_stat (*fn)(__isl_take isl_id *type,
		__isl_take isl_ast_expr *cast_expr, void *user),
	void *user);
isl_stat isl_ast_type_cast_cache_drop(__isl_keep isl_ast_type_cast_cache *cache,
	__isl_take isl_id *id);

#endif
