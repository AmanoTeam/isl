for (uint32_t c0 = 0; c0 <= 2; c0 += 1)
  for (uint32_t c1 = max(max(0, (int32_t) b0 - 4 * (int32_t) c0 - 1), -4 * (int32_t) b0 - 4 * (int32_t) c0 + 1); c1 <= 1; c1 += 1) {
    if (b0 >= 1 && 4 * c0 + c1 >= 1)
      for (uint32_t c2 = 1; c2 <= 2; c2 += 1)
        for (uint32_t c3 = 1; c3 <= 14; c3 += 1)
          write(c0, c1, 8 * b0 + c2 - 5, c3);
    if (b0 <= 1)
      for (uint32_t c2 = max(max(3, -8 * (int32_t) b0 + 6), 8 * (int32_t) c0 - 2 * (int32_t) c1 - 10); c2 <= min(min(7, 8 * c0 + 6), -8 * c0 + 2 * c1 + 22); c2 += 1)
        if (4 * c0 + c1 + 1 >= 2 * ((2 * c1 + c2 - 1) / 4) && (2 * c1 + c2 - 1) % 4 >= 1 && ((2 * c1 + c2 - 1) % 4) + 11 >= 2 * c2)
          for (uint32_t c3 = 1; c3 <= 14; c3 += 1)
            write(c0, c1, 8 * b0 + c2 - 5, c3);
  }
