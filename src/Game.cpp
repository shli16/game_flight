#include "Game.hpp"

#include "GameConfig.hpp"

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <sstream>

Game::Game(const std::string& asset_root)
    : window_(sf::VideoMode({static_cast<unsigned>(config::window_width),
                             static_cast<unsigned>(config::window_height)}),
              // SFML treats plain char* as locale/"ANSI"; build an sf::String explicitly.
              sf::String(config::window_title),
              sf::Style::Close) {
    window_.setFramerateLimit(config::frames_per_second);
    window_.setKeyRepeatEnabled(false);
    assets_.load(asset_root);
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    reset_run();
}

void Game::reset_run() {
    player_.reset();
    bullets_.clear();
    enemies_.clear();
    boss_active_ = false;
    stage_ = 0;
    enemies_spawned_ = 0;
    spawn_timer_ = 0.5f;
    state_timer_ = 0.f;
}

void Game::run() {
    sf::Clock clock;
    while (window_.isOpen()) {
        const float dt = clock.restart().asSeconds();
        handle_events();
        update(dt);
        draw();
    }
}

void Game::handle_events() {
    while (const std::optional event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
        }

        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Escape) {
                window_.close();
            }

            if (state_ == GameState::Title && key->code == sf::Keyboard::Key::Enter) {
                reset_run();
                state_ = GameState::Playing;
            }

            if ((state_ == GameState::GameOver || state_ == GameState::Victory) &&
                key->code == sf::Keyboard::Key::Enter) {
                state_ = GameState::Title;
            }
        }
    }
}

void Game::start_boss() {
    enemies_.clear();
    boss_.spawn(stage_);
    boss_active_ = true;
    state_ = GameState::BossIntro;
    state_timer_ = 1.6f;
}

void Game::advance_after_boss() {
    player_.add_score(config::boss_score[stage_]);
    player_.upgrade_bullets();
    boss_active_ = false;
    ++stage_;

    if (stage_ >= config::bosses_total) {
        state_ = GameState::Victory;
        state_timer_ = 0.f;
        return;
    }

    enemies_spawned_ = 0;
    spawn_timer_ = 1.0f;
    state_ = GameState::Playing;
}

void Game::spawn_enemy_wave(float dt) {
    if (boss_active_) {
        return;
    }

    const int needed = config::enemies_before_boss[stage_];
    if (enemies_spawned_ >= needed) {
        if (enemies_.empty()) {
            start_boss();
        }
        return;
    }

    spawn_timer_ -= dt;
    if (spawn_timer_ > 0.f) {
        return;
    }

    spawn_timer_ = 0.7f + (std::rand() % 50) / 100.f;

    Enemy e;
    e.position = {40.f + static_cast<float>(std::rand() % (config::window_width - 80)), -20.f};
    e.size = {config::enemy_sprite_size * 0.75f, config::enemy_sprite_size * 0.75f};
    e.hp = config::enemy_hp;
    const float speed = config::enemy_speed_min +
                        static_cast<float>(std::rand() % static_cast<int>(
                            config::enemy_speed_max - config::enemy_speed_min));
    e.velocity = {0.f, speed};
    e.shoot_timer = 0.8f;
    enemies_.push_back(e);
    ++enemies_spawned_;
}

void Game::update_collisions() {
    // Player bullets vs enemies / boss
    for (auto& b : bullets_) {
        if (!b.alive || b.owner != BulletOwner::Player) {
            continue;
        }

        for (auto& e : enemies_) {
            if (e.alive && b.collides(e)) {
                b.alive = false;
                if (e.hurt(b.damage)) {
                    player_.add_score(config::enemy_score);
                }
                break;
            }
        }

        if (b.alive && boss_active_ && boss_.alive && b.collides(boss_)) {
            b.alive = false;
            if (boss_.hurt(b.damage)) {
                advance_after_boss();
            }
        }
    }

    // Enemy bullets / bodies vs player
    if (!player_.alive || player_.is_invincible()) {
        return;
    }

    for (auto& b : bullets_) {
        if (b.alive && b.owner == BulletOwner::Enemy && b.collides(player_)) {
            b.alive = false;
            player_.take_hit();
            break;
        }
    }

    for (auto& e : enemies_) {
        if (e.alive && e.collides(player_)) {
            e.alive = false;
            player_.take_hit();
            break;
        }
    }

    if (boss_active_ && boss_.alive && boss_.collides(player_)) {
        player_.take_hit();
    }
}

void Game::update_playing(float dt) {
    player_.update(dt, window_, bullets_);

    for (auto& b : bullets_) {
        if (b.alive) {
            b.update(dt);
        }
    }
    bullets_.erase(std::remove_if(bullets_.begin(),
                                  bullets_.end(),
                                  [](const Bullet& b) { return !b.alive; }),
                   bullets_.end());

    for (auto& e : enemies_) {
        if (e.alive) {
            e.update(dt, bullets_);
        }
    }
    enemies_.erase(std::remove_if(enemies_.begin(),
                                  enemies_.end(),
                                  [](const Enemy& e) { return !e.alive; }),
                   enemies_.end());

    if (boss_active_ && boss_.alive) {
        boss_.update(dt, bullets_, player_.position);
    }

    spawn_enemy_wave(dt);
    update_collisions();

    if (!player_.alive) {
        state_ = GameState::GameOver;
        state_timer_ = 0.f;
    }
}

