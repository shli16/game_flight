#pragma once

#include "Entity.hpp"

#include <SFML/Graphics.hpp>

enum class BulletOwner { Player, Enemy };

struct Bullet : Entity {
    Vec2 velocity{};
    BulletOwner owner = BulletOwner::Player;
    int damage = 1;

    void update(float dt);
    void draw(sf::RenderTarget& target, const sf::Texture& texture) const;
};
