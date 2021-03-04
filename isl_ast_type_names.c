/*
 * Copyright 2021      Cerebras Systems
 *
 * Use of this software is governed by the MIT license
 *
 * Written by Sven Verdoolaege,
 * Cerebras Systems, 175 S San Antonio Rd, Los Altos, CA, USA
 */

#include <string.h>

#include <isl/id.h>
#include <isl/val.h>
#include <isl/aff.h>
#include <isl/set.h>
#include <isl/ast.h>
#include <isl_ast_type_names.h>
#include <isl_ast_build_private.h>

#undef TYPE
#define TYPE	isl_ast_type_names
#include "isl_ref_copy_templ.c"

/* Free "type_names" and return NULL.
 */
__isl_null isl_ast_type_names *isl_ast_type_names_free(
	__isl_take isl_ast_type_names *type_names)
{
	int i;

	if (!type_names)
		return NULL;

	if (--type_names->ref > 0)
		return NULL;

	for (i = 0; i < type_names->n; ++i) {
		isl_val_free(type_names->name[i].min);
		isl_val_free(type_names->name[i].max);
		isl_id_free(type_names->name[i].name);
	}

	free(type_names);

	return NULL;
}

/* Check that "mv" has the "expected" dimensionality,
 * printing the error message "msg" if it does not.
 */
static isl_stat check_range_dim(__isl_keep isl_multi_val *mv, int expected,
	const char *msg)
{
	isl_size n;

	n = isl_multi_val_size(mv);
	if (n < 0)
		return isl_stat_error;
	if (n != expected)
		isl_die(isl_multi_val_get_ctx(mv), isl_error_invalid, msg,
			return isl_stat_error);
	return isl_stat_ok;
}

/* Check that the bit size "v" is strictly positive.
 */
static isl_stat check_pos(__isl_keep isl_val *v)
{
	isl_bool is_pos;

	is_pos = isl_val_is_pos(v);
	if (is_pos < 0)
		return isl_stat_error;
	if (!is_pos)
		isl_die(isl_val_get_ctx(v), isl_error_invalid,
			"expecting strictly positive bit size",
			return isl_stat_error);
	return isl_stat_ok;
}

/* Fill in the minimal and maximal values of entry "i" of "ast_type_names"
 * given that the domain of the description has single value "type"
 * in a space called "signed".
 *
 * The value needs to be of the form "{ signed[bits] }", with "bits"
 * a positive integer.
 * The corresponding range is
 *
 *	-2^(bits - 1) : 2^(bits - 1) - 1
 */
static isl_stat type_names_set_range_signed(
	__isl_keep isl_ast_type_names *ast_type_names, int i,
	__isl_keep isl_multi_val *type)
{
	isl_val *v;

	if (check_range_dim(type, 1,
			    "expecting single-dimensional signed space") < 0)
		return isl_stat_error;

	v = isl_multi_val_get_at(type, 0);
	if (check_pos(v) < 0)
		goto error;
	v = isl_val_sub_ui(v, 1);
	v = isl_val_2exp(v);
	ast_type_names->name[i].min = isl_val_neg(isl_val_copy(v));
	ast_type_names->name[i].max = isl_val_sub_ui(v, 1);

	return isl_stat_ok;
error:
	isl_val_free(v);
	return isl_stat_error;
}

/* Fill in the minimal and maximal values of entry "i" of "ast_type_names"
 * given that the domain of the description has single value "type"
 * in a space called "unsigned".
 *
 * The value needs to be of the form "{ unsigned[bits] }", with "bits"
 * a positive integer.
 * The corresponding range is
 *
 *	0 : 2^(bits) - 1
 */
static isl_stat type_names_set_range_unsigned(
	__isl_keep isl_ast_type_names *ast_type_names, int i,
	__isl_keep isl_multi_val *type)
{
	isl_val *v;

	if (check_range_dim(type, 1,
			    "expecting single-dimensional unsigned space") < 0)
		return isl_stat_error;

	v = isl_multi_val_get_at(type, 0);
	if (check_pos(v) < 0)
		goto error;
	ast_type_names->name[i].min = isl_val_zero(isl_val_get_ctx(v));
	ast_type_names->name[i].max = isl_val_sub_ui(isl_val_2exp(v), 1);

	return isl_stat_ok;
error:
	isl_val_free(v);
	return isl_stat_error;
}

