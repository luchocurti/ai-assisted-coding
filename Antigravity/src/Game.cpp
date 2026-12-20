#include "Game.hpp"
#include "Config.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>

Game::Game()
    : m_rng(static_cast<uint32_t>(
          std::chrono::steady_clock::now().time_since_epoch().count())) {
}

Game::~Game() {
    shutdown();
}

bool Game::init() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';
        return false;
    }

    m_window = SDL_CreateWindow(
        Config::WINDOW_TITLE,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        Config::WINDOW_WIDTH,
        Config::WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if (!m_window) {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << '\n';
        shutdown();
        return false;
    }

    m_renderer = SDL_CreateRenderer(
        m_window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (!m_renderer) {
        m_renderer = SDL_CreateRenderer(m_window, -1, SDL_RENDERER_SOFTWARE);
    }

    if (!m_renderer) {
        std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << '\n';
        shutdown();
        return false;
    }

    // Audio is optional: if unavailable on the host, the game runs silently.
    m_sound.init();

    m_player.reset();
    initStars();

    m_state = GameState::Menu;
    m_running = true;
    return true;
}

void Game::run() {
    Uint64 prevCounter = SDL_GetPerformanceCounter();
    const double freq = static_cast<double>(SDL_GetPerformanceFrequency());
    const Uint32 targetFrameMs = 1000u / static_cast<Uint32>(Config::TARGET_FPS);

    while (m_running) {
        const Uint32 frameStartTicks = SDL_GetTicks();
        const Uint64 now = SDL_GetPerformanceCounter();
        float dt = static_cast<float>(static_cast<double>(now - prevCounter) / freq);
        prevCounter = now;
        dt = std::min(dt, Config::MAX_DELTA_TIME);

        handleEvents();
        update(dt);
        render();

        const Uint32 frameElapsed = SDL_GetTicks() - frameStartTicks;
        if (frameElapsed < targetFrameMs) {
            SDL_Delay(targetFrameMs - frameElapsed);
        }
    }
}

void Game::shutdown() {
    m_sound.shutdown();

    if (m_renderer) {
        SDL_DestroyRenderer(m_renderer);
        m_renderer = nullptr;
    }
    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }
    SDL_Quit();
}

void Game::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            m_running = false;
            continue;
        }

        if (event.type != SDL_KEYDOWN || event.key.repeat != 0) {
            continue;
        }

        const SDL_Keycode key = event.key.keysym.sym;

        if (key == SDLK_ESCAPE) {
            m_running = false;
            continue;
        }

        if (key == SDLK_m) {
            m_sound.toggleMute();
            continue;
        }

        switch (m_state) {
            case GameState::Menu:
                if (key == SDLK_SPACE || key == SDLK_RETURN) {
                    startNewGame();
                }
                break;

            case GameState::Playing:
                if (key == SDLK_p) {
                    m_state = GameState::Paused;
                }
                break;

            case GameState::Paused:
                if (key == SDLK_p) {
                    m_state = GameState::Playing;
                } else if (key == SDLK_r) {
                    startNewGame();
                }
                break;

            case GameState::GameOver:
                if (key == SDLK_SPACE || key == SDLK_RETURN || key == SDLK_r) {
                    startNewGame();
                }
                break;
        }
    }
}

void Game::update(float dt) {
    updateStars(dt);

    if (m_state != GameState::Playing) {
        updateParticles(dt);
        return;
    }

    if (m_waveBannerTimer > 0.0f) {
        m_waveBannerTimer = std::max(0.0f, m_waveBannerTimer - dt);
    }

    updatePlayer(dt);
    updateBullets(dt);
    updateEnemies(dt);
    updatePowerUps(dt);
    updateParticles(dt);
    handleCollisions();

    if (m_enemies.empty() && m_state == GameState::Playing) {
        m_waveClearDelay += dt;
        if (m_waveClearDelay >= 1.1f) {
            ++m_wave;
            spawnWave();
            m_waveClearDelay = 0.0f;
        }
    }
}

void Game::render() {
    Renderer::renderScene(
        m_renderer,
        m_state,
        m_player,
        m_stars,
        m_bullets,
        m_enemies,
        m_powerUps,
        m_particles,
        m_wave,
        m_highScore,
        m_waveBannerTimer,
        m_sound.isMuted()
    );
}

void Game::startNewGame() {
    m_player.reset();
    m_bullets.clear();
    m_enemies.clear();
    m_powerUps.clear();
    m_particles.clear();
    m_wave = 1;
    m_waveClearDelay = 0.0f;
    m_state = GameState::Playing;

    m_sound.playStart();
    spawnWave();
}

