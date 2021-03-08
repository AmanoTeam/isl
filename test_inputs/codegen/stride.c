for (uint32_t c0 = 0; c0 <= 100; c0 += 2) {
  for (uint32_t c3 = 0; c3 <= 100; c3 += 1)
    A(c0, c3);
  for (uint32_t c2 = 0; c2 <= 100; c2 += 1)
    B(c0, c2);
}
