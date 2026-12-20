#include "cfr.h"
#include "rps.h"
#include <iomanip>
#include <iostream>

void play_rps() {
  const rps::Regrets regrets_p1 = {1, 0, 0};
  const rps::Regrets regrets_p2 = {0, 1, 0};

  const auto [average_p1, average_p2] = rps::play(regrets_p1, regrets_p2);
  std::cout << "rock-paper-scissors, average strategy:\n";
  rps::print_strategy(average_p1);
  rps::print_strategy(average_p2);
}

void play_kuhn() {
  kuhn::RegretStrategySumsTable table;
  kuhn::train(table);
  kuhn::StrategyProfile profile = kuhn::average_strategy_profile(table);

  std::cout << "kuhn poker, average bet probability:\n";
  for (const auto &[key, strategy] : profile) {
    std::cout << key << ": " << strategy[1] << '\n';
  }
  std::cout << "game value: " << kuhn::game_value(profile) << " (expected "
            << -1.0 / 18.0 << ")\n";
  std::cout << "exploitability: " << kuhn::exploitability(profile) << '\n';
}

int main() {
  std::cout << std::fixed << std::setprecision(3);
  play_rps();
  play_kuhn();
  return 0;
}
