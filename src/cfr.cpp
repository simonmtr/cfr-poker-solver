#include "cfr.h"
#include <algorithm>
#include <array>
#include <vector>

namespace kuhn {
namespace {
Strategy normalize(const ActionSums &weights) {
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

double node_value(const StrategyProfile &strategy_profile, Cards cards,
                  const std::string &history) {
  if (is_terminal(history)) {
    return payoff(cards, history);
  }
  const Strategy &strategy = strategy_profile.at(info_set_key(cards, history));
  double value = 0.0;
  for (int a = 0; a < num_actions; ++a) {
    value +=
        strategy[a] * node_value(strategy_profile, cards, history + actions[a]);
  }
  return value;
}

std::vector<std::string> keys_of(int player) {
  std::array<std::string, 2> histories = {"", "pb"};
  if (player == 1) {
    histories = {"p", "b"};
  }
  std::vector<std::string> keys;
  for (Card card : {J, Q, K}) {
    for (const std::string &history : histories) {
      keys.push_back(info_set_key({card, card}, history));
    }
  }
  return keys;
}

double best_pure_value(StrategyProfile &profile,
                       const std::vector<std::string> &keys, int index,
                       int count, int player) {
  if (index == count) {
    return game_value(profile);
  }
  profile[keys[index]] = {1.0, 0.0};
  double pass_value = best_pure_value(profile, keys, index + 1, count, player);
  profile[keys[index]] = {0.0, 1.0};
  double bet_value = best_pure_value(profile, keys, index + 1, count, player);
  if (player == 0) {
    return std::max(pass_value, bet_value);
  }
  return std::min(pass_value, bet_value);
}

double best_response_value(const StrategyProfile &strategy_profile,
                           int player) {
  StrategyProfile profile = strategy_profile;
  const std::vector<std::string> keys = keys_of(player);
  const int count = static_cast<int>(keys.size());
  return best_pure_value(profile, keys, 0, count, player);
}

} // namespace

double game_value(const StrategyProfile &strategy_profile) {
  double total = 0.0;
  for (const Cards &cards : all_hands) {
    total += node_value(strategy_profile, cards, "");
  }
  return total / all_hands.size();
}

double best_response_value_p1(const StrategyProfile &strategy_profile) {
  return best_response_value(strategy_profile, 0);
}

double best_response_value_p2(const StrategyProfile &strategy_profile) {
  return best_response_value(strategy_profile, 1);
}

double exploitability(const StrategyProfile &strategy_profile) {
  return best_response_value_p1(strategy_profile) -
         best_response_value_p2(strategy_profile);
}

Strategy current_strategy(const RegretStrategySums &regret_strategy_sums) {
  ActionSums positive_regrets{};
  for (int a = 0; a < num_actions; ++a) {
    positive_regrets[a] = std::max(regret_strategy_sums.regret_sum[a], 0.0);
  }
  return normalize(positive_regrets);
}

Strategy average_strategy(const RegretStrategySums &regret_strategy_sums) {
  return normalize(regret_strategy_sums.strategy_sum);
}

double cfr(RegretStrategySumsTable &table, Cards cards,
           const std::string &history, double reach_p1, double reach_p2) {
  if (is_terminal(history)) {
    return payoff(cards, history);
  }

  const int player = current_player(history);
  RegretStrategySums &node = table[info_set_key(cards, history)];
  const Strategy strategy = current_strategy(node);

  ActionValues values{};
  double value = 0.0;
  for (int a = 0; a < num_actions; ++a) {
    const std::string next = history + actions[a];
    if (player == 0) {
      values[a] = cfr(table, cards, next, reach_p1 * strategy[a], reach_p2);
    } else {
      values[a] = cfr(table, cards, next, reach_p1, reach_p2 * strategy[a]);
    }
    value += strategy[a] * values[a];
  }

  double sign = 1.0;
  double own_reach = reach_p1;
  double opponent_reach = reach_p2;
  if (player == 1) {
    sign = -1.0;
    own_reach = reach_p2;
    opponent_reach = reach_p1;
  }
  for (int a = 0; a < num_actions; ++a) {
    node.regret_sum[a] += opponent_reach * sign * (values[a] - value);
    node.strategy_sum[a] += own_reach * strategy[a];
  }
  return value;
}

void train(RegretStrategySumsTable &table, int iterations) {
  for (int i = 0; i < iterations; ++i) {
    for (const Cards &cards : all_hands) {
      cfr(table, cards, "", 1.0, 1.0);
    }
  }
}

StrategyProfile average_strategy_profile(const RegretStrategySumsTable &table) {
  StrategyProfile strategy_profile;
  for (const auto &[key, regret_strategy_sums] : table) {
    strategy_profile[key] = average_strategy(regret_strategy_sums);
  }
  return strategy_profile;
}
} // namespace kuhn
