#include "kuhn.h"
#include <set>

namespace kuhn {
const std::set<std::string> terminal_states = {"pp", "bp", "bb", "pbp", "pbb"};
const std::string card_letters = "JQK";
bool is_terminal(const std::string &history) {
  return terminal_states.contains(history);
}

int payoff(Cards cards, const std::string &history) {
  bool folded = history.ends_with("bp");
  if (folded) {
    return current_player(history) == 0 ? 1 : -1;
  }
  int multiplier = 1;
  if (cards[0] <= cards[1]) {
    multiplier = -1;
  }
  int amount = 1;
  if (history.ends_with('b')) {
    amount = 2;
  }
  return multiplier * amount;
}

int current_player(const std::string &history) { return history.length() % 2; }

std::string info_set_key(Cards cards, const std::string &history) {
  return card_letters[cards[current_player(history)]] + history;
}
} // namespace kuhn
