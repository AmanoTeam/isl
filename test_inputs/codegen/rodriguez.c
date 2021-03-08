for (int32_t c0 = -24; c0 <= 60; c0 += 3)
  for (int32_t c1 = 2 * floord(-c0, 5) - 15 * (int32_t) (((uint32_t) c0 + 6 * (uint32_t) floord(-c0, 5) + 57) / 45) + 15; c1 <= min((-c0 / 3) + 60, (int32_t) ((-2 * (uint32_t) c0 + 120) / 5) + 36); c1 += 15)
    if (42 * c1 >= c0 + 90 * floord(-c0 + 42 * c1 - 13, 90) + 90)
      S(c0, c1);
