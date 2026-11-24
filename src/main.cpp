#include "rps.h"
#include <iomanip>
#include <iostream>

int main() {
  std::cout << std::fixed << std::setprecision(3);
  Regrets regret1 = {1, 0, 0};
  Regrets regret2 = {0, 1, 0};

  std::pair<Strategy, Strategy> p = play(regret1, regret2);
  print_strategy(p.first);
  print_strategy(p.second);
  return 0;
}
