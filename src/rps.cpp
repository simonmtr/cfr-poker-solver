#include "rps.h"
#include <array>
#include <cmath>

bool approx_eq(double x, double y) {
  constexpr double tolerance = 1e-9;
  return std::abs(x - y) <= tolerance;
}

constexpr std::array<std::array<int, 3>, 3> payoff_table = {{
    {0, -1, 1},
    {1, 0, -1},
    {-1, 1, 0},
}};

int payoff(Rps a, Rps b) { return payoff_table[a][b]; }

Strategy strategy_of_regrets() {}
