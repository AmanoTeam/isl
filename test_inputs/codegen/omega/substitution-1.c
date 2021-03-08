for (uint32_t c0 = 0; c0 <= 14; c0 += 1)
  for (uint32_t c1 = max(2 * (int32_t) c0 - 12, -(int32_t) c0 + 3 * (int32_t) ((c0 + 1) / 2)); c1 <= min(2 * c0, c0 / 2 + 9); c1 += 3)
    s0((2 * c0 - c1) / 3, (-c0 + 2 * c1) / 3);
