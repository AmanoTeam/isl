if (P2 >= 0 && P2 <= 3 && P1 == P2)
  for (uint32_t c0 = 0; c0 <= min(2, -(uint32_t) P2 + 4); c0 += 1)
    for (uint32_t c2 = -(((uint32_t) P2 + c0 + 2) % 3) + 2; c2 <= 3; c2 += 3)
      s0(c0, c0, c2, c2);
