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

int main() {
  std::cout << std::fixed << std::setprecision(3);
  play_rps();
  return 0;
}