/* Fill in the minimal and maximal values of entry "i" of "ast_type_names"
 * given that the domain of the description has single value "type"
 * in a space called "any".
 *
 * The value needs to be of the form "{ any[] }".
 * The corresponding range is
 *
 *	-infinity : infinity
 */
static isl_stat type_names_set_range_any(
	__isl_keep isl_ast_type_names *ast_type_names, int i,
	__isl_keep isl_multi_val *type)
{
	isl_ctx *ctx;

	if (check_range_dim(type, 0,
			    "expecting zero-dimensional any space") < 0)
		return isl_stat_error;

	ctx = isl_multi_val_get_ctx(type);
	ast_type_names->name[i].min = isl_val_neginfty(ctx);
	ast_type_names->name[i].max = isl_val_infty(ctx);

	return isl_stat_ok;
}

/* Fill in the minimal and maximal values of entry "i" of "ast_type_names"
 * given that the domain of the description has single value "type"
 * in a space called "type_name".
 *
 * Handle the different kinds of type based on the name.
 */
static isl_stat type_names_set_range_type_name(
	__isl_keep isl_ast_type_names *ast_type_names, int i,
	__isl_keep isl_multi_val *type, const char *type_name)
{
	if (!strcmp(type_name, "signed"))
		return type_names_set_range_signed(ast_type_names, i, type);
	if (!strcmp(type_name, "unsigned"))
		return type_names_set_range_unsigned(ast_type_names, i, type);
	if (!strcmp(type_name, "any"))
		return type_names_set_range_any(ast_type_names, i, type);
	isl_die(isl_multi_val_get_ctx(type), isl_error_invalid,
		"unknown type", return isl_stat_error);
	return isl_stat_ok;
}

/* Assuming the domain of "type_name" contains a single, fixed value,
 * return that value.
 */
static __isl_give isl_multi_val *extract_single_domain_value(
	__isl_keep isl_pw_multi_aff *type_name)
{
	isl_bool single;
	isl_set *domain;
	isl_point *pnt;
	isl_multi_val *mv;

	domain = isl_pw_multi_aff_domain(isl_pw_multi_aff_copy(type_name));
	single = isl_set_is_singleton(domain);
	pnt = isl_set_sample_point(domain);
	mv = isl_point_get_multi_val(pnt);
	isl_point_free(pnt);

	if (single < 0)
		return isl_multi_val_free(mv);
	if (!single) {
		isl_die(isl_multi_val_get_ctx(mv), isl_error_invalid,
			"type name domain expected to be a singleton",
			return isl_multi_val_free(mv));
	}

	return mv;
}

/* Fill in the minimal and maximal values of entry "i" of "ast_type_names"
 * from the description in "type_name".
 *
 * First extract the single value from the domain of "type_name" and
 * extract the name of its space.
 * Pass the information to type_names_set_range_type_name.
 */
static isl_stat type_names_set_range(
	__isl_keep isl_ast_type_names *ast_type_names, int i,
	__isl_keep isl_pw_multi_aff *type_name)
{
	isl_multi_val *type;
	isl_bool has_id;
	isl_id *id;
	isl_stat res;
	const char *name;

	type = extract_single_domain_value(type_name);

	has_id = isl_multi_val_has_range_tuple_id(type);
	if (has_id < 0)
		goto error;
	if (!has_id)
		isl_die(isl_multi_val_get_ctx(type), isl_error_invalid,
			"type name domain expected to be named",
			goto error);
	id = isl_multi_val_get_range_tuple_id(type);
	if (!id)
		goto error;
	name = isl_id_get_name(id);
	res = type_names_set_range_type_name(ast_type_names, i, type, name);
	isl_id_free(id);

	isl_multi_val_free(type);
	return res;
error:
	isl_multi_val_free(type);
	return isl_stat_error;
}

/* Fill in the name of entry "i" of "ast_type_names"
 * from the description in "type_name".
 *
 * "type_name" needs to be zero-dimensional and have a range tuple identifier.
 * The type name is this identifier.
 */
