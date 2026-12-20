#include "check.h"
#include "rps.h"
#include <cmath>

using namespace rps;
namespace {
bool approx_eq(double x, double y, double tolerance = 1e-9) {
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
  for (int own = 0; own < num_actions; ++own) {
    for (int opponent = 0; opponent < num_actions; ++opponent) {
      Rps own_action = static_cast<Rps>(own);
      Rps opponent_action = static_cast<Rps>(opponent);
      CHECK(payoff(own_action, opponent_action) ==
            -payoff(opponent_action, own_action));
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
  Strategy opponent_strategy = {0.4, 0.3, 0.3};
  train_step(regrets, strategy_sum, opponent_strategy);
  CHECK(array_eq(regrets, {0, 0.1, -0.1}));
  CHECK(array_eq(strategy_sum, {1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0}));
  train_step(regrets, strategy_sum, opponent_strategy);
  CHECK(array_eq(regrets, {-0.1, 0.1, -0.3}));
  CHECK(array_eq(strategy_sum, {1.0 / 3.0, 4.0 / 3.0, 1.0 / 3.0}));
}

void test_play() {
  constexpr int iterations = 100'000;
  Regrets regrets_p1 = {1, 0, 0};
  Regrets regrets_p2 = {0, 1, 0};
  auto [average_p1, average_p2] = play(regrets_p1, regrets_p2, iterations);
  for (int a = 0; a < num_actions; ++a) {
    CHECK(std::abs(average_p1[a] - (1.0 / 3.0)) < 0.01);
    CHECK(std::abs(average_p2[a] - (1.0 / 3.0)) < 0.01);
  }
}

void test_biased() {
  constexpr int iterations = 100'000;
  Regrets regrets{};
  Strategy strategy_sum{};
  Strategy opponent_strategy = {0.4, 0.3, 0.3};
  for (int i = 0; i < iterations; ++i) {
    train_step(regrets, strategy_sum, opponent_strategy);
  }
  Strategy expected = {1 / (3.0 * iterations), 1 - 2 / (3.0 * iterations),
                       1 / (3.0 * iterations)};
  Strategy average = average_strategy(strategy_sum);
  for (int a = 0; a < num_actions; ++a) {
    CHECK(std::abs(average[a] - expected[a]) < 1e-12);
  }
}

} // namespace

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

  return failures > 0 ? 1 : 0;
}
