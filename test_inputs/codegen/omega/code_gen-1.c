for (uint32_t c0 = 1; c0 <= 8; c0 += 1) {
  if (c0 >= 2) {
    if (c0 <= 6)
      for (uint32_t c1 = 0; c1 < c0 - 1; c1 += 1)
        s1(c0, c1);
    for (uint32_t c1 = c0 - 1; c1 <= 4; c1 += 1) {
      s1(c0, c1);
      s0(c0, c1);
    }
    for (uint32_t c1 = max(5, c0 - 1); c1 <= 7; c1 += 1)
      s0(c0, c1);
  } else {
    for (uint32_t c1 = 0; c1 <= 7; c1 += 1)
      s0(1, c1);
  }
}
