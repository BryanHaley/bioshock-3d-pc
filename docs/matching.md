# How well the code matches

A function matches when ADS turns our source into the same instructions as in the game. Compiled with armcc 1.2 (build 805) and the flags in `CMakeLists.txt`:

| Match | Functions |
|---|---|
| exact | 1114 |
| 90% to 100% | 127 |
| 80% to 90% | 307 |
| 70% to 80% | 301 |
| 60% to 70% | 227 |
| 50% to 60% | 173 |
| 40% to 50% | 101 |
| 30% to 40% | 102 |
| 20% to 30% | 79 |
| 10% to 20% | 53 |
| 0% to 10% | 13 |

Weighted by size, 68.7% of the game's 229,300 instructions match. `tests/expected.csv` has the figure for each function.

A function that doesn't match usually does the same work with other registers or in another order. Each was run beside the original with made-up inputs:

| Result | Functions |
|---|---|
| The same | 2225 |
| The same, unless two arguments point to the same thing | 252 |
| No answer: the run didn't finish | 105 |
| Different | 15 |

The 15 looked harmless when read through (a value that nobody set, or calls in another order), but that isn't proof.

These figures are from before the source was renamed and combined. That work didn't change any function's code, which `check` confirms, apart from the two below.

`Level_RestoreSavedState` and `RewardDialog_Draw` were only half there at first. Their second halves, `level_restore.c` and `reward_dialog.c`, were written by hand from the original's instructions and don't try to match. Continuing a saved game was then compared with the original in play: 2,000 steps, with the same pictures.

## Why the rest doesn't match

- **Other registers.** Which register holds what depends on how the source was written, such as the order of the variables, and the game doesn't say.
- **One variable more or fewer**, so one more or fewer register is saved, or the function needs other room on the stack.
- **A value loaded again or copied.** The source used the field it had just set, where ours uses the variable, or the other way round.
- **Structs passed by value**, and destructors that the C++ compiler put inline.
- **Another order of additions** within one expression.
