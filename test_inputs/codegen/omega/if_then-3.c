if (n >= 2) {
  for (uint32_t c0 = 1; c0 <= 100; c0 += 1) {
    s0(c0);
    for (uint32_t c1 = 1; c1 <= 100; c1 += 1) {
      s1(c0, c1);
      s2(c0, c1);
    }
  }
} else {
  for (uint32_t c0 = 1; c0 <= 100; c0 += 1)
    for (uint32_t c1 = 1; c1 <= 100; c1 += 1)
      s2(c0, c1);
}
