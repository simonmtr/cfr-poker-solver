#include "rps.h"
#include <cmath>
#include <iostream>
int failures = 0;
#define CHECK(x)                                                               \
  do {                                                                         \
    if (!(x)) {                                                                \
      std::cerr << __FILE__ << ":" << __LINE__ << ": " << #x << " failed\n";   \
      failures += 1;                                                           \
    }                                                                          \
  } while (false)
using namespace rps;
bool approx_eq(double x, double y) {
  constexpr double tolerance = 1e-9;
  return std::abs(x - y) <= tolerance;
}

void test_approx_eq() {
  CHECK(approx_eq(0.1 + 0.2, 0.3));
  CHECK(!approx_eq(1.0, 1.1));
}

bool array_eq(const Strategy &x, const Strategy &y) {
  return approx_eq(x[0], y[0]) && approx_eq(x[1], y[1]) &&
         approx_eq(x[2], y[2]);
}

void test_array_eq() {
  CHECK(array_eq({0, 0, 0}, {0, 0, 0}));
  CHECK(array_eq({0, 0, 0.1 + 0.2}, {0, 0, 0.3}));
}

void test_payoff() {
  CHECK(payoff(PAPER, ROCK) == 1);
  CHECK(payoff(ROCK, PAPER) == -1);
  CHECK(payoff(SCISSORS, SCISSORS) == 0);
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      Rps a = static_cast<Rps>(i);
      Rps b = static_cast<Rps>(j);
      CHECK(payoff(a, b) == -payoff(b, a));
    }
  }
}

void test_normalize() {
  CHECK(array_eq(normalize({1.0, 3.0, 0}), {0.25, 0.75, 0}));
  CHECK(array_eq(normalize({0, 0, 0}), {1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0}));
}

void test_strategy_of_regrets() {
  CHECK(array_eq(strategy_of_regrets({1, -2, 3}), {0.25, 0, 0.75}));
  CHECK(array_eq(strategy_of_regrets({-1, -1, 0}),
                 {1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0}));
  CHECK(array_eq(strategy_of_regrets({0, 0, 0}),
                 {1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0}));
}

void test_action_values() {
  CHECK(array_eq(action_values({0.4, 0.3, 0.3}), {0, 0.1, -0.1}));
  CHECK(array_eq(action_values({1, 0, 0}), {0, 1, -1}));
  CHECK(array_eq(action_values({1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0}), {0, 0, 0}));
}

void test_expected_value() {
  CHECK(approx_eq(expected_value({0, 1, 0}, {0, 0.1, -0.1}), 0.1));
  CHECK(approx_eq(
      expected_value({1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0}, {0, 0.1, -0.1}), 0));
}

void test_average_strategy() {
  CHECK(array_eq(average_strategy({1.0, 3.0, 0}), {0.25, 0.75, 0}));
  CHECK(
      array_eq(average_strategy({0, 0, 0}), {1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0}));
}

void test_train_step() {
  Regrets regrets{};
  Strategy strategy_sum{};
  Strategy opp = {0.4, 0.3, 0.3};
  train_step(regrets, strategy_sum, opp);
  CHECK(array_eq(regrets, {0, 0.1, -0.1}));
  CHECK(array_eq(strategy_sum, {1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0}));
  train_step(regrets, strategy_sum, opp);
  CHECK(array_eq(regrets, {-0.1, 0.1, -0.3}));
  CHECK(array_eq(strategy_sum, {1.0 / 3.0, 4.0 / 3.0, 1.0 / 3.0}));
}

void test_play() {
  constexpr int num_games = 100'000;
  Regrets regret1 = {1, 0, 0};
  Regrets regret2 = {0, 1, 0};
  std::pair<Strategy, Strategy> p = play(regret1, regret2, num_games);
  for (int i = 0; i < 3; ++i) {
    CHECK(std::abs(p.first[i] - (1.0 / 3.0)) < 0.01);
    CHECK(std::abs(p.second[i] - (1.0 / 3.0)) < 0.01);
  }
}

void test_biased() {
  constexpr int num_games = 100'000;
  Regrets regrets{};
  Strategy strategy_sum{};
  Strategy opp = {0.4, 0.3, 0.3};
  for (int i = 0; i < num_games; ++i) {
    train_step(regrets, strategy_sum, opp);
  }
  Strategy expected = {1 / (3.0 * num_games), 1 - 2 / (3.0 * num_games),
                       1 / (3.0 * num_games)};
  Strategy avg_strat = average_strategy(strategy_sum);
  for (int i = 0; i < 3; ++i) {
    CHECK(std::abs(avg_strat[i] - expected[i]) < 1e-12);
  }
}

int main() {
  test_approx_eq();
  test_array_eq();
  test_payoff();
  test_strategy_of_regrets();
  test_action_values();
  test_expected_value();
  test_average_strategy();
  test_normalize();
  test_train_step();
  test_play();
  test_biased();
  if (failures > 0) {
    return 1;
  }
  return 0;
}
