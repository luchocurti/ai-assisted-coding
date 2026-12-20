#pragma once

#include <SDL.h>

namespace Config {

// Window settings
constexpr int WINDOW_WIDTH = 900;
constexpr int WINDOW_HEIGHT = 700;
constexpr const char* WINDOW_TITLE = "Astro Blaster";

// Timing
constexpr int TARGET_FPS = 60;
constexpr float MAX_DELTA_TIME = 0.05f;

// HUD layout
constexpr int HUD_HEIGHT = 48;

// Player settings
constexpr float PLAYER_WIDTH = 40.0f;
constexpr float PLAYER_HEIGHT = 44.0f;
constexpr float PLAYER_SPEED = 420.0f;
constexpr float PLAYER_FIRE_COOLDOWN = 0.18f;
constexpr float PLAYER_RAPID_COOLDOWN = 0.08f;
constexpr float PLAYER_INVULN_TIME = 1.6f;
constexpr int PLAYER_STARTING_LIVES = 3;

// Bullet settings
constexpr float PLAYER_BULLET_SPEED = 720.0f;
constexpr float ENEMY_BULLET_SPEED = 300.0f;

// Power-up durations (seconds)
constexpr float POWERUP_DURATION = 8.0f;
constexpr float POWERUP_DROP_CHANCE = 0.18f;
constexpr float POWERUP_FALL_SPEED = 130.0f;

// Starfield
constexpr int STAR_COUNT = 110;

// Palette
inline constexpr SDL_Color COLOR_BG          = {10, 14, 28, 255};
inline constexpr SDL_Color COLOR_HUD_BG      = {16, 22, 42, 235};
inline constexpr SDL_Color COLOR_HUD_BORDER  = {45, 70, 120, 255};
inline constexpr SDL_Color COLOR_PLAYER      = {0, 220, 255, 255};
inline constexpr SDL_Color COLOR_PLAYER_CORE = {200, 250, 255, 255};
inline constexpr SDL_Color COLOR_SHIELD      = {80, 235, 255, 190};
inline constexpr SDL_Color COLOR_SCOUT       = {255, 75, 105, 255};
inline constexpr SDL_Color COLOR_ZIGZAG      = {255, 175, 50, 255};
inline constexpr SDL_Color COLOR_HEAVY       = {185, 85, 255, 255};
inline constexpr SDL_Color COLOR_PLAYER_SHOT = {110, 250, 255, 255};
inline constexpr SDL_Color COLOR_ENEMY_SHOT  = {255, 95, 75, 255};
inline constexpr SDL_Color COLOR_TEXT        = {235, 242, 255, 255};
inline constexpr SDL_Color COLOR_MUTED_TEXT  = {145, 165, 200, 255};
inline constexpr SDL_Color COLOR_ACCENT      = {255, 215, 70, 255};

} // namespace Config