static isl_stat type_names_set_name(
	__isl_keep isl_ast_type_names *ast_type_names, int i,
	__isl_keep isl_pw_multi_aff *type_name)
{
	isl_size n;
	isl_bool has_id;
	isl_id *id;

	n = isl_pw_multi_aff_size(type_name);
	if (n < 0)
		return isl_stat_error;
	if (n != 0)
		isl_die(isl_pw_multi_aff_get_ctx(type_name), isl_error_invalid,
			"expecting zero-dimensional type",
			return isl_stat_error);
	has_id = isl_pw_multi_aff_has_range_tuple_id(type_name);
	if (has_id < 0)
		return isl_stat_error;
	if (!has_id)
		isl_die(isl_pw_multi_aff_get_ctx(type_name), isl_error_invalid,
			"missing type name", return isl_stat_error);

	id = isl_pw_multi_aff_get_range_tuple_id(type_name);
	ast_type_names->name[i].name = id;

	return isl_stat_ok;
}

/* Fill in entry "i" of "ast_type_names" based on element "i"
 * of "type_names".
 */
static isl_stat type_names_set_entry(
	__isl_keep isl_ast_type_names *ast_type_names,
	__isl_keep isl_pw_multi_aff_list *type_names, int i)
{
	isl_stat res;
	isl_pw_multi_aff *type_name;

	type_name = isl_pw_multi_aff_list_get_at(type_names, i);
	res = type_names_set_range(ast_type_names, i, type_name);
	if (res >= 0)
		res = type_names_set_name(ast_type_names, i, type_name);
	isl_pw_multi_aff_free(type_name);

	return res;
}

/* Create an isl_ast_type_names based on the "type_names" list.
 *
 * Construct the data structure and then fill in the entries.
 */
__isl_give isl_ast_type_names *isl_ast_type_names_alloc(
	__isl_take isl_pw_multi_aff_list *type_names)
{
	int i;
	isl_ctx *ctx;
	isl_size n;
	isl_ast_type_names *ast_type_names = NULL;

	n = isl_pw_multi_aff_list_size(type_names);
	if (n < 0)
		goto error;

	ctx = isl_pw_multi_aff_list_get_ctx(type_names);
	ast_type_names = isl_calloc(ctx, struct isl_ast_type_names,
		sizeof(struct isl_ast_type_names) +
		n * sizeof(struct isl_ast_type_name));
	if (!ast_type_names)
		goto error;

	ast_type_names->ref = 1;
	ast_type_names->n = n;

	for (i = 0; i < n; ++i) {
		if (type_names_set_entry(ast_type_names, type_names, i) < 0)
			goto error;
	}

	isl_pw_multi_aff_list_free(type_names);
	return ast_type_names;
error:
	isl_pw_multi_aff_list_free(type_names);
	isl_ast_type_names_free(ast_type_names);
	return NULL;
}

/* Internal data for one side of a range of values attained
 * by a pair of piecewise affine functions.
 *
 * "fn" is the sequence of functions with information on this bound.
 *
 * "bound" is the best value known to be a bound.
 * "non_bound" is the best value known not to be a bound.
 * For a lower bound, "bound" is the greatest value and
 * "non_bound" the smallest.
 * For an upper bound, it is the other way around.
 */
struct isl_ast_range_test_bound {
	isl_pw_aff_list *fn;

	isl_val *bound;
	isl_val *non_bound;
};

/* Internal data for determining the range of values attained
 * by a pair of piecewise affine functions,
 * one for the lower bound of the range and
 * one for the upper bound of the range.
 *
 * "generated" are the constraints that have already been
 * effectively generated.
 *
 * At all times,
 *	lower.bound <= upper.bound
 *	lower.bound < lower.non_bound
 *	upper.non_bound < upper.bound
 */
struct isl_ast_range_test_data {
	isl_set *generated;

	struct isl_ast_range_test_bound lower;
	struct isl_ast_range_test_bound upper;
};

/* Initialize the fields of "data" based on
 * the lower bounds "lower" and the upper bounds "upper".
 *
 * No information is known about the lower or upper bound values
 * at this point.
 */