void Game::initStars() {
    m_stars.clear();
    m_stars.reserve(Config::STAR_COUNT);

    for (int i = 0; i < Config::STAR_COUNT; ++i) {
        const int layer = i % 3;
        Star star;
        star.pos.x = randomFloat(0.0f, static_cast<float>(Config::WINDOW_WIDTH));
        star.pos.y = randomFloat(0.0f, static_cast<float>(Config::WINDOW_HEIGHT));
        star.speed = 30.0f + static_cast<float>(layer) * 42.0f;
        star.size = (layer == 2) ? 3 : (layer == 1 ? 2 : 1);
        star.brightness = static_cast<Uint8>(100 + layer * 55);
        m_stars.push_back(star);
    }
}

void Game::updateStars(float dt) {
    const float speedScale = (m_state == GameState::Paused) ? 0.15f : 1.0f;
    for (auto& star : m_stars) {
        star.pos.y += star.speed * speedScale * dt;
        if (star.pos.y > static_cast<float>(Config::WINDOW_HEIGHT)) {
            star.pos.y = -4.0f;
            star.pos.x = randomFloat(0.0f, static_cast<float>(Config::WINDOW_WIDTH));
        }
    }
}

void Game::updatePlayer(float dt) {
    const Uint8* keys = SDL_GetKeyboardState(nullptr);

    float moveX = 0.0f;
    float moveY = 0.0f;
    if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A])  moveX -= 1.0f;
    if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D]) moveX += 1.0f;
    if (keys[SDL_SCANCODE_UP] || keys[SDL_SCANCODE_W])    moveY -= 1.0f;
    if (keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_S])  moveY += 1.0f;

    if (moveX != 0.0f && moveY != 0.0f) {
        const float invSqrt2 = 0.70710678f;
        moveX *= invSqrt2;
        moveY *= invSqrt2;
    }

    m_player.pos.x += moveX * m_player.speed * dt;
    m_player.pos.y += moveY * m_player.speed * dt;

    const float halfW = m_player.w * 0.5f;
    const float halfH = m_player.h * 0.5f;
    m_player.pos.x = std::clamp(m_player.pos.x, halfW + 8.0f, Config::WINDOW_WIDTH - halfW - 8.0f);
    m_player.pos.y = std::clamp(m_player.pos.y,
                                static_cast<float>(Config::HUD_HEIGHT) + halfH + 8.0f,
                                Config::WINDOW_HEIGHT - halfH - 12.0f);

    m_player.shootCooldown = std::max(0.0f, m_player.shootCooldown - dt);
    m_player.rapidFireTimer = std::max(0.0f, m_player.rapidFireTimer - dt);
    m_player.spreadShotTimer = std::max(0.0f, m_player.spreadShotTimer - dt);
    m_player.shieldTimer = std::max(0.0f, m_player.shieldTimer - dt);
    m_player.invulnTimer = std::max(0.0f, m_player.invulnTimer - dt);
    m_player.thrusterTimer += dt;

    if (keys[SDL_SCANCODE_SPACE] && m_player.shootCooldown <= 0.0f) {
        spawnPlayerBullets();
        m_player.shootCooldown = (m_player.rapidFireTimer > 0.0f)
            ? Config::PLAYER_RAPID_COOLDOWN
            : Config::PLAYER_FIRE_COOLDOWN;
    }
}

void Game::updateBullets(float dt) {
    for (auto& bullet : m_bullets) {
        if (!bullet.active) {
            continue;
        }
        bullet.pos.x += bullet.vel.x * dt;
        bullet.pos.y += bullet.vel.y * dt;

        if (bullet.pos.y < static_cast<float>(Config::HUD_HEIGHT) - 20.0f ||
            bullet.pos.y > Config::WINDOW_HEIGHT + 20.0f ||
            bullet.pos.x < -20.0f ||
            bullet.pos.x > Config::WINDOW_WIDTH + 20.0f) {
            bullet.active = false;
        }
    }

    m_bullets.erase(
        std::remove_if(m_bullets.begin(), m_bullets.end(),
                       [](const Bullet& b) { return !b.active; }),
        m_bullets.end());
}

