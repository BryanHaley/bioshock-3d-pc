# BioShock 3D

The source of BioShock 3D, IG Fun's phone game for BREW, rebuilt from the game itself. The names are ours: the original has none, so each one is our best guess from what the code does.

Every function of the game is here as C++, the language it was written in. There are two ways to build it:

| | How it's linked | Result |
|---|---|---|
| **Matching** (the default) | Our script puts each function where the original had it | Same as the original where the code matches |
| **Plain** | ADS's own linker | Behaves the same, but nothing is in its old place |

Both play a recorded game with exactly the same pictures as the original.

## What you need

- The original game's module, `bio3d.mod`. It isn't included, and neither are the game's data files.
- ARM Developer Suite 1.2, the compiler that the game was made with
- CMake 3.21 or newer, Ninja and Python 3
- clang-format, if you want to format the code

## Building

1. Put your `bio3d.mod` in a folder called `original`.
2. Say where ADS is, either in the environment variable `ADS_ROOT` or with `-DADS_ROOT=...` on the first line below.
3. Build:

```
cmake --preset default
cmake --build build
```

The game is now in `build/bio3d.mod`. For the plain build:

```
cmake --build build --target plain
```

That one is `build/plain/bio3d.mod`. To play either, use it in place of the original `bio3d.mod`, next to the game's own data files.

If your files are somewhere else, set `ORIGINAL_MODULE`, `REPLAY_TOOL` and `RECORDING`, or keep them in a `CMakeUserPresets.json`, which git ignores.

## Changing the code

| Command | What it does |
|---|---|
| `cmake --build build --target check` | Tells you which functions no longer compile to the code they had |
| `cmake --build build --target replay` | Plays a recorded game on the original and on the matching build, and compares every picture |
| `cmake --build build --target replay-plain` | The same for the plain build |
| `cmake --build build --target format` | Formats the source |

If you only rename or tidy things, `check` should still say 2597 of 2597. If you change what a function does, it will be listed as changed; that's fine. To accept the new code, run:

```
python tools/check.py --record @build/objects.txt
```

This compiler is touchy. The order of two variables, or a field declared as an array instead of one by one, can change the code of a function. If `check` lists something that you didn't mean to change, that's usually why.

### Replaying a recorded game

This needs `brew-replay` and a recording made with it, as `original/brew-replay.exe` and `original/recording`. Neither is included.

## What's where

| | |
|---|---|
| `src/`, `include/` | The game. One file per subject, usually with a header of the same name. Each weapon and most screens have a file of their own, because the compiler only puts a small constructor inline when a file uses it once |
| `include/brew.h` | The phone's functions, and the macros used all over the code |
| `include/common.h` | Names of all structs, and what doesn't belong to one subject |
| `names.csv` | Every name, with the one the decompiler gave it and its address |
| `tests/expected.csv` | For every function: how well it matches the original, whether the recording runs it, and a print of its code |
| `tools/` | The build scripts |
| `docs/` | How well it matches and why not better; what ADS's flags do |

Good places to start reading: `app.cpp`, `game.cpp`, `level.cpp` and `player.cpp`. For the classes, start with `entity.h`, `screen_manager.h` and `weapons.h`.

## Reading the code

- **Fixed-point numbers.** Fractions are kept in whole numbers: 0x10000 stands for 1, and 0x8000 for a half.
- **Classes.** They come from the game's own method tables, so which class has which methods is certain. The parent classes are worked out from what the tables share and which constructors call each other.
- **`VCALL(object, ENTITY_UPDATE)(object, time)`** is `object->Update(time)` written the long way. It's used where the short way makes other code than the original has.
- **`TurretBase`** and other `...Base` classes: the original sets up some fields before the class's own ones, which only a parent class does. We don't know what those were really called.
- **`GET_POSITION(entity, &spot)`** is `spot = entity->GetPosition()` without a copy in between.
- **`GetApp()->game`** is how nearly everything finds the rest of the game.
- **`unknown_74`** is a field at byte 0x74 that we haven't worked out. `reserved_` is space that no code here touches.
- **`Turret2`, `EntityView5`** and the like are the same thing seen from a function that only uses part of it. They could be joined up with the full struct, by hand and with `check` running.
- **`AT(int, thing, 8)`** reads the number 8 bytes into something whose type isn't known.

## What isn't finished

- 1,132 of the 2,597 functions (43.6%) compile to exactly the original's code, and 2,253 (86.8%) match by half or more. See [docs/matching.md](docs/matching.md).
- About 330 very small routines have no source yet. They're marked `original` in `names.csv`, and both builds take them from your `bio3d.mod`, along with the game's tables and constants.
- Some functions are still plain ones that take a struct, where the class they belong to isn't clear.
- The recorded game runs 913 of the functions. The others have been compared one by one with made-up inputs, but not in play.

For personal use. The game belongs to its owners.
