#include "Assets.hpp"

#include <algorithm>
#include <cstdint>
#include <iostream>

bool Assets::load_texture(sf::Texture& out, const std::string& path) {
    if (out.loadFromFile(path)) {
        out.setSmooth(true);
        return true;
    }
    return false;
}

bool Assets::load_picture(sf::Texture& out, const std::string& path_without_extension) {
    // Phone photos are usually JPEG. PNG still works if you already have one.
    const char* extensions[] = {".jpg", ".jpeg", ".png"};
    for (const char* extension : extensions) {
        if (load_texture(out, path_without_extension + extension)) {
            return true;
        }
    }
    return false;
}

void Assets::make_placeholder(sf::Texture& out, unsigned w, unsigned h, sf::Color color) {
    sf::Image image({w, h}, sf::Color::Transparent);

    const int cx = static_cast<int>(w) / 2;
    const int cy = static_cast<int>(h) / 2;

    for (unsigned y = 0; y < h; ++y) {
        for (unsigned x = 0; x < w; ++x) {
            const int dx = static_cast<int>(x) - cx;
            const int dy = static_cast<int>(y) - cy;

            // Rounded rectangle body
            const bool in_x = x >= w / 8 && x < w - w / 8;
            const bool in_y = y >= h / 10 && y < h - h / 10;
            if (!(in_x && in_y)) {
                continue;
            }

            // Soft edge darkening
            const bool edge = x < w / 8 + 2 || y < h / 10 + 2 ||
                              x + 2 >= w - w / 8 || y + 2 >= h - h / 10;

            // Brighter “screen” in the middle (reads like a phone face)
            const bool screen = x >= w / 4 && x < w - w / 4 &&
                                y >= h / 4 && y < h - h / 3;

            if (screen) {
                image.setPixel(
                    {x, y},
                    sf::Color(static_cast<std::uint8_t>(std::min(255, color.r + 40 + dx)),
                              static_cast<std::uint8_t>(std::min(255, color.g + 40)),
                              static_cast<std::uint8_t>(std::min(255, color.b + 60 - dy / 2)),
                              255));
            } else if (edge) {
                image.setPixel({x, y}, sf::Color(color.r / 2, color.g / 2, color.b / 2, 255));
            } else {
                image.setPixel({x, y}, color);
            }
        }
    }

    if (!out.loadFromImage(image)) {
        std::cerr << "Failed to create placeholder texture\n";
        return;
    }
    out.setSmooth(true);
}

bool Assets::load(const std::string& asset_root) {
    if (!load_picture(player_, asset_root + "/player")) {
        std::cerr << "No " << asset_root << "/player.jpg yet — using a placeholder.\n"
                  << "Drop a phone photo there, then rebuild!\n";
        make_placeholder(player_, 48, 64, sf::Color(80, 200, 230));
    }

    if (!load_picture(enemy_, asset_root + "/enemies/enemy")) {
        make_placeholder(enemy_, 32, 32, sf::Color(220, 70, 70));
    }

    if (!load_picture(bullet_, asset_root + "/bullet")) {
        make_placeholder(bullet_, 8, 16, sf::Color(255, 230, 80));
    }

    const sf::Color boss_colors[5] = {
        sf::Color(255, 180, 40),
        sf::Color(100, 200, 255),
        sf::Color(200, 80, 255),
        sf::Color(80, 255, 140),
        sf::Color(255, 60, 60),
    };

    for (int i = 0; i < 5; ++i) {
        const std::string path = asset_root + "/bosses/boss" + std::to_string(i + 1);
        if (!load_picture(bosses_[i], path)) {
            make_placeholder(bosses_[i], 96, 80, boss_colors[i]);
        }
    }

    const std::string font_candidates[] = {
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/System/Library/Fonts/Supplemental/Courier New.ttf",
        "/Library/Fonts/Arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        asset_root + "/font.ttf",
    };

    font_ok_ = false;
    for (const std::string& path : font_candidates) {
        if (font_.openFromFile(path)) {
            font_ok_ = true;
            break;
        }
    }
    if (!font_ok_) {
        std::cerr << "No font found — score text may be blank. "
                     "Add assets/font.ttf to fix.\n";
    }

    return true;
}

const sf::Texture& Assets::boss(int index) const {
    if (index < 0) {
        index = 0;
    }
    if (index > 4) {
        index = 4;
    }
    return bosses_[index];
}