void Game::update(float dt) {
    star_scroll_ += 60.f * dt;
    if (star_scroll_ > config::window_height) {
        star_scroll_ = 0.f;
    }

    switch (state_) {
        case GameState::Title:
        case GameState::Victory:
        case GameState::GameOver:
            break;

        case GameState::BossIntro:
            state_timer_ -= dt;
            // Let the boss fly in during the intro banner
            if (boss_active_) {
                boss_.update(dt, bullets_, player_.position);
            }
            player_.update(dt, window_, bullets_);
            for (auto& b : bullets_) {
                if (b.alive) {
                    b.update(dt);
                }
            }
            if (state_timer_ <= 0.f) {
                state_ = GameState::Playing;
            }
            break;

        case GameState::Playing:
            update_playing(dt);
            break;
    }
}

void Game::draw_stars(sf::RenderTarget& target) {
    // Cheap "scrolling space" background — fun to tweak colors/speeds
    for (int i = 0; i < 40; ++i) {
        const float x = static_cast<float>((i * 97) % config::window_width);
        float y = static_cast<float>((i * 53) % config::window_height) + star_scroll_ * (0.4f + (i % 3) * 0.3f);
        while (y > config::window_height) {
            y -= config::window_height;
        }
        sf::CircleShape star(i % 3 == 0 ? 1.8f : 1.2f);
        star.setPosition({x, y});
        star.setFillColor(sf::Color(180, 200, 255, 180));
        target.draw(star);
    }
}

void Game::draw_centered_text(sf::RenderTarget& target,
                              const std::string& line1,
                              const std::string& line2,
                              unsigned size) {
    if (!assets_.has_font()) {
        return;
    }

    sf::Text t1(assets_.font(), line1, size);
    const sf::FloatRect r1 = t1.getLocalBounds();
    t1.setOrigin({r1.position.x + r1.size.x * 0.5f, r1.position.y + r1.size.y * 0.5f});
    t1.setPosition({config::window_width * 0.5f, config::window_height * 0.4f});
    t1.setFillColor(sf::Color::White);
    target.draw(t1);

    sf::Text t2(assets_.font(), line2, 18);
    const sf::FloatRect r2 = t2.getLocalBounds();
    t2.setOrigin({r2.position.x + r2.size.x * 0.5f, r2.position.y + r2.size.y * 0.5f});
    t2.setPosition({config::window_width * 0.5f, config::window_height * 0.4f + 48.f});
    t2.setFillColor(sf::Color(200, 220, 255));
    target.draw(t2);
}

void Game::draw_hud(sf::RenderTarget& target) {
    if (!assets_.has_font()) {
        return;
    }

    std::ostringstream oss;
    oss << "Score " << player_.score() << "   Lives " << player_.lives()
        << "   Stage " << (stage_ + 1) << "/" << config::bosses_total
        << "   Power " << (player_.bullet_power() + 1);

    sf::Text hud(assets_.font(), oss.str(), 16);
    hud.setPosition({12.f, 10.f});
    hud.setFillColor(sf::Color::White);
    target.draw(hud);

    if (boss_active_ && boss_.alive && state_ != GameState::BossIntro) {
        sf::Text boss_label(assets_.font(), boss_.name(), 16);
        const auto bounds = boss_label.getLocalBounds();
        boss_label.setOrigin({bounds.position.x + bounds.size.x * 0.5f, 0.f});
        boss_label.setPosition({config::window_width * 0.5f, 34.f});
        boss_label.setFillColor(sf::Color(255, 220, 120));
        target.draw(boss_label);
    }
}

void Game::draw() {
    window_.clear(sf::Color(8, 10, 28));
    draw_stars(window_);

    if (state_ == GameState::Title) {
        draw_centered_text(window_,
                           "FLIGH",
                           "Enter = start   Arrows/WASD = move   Space = shoot");
        window_.display();
        return;
    }

    for (const auto& e : enemies_) {
        if (e.alive) {
            e.draw(window_, assets_.enemy());
        }
    }

    if (boss_active_ && boss_.alive) {
        boss_.draw(window_, assets_.boss(boss_.stage()));
    }

    for (const auto& b : bullets_) {
        if (b.alive) {
            b.draw(window_, assets_.bullet());
        }
    }

    player_.draw(window_, assets_.player());
    draw_hud(window_);

    if (player_.power_banner() > 0.f && assets_.has_font()) {
        draw_centered_text(window_, "POWER UP!", "Extra bullet");
    }

    if (state_ == GameState::BossIntro && assets_.has_font()) {
        std::string title = std::string("BOSS: ") + boss_.name();
        draw_centered_text(window_, title, "Get ready!");
    }

    if (state_ == GameState::GameOver) {
        draw_centered_text(window_, "GAME OVER", "Press Enter for title screen");
    }

    if (state_ == GameState::Victory) {
        draw_centered_text(window_, "YOU WIN!", "All 5 bosses defeated — Press Enter");
    }

    window_.display();
}
