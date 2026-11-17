#include "rps.h"
#include <algorithm>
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

Strategy strategy_of_regrets(const Regrets &regrets) {
  Regrets pos_regrets = {std::max(regrets[0], 0.0), std::max(regrets[1], 0.0),
                         std::max(regrets[2], 0.0)};
  double sum_of_regrets = pos_regrets[0] + pos_regrets[1] + pos_regrets[2];
  Strategy strat{};
  if (sum_of_regrets > 0) {
    for (int i = 0; i < 3; ++i) {
      strat[i] = pos_regrets[i] / sum_of_regrets;
    }
  } else {
    for (int i = 0; i < 3; ++i) {
      strat[i] = 1.0 / 3.0;
    }
  }
  return strat;
}

Values action_values(const Strategy &opp_strategy) {
  Values vals{};
  for (int player = 0; player < 3; ++player) {
    for (int opp = 0; opp < 3; ++opp) {
      vals[player] += opp_strategy[opp] *
                      payoff(static_cast<Rps>(player), static_cast<Rps>(opp));
    }
  }
  return vals;
}
