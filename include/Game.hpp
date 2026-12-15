#pragma once

#include "Assets.hpp"
#include "Boss.hpp"
#include "Bullet.hpp"
#include "Enemy.hpp"
#include "Player.hpp"

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

enum class GameState {
    Title,
    Playing,
    BossIntro,
    Victory,
    GameOver,
};

class Game {
public:
    explicit Game(const std::string& asset_root);

    void run();

private:
    sf::RenderWindow window_;
    Assets assets_;
    Player player_;
    std::vector<Bullet> bullets_;
    std::vector<Enemy> enemies_;
    Boss boss_;
    bool boss_active_ = false;

    GameState state_ = GameState::Title;
    int stage_ = 0;               // 0..4 — which boss we are heading toward
    int enemies_spawned_ = 0;
    float spawn_timer_ = 0.f;
    float state_timer_ = 0.f;
    float star_scroll_ = 0.f;

    void reset_run();
    void handle_events();
    void update(float dt);
    void draw();

    void update_playing(float dt);
    void spawn_enemy_wave(float dt);
    void update_collisions();
    void start_boss();
    void advance_after_boss();

    void draw_stars(sf::RenderTarget& target);
    void draw_hud(sf::RenderTarget& target);
    void draw_centered_text(sf::RenderTarget& target,
                            const std::string& line1,
                            const std::string& line2,
                            unsigned size = 28);
};
