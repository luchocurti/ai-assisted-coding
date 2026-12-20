#include "Entities.hpp"
#include "Config.hpp"

bool Rect::intersects(const Rect& other) const {
    return x < other.x + other.w &&
           x + w > other.x &&
           y < other.y + other.h &&
           y + h > other.y;
}

Rect Bullet::bounds() const {
    return Rect{pos.x - w * 0.5f, pos.y - h * 0.5f, w, h};
}

Rect Enemy::bounds() const {
    return Rect{pos.x - w * 0.5f, pos.y - h * 0.5f, w, h};
}

Rect PowerUp::bounds() const {
    return Rect{pos.x - size * 0.5f, pos.y - size * 0.5f, size, size};
}

void Player::reset() {
    w = Config::PLAYER_WIDTH;
    h = Config::PLAYER_HEIGHT;
    speed = Config::PLAYER_SPEED;
    pos = Vec2{
        Config::WINDOW_WIDTH * 0.5f,
        Config::WINDOW_HEIGHT - 64.0f
    };
    lives = Config::PLAYER_STARTING_LIVES;
    score = 0;
    shootCooldown = 0.0f;
    rapidFireTimer = 0.0f;
    spreadShotTimer = 0.0f;
    shieldTimer = 0.0f;
    invulnTimer = 0.0f;
    thrusterTimer = 0.0f;
}

Rect Player::bounds() const {
    // Slightly forgiving hitbox compared to visual wingspan
    const float inset = 6.0f;
    return Rect{
        pos.x - (w * 0.5f - inset),
        pos.y - (h * 0.5f - inset),
        w - inset * 2.0f,
        h - inset * 2.0f
    };
}

bool Player::hasShield() const {
    return shieldTimer > 0.0f;
}

bool Player::isInvulnerable() const {
    return invulnTimer > 0.0f;
}
