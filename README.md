# cfr-poker-solver

A small C++20 solver that learns to play Kuhn poker with counterfactual regret minimization (CFR), written from scratch without dependencies. The result is checked against the known equilibrium of the game.

It also contains regret matching for rock-paper-scissors, the simpler algorithm that CFR builds on.

## Run

Requires CMake 3.20+ and a C++20 compiler.

```bash
./run.sh                    # build, test, run
BUILD_TYPE=Debug ./run.sh   # same, with address and undefined behavior sanitizers
```

## Kuhn poker

Two players, three cards (J, Q, K), one card each. Both players ante 1 chip. A player can pass (`p`) or bet 1 chip (`b`). Facing a bet, passing means folding and betting means calling. At showdown, the higher card wins.

| History | Meaning | Result |
|---|---|---|
| `pp` | both pass | higher card wins 1 |
| `bp` | player 1 bets, player 2 folds | player 1 wins 1 |
| `bb` | player 1 bets, player 2 calls | higher card wins 2 |
| `pbp` | player 1 passes, player 2 bets, player 1 folds | player 2 wins 1 |
| `pbb` | player 1 passes, player 2 bets, player 1 calls | higher card wins 2 |

A player knows only their own card and the history. This is an information set, written as card plus history: `Qpb` is player 1 holding a queen, having passed and now facing a bet. The game has 12 of them.

## How it works

Each iteration walks the full game tree for all six deals. At every information set, the solver:

1. Turns the positive accumulated regrets into the current strategy (regret matching). Without positive regret, it plays 50/50.
2. Computes the value of each action, and its regret: how much better that action would have done than the current strategy.
3. Adds the regret, weighted by the opponent's probability of reaching this point, and adds the current strategy, weighted by the player's own probability of reaching it.

The current strategy can keep changing. The average strategy is what converges to an equilibrium, so that is what the results report.

One difference from textbook CFR: regrets are updated after each deal, not once per iteration after all six deals. Later deals in the same iteration therefore already use the updated regrets.

## Results

Exploitability falls toward 0 as training continues:

| Iterations | Exploitability | Game value for player 1 |
|---|---|---|
| 1,000 | 0.0130 | -0.0552 |
| 10,000 | 0.0030 | -0.0555 |
| 100,000 | 0.0013 | -0.0556 |
| 1,000,000 | 0.00029 | -0.0556 |
| Theory | 0 | -1/18 ≈ -0.0556 |

Exploitability here is the sum of both players' gains from switching to a best response, in chips per game. Some sources report the average, which is half of this. It is 0 exactly at an equilibrium. For comparison, playing 50/50 everywhere gives 11/12 ≈ 0.917.

`./run.sh` trains for 100,000 iterations. For other counts, change the `iterations` argument of `kuhn::train`.

Kuhn poker has a family of equilibria. Player 1 can choose the probability α of bluffing with a jack, anywhere from 0 to 1/3, and the rest of the strategy follows from it. After 100,000 iterations, the solver ends at α ≈ 0.220.

| Information set | Situation | Bet or call probability | Theory |
|---|---|---|---|
| `J` | player 1 opens | 0.220 | α |
| `Q` | player 1 opens | 0.000 | 0 |
| `K` | player 1 opens | 0.663 | 3α |
| `Jpb` | player 1 faces a bet | 0.000 | 0 |
| `Qpb` | player 1 faces a bet | 0.555 | α + 1/3 |
| `Kpb` | player 1 faces a bet | 1.000 | 1 |
| `Jp` | player 2 after a pass | 0.332 | 1/3 |
| `Qp` | player 2 after a pass | 0.000 | 0 |
| `Kp` | player 2 after a pass | 1.000 | 1 |
| `Jb` | player 2 faces a bet | 0.000 | 0 |
| `Qb` | player 2 faces a bet | 0.336 | 1/3 |
| `Kb` | player 2 faces a bet | 1.000 | 1 |

The tests in `tests/test_cfr.cpp` check these results up to 100,000 iterations: the game value, every probability within 0.01 of theory, and falling exploitability.

## Layout

| Path | Content |
|---|---|
| `src/rps.*` | regret matching for rock-paper-scissors |
| `src/kuhn.*` | Kuhn poker rules |
| `src/cfr.*` | CFR, game value, best response, exploitability |
| `src/main.cpp` | trains both games and prints the results |
| `tests/` | unit and convergence tests |

## License

See [LICENSE](LICENSE).