void Game::updateEnemies(float dt) {
    for (auto& enemy : m_enemies) {
        if (!enemy.active) {
            continue;
        }

        enemy.phaseTimer += dt;
        enemy.hitFlashTimer = std::max(0.0f, enemy.hitFlashTimer - dt);

        if (enemy.type == EnemyType::ZigZag) {
            enemy.vel.x = std::sin(enemy.phaseTimer * 3.4f) * 165.0f;
        }

        enemy.pos.x += enemy.vel.x * dt;
        enemy.pos.y += enemy.vel.y * dt;

        // Keep enemies inside horizontal arena bounds
        const float halfW = enemy.w * 0.5f;
        if (enemy.pos.x < halfW + 8.0f) {
            enemy.pos.x = halfW + 8.0f;
            enemy.vel.x = std::fabs(enemy.vel.x);
        } else if (enemy.pos.x > Config::WINDOW_WIDTH - halfW - 8.0f) {
            enemy.pos.x = Config::WINDOW_WIDTH - halfW - 8.0f;
            enemy.vel.x = -std::fabs(enemy.vel.x);
        }

        // Enemy firing behavior
        enemy.shootTimer -= dt;
        if (enemy.shootTimer <= 0.0f && enemy.pos.y > static_cast<float>(Config::HUD_HEIGHT) + 20.0f) {
            Bullet shot;
            shot.pos = Vec2{enemy.pos.x, enemy.pos.y + enemy.h * 0.5f};
            shot.fromPlayer = false;
            shot.w = 5.0f;
            shot.h = 12.0f;
            shot.color = Config::COLOR_ENEMY_SHOT;

            if (enemy.type == EnemyType::Heavy) {
                // Aimed shot toward player + slight spread
                const float dx = m_player.pos.x - enemy.pos.x;
                const float dy = m_player.pos.y - enemy.pos.y;
                const float len = std::max(1.0f, std::sqrt(dx * dx + dy * dy));
                const float speed = Config::ENEMY_BULLET_SPEED + static_cast<float>(m_wave) * 10.0f;
                shot.vel = Vec2{(dx / len) * speed, (dy / len) * speed};
                m_bullets.push_back(shot);
                enemy.shootTimer = std::max(1.1f, 2.3f - static_cast<float>(m_wave) * 0.08f);
            } else {
                shot.vel = Vec2{0.0f, Config::ENEMY_BULLET_SPEED + static_cast<float>(m_wave) * 12.0f};
                m_bullets.push_back(shot);
                enemy.shootTimer = randomFloat(1.6f, 3.2f);
            }
        }

        // Recycle enemy at top if it passes bottom
        if (enemy.pos.y - enemy.h * 0.5f > Config::WINDOW_HEIGHT + 16.0f) {
            enemy.pos.y = static_cast<float>(Config::HUD_HEIGHT) - enemy.h;
            enemy.pos.x = randomFloat(48.0f, Config::WINDOW_WIDTH - 48.0f);
        }
    }

    m_enemies.erase(
        std::remove_if(m_enemies.begin(), m_enemies.end(),
                       [](const Enemy& e) { return !e.active; }),
        m_enemies.end());
}

void Game::updatePowerUps(float dt) {
    for (auto& pu : m_powerUps) {
        if (!pu.active) {
            continue;
        }
        pu.pulseTimer += dt;
        pu.pos.y += pu.vel.y * dt;
        if (pu.pos.y > Config::WINDOW_HEIGHT + 30.0f) {
            pu.active = false;
        }
    }

    m_powerUps.erase(
        std::remove_if(m_powerUps.begin(), m_powerUps.end(),
                       [](const PowerUp& p) { return !p.active; }),
        m_powerUps.end());
}

void Game::updateParticles(float dt) {
    for (auto& p : m_particles) {
        if (!p.active) {
            continue;
        }
        p.pos.x += p.vel.x * dt;
        p.pos.y += p.vel.y * dt;
        p.vel.x *= 0.97f;
        p.vel.y *= 0.97f;
        p.life -= dt;
        if (p.life <= 0.0f) {
            p.active = false;
        }
    }

    m_particles.erase(
        std::remove_if(m_particles.begin(), m_particles.end(),
                       [](const Particle& p) { return !p.active; }),
        m_particles.end());
}