static void isl_ast_range_test_data_init(struct isl_ast_range_test_data *data,
	__isl_take isl_pw_aff_list *lower, __isl_take isl_pw_aff_list *upper,
	__isl_keep isl_ast_build *build)
{
	isl_ctx *ctx;

	ctx = isl_ast_build_get_ctx(build);

	data->generated = isl_ast_build_get_generated(build);
	data->lower.fn = lower;
	data->upper.fn = upper;
	data->lower.bound = isl_val_neginfty(ctx);
	data->upper.bound = isl_val_infty(ctx);
	data->upper.non_bound = isl_val_copy(data->lower.bound);
	data->lower.non_bound = isl_val_copy(data->upper.bound);
}

/* Free all the memory in "data" allocated by isl_ast_range_test_data_init.
 */
static void isl_ast_range_test_bound_clear(
	struct isl_ast_range_test_bound *data)
{
	isl_pw_aff_list_free(data->fn);
	isl_val_free(data->bound);
	isl_val_free(data->non_bound);
}

/* Free all the memory in "data" allocated by isl_ast_range_test_data_init.
 */
static void isl_ast_range_test_data_clear(struct isl_ast_range_test_data *data)
{
	isl_set_free(data->generated);
	isl_ast_range_test_bound_clear(&data->lower);
	isl_ast_range_test_bound_clear(&data->upper);
}

/* Data structure that specifies how is_bound
 * should determine whether a given value is a bound on the function.
 *
 * "is_known_bound" returns true if "bound" is a bound given
 * that "known" is a known bound.
 * "non_bound_set" returns the set where "bound" is not a bound on "fn",
 * given pa = fn - bound.
 * "non_bound_from_sample" takes the value "v1" attained in a point
 * where fn - bound is not a bound and the value one in "v2" and
 * returns a non-bound.
 */
struct isl_ast_is_bound_control {
	isl_bool (*is_known_bound)(__isl_keep isl_val *bound,
		__isl_keep isl_val *known);
	__isl_give isl_set *(*non_bound_set)(__isl_take isl_pw_aff *pa);
	__isl_give isl_val *(*non_bound_from_sample)(__isl_take isl_val *v1,
		unsigned long v2);
};

/* Return the second argument, simply freeing the first.
 */
static __isl_give isl_val *second(__isl_take isl_val *v1,
	__isl_take isl_val *v2)
{
	isl_val_free(v1);
	return v2;
}

/* Internal data structure for pw_aff_has_bound.
 *
 * "range_data" contains information about the bound.
 * In particular, it contains information on the best non-bound,
 * which may get updated by pw_aff_has_bound.
 * "control" specifies how pw_aff_has_bound should determine whether "bound"
 * is a bound on the functions, in particular whether it should
 * check for a lower bound or an upper bound.
 * "bound" is the candidate that is being checked for being a bound.
 * "generated" are the constraints that have already been
 * effectively generated.
 */
struct isl_ast_has_bound_data {
	struct isl_ast_range_test_bound *range_data;
	struct isl_ast_is_bound_control *control;
	isl_val *bound;
	isl_set *generated;
};

/* Is data->bound a bound on the function "fn"?
 *
 * data->bound is a bound if the set where it is not a bound is empty,
 * i.e., if non_bound_set(fn - bound) is empty.
 * If non_bound_set(fn - bound) is not empty, then the value attained
 * by "fn" in any element of that set is not excluded by data->bound.
 * Use this value to obtain a non-bound by adding (in the case of
 * a lower bound) or subtracting one (in the case of an upper bound).
 * This is necessarily a better non-bound than
 * the previously known non-bound since otherwise the functions is_lower_bound
 * and is_upper_bound would not even have been called from get_type.
 *
 * "fn" may not contain any information
 * on the already generated code, so include this information
 * before checking whether non_bound_set(fn - bound) is empty.
 */
