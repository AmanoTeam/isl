for (uint32_t c0 = 0; c0 <= 10; c0 += 1)
  for (uint32_t c1 = max(2 * (int32_t) c0 - 4, (int32_t) c0); c1 <= min(2 * c0, c0 + 6); c1 += 1)
    s0(2 * c0 - c1, -c0 + c1);
