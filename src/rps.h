#pragma once
#include <array>
#include <utility>
namespace rps {
enum Rps { ROCK, PAPER, SCISSORS };

constexpr int num_actions = 3;
using Strategy = std::array<double, num_actions>;
using Regrets = std::array<double, num_actions>;
using Values = std::array<double, num_actions>;

int payoff(Rps own_action, Rps opponent_action);

Strategy normalize(const std::array<double, num_actions> &weights);

Strategy strategy_of_regrets(const Regrets &regrets);

Values action_values(const Strategy &opponent_strategy);

double expected_value(const Strategy &strategy, const Values &values);

void train_step(Regrets &regrets, Strategy &strategy_sum,
                const Strategy &opponent_strategy);

Strategy average_strategy(const Strategy &strategy_sum);

void print_strategy(const Strategy &strategy);

std::pair<Strategy, Strategy> play(Regrets regrets_p1, Regrets regrets_p2,
                                   int iterations = 100'000,
                                   int print_every = 0);
} // namespace rps
