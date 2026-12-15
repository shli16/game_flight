#pragma once

#include "Vec2.hpp"

#include <SFML/Graphics.hpp>

// Base idea for anything that lives in the game world:
// a position, a size, and whether it is still alive.
struct Entity {
    Vec2 position{};
    Vec2 size{32.f, 32.f};
    bool alive = true;

    sf::FloatRect bounds() const {
        return sf::FloatRect({position.x - size.x * 0.5f, position.y - size.y * 0.5f},
                             {size.x, size.y});
    }

    bool collides(const Entity& other) const {
        return bounds().findIntersection(other.bounds()).has_value();
    }
};