static isl_bool pw_aff_has_bound(__isl_keep isl_pw_aff *fn, void *user)
{
	struct isl_ast_has_bound_data *data = user;
	struct isl_ast_range_test_bound *range_data = data->range_data;
	struct isl_ast_is_bound_control *control = data->control;
	isl_val *bound = data->bound;
	isl_set *generated = data->generated;
	isl_bool empty;
	isl_val *v;
	isl_point *s;
	isl_pw_aff *pa;
	isl_set *test;

	v = isl_val_neg(isl_val_copy(bound));
	pa = isl_pw_aff_add_constant_val(isl_pw_aff_copy(fn), v);
	test = control->non_bound_set(pa);
	test = isl_set_intersect(test, isl_set_copy(generated));
	s = isl_set_sample_point(test);
	empty = isl_point_is_void(s);

	if (empty < 0 || empty) {
		isl_point_free(s);
		return empty;
	}

	v = isl_pw_aff_eval(isl_pw_aff_copy(fn), s);
	v = control->non_bound_from_sample(v, 1);
	range_data->non_bound = second(range_data->non_bound, v);

	return empty;
}

/* Is "bound" a bound on the sequence of functions data->fn?
 * "control" specifies how this function should determine whether "bound"
 * is a bound on the functions, in particular whether it should
 * check for a lower bound or an upper bound.
 * "generated" are the constraints that have already been
 * effectively generated.
 *
 * If "bound" is already known to be a bound,
 * then the test can be skipped.
 * Otherwise, update the best known bound if "bound" turns out to be a bound.
 * This value is necessarily better than
 * the previously known bound since otherwise the test would have been skipped.
 */
static isl_bool is_bound(struct isl_ast_range_test_bound *data,
	struct isl_ast_is_bound_control *control, __isl_keep isl_val *bound,
	__isl_keep isl_set *generated)
{
	struct isl_ast_has_bound_data pa_data =
		{ data, control, bound, generated };
	isl_bool known, is_bound;

	known = control->is_known_bound(bound, data->bound);
	if (known < 0 || known)
		return known;

	is_bound = isl_pw_aff_list_every(data->fn, &pw_aff_has_bound, &pa_data);

	if (is_bound >= 0 && is_bound)
		data->bound = second(data->bound, isl_val_copy(bound));

	return is_bound;
}

/* Is it possible for "bound" to be a lower bound
 * on the function data->lower.fn?
 *
 * It definitely needs to be strictly smaller than
 * the smallest value known not to be a lower bound.
 */
static isl_bool can_be_lower_bound(struct isl_ast_range_test_data *data,
	__isl_keep isl_val *bound)
{
	return isl_val_lt(bound, data->lower.non_bound);
}

/* Is "bound" a lower bound on the function data->lower.fn?
 *
 * "bound" is a lower bound if there is no value of the function with
 *
 *	fn < bound,
 *
 * i.e.,
 *
 *	fn - bound < 0
 *
 * taking into account the definition domain of the lower bound function.
 *
 * "bound" is known to be a lower bound if it is less than or equal
 * to the best known lower bound.
 * For any point s with fn(s) - bound < 0, fn(s) + 1 is not a lower bound
 * on fn and is smaller than or equal to "bound", which in turn
 * is smaller than the previously known non-lower bound.
 */
static isl_bool is_lower_bound(struct isl_ast_range_test_data *data,
	__isl_keep isl_val *bound)
{
	struct isl_ast_is_bound_control control = {
		.is_known_bound = &isl_val_le,
		.non_bound_set = &isl_pw_aff_neg_set,
		.non_bound_from_sample = &isl_val_add_ui,
	};
	return is_bound(&data->lower, &control, bound, data->generated);
}

/* Is it possible for "bound" to be an upper bound
 * on the function data->upper.fn?
 *
 * It definitely needs to be strictly greater than
 * the greatest value known not to be an upper bound.
 */
static isl_bool can_be_upper_bound(struct isl_ast_range_test_data *data,
	__isl_keep isl_val *bound)
{
	return isl_val_gt(bound, data->upper.non_bound);
}

/* Is "bound" an upper bound on the function data->upper.fn?
 *
 * "bound" is an upper bound if there is no value of the function with
 *
 *	fn > bound,
 *
 * i.e.,
 *
 *	fn - bound > 0
 *
 * taking into account the definition domain of the upper bound function.
 *
 * "bound" is known to be an upper bound if it is greater than or equal
 * to the best known upper bound.
 * For any point s with fn(s) - bound > 0, fn(s) - 1 is not an upper bound
 * on fn and is greater than or equal to "bound", which in turn
 * is greater than the previously known non-upper bound.
 */
