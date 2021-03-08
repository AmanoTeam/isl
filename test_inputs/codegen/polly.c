if ((int64_t) p_0 >= (int64_t) p_1 + 1) {
  for (uint32_t c0 = 0; (int32_t) c0 <= p_1 - 4 * floord((int64_t) p_1 + 2, 4); c0 += 1)
    Stmt2(c0);
  if (4 * floord((int64_t) p_1 + 2, 4) >= (int64_t) p_1 + 1)
    for (uint32_t c0 = 0; c0 <= (uint32_t) p_1 - 4 * floord((int64_t) p_1 + 2, 4) + 4; c0 += 1)
      Stmt2(c0);
} else if ((int64_t) p_0 >= (int64_t) p_1 + 4 * floord((int64_t) p_0 - (int64_t) p_1, 4) + 1) {
  for (uint32_t c0 = 0; (int32_t) c0 <= p_0 - 4 * floord((int64_t) p_0 + 2, 4); c0 += 1)
    Stmt2(c0);
  if (4 * floord((int64_t) p_0 + 2, 4) >= (int64_t) p_0 + 1)
    for (uint32_t c0 = 0; c0 <= (uint32_t) p_0 - 4 * floord((int64_t) p_0 + 2, 4) + 4; c0 += 1)
      Stmt2(c0);
} else if (4 * floord((int64_t) p_0 + 2, 4) >= (int64_t) p_0 + 1) {
  for (uint32_t c0 = 0; c0 <= (uint32_t) p_0 - 4 * floord((int64_t) p_0 + 2, 4) + 4; c0 += 1)
    Stmt2(c0);
} else {
  for (uint32_t c0 = 0; c0 <= (uint32_t) p_0 - 4 * (uint32_t) floord(p_0 + 2, 4); c0 += 1)
    Stmt2(c0);
}
