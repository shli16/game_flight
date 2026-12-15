#include "Game.hpp"

#include <filesystem>
#include <iostream>
#include <string>

// Find the assets folder whether you run from build/ or the project root.
static std::string find_asset_root() {
    namespace fs = std::filesystem;
    const fs::path candidates[] = {
        "assets",
        "../assets",
        "../../assets",
    };

    for (const auto& path : candidates) {
        if (fs::exists(path / "player.jpg") || fs::exists(path / "player.jpeg") ||
            fs::exists(path / "player.png") || fs::is_directory(path)) {
            return path.string();
        }
    }
    return "assets";
}

int main() {
    try {
        const std::string asset_root = find_asset_root();
        std::cout << "Fligh starting. Assets: " << asset_root << "\n";
        std::cout << "Tip: replace assets/player.jpg with a phone photo!\n";
        std::cout << "Tip: edit include/GameConfig.hpp to change the game.\n";

        Game game(asset_root);
        game.run();
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}
