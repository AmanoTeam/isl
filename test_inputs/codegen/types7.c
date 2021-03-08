for (uint32_t c0 = 0; c0 <= 4294967294; c0 += 1)
  for (uint32_t c1 = 0; c1 <= 4294967294; c1 += 1)
    for (uint32_t c2 = 0; c2 <= 4294967294; c2 += 1) {
      if ((uint64_t) c0 + (uint64_t) c2 >= (uint64_t) c1 && (uint64_t) c1 + 4294967294 >= (uint64_t) c0 + (uint64_t) c2)
        S2(c0 - c1 + c2, c1, c2);
      S1(c0, c1, c2);
    }
