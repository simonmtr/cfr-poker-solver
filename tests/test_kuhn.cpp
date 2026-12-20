#include "check.h"
#include "kuhn.h"

using namespace kuhn;
namespace {
void test_payoff() {
  Cards p1_lower = {J, Q};
  CHECK(payoff(p1_lower, "pp") == -1);
  CHECK(payoff(p1_lower, "bp") == 1);
  CHECK(payoff(p1_lower, "bb") == -2);
  CHECK(payoff(p1_lower, "pbp") == -1);
  CHECK(payoff(p1_lower, "pbb") == -2);

  Cards p1_higher = {K, J};
  CHECK(payoff(p1_higher, "pp") == 1);
  CHECK(payoff(p1_higher, "bp") == 1);
  CHECK(payoff(p1_higher, "bb") == 2);
  CHECK(payoff(p1_higher, "pbp") == -1);
  CHECK(payoff(p1_higher, "pbb") == 2);
}

void test_is_terminal() {
  CHECK(is_terminal("pp"));
  CHECK(is_terminal("bp"));
  CHECK(is_terminal("bb"));
  CHECK(is_terminal("pbp"));
  CHECK(is_terminal("pbb"));

  CHECK(!is_terminal(""));
  CHECK(!is_terminal("p"));
  CHECK(!is_terminal("b"));
  CHECK(!is_terminal("pb"));
}

void test_current_player() {
  CHECK(current_player("") == 0);
  CHECK(current_player("p") == 1);
  CHECK(current_player("b") == 1);
  CHECK(current_player("pb") == 0);
}

void test_info_set_key() {
  Cards p1_king_p2_queen = {K, Q};
  CHECK(info_set_key(p1_king_p2_queen, "") == "K");
  CHECK(info_set_key(p1_king_p2_queen, "p") == "Qp");
  CHECK(info_set_key(p1_king_p2_queen, "pb") == "Kpb");
  CHECK(info_set_key({J, K}, "") == "J");
}

} // namespace

int main() {
  test_payoff();
  test_is_terminal();
  test_current_player();
  test_info_set_key();

  return failures > 0 ? 1 : 0;
}
