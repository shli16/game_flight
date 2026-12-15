cmake_minimum_required(VERSION 3.16)
project(fligh LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Homebrew currently ships SFML 3.x
find_package(SFML 3 COMPONENTS System Window Graphics REQUIRED)

add_executable(fligh
    src/main.cpp
    src/Assets.cpp
    src/Bullet.cpp
    src/Player.cpp
    src/Enemy.cpp
    src/Boss.cpp
    src/Game.cpp
)

target_include_directories(fligh PRIVATE include)
target_link_libraries(fligh PRIVATE SFML::System SFML::Window SFML::Graphics)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(fligh PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_custom_command(TARGET fligh POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:fligh>/assets
    COMMENT "Copying assets next to fligh binary"
)
