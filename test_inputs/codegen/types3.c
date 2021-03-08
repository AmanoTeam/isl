for (uint64_t c0 = 0; c0 <= 4294967295; c0 += 1)
  for (uint32_t c1 = 0; c1 <= 4294967294; c1 += 1)
    for (int64_t c2 = -1; c2 <= min((int64_t) c0, (int64_t) c1 - 1); c2 += 1)
      S(c0, c1, c2);
