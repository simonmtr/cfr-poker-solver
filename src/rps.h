#pragma once
#include <array>

enum Rps { ROCK, PAPER, SCISSORS };

using Strategy = std::array<double, 3>;

int payoff(Rps a, Rps b);

bool approx_eq(double x, double y);
