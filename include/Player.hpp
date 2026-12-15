#pragma once

#include "Bullet.hpp"
#include "Entity.hpp"

#include <SFML/Graphics.hpp>

#include <vector>

class Player : public Entity {
public:
    Player();

    void reset();
    void update(float dt, const sf::RenderWindow& window, std::vector<Bullet>& bullets);
    void draw(sf::RenderTarget& target, const sf::Texture& texture) const;

    void take_hit();
    bool is_invincible() const { return invincible_timer_ > 0.f; }

    int lives() const { return lives_; }
    int score() const { return score_; }
    void add_score(int amount) { score_ += amount; }

    int bullet_power() const { return bullet_power_; }
    float power_banner() const { return power_banner_; }
    void upgrade_bullets();

private:
    int lives_ = 0;
    int score_ = 0;
    int bullet_power_ = 0;
    float power_banner_ = 0.f;
    float fire_timer_ = 0.f;
    float invincible_timer_ = 0.f;

    void try_fire(std::vector<Bullet>& bullets);
};
