#pragma once

#include <SDL.h>

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;
};

struct Rect {
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;

    bool intersects(const Rect& other) const;
};

struct Star {
    Vec2 pos;
    float speed = 40.0f;
    int size = 2;
    Uint8 brightness = 180;
};

struct Particle {
    Vec2 pos;
    Vec2 vel;
    float life = 0.0f;
    float maxLife = 0.5f;
    float size = 3.0f;
    SDL_Color color{255, 255, 255, 255};
    bool active = true;
};

struct Bullet {
    Vec2 pos;
    Vec2 vel;
    float w = 4.0f;
    float h = 14.0f;
    bool fromPlayer = true;
    int damage = 1;
    SDL_Color color{110, 250, 255, 255};
    bool active = true;

    Rect bounds() const;
};

enum class EnemyType {
    Scout,
    ZigZag,
    Heavy
};

struct Enemy {
    EnemyType type = EnemyType::Scout;
    Vec2 pos;
    Vec2 vel;
    float w = 36.0f;
    float h = 34.0f;
    int hp = 1;
    int maxHp = 1;
    int scoreValue = 100;
    float phaseTimer = 0.0f;
    float shootTimer = 1.5f;
    float hitFlashTimer = 0.0f;
    bool active = true;

    Rect bounds() const;
};

enum class PowerUpType {
    RapidFire,
    SpreadShot,
    Shield
};

struct PowerUp {
    PowerUpType type = PowerUpType::RapidFire;
    Vec2 pos;
    Vec2 vel;
    float size = 24.0f;
    float pulseTimer = 0.0f;
    bool active = true;

    Rect bounds() const;
};

struct Player {
    Vec2 pos;
    float w = 40.0f;
    float h = 44.0f;
    float speed = 420.0f;
    int lives = 3;
    int score = 0;

    float shootCooldown = 0.0f;
    float rapidFireTimer = 0.0f;
    float spreadShotTimer = 0.0f;
    float shieldTimer = 0.0f;
    float invulnTimer = 0.0f;
    float thrusterTimer = 0.0f;

    void reset();
    Rect bounds() const;
    bool hasShield() const;
    bool isInvulnerable() const;
};
