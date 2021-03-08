for (uint32_t c0 = 1; c0 <= 11; c0 += 1) {
  for (uint32_t c1 = max(1, (int32_t) c0 - 3); (int32_t) c1 <= min((int32_t) c0, -(int32_t) c0 + 8); c1 += 1)
    s1(c1, c0 - c1 + 1);
  for (uint32_t c1 = max(1, -(int32_t) c0 + 9); (int32_t) c1 <= min((int32_t) c0 - 4, -(int32_t) c0 + 12); c1 += 1)
    s0(c1, c0 + c1 - 8);
  for (uint32_t c1 = max((int32_t) c0 - 3, -(int32_t) c0 + 9); c1 <= min(c0, -c0 + 12); c1 += 1) {
    s0(c1, c0 + c1 - 8);
    s1(c1, c0 - c1 + 1);
  }
  for (uint32_t c1 = max((int32_t) c0 - 3, -(int32_t) c0 + 13); c1 <= min(8, c0); c1 += 1)
    s1(c1, c0 - c1 + 1);
  for (uint32_t c1 = max((int32_t) c0 + 1, -(int32_t) c0 + 9); c1 <= min(8, -c0 + 12); c1 += 1)
    s0(c1, c0 + c1 - 8);
}
