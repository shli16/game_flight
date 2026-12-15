#include "Bullet.hpp"

#include "GameConfig.hpp"

void Bullet::update(float dt) {
    position += velocity * dt;

    // Despawn if far off screen
    if (position.y < -40.f || position.y > config::window_height + 40.f ||
        position.x < -40.f || position.x > config::window_width + 40.f) {
        alive = false;
    }
}

void Bullet::draw(sf::RenderTarget& target, const sf::Texture& texture) const {
    sf::Sprite sprite(texture);
    const auto tex = texture.getSize();
    sprite.setOrigin({tex.x * 0.5f, tex.y * 0.5f});
    sprite.setPosition({position.x, position.y});

    if (owner == BulletOwner::Enemy) {
        sprite.setColor(sf::Color(255, 120, 120));
        sprite.setRotation(sf::degrees(180.f));
    }

    target.draw(sprite);
}
