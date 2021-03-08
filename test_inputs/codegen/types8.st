# An example where a cast is required to evaluate a condition
# that involves constant stealing.
domain: "[n, i] -> { S[] : 2099197 + 1023 * i//1024 <= n }"
child:
    context: "[n, i] -> { [] : -10 <= n <= 2^31 - 1 and -1 <= i <= 2^31-2 }"
