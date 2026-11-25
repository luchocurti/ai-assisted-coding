#ifndef GAME_HPP
#define GAME_HPP

#include <SDL.h>

#include <random>

#include "Snake.hpp"

class Game {
public:
    Game();
    ~Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    // Returns false if SDL initialization failed.
    bool init();

    // Main loop; returns when the window is closed.
    void run();

private:
    void handleEvents();
    void update();
    void render();
    void restart();
    void spawnFood();
    void updateTitle();
    void drawCell(const Point& p, Uint8 r, Uint8 g, Uint8 b);

    SDL_Window* window_;
    SDL_Renderer* renderer_;
    Snake snake_;
    Point food_;
    int score_;
    int bestScore_;
    bool running_;
    bool gameOver_;
    std::mt19937 rng_;
};

#endif // GAME_HPP
