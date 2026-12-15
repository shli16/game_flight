# Fligh — Phone Fighter

A small **Raiden-style** vertical shooter written in **modern C++17**, made so a curious 10-year-old can change things and see them happen.

Fly your ship (swap it for a **phone photo**), blast waves of enemies, and defeat **five bosses**.

## Controls

| Key | Action |
|-----|--------|
| Arrow keys or WASD | Move |
| Space or Z | Shoot |
| Enter | Start / return to title |
| Escape | Quit |

## Put your phone in the game

If `assets/player.jpg` is missing, the game draws a cyan placeholder automatically.

1. Take a photo of the phone (or any fun picture).
2. Crop it roughly square or tall.
3. Save / copy it as: **`assets/player.jpg`** (`.jpeg` or `.png` also work)
4. Rebuild and run.

The game scales that image automatically. Same idea for `assets/bosses/boss1.jpg` … `boss5.jpg`.

A JPEG has no transparent background, so the photo will look like a rectangle. That is fine.

## Easy things to change (start here!)

Open **`include/GameConfig.hpp`**. Examples:

- `player_speed` — go faster or slower
- `player_max_lives` — more chances
- `boss_hp[...]` — make bosses easier or harder
- `boss_names[...]` — rename the bosses
- `show_hitboxes = true` — see collision boxes (great for debugging)

Then rebuild.

## What you’ll need (macOS / Linux)

Common open-source stack:

- A C++17 compiler (`clang++` or `g++`)
- [CMake](https://cmake.org/)
- [SFML](https://www.sfml-dev.org/) 3.x (window + graphics) — Homebrew installs this by default

### macOS (Homebrew)

```bash
xcode-select --install
brew install cmake sfml
```

### Ubuntu / Debian

```bash
sudo apt update
sudo apt install build-essential cmake libsfml-dev
```

## Build & run

```bash
cd /Users/safran/code/game/fligh
cmake -S . -B build
cmake --build build
./build/fligh
```

## Project map

```
fligh/
  include/GameConfig.hpp   ← tweak numbers & names here
  include/                 headers (declarations)
  src/                     C++ code (how it works)
  assets/player.jpg        ← drop the phone photo here
  assets/bosses/           boss pictures (boss1.jpg … boss5.jpg)
  AGENTS.md                notes for AI helpers working on this repo
```

## Learning path ideas

1. Change a number in `GameConfig.hpp` and rebuild.
2. Rename a boss.
3. Replace `player.jpg`.
4. Read `src/Boss.cpp` — each boss has its own attack function.
5. Add a sixth boss (harder challenge — ask an adult or Cursor for help).

## License

Code is yours to learn with. SFML is zlib-licensed open source.
# game_flight
