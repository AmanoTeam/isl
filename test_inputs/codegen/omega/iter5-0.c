for (uint32_t c0 = 2; c0 <= 9; c0 += 1)
  for (uint32_t c1 = c0 + 1; c1 <= min(16, 2 * c0); c1 += 1)
    s0(c0, c1);
