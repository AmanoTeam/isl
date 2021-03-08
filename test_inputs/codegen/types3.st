# An example where a cast to int64_t is required on both arguments
# of the min-expression.
# Otherwise, the comparison is performed in terms of uint64_t,
# which yields the wrong results when the iterator corresponding to b
# is equal to 0.
domain: "{ S[a,b,c] : 0 <= a < 2^32 and 0 <= b < 2^32-1 and -1 <= c <= a, b-1 }"
