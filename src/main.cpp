#include "rps.h"
#include <iomanip>
#include <iostream>

void play_rps() {
  rps::Regrets regret1 = {1, 0, 0};
  rps::Regrets regret2 = {0, 1, 0};

  std::pair<rps::Strategy, rps::Strategy> p = rps::play(regret1, regret2);
  std::cout << "rock-paper-scissors, average strategy:\n";
  rps::print_strategy(p.first);
  rps::print_strategy(p.second);
}

int main() {
  std::cout << std::fixed << std::setprecision(3);
  play_rps();
  return 0;
}
