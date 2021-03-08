for (uint32_t c0 = 0; c0 <= 9; c0 += 1)
  for (uint32_t c1 = 0; c1 <= 9; c1 += 1) {
    if (c0 == 0)
      A(c1);
    B(c0, c1);
  }
