#include "Enemy.hpp"

#include "GameConfig.hpp"

#include <cmath>
#include <cstdlib>

void Enemy::update(float dt, std::vector<Bullet>& bullets) {
    position += velocity * dt;

    // Drift a little left/right so the path is not a boring straight line
    position.x += std::sin(position.y * 0.02f) * 40.f * dt;

    shoot_timer -= dt;
    if (shoot_timer <= 0.f) {
        shoot_timer = 1.2f + (std::rand() % 80) / 100.f;

        Bullet b;
        b.position = position;
        b.size = {6.f, 10.f};
        b.velocity = {0.f, config::enemy_bullet_speed};
        b.owner = BulletOwner::Enemy;
        bullets.push_back(b);
    }

    if (position.y > config::window_height + 40.f) {
        alive = false;
    }
}

bool Enemy::hurt(int damage) {
    hp -= damage;
    if (hp <= 0) {
        alive = false;
        return true;
    }
    return false;
}

void Enemy::draw(sf::RenderTarget& target, const sf::Texture& texture) const {
    sf::Sprite sprite(texture);
    const auto tex = texture.getSize();
    sprite.setOrigin({tex.x * 0.5f, tex.y * 0.5f});
    sprite.setPosition({position.x, position.y});
    sprite.setScale({config::enemy_sprite_size / static_cast<float>(tex.x),
                     config::enemy_sprite_size / static_cast<float>(tex.y)});
    target.draw(sprite);
}
