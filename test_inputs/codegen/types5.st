# An example where the upper bound on the second loop
# could be cast to a smaller type, but this is not required for correctness.
domain: "{ S[a,b] : 0 <= a < 2^40 and 0 <= b <= 10 + (a mod 8) }"
