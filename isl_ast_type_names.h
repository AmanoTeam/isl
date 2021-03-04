#ifndef ISL_AST_TYPE_NAMES_H
#define ISL_AST_TYPE_NAMES_H

#include <isl/id.h>
#include <isl/val.h>
#include <isl/set.h>
#include <isl/aff.h>
#include <isl/ast_build.h>

/* The description of a type.
 *
 * "min" and "max" are the minimal and maximal values
 * of the range covered by the type.
 * "name" is the name of the type.
 */
struct isl_ast_type_name {
	isl_val *min;
	isl_val *max;
	isl_id *name;
};

/* A sequence of type descriptions.
 *
 * "n" is the number of types.
 * "name" is of size "n" and contains the actual types.
 */
struct isl_ast_type_names {
	int ref;

	int n;
	struct isl_ast_type_name name[];
};
typedef struct isl_ast_type_names isl_ast_type_names;

__isl_give isl_ast_type_names *isl_ast_type_names_alloc(
	__isl_take isl_pw_multi_aff_list *type_names);
__isl_give isl_ast_type_names *isl_ast_type_names_copy(
	__isl_keep isl_ast_type_names *type_names);
__isl_null isl_ast_type_names *isl_ast_type_names_free(
	__isl_take isl_ast_type_names *type_names);

__isl_give isl_id *isl_ast_type_names_get_iterator_type(
	__isl_keep isl_ast_type_names *type_names,
	__isl_keep isl_set *lower_set, __isl_keep isl_set *upper_set,
	__isl_keep isl_ast_build *build);
__isl_give isl_id *isl_ast_type_names_get_aff_type(
	__isl_keep isl_ast_type_names *type_names, __isl_keep isl_aff *aff,
	__isl_keep isl_ast_build *build);
__isl_give isl_id *isl_ast_type_names_get_pw_aff_type(
	__isl_keep isl_ast_type_names *type_names, __isl_keep isl_pw_aff *pa,
	__isl_keep isl_ast_build *build);
__isl_give isl_id *isl_ast_type_names_get_pw_aff_list_bounds_type(
	__isl_keep isl_ast_type_names *type_names,
	__isl_keep isl_pw_aff_list *lower_list,
	__isl_keep isl_pw_aff_list *upper_list,
	__isl_keep isl_ast_build *build);

isl_bool isl_ast_type_names_is_subtype(
	__isl_keep isl_ast_type_names *type_names,
	__isl_keep isl_id *id1, __isl_keep isl_id *id2);

#endif
