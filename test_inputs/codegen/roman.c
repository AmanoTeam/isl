for (uint32_t c1 = 0; (int64_t) c1 <= min((int64_t) np1 - (int64_t) i, -(int64_t) i + 1); c1 += 1) {
  S_9(c1);
  S_12(c1);
}
for (uint32_t c1 = max(0, -(int64_t) i + 2); c1 <= -((-(uint64_t) np1 + (uint64_t) i + 4294967295) % 4294967296) + 4294967295; c1 += 1) {
  S_9(c1);
  S_10(c1);
  for (uint32_t c3 = 0; (int64_t) c3 <= min(19, (int64_t) i + (int64_t) c1 - 3); c3 += 1) {
    S_15(c1, c3);
    for (uint32_t c5 = 0; c5 < c3; c5 += 1) {
      S_16(c1, c3, c5);
      S_17(c1, c3, c5);
    }
    S_16(c1, c3, c3);
    S_18(c1, c3);
    S_24(c1, c3);
    S_19(c1, c3);
  }
  if ((uint32_t) i + c1 <= 21) {
    S_15(c1, (uint32_t) i + c1 - 2);
    for (uint32_t c5 = 0; c5 < (uint32_t) i + c1 - 2; c5 += 1) {
      S_16(c1, (uint32_t) i + c1 - 2, c5);
      S_17(c1, (uint32_t) i + c1 - 2, c5);
    }
    S_16(c1, (uint32_t) i + c1 - 2, (uint32_t) i + c1 - 2);
    S_18(c1, (uint32_t) i + c1 - 2);
    S_24(c1, (uint32_t) i + c1 - 2);
  }
  S_12(c1);
}
