#include "rps.h"
#include <cassert>
#include <iostream>

void test_approx_eq() {
  assert(approx_eq(0.1 + 0.2, 0.3));
  assert(!approx_eq(1.0, 1.1));
}

void test_payoff() {
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      Rps a = static_cast<Rps>(i);
      Rps b = static_cast<Rps>(j);
      assert(payoff(a, b) == -payoff(b, a));
    }
  }
}

int main() {
  test_approx_eq();
  test_payoff();
  std::cout << "Tests green\n";
}
