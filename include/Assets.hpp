#pragma once

#include <SFML/Graphics.hpp>

#include <string>

// Loads pictures from the assets/ folder.
// Tip for learners: drop a phone photo at assets/player.jpg (png works too).
class Assets {
public:
    bool load(const std::string& asset_root);

    const sf::Texture& player() const { return player_; }
    const sf::Texture& enemy() const { return enemy_; }
    const sf::Texture& bullet() const { return bullet_; }
    const sf::Texture& boss(int index) const;  // index 0..4

    sf::Font& font() { return font_; }
    const sf::Font& font() const { return font_; }
    bool has_font() const { return font_ok_; }

private:
    sf::Texture player_;
    sf::Texture enemy_;
    sf::Texture bullet_;
    sf::Texture bosses_[5];
    sf::Font font_;
    bool font_ok_ = false;

    static bool load_texture(sf::Texture& out, const std::string& path);
    // Tries .jpg, .jpeg, then .png. Pass a path without the extension.
    static bool load_picture(sf::Texture& out, const std::string& path_without_extension);
    static void make_placeholder(sf::Texture& out, unsigned w, unsigned h, sf::Color color);
};
