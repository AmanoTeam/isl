if (n >= -1 && n <= 9) {
  if (n >= 0)
    S1(n);
  S1((uint32_t) n + 1);
}
