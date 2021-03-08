for (uint32_t c0 = 0; c0 <= 8; c0 += 1) {
  for (uint32_t c1 = 0; c1 <= -c0 + 8; c1 += 1)
    for (uint32_t c2 = 10 * c0; c2 <= 10 * c0 + 9; c2 += 1) {
      A(c2, 10 * c1);
      A(c2, 10 * c1 + 1);
      A(c2, 10 * c1 + 2);
      A(c2, 10 * c1 + 3);
      A(c2, 10 * c1 + 4);
      A(c2, 10 * c1 + 5);
      A(c2, 10 * c1 + 6);
      A(c2, 10 * c1 + 7);
      A(c2, 10 * c1 + 8);
      A(c2, 10 * c1 + 9);
    }
  for (uint32_t c1 = -c0 + 9; c1 <= -c0 + 10; c1 += 1)
    for (uint32_t c2 = 10 * c0; c2 <= min(10 * c0 + 9, -10 * c1 + 100); c2 += 1)
      for (uint32_t c3 = 10 * c1; c3 <= min(10 * c1 + 9, -c2 + 100); c3 += 1)
        A(c2, c3);
}
for (uint32_t c0 = 9; c0 <= 10; c0 += 1)
  for (uint32_t c1 = 0; c1 <= -c0 + 10; c1 += 1)
    for (uint32_t c2 = 10 * c0; c2 <= min(10 * c0 + 9, -10 * c1 + 100); c2 += 1)
      for (uint32_t c3 = 10 * c1; c3 <= min(10 * c1 + 9, -c2 + 100); c3 += 1)
        A(c2, c3);
