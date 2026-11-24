#pragma once
#include <array>

enum Rps { ROCK, PAPER, SCISSORS };

using Strategy = std::array<double, 3>;
using Regrets = std::array<double, 3>;
using Values = std::array<double, 3>;

int payoff(Rps a, Rps b);

bool approx_eq(double x, double y);

Strategy normalize(const std::array<double, 3> &array_sum);

Strategy strategy_of_regrets(const Regrets &regrets);

Values action_values(const Strategy &opp_strategy);

double expected_value(const Strategy &o, const Values &u);

void train_step(Regrets &regrets, Strategy &strategy_sum, const Strategy &opp);

Strategy average_strategy(const Strategy &strategy_sum);
