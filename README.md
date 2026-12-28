# BioShock 3D

The source of BioShock 3D, IG Fun's phone game for BREW, rebuilt from the game itself. The names are ours: the original has none, so each one is our best guess from what the code does.

Every function of the game is here as C++, the language it was written in. It runs on [today's PCs](#the-pc-version), or can be built for the phone again, in two ways:

| | How it's linked | Result |
|---|---|---|
| **Matching** (the default) | Our script puts each function where the original had it | Same as the original where the code matches |
| **Plain** | ADS's own linker | Behaves the same, but nothing is in its old place |

Both play a recorded game with exactly the same pictures as the original.

## The PC version

The same game code with SDL3 in place of the phone. It needs Windows 10 or later.

### Playing

1. Start `BioShock 3D.exe`.
2. The first time, drag your `bio3d.mod` onto the window or choose it. The game's other files (`bio3d.idx` and `bio1.dat` to `bio7.dat`) have to be in the same folder as it.
3. The files are copied into `assets`, and from then on the game starts right away.

Saved games go in `saves` and the options in `settings.ini`, next to the program. If nothing can be written there, all of it goes in your own AppData folder. The program holds none of the game's files, so it can be shared without them.

| Key | Gamepad | |
|---|---|---|
| W A S D | Left stick | Walk |
| Arrows | Right stick | Turn and look; choose in menus |
| Space, left click | Triggers | Attack; choose in menus with the key or mouse |
| E | A | Use, pick up |
| Q / F | Shoulder buttons | Plasmids / weapons; hold for the wheel |
| Tab | Back | Change ammunition |
| R | X | Reload, refill EVE; the left menu button |
| H | Y | First aid; the right menu button |
| C, Ctrl, Enter | B | Crouch; the keys also choose in menus |
| Esc, Backspace | Start | Pause menu, back |
| 0-9, keypad * and / | | The phone's own keys (/ is #) |
| F1 | | Options |
| F11, Alt+Enter | | Fullscreen |

In the options you can change the window, the resolution, the field of view and the volume while you play.

- **The speed is fixed.** The game moves everything one step per picture, at about 15 pictures a second as on the phone. Faster pictures would make a faster game, so there's no framerate option.
- **The game fills the window**, whatever its shape. A wide window shows more at the sides and a high one more above and below; nothing is stretched. The health bars, counters and names sit at the edges, messages and menus stay in the middle, and the backgrounds go on to the edges.
- **The resolution** follows the window's shape too. The highest ones take a fast processor, as the game draws everything without the graphics card.

### Building

You need CMake 3.21 or newer (4.2 or newer for Visual Studio 2026) and the Visual Studio 2026 build tools with C++. Get SDL and Dear ImGui first:

```
git submodule update --init
cmake --preset windows
cmake --build --preset windows
```

The program is `build/windows/bin/Release/BioShock 3D.exe`, and needs no other files.

It's a 32-bit program, because the game keeps addresses in 32-bit numbers. There's a `linux` preset too, which needs the 32-bit libraries, but nobody has tried it yet. A 64-bit build can come later, and macOS needs that first.

### How it works

- `pc/phone.cpp` does what the phone did: files, timers, pictures, sound and keys.
- `pc/view.cpp` fits the phone's screen of 240 by 320 into a window of any shape.
- `pc/bridge.h` and `pc/method_tables.cpp` let today's compilers call the game's methods by their place in the original's tables.
- `pc/routines.cpp` has the small routines that have no source in `src/`.
- `pc/game_data.h` stands for the game's constants, which are read from your `bio3d.mod` when the game starts.
- In `src/`, everything for the PC is inside `#ifdef PC`. Most of it keeps variables side by side that the game reads past the end of.
- `pc/speech.cpp` decodes the sound effects, written from the public standard TIA/EIA/IS-733. `pc/music.cpp` plays the MIDI music with simple instruments of its own, so it won't sound just like any one phone.

To compare it with the original, replay a recording without a window. The last number is the resolution, 1 for the phone's. A width and height after it try another window shape:

```
"BioShock 3D.exe" --replay <assets> <empty folder for saves> <keys.txt> <result.txt> 1
```

`keys.txt` starts with the number of steps, followed by a line for every key: step, key code, and 1 or 0 for down or up. The result has a checksum for every new picture. With both of our recordings, all pictures are the same as the original's.

## What you need for the phone version

- The original game's module, `bio3d.mod`. It isn't included, and neither are the game's data files.
- ARM Developer Suite 1.2, the compiler that the game was made with
- CMake 3.21 or newer, Ninja and Python 3
- clang-format, if you want to format the code

## Building the phone version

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
| `pc/` | What the PC version has in place of the phone, and its launcher and options |
| `external/` | SDL and Dear ImGui, for the PC version |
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
- About 330 very small routines have no source yet. They're marked `original` in `names.csv`, and both phone builds take them from your `bio3d.mod`, along with the game's tables and constants. The PC version has its own source for those it needs.
- Some functions are still plain ones that take a struct, where the class they belong to isn't clear.
- The recorded game runs 913 of the functions. The others have been compared one by one with made-up inputs, but not in play.

The rebuilt code is MIT licensed. The game assets (not shared here) belong to its owners. SDL is under the zlib licence and Dear ImGui under the MIT licence; both come with their own licence files in `external/`.
