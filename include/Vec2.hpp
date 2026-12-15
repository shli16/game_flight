#pragma once

#include <cmath>

// Tiny 2D vector — used for positions and velocities everywhere.
struct Vec2 {
    float x = 0.f;
    float y = 0.f;

    Vec2() = default;
    Vec2(float x_, float y_) : x(x_), y(y_) {}

    Vec2 operator+(Vec2 o) const { return {x + o.x, y + o.y}; }
    Vec2 operator-(Vec2 o) const { return {x - o.x, y - o.y}; }
    Vec2 operator*(float s) const { return {x * s, y * s}; }

    Vec2& operator+=(Vec2 o) {
        x += o.x;
        y += o.y;
        return *this;
    }

    float length() const { return std::sqrt(x * x + y * y); }

    Vec2 normalized() const {
        const float len = length();
        if (len < 0.0001f) {
            return {0.f, 0.f};
        }
        return {x / len, y / len};
    }
};

inline float distance(Vec2 a, Vec2 b) {
    return (a - b).length();
}
