# An example where the upper bound on the inner loop
# needs to be cast to a signed type.
# Otherwise, -1 is converted to an unsigned number and
# not considered to be smaller than, say, 0.
domain: "{ S[a,b] : 0 <= a < 2^31-1 and -1 <= b <= a }"
