# An example where the initial value may attain a value
# that cannot be represented by a 32 bit unsigned integer,
# requiring a larger type for the loop iterator,
# even though the value of the iterator after any increment
# does always fit within a 32 bit unsigned integer.
domain: "[m,n] -> { S[i] : m <= i <= n }"
child:
  context: "[m,n] -> { [] : 0 <= m <= 2^32 and 0 <= n < 2^32 - 1 }"
