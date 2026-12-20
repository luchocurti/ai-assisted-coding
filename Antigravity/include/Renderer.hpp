#pragma once

#include "Entities.hpp"
#include <SDL.h>
#include <vector>

enum class GameState {
    Menu,
    Playing,
    Paused,
    GameOver
};

/**
 * @brief Handles all 2D rendering for Astro Blaster using SDL_Renderer.
 */
class Renderer {
public:
    static void renderScene(SDL_Renderer* renderer,
                            GameState state,
                            const Player& player,
                            const std::vector<Star>& stars,
                            const std::vector<Bullet>& bullets,
                            const std::vector<Enemy>& enemies,
                            const std::vector<PowerUp>& powerUps,
                            const std::vector<Particle>& particles,
                            int wave,
                            int highScore,
                            float waveBannerTimer,
                            bool muted);

private:
    static void drawStars(SDL_Renderer* renderer, const std::vector<Star>& stars);
    static void drawPlayer(SDL_Renderer* renderer, const Player& player);
    static void drawEnemies(SDL_Renderer* renderer, const std::vector<Enemy>& enemies);
    static void drawBullets(SDL_Renderer* renderer, const std::vector<Bullet>& bullets);
    static void drawPowerUps(SDL_Renderer* renderer, const std::vector<PowerUp>& powerUps);
    static void drawParticles(SDL_Renderer* renderer, const std::vector<Particle>& particles);
    static void drawHud(SDL_Renderer* renderer,
                        const Player& player,
                        int wave,
                        int highScore,
                        bool muted);
    static void drawMenuOverlay(SDL_Renderer* renderer, int highScore);
    static void drawPausedOverlay(SDL_Renderer* renderer);
    static void drawGameOverOverlay(SDL_Renderer* renderer, int score, int highScore, int wave);

    static void drawFilledCircle(SDL_Renderer* renderer, int cx, int cy, int radius);
    static void drawCircleOutline(SDL_Renderer* renderer, int cx, int cy, int radius);
};