static isl_bool is_upper_bound(struct isl_ast_range_test_data *data,
	__isl_keep isl_val *bound)
{
	struct isl_ast_is_bound_control control = {
		.is_known_bound = &isl_val_ge,
		.non_bound_set = &isl_pw_aff_pos_set,
		.non_bound_from_sample = &isl_val_sub_ui,
	};
	return is_bound(&data->upper, &control, bound, data->generated);
}

/* Return the name of the first type in the list of "type_names"
 * such that the minimal value is less than or equal to any value
 * attained by any function in "lower_fn" and
 * such that the maximal value is greater than or equal to
 * any value attained by any function in "upper_fn".
 * If no such type can be found, then return the identifier
 * representing the absence of type information.
 *
 * For each potential type, first check if it is already known
 * that the lower or upper bounds cannot hold based on previous tests.
 * If so, skip the type.
 * Otherwise, check whether the lower and upper bounds are valid and,
 * if so, return the corresponding name.
 */
static __isl_give isl_id *get_type(__isl_keep isl_ast_type_names *type_names,
	__isl_take isl_pw_aff_list *lower_fn,
	__isl_take isl_pw_aff_list *upper_fn,
	__isl_keep isl_ast_build *build)
{
	int i;
	struct isl_ast_range_test_data data;

	isl_ast_range_test_data_init(&data, lower_fn, upper_fn, build);

	for (i = 0; i < type_names->n; ++i) {
		isl_bool lower, upper;

		lower = can_be_lower_bound(&data, type_names->name[i].min);
		upper = can_be_upper_bound(&data, type_names->name[i].max);
		if (lower < 0 || upper < 0)
			goto error;
		if (!lower || !upper)
			continue;

		lower = is_lower_bound(&data, type_names->name[i].min);
		if (lower < 0)
			goto error;
		if (!lower)
			continue;
		upper = is_upper_bound(&data, type_names->name[i].max);
		if (upper < 0)
			goto error;
		if (!upper)
			continue;
		break;
	}

	isl_ast_range_test_data_clear(&data);
	if (i >= type_names->n)
		return isl_ast_build_get_no_type(build);
	return isl_id_copy(type_names->name[i].name);
error:
	isl_ast_range_test_data_clear(&data);
	return NULL;
}

/* Return the name of the first type in the list of "type_names"
 * such that the minimal value is less than or equal to any value
 * attained by "lower_fn" and
 * such that the maximal value is greater than or equal to
 * any value attained by "upper_fn".
 * If no such type can be found, then return the identifier
 * representing the absence of type information.
 */
static __isl_give isl_id *get_type_pw_aff(
	__isl_keep isl_ast_type_names *type_names,
	__isl_take isl_pw_aff *lower_fn, __isl_take isl_pw_aff *upper_fn,
	__isl_keep isl_ast_build *build)
{
	isl_pw_aff_list *lower_list, *upper_list;

	lower_list = isl_pw_aff_list_from_pw_aff(lower_fn);
	upper_list = isl_pw_aff_list_from_pw_aff(upper_fn);
	return get_type(type_names, lower_list, upper_list, build);
}

/* Given a set of values of the current iterator
 * described by lower bounds "lower_set" and upper bounds "upper_set",
 * return the name of the first type in the list of "type_names"
 * such that the minimal value is less than or equal to any value
 * in "lower_set" and
 * such that the maximal value is greater than or equal to
 * any value in "upper_set".
 * If no such type can be found, then return the identifier
 * representing the absence of type information.
 *
 * Construct a pair of functions equal to the loop iterator
 * with information about lower and upper bounds and
 * determine the type needed for these functions.
 */
__isl_give isl_id *isl_ast_type_names_get_iterator_type(
	__isl_keep isl_ast_type_names *type_names,
	__isl_keep isl_set *lower_set, __isl_keep isl_set *upper_set,
	__isl_keep isl_ast_build *build)
{
	isl_aff *var;
	isl_pw_aff *lower, *upper;

	if (!type_names)
		return NULL;
	if (type_names->n == 0)
		return isl_ast_build_get_no_type(build);

	var = isl_ast_build_get_iterator(build);
	lower = isl_pw_aff_alloc(isl_set_copy(lower_set), isl_aff_copy(var));
	upper = isl_pw_aff_alloc(isl_set_copy(upper_set), var);

	return get_type_pw_aff(type_names, lower, upper, build);
}

