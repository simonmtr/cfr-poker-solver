#include "rps.h"
#include <algorithm>
#include <array>
#include <iostream>
namespace rps {
constexpr std::array<std::array<int, num_actions>, num_actions> payoff_table =
    {{
        {0, -1, 1},
        {1, 0, -1},
        {-1, 1, 0},
    }};

int payoff(Rps own_action, Rps opponent_action) {
  return payoff_table[own_action][opponent_action];
}

Strategy normalize(const std::array<double, num_actions> &weights) {
  double total = 0.0;
  for (int a = 0; a < num_actions; ++a) {
    total += weights[a];
  }
  Strategy strategy{};
  if (total > 0.0) {
    for (int a = 0; a < num_actions; ++a) {
      strategy[a] = weights[a] / total;
    }
  } else {
    for (int a = 0; a < num_actions; ++a) {
      strategy[a] = 1.0 / num_actions;
    }
  }
  return strategy;
}

Strategy strategy_of_regrets(const Regrets &regrets) {
  Regrets positive_regrets{};
  for (int a = 0; a < num_actions; ++a) {
    positive_regrets[a] = std::max(regrets[a], 0.0);
  }
  return normalize(positive_regrets);
}

Strategy average_strategy(const Strategy &strategy_sum) {
  return normalize(strategy_sum);
}

Values action_values(const Strategy &opponent_strategy) {
  Values values{};
  for (int own = 0; own < num_actions; ++own) {
    for (int opponent = 0; opponent < num_actions; ++opponent) {
      values[own] += opponent_strategy[opponent] *
                     payoff(static_cast<Rps>(own), static_cast<Rps>(opponent));
    }
  }
  return values;
}

double expected_value(const Strategy &strategy, const Values &values) {
  double value = 0.0;
  for (int a = 0; a < num_actions; ++a) {
    value += strategy[a] * values[a];
  }
  return value;
}

void train_step(Regrets &regrets, Strategy &strategy_sum,
                const Strategy &opponent_strategy) {
  const Strategy strategy = strategy_of_regrets(regrets);
  const Values values = action_values(opponent_strategy);
  const double value = expected_value(strategy, values);
  for (int a = 0; a < num_actions; ++a) {
    regrets[a] += values[a] - value;
  }
  for (int a = 0; a < num_actions; ++a) {
    strategy_sum[a] += strategy[a];
  }
}

void print_strategy(const Strategy &strategy) {
  std::cout << strategy[0] << " | " << strategy[1] << " | " << strategy[2]
            << '\n';
}

std::pair<Strategy, Strategy> play(Regrets regrets_p1, Regrets regrets_p2,
                                   int iterations, int print_every) {
  Strategy strategy_sum_p1 = {0.0, 0.0, 0.0};
  Strategy strategy_sum_p2 = {0.0, 0.0, 0.0};
  for (int i = 1; i <= iterations; ++i) {
    const Strategy strategy_p1 = strategy_of_regrets(regrets_p1);
    const Strategy strategy_p2 = strategy_of_regrets(regrets_p2);
    train_step(regrets_p1, strategy_sum_p1, strategy_p2);
    train_step(regrets_p2, strategy_sum_p2, strategy_p1);
    if (print_every > 0 && i % print_every == 0) {
      const Strategy average_p1 = average_strategy(strategy_sum_p1);
      const Strategy average_p2 = average_strategy(strategy_sum_p2);
      std::cout << "Iteration: " << i << '\n';
      std::cout << "Player 1: ";
      print_strategy(strategy_p1);
      std::cout << "AVG strat: ";
      print_strategy(average_p1);
      std::cout << "Player 2: ";
      print_strategy(strategy_p2);
      std::cout << "AVG strat: ";
      print_strategy(average_p2);
    }
  }
  return {average_strategy(strategy_sum_p1), average_strategy(strategy_sum_p2)};
}
} // namespace rps
