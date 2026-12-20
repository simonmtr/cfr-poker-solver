#pragma once
#include <array>
#include <string>
namespace kuhn {
enum Card { J, Q, K };

using Cards = std::array<Card, 2>;

bool is_terminal(const std::string &history);

int payoff(Cards cards, const std::string &history);

int current_player(const std::string &history);

std::string info_set_key(Cards cards, const std::string &history);
} // namespace kuhn
