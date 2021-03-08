# An example with an affine combination of iterators in a function call
# where some subexpression exceeds the type, but the entire expression
# does not.  This means that no cast is required to evaluate the expression
# since the expression is assumed to be evaluated in two's complement and
# therefore any extra bits that may be needed to represent intermediate results
# can be ignored.
# Note that the guard around the statement does need to deal
# with expressions that exceed the type, so that casts are needed there.
domain: "{ S1[i,j,k] : 0 <= i,j,k < 2^32 - 1; \
           S2[i,j,k] : 0 <= i,j,k,i+j-k < 2^32 - 1 }"
child:
  schedule: "[{ S1[i,j,k] -> [i]; S2[i,j,k] -> [i+j-k] }, \
              { S1[i,j,k] -> [j]; S2[i,j,k] -> [j] }, \
              { S1[i,j,k] -> [k]; S2[i,j,k] -> [k] }]"
