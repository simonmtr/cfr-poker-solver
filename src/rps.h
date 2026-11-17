#pragma once
#include <array>

enum Rps { ROCK, PAPER, SCISSORS };

using Strategy = std::array<double, 3>;
using Regrets = std::array<double, 3>;
using Values = std::array<double, 3>;

int payoff(Rps a, Rps b);

bool approx_eq(double x, double y);

Strategy strategy_of_regrets(const Regrets &regrets);

Values action_values(const Strategy &opp_strategy);
