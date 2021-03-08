for (uint32_t c0 = 0; c0 <= 99; c0 += 1) {
  if (c0 >= 4 && c0 <= 6) {
    for (uint32_t c1 = 0; c1 <= 99; c1 += 1)
      A(c0, c1);
  } else {
    for (uint32_t c1 = 0; c1 <= 99; c1 += 1)
      A(c0, c1);
  }
}