/* Return the name of the first type in the list of "type_names"
 * such that the minimal value is less than or equal to any value
 * attained by "aff" and
 * such that the maximal value is greater than or equal to
 * any value attained by "aff".
 * If no such type can be found, then return the identifier
 * representing the absence of type information.
 */
__isl_give isl_id *isl_ast_type_names_get_aff_type(
	__isl_keep isl_ast_type_names *type_names, __isl_keep isl_aff *aff,
	__isl_keep isl_ast_build *build)
{
	isl_pw_aff *pa;

	if (!type_names)
		return NULL;
	if (type_names->n == 0)
		return isl_ast_build_get_no_type(build);

	pa = isl_pw_aff_from_aff(isl_aff_copy(aff));
	return get_type_pw_aff(type_names, isl_pw_aff_copy(pa), pa, build);
}

/* Return the name of the first type in the list of "type_names"
 * such that the minimal value is less than or equal to any value
 * attained by "pa" and
 * such that the maximal value is greater than or equal to
 * any value attained by "pa".
 * If no such type can be found, then return the identifier
 * representing the absence of type information.
 */
__isl_give isl_id *isl_ast_type_names_get_pw_aff_type(
	__isl_keep isl_ast_type_names *type_names, __isl_keep isl_pw_aff *pa,
	__isl_keep isl_ast_build *build)
{
	if (!type_names)
		return NULL;
	if (type_names->n == 0)
		return isl_ast_build_get_no_type(build);

	pa = isl_pw_aff_copy(pa);
	return get_type_pw_aff(type_names, isl_pw_aff_copy(pa), pa, build);
}

/* Return the name of the first type in the list of "type_names"
 * such that the minimal value is less than or equal to any value
 * attained by any function in "lower_list" and
 * such that the maximal value is greater than or equal to
 * any value attained by any function in "upper_list".
 * If no such type can be found, then return the identifier
 * representing the absence of type information.
 */
__isl_give isl_id *isl_ast_type_names_get_pw_aff_list_bounds_type(
	__isl_keep isl_ast_type_names *type_names,
	__isl_keep isl_pw_aff_list *lower_list,
	__isl_keep isl_pw_aff_list *upper_list,
	__isl_keep isl_ast_build *build)
{
	if (!type_names)
		return NULL;
	if (type_names->n == 0)
		return isl_ast_build_get_no_type(build);

	lower_list = isl_pw_aff_list_copy(lower_list);
	upper_list = isl_pw_aff_list_copy(upper_list);
	return get_type(type_names, lower_list, upper_list, build);
}

/* Is the type called "id1" a subtype of the type called "id2"?
 * That is, is the range of values that "id1" can attain
 * a subset of that of "id2"?
 *
 * If "id1" is the same as "id2", then it is clearly a subtype.
 * Otherwise, look for the corresponding minimal and maximal values and
 * compare them.
 */
isl_bool isl_ast_type_names_is_subtype(
	__isl_keep isl_ast_type_names *type_names,
	__isl_keep isl_id *id1, __isl_keep isl_id *id2)
{
	int i;
	int pos1, pos2;
	isl_bool ok;

	if (!type_names || !id1 || !id2)
		return isl_bool_error;
	if (id1 == id2)
		return isl_bool_true;

	pos1 = -1;
	pos2 = -1;
	for (i = 0; i < type_names->n; ++i) {
		if (pos1 == -1 && id1 == type_names->name[i].name) {
			pos1 = i;
			if (pos2 != -1)
				break;
		}
		if (pos2 == -1 && id2 == type_names->name[i].name) {
			pos2 = i;
			if (pos1 != -1)
				break;
		}
	}
	if (pos1 == -1 || pos2 == -1)
		isl_die(isl_id_get_ctx(id1), isl_error_internal,
			"invalid type name identifier", return isl_bool_error);
	ok = isl_val_ge(type_names->name[pos1].min, type_names->name[pos2].min);
	if (ok < 0 || !ok)
		return ok;
	ok = isl_val_le(type_names->name[pos1].max, type_names->name[pos2].max);
	return ok;
}
