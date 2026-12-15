# Experiments for young programmers

Do these one at a time. After each change:

```bash
cmake --build build && ./build/fligh
```

## Level 1 — Numbers

In `include/GameConfig.hpp`:

1. Set `player_max_lives = 5` — easier.
2. Set `player_speed = 450` — zip around.
3. Set `player_fire_cooldown = 0.08` — rapid fire.
4. Lower every value in `boss_hp` — bosses melt faster.
5. Rename `boss_names` to silly names you invent.

## Level 2 — Pictures

1. Replace `assets/player.jpg` with a phone photo.
2. Draw or download a funny `assets/bosses/boss5.jpg`.

## Level 3 — Read the boss brains

Open `src/Boss.cpp`.

- `pattern_scout` = slides and shoots down  
- `pattern_spinner` = bullet circle  
- `pattern_final` = the hard mix  

Try changing `fire_ring(bullets, 10, ...)` to `fire_ring(bullets, 16, ...)` on boss 3.

## Level 4 — Ask for a feature

Ideas when you’re ready:

- A shield power-up
- Two bullets side-by-side
- Sound effects (SFML audio)
- A sixth boss
