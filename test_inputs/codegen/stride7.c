for (uint32_t c0 = 2; c0 <= 100; c0 += 64)
  for (uint32_t c2 = c0 - 1; c2 <= 120; c2 += 1)
    s2(c0, c2);
for (uint32_t c0 = 66; c0 <= 200; c0 += 64)
  for (uint32_t c2 = 122; c2 <= c0 + 62; c2 += 1)
    s4(c0, c2);
