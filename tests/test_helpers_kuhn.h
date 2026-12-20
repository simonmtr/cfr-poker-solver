#pragma once
#include "cfr.h"

namespace kuhn {
inline Strategy bet_with(double probability) {
  return {1.0 - probability, probability};
}

inline StrategyProfile kuhn_equilibrium(double alpha) {
  return {
      {"J", bet_with(alpha)},
      {"Q", bet_with(0.0)},
      {"K", bet_with(3.0 * alpha)},
      {"Jpb", bet_with(0.0)},
      {"Qpb", bet_with(alpha + 1.0 / 3.0)},
      {"Kpb", bet_with(1.0)},

      {"Jp", bet_with(1.0 / 3.0)},
      {"Qp", bet_with(0.0)},
      {"Kp", bet_with(1.0)},
      {"Jb", bet_with(0.0)},
      {"Qb", bet_with(1.0 / 3.0)},
      {"Kb", bet_with(1.0)},
  };
}
} // namespace kuhn
