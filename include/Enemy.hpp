#pragma once

#include "Bullet.hpp"
#include "Entity.hpp"

#include <SFML/Graphics.hpp>

#include <vector>

struct Enemy : Entity {
    Vec2 velocity{};
    int hp = 1;
    float shoot_timer = 0.f;

    void update(float dt, std::vector<Bullet>& bullets);
    void draw(sf::RenderTarget& target, const sf::Texture& texture) const;
    bool hurt(int damage);
};
