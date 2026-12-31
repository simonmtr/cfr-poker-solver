#pragma once
#include "kuhn.h"
#include <map>
#include <string>
namespace kuhn {
constexpr int num_actions = 2;
using Strategy = std::array<double, num_actions>;
constexpr std::array<char, num_actions> actions = {'p', 'b'};

constexpr std::array<Cards, 6> all_hands = {{
    {J, Q},
    {J, K},
    {Q, J},
    {Q, K},
    {K, J},
    {K, Q},
}};

using StrategyProfile = std::map<std::string, Strategy>;

double game_value(const StrategyProfile &strategy_profile);

double best_response_value_p1(const StrategyProfile &strategy_profile);

double best_response_value_p2(const StrategyProfile &strategy_profile);

double exploitability(const StrategyProfile &strategy_profile);

using ActionSums = std::array<double, num_actions>;
using ActionValues = std::array<double, num_actions>;

struct RegretStrategySums {
  ActionSums regret_sum{};
  ActionSums strategy_sum{};
};

using RegretStrategySumsTable = std::map<std::string, RegretStrategySums>;

Strategy current_strategy(const RegretStrategySums &regret_strategy_sums);

Strategy average_strategy(const RegretStrategySums &regret_strategy_sums);

double cfr(RegretStrategySumsTable &table, Cards cards,
           const std::string &history, double reach_p1, double reach_p2);

void train(RegretStrategySumsTable &table, int iterations = 100'000);

StrategyProfile average_strategy_profile(const RegretStrategySumsTable &table);
} // namespace kuhn
