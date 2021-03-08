for (int32_t c1 = -1024; c1 <= 0; c1 += 32)
  for (uint32_t c2 = max(-(int32_t) ((niter - 1) % 32) + (int32_t) niter - 1, -(int32_t) ((niter - (uint32_t) c1) % 32) + (int32_t) niter - c1 - 32); c2 <= min(niter + 1022, niter - (uint32_t) c1 - 1); c2 += 32)
    for (uint32_t c5 = max(max(0, -c1 - 1023), (int32_t) niter - c1 - (int32_t) c2 - 32); c5 <= min(min(31, -(uint32_t) c1), niter - (uint32_t) c1 - c2 - 1); c5 += 1)
      S_4(niter - 1, -(uint32_t) c1 - c5);
