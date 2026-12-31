#include "cfr.h"
#include "check.h"
#include "test_helpers_kuhn.h"
#include <cmath>
#include <iostream>

using namespace kuhn;
namespace {
constexpr std::array<double, 4> alphas = {0.0, 0.1, 0.2, 1.0 / 3.0};

bool approx_eq(double x, double y, double tolerance = 1e-9) {
  return std::abs(x - y) <= tolerance;
}

bool array_eq(const Strategy &x, const Strategy &y) {
  return approx_eq(x[0], y[0]) && approx_eq(x[1], y[1]);
}

StrategyProfile constant_strategy_profile(Strategy strategy) {
  StrategyProfile strategy_profile;
  for (const char *key : {"J", "Q", "K", "Jpb", "Qpb", "Kpb", "Jp", "Qp", "Kp",
                          "Jb", "Qb", "Kb"}) {
    strategy_profile[key] = strategy;
  }
  return strategy_profile;
}

void test_game_value() {
  CHECK(approx_eq(game_value(constant_strategy_profile({1.0, 0.0})), 0.0));
  CHECK(approx_eq(game_value(constant_strategy_profile({0.0, 1.0})), 0.0));
  StrategyProfile fold_to_bet = constant_strategy_profile({0.0, 1.0});
  for (const char *key : {"Jb", "Qb", "Kb"}) {
    fold_to_bet[key] = {1.0, 0.0};
  }
  CHECK(approx_eq(game_value(fold_to_bet), 1.0));
  for (double alpha : alphas) {
    CHECK(approx_eq(game_value(kuhn_equilibrium(alpha)), -1.0 / 18.0));
  }
}

void test_best_response_value_p1() {
  for (double alpha : alphas) {
    CHECK(approx_eq(best_response_value_p1(kuhn_equilibrium(alpha)),
                    -1.0 / 18.0));
  }
  StrategyProfile uniform = constant_strategy_profile({0.5, 0.5});
  CHECK(best_response_value_p1(uniform) > game_value(uniform));
}

void test_best_response_value_p2() {
  for (double alpha : alphas) {
    CHECK(approx_eq(best_response_value_p2(kuhn_equilibrium(alpha)),
                    -1.0 / 18.0));
  }
  StrategyProfile uniform = constant_strategy_profile({0.5, 0.5});
  CHECK(best_response_value_p2(uniform) < game_value(uniform));
}

void test_exploitability() {
  for (double alpha : alphas) {
    CHECK(approx_eq(exploitability(kuhn_equilibrium(alpha)), 0.0));
  }
  CHECK(approx_eq(exploitability(constant_strategy_profile({0.5, 0.5})),
                  11.0 / 12.0));
}

void test_current_strategy() {
  CHECK(array_eq(current_strategy({{1.0, 3.0}, {}}), {0.25, 0.75}));
  CHECK(array_eq(current_strategy({{-1.0, 2.0}, {}}), {0.0, 1.0}));
  CHECK(array_eq(current_strategy({{-1.0, -1.0}, {}}), {0.5, 0.5}));
  CHECK(array_eq(current_strategy({{0.0, 0.0}, {}}), {0.5, 0.5}));
}

void test_average_strategy() {
  CHECK(array_eq(average_strategy({{}, {1.0, 3.0}}), {0.25, 0.75}));
  CHECK(array_eq(average_strategy({{}, {0.0, 0.0}}), {0.5, 0.5}));
}

void test_cfr() {
  RegretStrategySumsTable terminal;
  CHECK(approx_eq(cfr(terminal, {K, J}, "bb", 1.0, 1.0), 2.0));
  CHECK(terminal.empty());

  RegretStrategySumsTable player1;
  CHECK(approx_eq(cfr(player1, {K, J}, "pb", 1.0, 1.0), 0.5));
  CHECK(player1.size() == 1);
  CHECK(array_eq(player1["Kpb"].regret_sum, {-1.5, 1.5}));
  CHECK(array_eq(player1["Kpb"].strategy_sum, {0.5, 0.5}));

  RegretStrategySumsTable player2;
  CHECK(approx_eq(cfr(player2, {K, J}, "b", 1.0, 1.0), 1.5));
  CHECK(array_eq(player2["Jb"].regret_sum, {0.5, -0.5}));
  CHECK(array_eq(player2["Jb"].strategy_sum, {0.5, 0.5}));

  RegretStrategySumsTable own_half;
  cfr(own_half, {K, J}, "b", 1.0, 0.5);
  CHECK(array_eq(own_half["Jb"].regret_sum, {0.5, -0.5}));
  CHECK(array_eq(own_half["Jb"].strategy_sum, {0.25, 0.25}));

  RegretStrategySumsTable opponent_half;
  cfr(opponent_half, {K, J}, "b", 0.5, 1.0);
  CHECK(array_eq(opponent_half["Jb"].regret_sum, {0.25, -0.25}));
  CHECK(array_eq(opponent_half["Jb"].strategy_sum, {0.5, 0.5}));
}

void test_average_strategy_profile() {
  RegretStrategySumsTable table;
  table["K"].strategy_sum = {1.0, 3.0};
  table["Jb"].strategy_sum = {0.0, 0.0};
  StrategyProfile strategy_profile = average_strategy_profile(table);
  CHECK(strategy_profile.size() == 2);
  CHECK(array_eq(strategy_profile["K"], {0.25, 0.75}));
  CHECK(array_eq(strategy_profile["Jb"], {0.5, 0.5}));
}

void test_train() {
  RegretStrategySumsTable one_iteration;
  train(one_iteration, 1);
  CHECK(one_iteration.size() == 12);

  RegretStrategySumsTable table;
  train(table, 1'000);
  double after_1k = exploitability(average_strategy_profile(table));
  train(table, 9'000);
  double after_10k = exploitability(average_strategy_profile(table));
  train(table, 90'000);
  double after_100k = exploitability(average_strategy_profile(table));
  CHECK(after_1k > after_10k);
  CHECK(after_10k > after_100k);
  CHECK(after_100k < 5e-3);

  StrategyProfile strategy_profile = average_strategy_profile(table);
  CHECK(approx_eq(game_value(strategy_profile), -1.0 / 18.0, 1e-3));
  constexpr double tolerance = 1e-2;
  double alpha = strategy_profile["J"][1];
  CHECK(alpha >= -tolerance && alpha <= 1.0 / 3.0 + tolerance);
  for (const auto &[key, strategy] : kuhn_equilibrium(alpha)) {
    const Strategy &got = strategy_profile[key];
    bool matches = approx_eq(got[0], strategy[0], tolerance) &&
                   approx_eq(got[1], strategy[1], tolerance);
    if (!matches) {
      std::cerr << key << ": got " << got[1] << ", expected " << strategy[1]
                << '\n';
    }
    CHECK(matches);
  }
}

} // namespace

int main() {
  test_game_value();
  test_best_response_value_p1();
  test_best_response_value_p2();
  test_exploitability();
  test_current_strategy();
  test_average_strategy();
  test_cfr();
  test_average_strategy_profile();
  test_train();

  return failures > 0 ? 1 : 0;
}