void Game::handleCollisions() {
    // Player bullets vs Enemies
    for (auto& bullet : m_bullets) {
        if (!bullet.active || !bullet.fromPlayer) {
            continue;
        }

        const Rect bRect = bullet.bounds();
        for (auto& enemy : m_enemies) {
            if (!enemy.active) {
                continue;
            }

            if (bRect.intersects(enemy.bounds())) {
                bullet.active = false;
                enemy.hp -= bullet.damage;
                enemy.hitFlashTimer = 0.08f;

                if (enemy.hp <= 0) {
                    enemy.active = false;
                    m_player.score += enemy.scoreValue;
                    m_highScore = std::max(m_highScore, m_player.score);

                    SDL_Color explosionColor = Config::COLOR_SCOUT;
                    if (enemy.type == EnemyType::ZigZag) explosionColor = Config::COLOR_ZIGZAG;
                    if (enemy.type == EnemyType::Heavy)  explosionColor = Config::COLOR_HEAVY;

                    spawnExplosion(enemy.pos, explosionColor,
                                   enemy.type == EnemyType::Heavy ? 26 : 16,
                                   enemy.type == EnemyType::Heavy ? 1.3f : 1.0f);
                    m_sound.playExplosion();
                    maybeDropPowerUp(enemy.pos);
                } else {
                    spawnExplosion(bullet.pos, SDL_Color{255, 255, 255, 255}, 5, 0.5f);
                    m_sound.playHit();
                }
                break;
            }
        }
    }

    // Enemy bullets vs Player
    const Rect pRect = m_player.bounds();
    for (auto& bullet : m_bullets) {
        if (!bullet.active || bullet.fromPlayer) {
            continue;
        }
        if (bullet.bounds().intersects(pRect)) {
            bullet.active = false;
            damagePlayer();
        }
    }

    // Enemies vs Player
    for (auto& enemy : m_enemies) {
        if (!enemy.active) {
            continue;
        }
        if (enemy.bounds().intersects(pRect)) {
            enemy.active = false;
            spawnExplosion(enemy.pos, Config::COLOR_SCOUT, 16, 1.0f);
            damagePlayer();
        }
    }

    // PowerUps vs Player
    for (auto& pu : m_powerUps) {
        if (!pu.active) {
            continue;
        }
        if (pu.bounds().intersects(pRect)) {
            pu.active = false;
            m_sound.playPowerUp();
            m_player.score += 50;
            m_highScore = std::max(m_highScore, m_player.score);

            switch (pu.type) {
                case PowerUpType::RapidFire:
                    m_player.rapidFireTimer = Config::POWERUP_DURATION;
                    spawnExplosion(pu.pos, SDL_Color{100, 235, 255, 255}, 12, 0.8f);
                    break;
                case PowerUpType::SpreadShot:
                    m_player.spreadShotTimer = Config::POWERUP_DURATION;
                    spawnExplosion(pu.pos, Config::COLOR_ACCENT, 12, 0.8f);
                    break;
                case PowerUpType::Shield:
                    m_player.shieldTimer = Config::POWERUP_DURATION;
                    spawnExplosion(pu.pos, SDL_Color{90, 255, 160, 255}, 12, 0.8f);
                    break;
            }
        }
    }
}

void Game::spawnWave() {
    m_waveBannerTimer = 1.6f;

    const int scoutCount = std::min(12, 4 + m_wave * 2);
    const int zigZagCount = (m_wave >= 2) ? std::min(7, m_wave) : 0;
    const int heavyCount = (m_wave >= 3) ? std::min(4, (m_wave - 1) / 2) : 0;

    for (int i = 0; i < scoutCount; ++i) {
        const float x = randomFloat(50.0f, Config::WINDOW_WIDTH - 50.0f);
        const float y = static_cast<float>(Config::HUD_HEIGHT) - 30.0f - static_cast<float>(i) * 42.0f;
        spawnEnemy(EnemyType::Scout, x, y);
    }

    for (int i = 0; i < zigZagCount; ++i) {
        const float x = randomFloat(80.0f, Config::WINDOW_WIDTH - 80.0f);
        const float y = static_cast<float>(Config::HUD_HEIGHT) - 90.0f - static_cast<float>(i) * 65.0f;
        spawnEnemy(EnemyType::ZigZag, x, y);
    }

    for (int i = 0; i < heavyCount; ++i) {
        const float spacing = Config::WINDOW_WIDTH / static_cast<float>(heavyCount + 1);
        const float x = spacing * static_cast<float>(i + 1);
        const float y = static_cast<float>(Config::HUD_HEIGHT) - 140.0f - static_cast<float>(i) * 45.0f;
        spawnEnemy(EnemyType::Heavy, x, y);
    }
}

