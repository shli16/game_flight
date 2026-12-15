# AGENTS.md — Fligh

Guidance for AI coding agents (and humans) working in this repository.

## Project purpose

**Fligh** is an educational Raiden-style vertical shooter for a ~10-year-old learner.

Goals when changing code:

1. Keep the game **playable** (build, run, finish 5 bosses).
2. Keep **`include/GameConfig.hpp`** as the main “safe playground” for tweaks.
3. Prefer **clear names, short files, and comments that teach**, not clever abstractions.
4. Stay on **C++17 + SFML 3** so macOS/Linux setup stays ordinary (`cmake`, `sfml`).

## Non-negotiables

- Language: **modern C++** (C++17). Do not rewrite in Python/JS/Godot unless the user asks.
- Library: **SFML 3** for window/input/graphics. Avoid pulling heavy engines.
- Content: **five bosses** with distinct patterns (see `src/Boss.cpp`).
- Player art: load **`assets/player.jpg`** (also `.jpeg` / `.png`) so a phone photo can replace the ship.
- Docs: keep `README.md` build steps accurate when dependencies change.

## Where to edit what

| Want to… | Prefer editing |
|----------|----------------|
| Speeds, lives, HP, names, hitboxes | `include/GameConfig.hpp` |
| Player movement / shooting feel | `src/Player.cpp` + config |
| Boss attack patterns | `src/Boss.cpp` |
| Wave timing / stage flow | `src/Game.cpp` |
| Loading images / fonts | `src/Assets.cpp` |
| New kid-facing knobs | add to `GameConfig.hpp` first |

## Code style for this repo

- Small types (`Vec2`, `Entity`, `Bullet`) over deep inheritance.
- `enum class` for states and owners.
- No raw `new`/`delete` for game objects — use values / `std::vector`.
- Explain “why” in comments when the idea helps a beginner; skip noisy narration.
- Do not “enterprise” the project (no ECS framework, no dependency injection).

## Build reminder

```bash
cmake -S . -B build && cmake --build build && ./build/fligh
```

Assets are copied next to the binary on build (`CMakeLists.txt` post-build step).

## When helping the learner

- Suggest **one small experiment** at a time (change one constant, rebuild).
- Point at the exact file/function rather than dumping large rewrites.
- If adding features (power-ups, sound, sixth boss), keep the kid-config surface in `GameConfig.hpp`.
