#include "rps.h"
#include <algorithm>
#include <array>
#include <iostream>
namespace rps {
constexpr std::array<std::array<int, 3>, 3> payoff_table = {{
    {0, -1, 1},
    {1, 0, -1},
    {-1, 1, 0},
}};

int payoff(Rps a, Rps b) { return payoff_table[a][b]; }

Strategy normalize(const std::array<double, 3> &weights) {
  double total = weights[0] + weights[1] + weights[2];
  Strategy strat{};
  if (total > 0) {
    for (int i = 0; i < 3; ++i) {
      strat[i] = weights[i] / total;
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

void print_strategy(const Strategy &strat) {
  std::cout << strat[0] << " | " << strat[1] << " | " << strat[2] << '\n';
}

std::pair<Strategy, Strategy> play(Regrets regret1, Regrets regret2,
                                   int iterations, int print_every) {
  Strategy sum1 = {0, 0, 0};
  Strategy sum2 = {0, 0, 0};
  for (int i = 1; i <= iterations; ++i) {
    Strategy strat1 = strategy_of_regrets(regret1);
    Strategy strat2 = strategy_of_regrets(regret2);
    train_step(regret1, sum1, strat2);
    train_step(regret2, sum2, strat1);
    if (print_every > 0 && i % print_every == 0) {
      Strategy avgstrat1 = average_strategy(sum1);
      Strategy avgstrat2 = average_strategy(sum2);
      std::cout << "Iteration: " << i << '\n';
      std::cout << "Player 1: ";
      print_strategy(strat1);
      std::cout << "AVG strat: ";
      print_strategy(avgstrat1);
      std::cout << "Player 2: ";
      print_strategy(strat2);
      std::cout << "AVG strat: ";
      print_strategy(avgstrat2);
    }
  }
  return {average_strategy(sum1), average_strategy(sum2)};
}
} // namespace rps
