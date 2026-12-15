#pragma once

#include "Bullet.hpp"
#include "Entity.hpp"

#include <SFML/Graphics.hpp>

#include <vector>

// Each boss index (0..4) uses a different attack pattern — like Raiden stages.
class Boss : public Entity {
public:
    void spawn(int stage_index);  // 0 = first boss, 4 = final boss
    void update(float dt, std::vector<Bullet>& bullets, Vec2 player_pos);
    void draw(sf::RenderTarget& target, const sf::Texture& texture) const;

    bool hurt(int damage);
    bool defeated() const { return !alive; }

    int stage() const { return stage_; }
    int hp() const { return hp_; }
    int max_hp() const { return max_hp_; }
    const char* name() const;

private:
    int stage_ = 0;
    int hp_ = 1;
    int max_hp_ = 1;
    float timer_ = 0.f;
    float shoot_timer_ = 0.f;
    float phase_ = 0.f;

    void pattern_scout(float dt, std::vector<Bullet>& bullets);
    void pattern_fortress(float dt, std::vector<Bullet>& bullets);
    void pattern_spinner(float dt, std::vector<Bullet>& bullets);
    void pattern_twin(float dt, std::vector<Bullet>& bullets, Vec2 player_pos);
    void pattern_final(float dt, std::vector<Bullet>& bullets, Vec2 player_pos);

    void fire_down(std::vector<Bullet>& bullets, float offset_x, float speed_scale = 1.f);
    void fire_aimed(std::vector<Bullet>& bullets, Vec2 target, float speed_scale = 1.f);
    void fire_ring(std::vector<Bullet>& bullets, int count, float speed_scale = 1.f);
};
