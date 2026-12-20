#pragma once
#include <iostream>
inline int failures = 0;
#define CHECK(x)                                                               \
  do {                                                                         \
    if (!(x)) {                                                                \
      std::cerr << __FILE__ << ":" << __LINE__ << ": " << #x << " failed\n";   \
      failures += 1;                                                           \
    }                                                                          \
  } while (false)
