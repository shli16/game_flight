#include "Boss.hpp"

#include "GameConfig.hpp"

#include <cmath>

namespace {
constexpr float kPi = 3.14159265f;
}

void Boss::spawn(int stage_index) {
    stage_ = stage_index;
    if (stage_ < 0) {
        stage_ = 0;
    }
    if (stage_ >= config::bosses_total) {
        stage_ = config::bosses_total - 1;
    }

    max_hp_ = config::boss_hp[stage_];
    hp_ = max_hp_;
    alive = true;
    size = {config::boss_sprite_width * 0.9f, config::boss_sprite_height * 0.85f};
    position = {config::window_width * 0.5f, -80.f};
    timer_ = 0.f;
    shoot_timer_ = 1.0f;
    phase_ = 0.f;
}

const char* Boss::name() const {
    return config::boss_names[stage_];
}

bool Boss::hurt(int damage) {
    if (!alive) {
        return false;
    }
    hp_ -= damage;
    if (hp_ <= 0) {
        hp_ = 0;
        alive = false;
        return true;
    }
    return false;
}

void Boss::fire_down(std::vector<Bullet>& bullets, float offset_x, float speed_scale) {
    Bullet b;
    b.position = {position.x + offset_x, position.y + size.y * 0.4f};
    b.size = {6.f, 10.f};
    b.velocity = {0.f, config::enemy_bullet_speed * speed_scale};
    b.owner = BulletOwner::Enemy;
    bullets.push_back(b);
}

void Boss::fire_aimed(std::vector<Bullet>& bullets, Vec2 target, float speed_scale) {
    Bullet b;
    b.position = position;
    b.size = {6.f, 10.f};
    const Vec2 dir = (target - position).normalized();
    b.velocity = dir * (config::enemy_bullet_speed * speed_scale);
    b.owner = BulletOwner::Enemy;
    bullets.push_back(b);
}

void Boss::fire_ring(std::vector<Bullet>& bullets, int count, float speed_scale) {
    for (int i = 0; i < count; ++i) {
        const float angle = (kPi * 2.f * static_cast<float>(i)) / static_cast<float>(count) + phase_;
        Bullet b;
        b.position = position;
        b.size = {6.f, 10.f};
        b.velocity = {std::cos(angle), std::sin(angle)};
        b.velocity = b.velocity * (config::enemy_bullet_speed * speed_scale);
        b.owner = BulletOwner::Enemy;
        bullets.push_back(b);
    }
}

// Boss 1 — Scout: slides left/right, shoots straight down
void Boss::pattern_scout(float dt, std::vector<Bullet>& bullets) {
    position.x = config::window_width * 0.5f + std::sin(timer_ * 1.4f) * 140.f;

    shoot_timer_ -= dt;
    if (shoot_timer_ <= 0.f) {
        shoot_timer_ = 0.45f;
        fire_down(bullets, -20.f);
        fire_down(bullets, 20.f);
    }
}

// Boss 2 — Fortress: slower, three guns, denser shots
void Boss::pattern_fortress(float dt, std::vector<Bullet>& bullets) {
    position.x = config::window_width * 0.5f + std::sin(timer_ * 0.8f) * 100.f;

    shoot_timer_ -= dt;
    if (shoot_timer_ <= 0.f) {
        shoot_timer_ = 0.35f;
        fire_down(bullets, -30.f, 0.9f);
        fire_down(bullets, 0.f, 1.1f);
        fire_down(bullets, 30.f, 0.9f);
    }
}

// Boss 3 — Spinner: circular bullet rings
void Boss::pattern_spinner(float dt, std::vector<Bullet>& bullets) {
    position.x = config::window_width * 0.5f + std::sin(timer_ * 1.1f) * 90.f;
    phase_ += dt * 2.5f;

    shoot_timer_ -= dt;
    if (shoot_timer_ <= 0.f) {
        shoot_timer_ = 0.85f;
        fire_ring(bullets, 10, 0.85f);
    }
}

// Boss 4 — Twin Core: aims at the player + side shots
void Boss::pattern_twin(float dt, std::vector<Bullet>& bullets, Vec2 player_pos) {
    position.x = config::window_width * 0.5f + std::sin(timer_ * 1.6f) * 150.f;

    shoot_timer_ -= dt;
    if (shoot_timer_ <= 0.f) {
        shoot_timer_ = 0.55f;
        fire_aimed(bullets, player_pos, 1.15f);
        fire_down(bullets, -40.f);
        fire_down(bullets, 40.f);
    }
}

// Boss 5 — Final: mix of ring + aimed fire (the hard one!)
void Boss::pattern_final(float dt, std::vector<Bullet>& bullets, Vec2 player_pos) {
    position.x = config::window_width * 0.5f + std::sin(timer_ * 1.8f) * 160.f;
    phase_ += dt * 3.0f;

    shoot_timer_ -= dt;
    if (shoot_timer_ <= 0.f) {
        shoot_timer_ = 0.65f;
        fire_ring(bullets, 12, 0.75f);
        fire_aimed(bullets, player_pos, 1.25f);
    }
}

void Boss::update(float dt, std::vector<Bullet>& bullets, Vec2 player_pos) {
    if (!alive) {
        return;
    }

    timer_ += dt;

    // Fly onto the screen, then hold near the top
    const float target_y = 120.f;
    if (position.y < target_y) {
        position.y += 80.f * dt;
        return;  // no shooting until fully entered
    }
    position.y = target_y;

    switch (stage_) {
        case 0:
            pattern_scout(dt, bullets);
            break;
        case 1:
            pattern_fortress(dt, bullets);
            break;
        case 2:
            pattern_spinner(dt, bullets);
            break;
        case 3:
            pattern_twin(dt, bullets, player_pos);
            break;
        default:
            pattern_final(dt, bullets, player_pos);
            break;
    }
}

void Boss::draw(sf::RenderTarget& target, const sf::Texture& texture) const {
    if (!alive) {
        return;
    }

    sf::Sprite sprite(texture);
    const auto tex = texture.getSize();
    sprite.setOrigin({tex.x * 0.5f, tex.y * 0.5f});
    sprite.setPosition({position.x, position.y});
    sprite.setScale({config::boss_sprite_width / static_cast<float>(tex.x),
                     config::boss_sprite_height / static_cast<float>(tex.y)});

    // Flash when damaged
    if (hp_ < max_hp_ && (static_cast<int>(timer_ * 20.f) % 2 == 0) &&
        hp_ <= max_hp_ / 3) {
        sprite.setColor(sf::Color(255, 180, 180));
    }

    target.draw(sprite);

    // HP bar under the boss
    const float bar_w = 120.f;
    const float bar_h = 8.f;
    const float ratio = static_cast<float>(hp_) / static_cast<float>(max_hp_);

    sf::RectangleShape back({bar_w, bar_h});
    back.setOrigin({bar_w * 0.5f, 0.f});
    back.setPosition({position.x, position.y + config::boss_sprite_height * 0.5f + 6.f});
    back.setFillColor(sf::Color(40, 40, 40));
    target.draw(back);

    sf::RectangleShape fill({bar_w * ratio, bar_h});
    fill.setPosition({position.x - bar_w * 0.5f, position.y + config::boss_sprite_height * 0.5f + 6.f});
    fill.setFillColor(sf::Color(80, 220, 120));
    target.draw(fill);
}
