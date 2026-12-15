#include "Player.hpp"

#include "GameConfig.hpp"

Player::Player() {
    reset();
}

void Player::reset() {
    size = {config::player_sprite_width * config::player_hitbox_scale,
            config::player_sprite_height * config::player_hitbox_scale};
    position = {config::window_width * 0.5f, config::window_height - 100.f};
    alive = true;
    lives_ = config::player_max_lives;
    score_ = 0;
    bullet_power_ = 0;
    power_banner_ = 0.f;
    fire_timer_ = 0.f;
    invincible_timer_ = 0.f;
}

void Player::upgrade_bullets() {
    if (bullet_power_ >= config::bullet_power_max) {
        return;
    }
    ++bullet_power_;
    power_banner_ = 1.4f;
}

void Player::try_fire(std::vector<Bullet>& bullets) {
    if (fire_timer_ > 0.f) {
        return;
    }
    fire_timer_ = config::player_fire_cooldown;

    // Level 0 is one bullet. Each upgrade adds one more, spread in a fan.
    const int count = 1 + bullet_power_;
    for (int i = 0; i < count; ++i) {
        float side = 0.f;
        if (count > 1) {
            side = (static_cast<float>(i) / static_cast<float>(count - 1) - 0.5f) * 2.f;
        }

        Bullet b;
        b.position = {position.x + side * 18.f, position.y - size.y * 0.6f};
        b.size = {6.f, 12.f};
        b.velocity = {side * config::player_bullet_speed * 0.28f, -config::player_bullet_speed};
        b.owner = BulletOwner::Player;
        b.damage = config::player_bullet_damage;
        bullets.push_back(b);
    }
}

void Player::update(float dt, const sf::RenderWindow& window, std::vector<Bullet>& bullets) {
    if (!alive) {
        return;
    }

    if (power_banner_ > 0.f) {
        power_banner_ -= dt;
    }

    // --- Movement (arrow keys or WASD) ---
    Vec2 dir{};
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        dir.x -= 1.f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        dir.x += 1.f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        dir.y -= 1.f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        dir.y += 1.f;
    }

    if (dir.length() > 0.f) {
        position += dir.normalized() * config::player_speed * dt;
    }

    // Keep the phone on screen
    const float half_w = config::player_sprite_width * 0.5f;
    const float half_h = config::player_sprite_height * 0.5f;
    if (position.x < half_w) {
        position.x = half_w;
    }
    if (position.x > config::window_width - half_w) {
        position.x = config::window_width - half_w;
    }
    if (position.y < half_h) {
        position.y = half_h;
    }
    if (position.y > config::window_height - half_h) {
        position.y = config::window_height - half_h;
    }

    // --- Shooting (Space or Z) ---
    fire_timer_ -= dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z)) {
        try_fire(bullets);
    }

    if (invincible_timer_ > 0.f) {
        invincible_timer_ -= dt;
    }

    (void)window;
}

void Player::take_hit() {
    if (invincible_timer_ > 0.f || !alive) {
        return;
    }

    --lives_;
    invincible_timer_ = config::invincible_time_after_hit;
    if (lives_ <= 0) {
        alive = false;
    }
}

void Player::draw(sf::RenderTarget& target, const sf::Texture& texture) const {
    if (!alive) {
        return;
    }

    // Blink while invincible so you can see the grace period
    if (is_invincible() && static_cast<int>(invincible_timer_ * 10.f) % 2 == 0) {
        return;
    }

    sf::Sprite sprite(texture);
    const auto tex = texture.getSize();
    sprite.setOrigin({tex.x * 0.5f, tex.y * 0.5f});
    sprite.setPosition({position.x, position.y});

    // Scale whatever photo you drop in to a consistent game size
    sprite.setScale({config::player_sprite_width / static_cast<float>(tex.x),
                     config::player_sprite_height / static_cast<float>(tex.y)});

    target.draw(sprite);

    if (config::show_hitboxes) {
        sf::RectangleShape box({size.x, size.y});
        box.setOrigin({size.x * 0.5f, size.y * 0.5f});
        box.setPosition({position.x, position.y});
        box.setFillColor(sf::Color::Transparent);
        box.setOutlineColor(sf::Color::Green);
        box.setOutlineThickness(1.f);
        target.draw(box);
    }
}
