for (int32_t c0 = -9; c0 <= 9; c0 += 1)
  for (uint32_t c1 = max(1, -c0 + 1); c1 <= min(10, -(uint32_t) c0 + 10); c1 += 1)
    s0(c0, c1);
