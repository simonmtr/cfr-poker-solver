#pragma once
#include <array>
#include <utility>
namespace rps {
enum Rps { ROCK, PAPER, SCISSORS };

using Strategy = std::array<double, 3>;
using Regrets = std::array<double, 3>;
using Values = std::array<double, 3>;

int payoff(Rps a, Rps b);

Strategy normalize(const std::array<double, 3> &array_sum);

Strategy strategy_of_regrets(const Regrets &regrets);

Values action_values(const Strategy &opp_strategy);

double expected_value(const Strategy &o, const Values &u);

void train_step(Regrets &regrets, Strategy &strategy_sum, const Strategy &opp);

Strategy average_strategy(const Strategy &strategy_sum);

void print_strategy(const Strategy &strat);

std::pair<Strategy, Strategy> play(Regrets regret1, Regrets regret2,
                                   int iterations = 100'000,
                                   int print_every = 0);
} // namespace rps
