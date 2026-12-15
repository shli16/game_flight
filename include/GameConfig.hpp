#pragma once

// =============================================================================
//  GAME CONFIG — change these numbers, rebuild, and see what happens!
//  This is the best place for a new programmer to start experimenting.
// =============================================================================

namespace config {

// --- Window -----------------------------------------------------------------
inline constexpr int   window_width  = 720;
inline constexpr int   window_height = 1080;
inline constexpr char  window_title[] = "Fligh - Phone Fighter";
inline constexpr int   frames_per_second = 60;

// --- Player (your phone!) ---------------------------------------------------
// Put your phone photo here:  assets/player.jpg
inline constexpr float player_speed        = 320.f;   // pixels per second
inline constexpr float player_fire_cooldown = 0.18f;  // seconds between shots
inline constexpr int   player_max_lives    = 3;
inline constexpr float player_hitbox_scale = 0.55f;   // smaller = easier (0.3–1.0)
inline constexpr float player_sprite_width  = 96.f;   // how big the phone photo looks
inline constexpr float player_sprite_height = 128.f;

// --- Bullets ----------------------------------------------------------------
inline constexpr float player_bullet_speed = 520.f;
inline constexpr float enemy_bullet_speed  = 220.f;
inline constexpr int   player_bullet_damage = 1;

// Each boss you beat adds one extra bullet, until this cap.
inline constexpr int bullet_power_max = 2;  // 0 = one shot, 2 = three shots

// --- Regular enemies --------------------------------------------------------
inline constexpr float enemy_speed_min = 80.f;
inline constexpr float enemy_speed_max = 160.f;
inline constexpr int   enemy_hp        = 2;
inline constexpr int   enemy_score     = 100;
inline constexpr float enemy_sprite_size = 56.f;      // how big the enemy picture looks

// --- Stages & bosses (5 bosses total) ---------------------------------------
inline constexpr int bosses_total = 5;

// How many small enemies spawn before each boss appears
inline constexpr int enemies_before_boss[bosses_total] = {8, 10, 12, 14, 16};

// How big each boss picture looks on screen
inline constexpr float boss_sprite_width  = 160.f;
inline constexpr float boss_sprite_height = 130.f;

// Boss hit points (raise these to make bosses tougher)
inline constexpr int boss_hp[bosses_total] = {40, 55, 70, 85, 110};

// Points for defeating each boss
inline constexpr int boss_score[bosses_total] = {1000, 1500, 2000, 2500, 5000};

// Boss display names (shown on screen)
inline constexpr const char* boss_names[bosses_total] = {
    "Scout Cruiser",
    "Ice Fortress",
    "Spin Raider",
    "Twin Core",
    "Final Phone-Eater",
};

// --- Feel / difficulty knobs ------------------------------------------------
inline constexpr float invincible_time_after_hit = 1.5f;  // seconds
inline constexpr bool  show_hitboxes = false;             // true = debug boxes

}  // namespace config
