#include "Game.hpp"

#include <iostream>
#include <string>

#include "Config.hpp"

Game::Game()
    : window_(nullptr),
      renderer_(nullptr),
      food_{0, 0},
      score_(0),
      bestScore_(0),
      running_(false),
      gameOver_(false),
      rng_(std::random_device{}()) {}

Game::~Game() {
    if (renderer_) SDL_DestroyRenderer(renderer_);
    if (window_) SDL_DestroyWindow(window_);
    SDL_Quit();
}

bool Game::init() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
        return false;
    }

    window_ = SDL_CreateWindow("Snake", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (!window_) {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
        return false;
    }

    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer_) {
        // Fall back to software rendering
        renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_SOFTWARE);
    }
    if (!renderer_) {
        std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << std::endl;
        return false;
    }

    SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);
    restart();
    running_ = true;
    return true;
}

void Game::restart() {
    snake_.reset();
    score_ = 0;
    gameOver_ = false;
    spawnFood();
    updateTitle();
}

void Game::spawnFood() {
    std::uniform_int_distribution<int> distX(0, Config::GRID_WIDTH - 1);
    std::uniform_int_distribution<int> distY(0, Config::GRID_HEIGHT - 1);
    do {
        food_ = {distX(rng_), distY(rng_)};
    } while (snake_.occupies(food_));
}

void Game::updateTitle() {
    std::string title = "Snake - Score: " + std::to_string(score_) +
                        "  Best: " + std::to_string(bestScore_);
    if (gameOver_) {
        title += "  - GAME OVER (press R to restart)";
    }
    SDL_SetWindowTitle(window_, title.c_str());
}

void Game::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            running_ = false;
        } else if (event.type == SDL_KEYDOWN && event.key.repeat == 0) {
            switch (event.key.keysym.sym) {
                case SDLK_ESCAPE: running_ = false; break;
                case SDLK_UP:
                case SDLK_w:      snake_.setDirection(Direction::Up); break;
                case SDLK_DOWN:
                case SDLK_s:      snake_.setDirection(Direction::Down); break;
                case SDLK_LEFT:
                case SDLK_a:      snake_.setDirection(Direction::Left); break;
                case SDLK_RIGHT:
                case SDLK_d:      snake_.setDirection(Direction::Right); break;
                case SDLK_r:      restart(); break;
                default: break;
            }
        }
    }
}

void Game::update() {
    if (gameOver_) return;

    snake_.applyDirection();
    const Point next = snake_.nextHead();

    const bool outOfBounds = next.x < 0 || next.x >= Config::GRID_WIDTH ||
                             next.y < 0 || next.y >= Config::GRID_HEIGHT;
    if (outOfBounds || snake_.occupies(next)) {
        gameOver_ = true;
        if (score_ > bestScore_) bestScore_ = score_;
        updateTitle();
        return;
    }

    const bool eating = (next == food_);
    snake_.step(eating);
    if (eating) {
        ++score_;
        spawnFood();
        updateTitle();
    }
}

void Game::drawCell(const Point& p, Uint8 r, Uint8 g, Uint8 b) {
    SDL_Rect rect{p.x * Config::CELL_SIZE + 1, p.y * Config::CELL_SIZE + 1,
                  Config::CELL_SIZE - 2, Config::CELL_SIZE - 2};
    SDL_SetRenderDrawColor(renderer_, r, g, b, 255);
    SDL_RenderFillRect(renderer_, &rect);
}

void Game::render() {
    // Background
    SDL_SetRenderDrawColor(renderer_, 24, 26, 32, 255);
    SDL_RenderClear(renderer_);

    // Food
    drawCell(food_, 230, 70, 70);

    // Snake (head is brighter)
    bool isHead = true;
    for (const Point& segment : snake_.body()) {
        if (isHead) {
            drawCell(segment, 140, 240, 120);
            isHead = false;
        } else {
            drawCell(segment, 60, 180, 80);
        }
    }

    // Game over overlay
    if (gameOver_) {
        SDL_Rect full{0, 0, Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT};
        SDL_SetRenderDrawColor(renderer_, 200, 0, 0, 90);
        SDL_RenderFillRect(renderer_, &full);
    }

    SDL_RenderPresent(renderer_);
}

void Game::run() {
    Uint32 lastStep = SDL_GetTicks();

    while (running_) {
        handleEvents();

        const Uint32 now = SDL_GetTicks();
        if (now - lastStep >= static_cast<Uint32>(Config::STEP_DELAY_MS)) {
            update();
            lastStep = now;
        }

        render();
        SDL_Delay(1);
    }
}
