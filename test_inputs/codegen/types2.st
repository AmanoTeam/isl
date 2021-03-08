# An example where the loop iterator cannot be represented
# by a 32 bit unsigned integer because the iterator
# still gets incremented before detecting that it no longer
# satisfies the upper bound.
domain: "{ S[i] : 0 <= i < 2^32 }"
