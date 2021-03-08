for (uint32_t c0 = 0; c0 <= 1; c0 += 1)
  for (uint32_t c5 = 0; c5 <= 30; c5 += 1)
    for (uint32_t c6 = max(0, 2 * (int32_t) c5 - 32); c6 <= 30; c6 += 1) {
      if (2 * length + c6 >= 2 * (length % 16) + 2 && 2 * (length % 16) >= c6 + 2 && (2 * (int32_t) c5 - (int32_t) c6) % 32 == 0 && (-(2 * (length % 16)) + 2 * length + 2 * c5 - c6) % 64 == 0)
        S_3(c0, 0, -(length % 32) + length + c5);
      if (length <= 15 && length >= c5 + 1 && c6 >= 1 && length >= c6)
        S_0(c0, c5, c6 - 1);
    }
