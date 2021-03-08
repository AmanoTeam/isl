for (uint32_t c0 = 0; (int32_t) c0 < (int32_t) n - 31; c0 += 32)
  for (uint32_t c1 = 0; c1 <= n; c1 += 32) {
    if (n >= c1 + 32) {
      for (uint32_t c2 = 0; c2 <= 31; c2 += 1)
        for (uint32_t c3 = 0; c3 <= 31; c3 += 1)
          S_1(c0 + c2, c1 + c3);
    } else {
      for (uint32_t c2 = 0; c2 <= 31; c2 += 1) {
        for (uint32_t c3 = 0; c3 < n - c1; c3 += 1)
          S_1(c0 + c2, c1 + c3);
        S_2(c0 + c2);
      }
    }
  }
for (uint32_t c1 = 0; c1 < n; c1 += 32) {
  if (n >= c1 + 32) {
    for (uint32_t c2 = 0; c2 < n % 32; c2 += 1)
      for (uint32_t c3 = 0; c3 <= 31; c3 += 1)
        S_1(-((n + 32) % 32) + n + c2, c1 + c3);
  } else {
    for (uint32_t c2 = 0; c2 < n - c1; c2 += 1) {
      for (uint32_t c3 = 0; c3 < n - c1; c3 += 1)
        S_1(c1 + c2, c1 + c3);
      S_2(c1 + c2);
    }
  }
}
