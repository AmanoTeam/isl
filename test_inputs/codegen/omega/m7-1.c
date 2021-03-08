for (uint32_t c0 = 1; c0 <= 9; c0 += 1) {
  if ((c0 + 1) % 2 == 0) {
    for (uint32_t c1 = 1; c1 <= 9; c1 += 1)
      s0(c1, c0);
  } else {
    for (uint32_t c1 = 1; c1 <= 9; c1 += 1) {
      s0(c1, c0);
      s1(c1, c0);
    }
  }
}
