if (n % 2 == 0)
  for (uint32_t c0 = (uint32_t) (-n / 2) + 2 * (uint32_t) floord(n - 1, 4) + 2; c0 <= 100; c0 += 2)
    S(c0);
