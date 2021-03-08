for (uint32_t c0 = 1; c0 <= 100; c0 += 1) {
  if (c0 >= 61) {
    for (uint32_t c1 = 1; c1 <= 100; c1 += 1)
      for (uint32_t c2 = 1; c2 <= 100; c2 += 1)
        for (uint32_t c3 = 1; c3 <= 100; c3 += 1)
          for (uint32_t c4 = 1; c4 <= 100; c4 += 1)
            s1(c0, c1, c2, c3, c4);
  } else if (c0 <= 4) {
    for (uint32_t c1 = 1; c1 <= 100; c1 += 1)
      for (uint32_t c2 = 1; c2 <= 100; c2 += 1)
        for (uint32_t c3 = 1; c3 <= 100; c3 += 1)
          for (uint32_t c4 = 1; c4 <= 100; c4 += 1)
            s1(c0, c1, c2, c3, c4);
  } else {
    for (uint32_t c1 = 1; c1 <= 100; c1 += 1)
      for (uint32_t c2 = 1; c2 <= 100; c2 += 1)
        for (uint32_t c3 = 1; c3 <= 100; c3 += 1)
          for (uint32_t c4 = 1; c4 <= 100; c4 += 1) {
            s1(c0, c1, c2, c3, c4);
            s0(c0, c1, c2, c3, c4);
          }
  }
}
