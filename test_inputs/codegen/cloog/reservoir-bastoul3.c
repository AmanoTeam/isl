for (uint32_t c0 = 3; c0 <= 9; c0 += 1)
  for (uint32_t c1 = max((int32_t) c0 - 6, -(int32_t) (c0 % 2) + 2); c1 <= min(3, c0 - 2); c1 += 2)
    S1(c0, c1, (c0 - c1) / 2);
