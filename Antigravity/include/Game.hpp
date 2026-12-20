#pragma once

#include "Entities.hpp"
#include "Renderer.hpp"
#include "SoundEngine.hpp"

#include <SDL.h>
#include <random>
#include <vector>

/**
 * @brief Main game controller managing the SDL window, loop, state, and gameplay logic.
 */
class Game {
public:
    Game();
    ~Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    /**
     * @brief Initializes SDL, creates window/renderer, and prepares initial entities.
     * @return true on success, false on initialization error.
     */
    bool init();

    /**
     * @brief Runs the main 60 FPS game loop until the user quits.
     */
    void run();

    /**
     * @brief Releases all SDL and audio resources.
     */
    void shutdown();

private:
    void handleEvents();
    void update(float dt);
    void render();

    void startNewGame();
    void initStars();
    void updateStars(float dt);
    void updatePlayer(float dt);
    void updateBullets(float dt);
    void updateEnemies(float dt);
    void updatePowerUps(float dt);
    void updateParticles(float dt);
    void handleCollisions();

    void spawnWave();
    void spawnEnemy(EnemyType type, float x, float y);
    void spawnPlayerBullets();
    void spawnExplosion(Vec2 center, SDL_Color color, int count, float speedScale = 1.0f);
    void maybeDropPowerUp(Vec2 pos);
    void damagePlayer();

    float randomFloat(float minVal, float maxVal);
    int randomInt(int minVal, int maxVal);

    SDL_Window* m_window = nullptr;
    SDL_Renderer* m_renderer = nullptr;
    SoundEngine m_sound;

    bool m_running = false;
    GameState m_state = GameState::Menu;

    Player m_player;
    std::vector<Star> m_stars;
    std::vector<Bullet> m_bullets;
    std::vector<Enemy> m_enemies;
    std::vector<PowerUp> m_powerUps;
    std::vector<Particle> m_particles;

    int m_wave = 1;
    int m_highScore = 0;
    float m_waveBannerTimer = 0.0f;
    float m_waveClearDelay = 0.0f;

    std::mt19937 m_rng;
};
