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

Strategy normalize(const std::array<double, 3> &array_sum) {
  double sum_of_strategies = array_sum[0] + array_sum[1] + array_sum[2];
  Strategy strat{};
  if (sum_of_strategies > 0) {
    for (int i = 0; i < 3; ++i) {
      strat[i] = array_sum[i] / sum_of_strategies;
    }
  } else {
    for (int i = 0; i < 3; ++i) {
      strat[i] = 1.0 / 3.0;
    }
  }
  return strat;
}

Strategy strategy_of_regrets(const Regrets &regrets) {
  Regrets pos_regrets = {std::max(regrets[0], 0.0), std::max(regrets[1], 0.0),
                         std::max(regrets[2], 0.0)};
  return normalize(pos_regrets);
}

Strategy average_strategy(const Strategy &strategy_sum) {
  return normalize(strategy_sum);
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

double expected_value(const Strategy &o, const Values &u) {
  double res = 0.0;
  for (int i = 0; i < 3; ++i) {
    res += o[i] * u[i];
  }
  return res;
}

void train_step(Regrets &regrets, Strategy &strategy_sum, const Strategy &opp) {
  Strategy player_strat = strategy_of_regrets(regrets);
  Values u = action_values(opp);
  double ev = expected_value(player_strat, u);
  for (int i = 0; i < 3; ++i) {
    regrets[i] += u[i] - ev;
  }
  for (int i = 0; i < 3; ++i) {
    strategy_sum[i] += player_strat[i];
  }
}