void Game::spawnEnemy(EnemyType type, float x, float y) {
    Enemy enemy;
    enemy.type = type;
    enemy.pos = Vec2{x, y};
    enemy.phaseTimer = randomFloat(0.0f, 6.28f);

    const float waveBoost = 1.0f + static_cast<float>(m_wave - 1) * 0.08f;

    switch (type) {
        case EnemyType::Scout:
            enemy.w = 32.0f;
            enemy.h = 30.0f;
            enemy.vel = Vec2{randomFloat(-45.0f, 45.0f), 110.0f * waveBoost};
            enemy.hp = 1;
            enemy.maxHp = 1;
            enemy.scoreValue = 100;
            enemy.shootTimer = randomFloat(1.2f, 2.8f);
            break;

        case EnemyType::ZigZag:
            enemy.w = 38.0f;
            enemy.h = 34.0f;
            enemy.vel = Vec2{0.0f, 88.0f * waveBoost};
            enemy.hp = 2;
            enemy.maxHp = 2;
            enemy.scoreValue = 200;
            enemy.shootTimer = randomFloat(1.4f, 2.6f);
            break;

        case EnemyType::Heavy:
            enemy.w = 52.0f;
            enemy.h = 44.0f;
            enemy.vel = Vec2{randomFloat(-30.0f, 30.0f), 55.0f * waveBoost};
            enemy.hp = 5 + m_wave / 2;
            enemy.maxHp = enemy.hp;
            enemy.scoreValue = 450;
            enemy.shootTimer = randomFloat(1.0f, 2.0f);
            break;
    }

    m_enemies.push_back(enemy);
}

void Game::spawnPlayerBullets() {
    auto addBullet = [&](float offsetX, float vx) {
        Bullet b;
        b.pos = Vec2{m_player.pos.x + offsetX, m_player.pos.y - m_player.h * 0.5f};
        b.vel = Vec2{vx, -Config::PLAYER_BULLET_SPEED};
        b.fromPlayer = true;
        b.w = 4.0f;
        b.h = 15.0f;
        b.color = (m_player.rapidFireTimer > 0.0f)
            ? SDL_Color{140, 255, 220, 255}
            : Config::COLOR_PLAYER_SHOT;
        m_bullets.push_back(b);
    };

    if (m_player.spreadShotTimer > 0.0f) {
        addBullet(0.0f, 0.0f);
        addBullet(-10.0f, -150.0f);
        addBullet(10.0f, 150.0f);
    } else {
        addBullet(-8.0f, 0.0f);
        addBullet(8.0f, 0.0f);
    }

    m_sound.playShoot();
}

void Game::spawnExplosion(Vec2 center, SDL_Color color, int count, float speedScale) {
    for (int i = 0; i < count; ++i) {
        const float angle = randomFloat(0.0f, 6.2831853f);
        const float speed = randomFloat(45.0f, 220.0f) * speedScale;
        Particle p;
        p.pos = center;
        p.vel = Vec2{std::cos(angle) * speed, std::sin(angle) * speed};
        p.maxLife = randomFloat(0.25f, 0.65f);
        p.life = p.maxLife;
        p.size = randomFloat(3.0f, 6.0f);
        p.color = color;
        m_particles.push_back(p);
    }
}

void Game::maybeDropPowerUp(Vec2 pos) {
    if (randomFloat(0.0f, 1.0f) > Config::POWERUP_DROP_CHANCE) {
        return;
    }

    PowerUp pu;
    pu.pos = pos;
    pu.vel = Vec2{0.0f, Config::POWERUP_FALL_SPEED};

    const int pick = randomInt(0, 2);
    if (pick == 0) pu.type = PowerUpType::RapidFire;
    else if (pick == 1) pu.type = PowerUpType::SpreadShot;
    else pu.type = PowerUpType::Shield;

    m_powerUps.push_back(pu);
}

void Game::damagePlayer() {
    if (m_player.isInvulnerable()) {
        return;
    }

    if (m_player.hasShield()) {
        m_player.shieldTimer = 0.0f;
        m_player.invulnTimer = 0.8f;
        spawnExplosion(m_player.pos, Config::COLOR_SHIELD, 18, 1.1f);
        m_sound.playHit();
        return;
    }

    --m_player.lives;
    spawnExplosion(m_player.pos, Config::COLOR_PLAYER, 24, 1.2f);

    if (m_player.lives <= 0) {
        m_player.lives = 0;
        m_state = GameState::GameOver;
        m_sound.playGameOver();
    } else {
        m_player.invulnTimer = Config::PLAYER_INVULN_TIME;
        m_sound.playExplosion();
    }
}

float Game::randomFloat(float minVal, float maxVal) {
    std::uniform_real_distribution<float> dist(minVal, maxVal);
    return dist(m_rng);
}

int Game::randomInt(int minVal, int maxVal) {
    std::uniform_int_distribution<int> dist(minVal, maxVal);
    return dist(m_rng);
}
