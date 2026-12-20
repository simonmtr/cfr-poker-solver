#include "check.h"
#include "kuhn.h"

void test_payoff() {
  kuhn::Cards p1_lower = {kuhn::J, kuhn::Q};
  CHECK(kuhn::payoff(p1_lower, "pp") == -1);
  CHECK(kuhn::payoff(p1_lower, "bp") == 1);
  CHECK(kuhn::payoff(p1_lower, "bb") == -2);
  CHECK(kuhn::payoff(p1_lower, "pbp") == -1);
  CHECK(kuhn::payoff(p1_lower, "pbb") == -2);

  kuhn::Cards p1_higher = {kuhn::K, kuhn::J};
  CHECK(kuhn::payoff(p1_higher, "pp") == 1);
  CHECK(kuhn::payoff(p1_higher, "bp") == 1);
  CHECK(kuhn::payoff(p1_higher, "bb") == 2);
  CHECK(kuhn::payoff(p1_higher, "pbp") == -1);
  CHECK(kuhn::payoff(p1_higher, "pbb") == 2);
}

void test_is_terminal() {
  CHECK(kuhn::is_terminal("pp"));
  CHECK(kuhn::is_terminal("bp"));
  CHECK(kuhn::is_terminal("bb"));
  CHECK(kuhn::is_terminal("pbp"));
  CHECK(kuhn::is_terminal("pbb"));

  CHECK(!kuhn::is_terminal(""));
  CHECK(!kuhn::is_terminal("p"));
  CHECK(!kuhn::is_terminal("b"));
  CHECK(!kuhn::is_terminal("pb"));
}

void test_current_player() {
  CHECK(kuhn::current_player("") == 0);
  CHECK(kuhn::current_player("p") == 1);
  CHECK(kuhn::current_player("b") == 1);
  CHECK(kuhn::current_player("pb") == 0);
}

void test_info_set_key() {
  kuhn::Cards p1_king_p2_queen = {kuhn::K, kuhn::Q};
  CHECK(kuhn::info_set_key(p1_king_p2_queen, "") == "K");
  CHECK(kuhn::info_set_key(p1_king_p2_queen, "p") == "Qp");
  CHECK(kuhn::info_set_key(p1_king_p2_queen, "pb") == "Kpb");
  CHECK(kuhn::info_set_key({kuhn::J, kuhn::K}, "") == "J");
}

int main() {
  test_payoff();
  test_is_terminal();
  test_current_player();
  test_info_set_key();
  if (failures > 0) {
    return 1;
  }
  return 0;
}
