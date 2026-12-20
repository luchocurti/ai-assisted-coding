#include "Renderer.hpp"
#include "BitmapFont.hpp"
#include "Config.hpp"

#include <algorithm>
#include <cmath>
#include <string>

namespace {

void setColor(SDL_Renderer* renderer, SDL_Color c) {
    SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
}

void drawTriangleFilled(SDL_Renderer* renderer,
                        int x1, int y1,
                        int x2, int y2,
                        int x3, int y3) {
    // Sort vertices by Y ascending
    if (y1 > y2) { std::swap(y1, y2); std::swap(x1, x2); }
    if (y1 > y3) { std::swap(y1, y3); std::swap(x1, x3); }
    if (y2 > y3) { std::swap(y2, y3); std::swap(x2, x3); }

    const auto drawSpan = [&](int y, float xa, float xb) {
        if (xa > xb) {
            std::swap(xa, xb);
        }
        SDL_RenderDrawLine(renderer,
                           static_cast<int>(std::lround(xa)), y,
                           static_cast<int>(std::lround(xb)), y);
    };

    if (y3 == y1) {
        return;
    }

    for (int y = y1; y <= y3; ++y) {
        const float t13 = static_cast<float>(y - y1) / static_cast<float>(y3 - y1);
        const float xa = static_cast<float>(x1) + t13 * static_cast<float>(x3 - x1);

        float xb = xa;
        if (y < y2 && y2 != y1) {
            const float t12 = static_cast<float>(y - y1) / static_cast<float>(y2 - y1);
            xb = static_cast<float>(x1) + t12 * static_cast<float>(x2 - x1);
        } else if (y3 != y2) {
            const float t23 = static_cast<float>(y - y2) / static_cast<float>(y3 - y2);
            xb = static_cast<float>(x2) + t23 * static_cast<float>(x3 - x2);
        }

        drawSpan(y, xa, xb);
    }
}

void drawLifeIcon(SDL_Renderer* renderer, int cx, int cy) {
    setColor(renderer, Config::COLOR_PLAYER);
    drawTriangleFilled(renderer, cx, cy - 7, cx - 7, cy + 6, cx + 7, cy + 6);
    setColor(renderer, Config::COLOR_PLAYER_CORE);
    SDL_Rect core{cx - 2, cy - 2, 4, 5};
    SDL_RenderFillRect(renderer, &core);
}

} // namespace

void Renderer::renderScene(SDL_Renderer* renderer,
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
                           bool muted) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    setColor(renderer, Config::COLOR_BG);
    SDL_RenderClear(renderer);

    drawStars(renderer, stars);
    drawParticles(renderer, particles);
    drawPowerUps(renderer, powerUps);
    drawBullets(renderer, bullets);
    drawEnemies(renderer, enemies);

    if (state != GameState::Menu) {
        drawPlayer(renderer, player);
    }

    drawHud(renderer, player, wave, highScore, muted);

    if (state == GameState::Playing && waveBannerTimer > 0.0f) {
        const float alphaFactor = std::min(1.0f, waveBannerTimer / 0.5f);
        SDL_Color bannerColor = Config::COLOR_ACCENT;
        bannerColor.a = static_cast<Uint8>(255.0f * alphaFactor);
        BitmapFont::drawText(renderer,
                             "WAVE " + std::to_string(wave),
                             Config::WINDOW_WIDTH / 2,
                             Config::WINDOW_HEIGHT / 2 - 40,
                             4,
                             bannerColor,
                             true);
    }

    if (state == GameState::Menu) {
        drawMenuOverlay(renderer, highScore);
    } else if (state == GameState::Paused) {
        drawPausedOverlay(renderer);
    } else if (state == GameState::GameOver) {
        drawGameOverOverlay(renderer, player.score, highScore, wave);
    }

    SDL_RenderPresent(renderer);
}

void Renderer::drawStars(SDL_Renderer* renderer, const std::vector<Star>& stars) {
    for (const auto& star : stars) {
        SDL_SetRenderDrawColor(renderer, star.brightness, star.brightness,
                               static_cast<Uint8>(std::min(255, star.brightness + 25)), 255);
        SDL_Rect rect{
            static_cast<int>(star.pos.x),
            static_cast<int>(star.pos.y),
            star.size,
            star.size
        };
        SDL_RenderFillRect(renderer, &rect);
    }
}

void Renderer::drawPlayer(SDL_Renderer* renderer, const Player& player) {
    // Blink during invulnerability frames
    if (player.isInvulnerable()) {
        const int blinkPhase = static_cast<int>(player.invulnTimer * 14.0f);
        if (blinkPhase % 2 == 0) {
            return;
        }
    }

    const int cx = static_cast<int>(player.pos.x);
    const int cy = static_cast<int>(player.pos.y);
    const int halfW = static_cast<int>(player.w * 0.5f);
    const int halfH = static_cast<int>(player.h * 0.5f);

    // Thruster flame
    const int flameLen = 8 + (static_cast<int>(player.thrusterTimer * 30.0f) % 8);
    SDL_SetRenderDrawColor(renderer, 255, 145, 45, 220);
    drawTriangleFilled(renderer,
                       cx - 6, cy + halfH - 4,
                       cx + 6, cy + halfH - 4,
                       cx, cy + halfH + flameLen);
    SDL_SetRenderDrawColor(renderer, 255, 235, 120, 240);
    drawTriangleFilled(renderer,
                       cx - 3, cy + halfH - 4,
                       cx + 3, cy + halfH - 4,
                       cx, cy + halfH + flameLen - 4);

    // Main ship hull & wings
    setColor(renderer, Config::COLOR_PLAYER);
    drawTriangleFilled(renderer,
                       cx, cy - halfH,
                       cx - halfW, cy + halfH - 4,
                       cx + halfW, cy + halfH - 4);

    // Inner wing accents
    SDL_SetRenderDrawColor(renderer, 20, 140, 210, 255);
    drawTriangleFilled(renderer,
                       cx, cy - halfH + 10,
                       cx - halfW + 7, cy + halfH - 6,
                       cx + halfW - 7, cy + halfH - 6);

    // Cockpit canopy
    setColor(renderer, Config::COLOR_PLAYER_CORE);
    SDL_Rect cockpit{cx - 4, cy - 8, 8, 14};
    SDL_RenderFillRect(renderer, &cockpit);

    // Wingtip cannons
    SDL_SetRenderDrawColor(renderer, 160, 245, 255, 255);
    SDL_Rect leftCannon{cx - halfW + 3, cy + 4, 4, 12};
    SDL_Rect rightCannon{cx + halfW - 7, cy + 4, 4, 12};
    SDL_RenderFillRect(renderer, &leftCannon);
    SDL_RenderFillRect(renderer, &rightCannon);

    // Energy shield ring
    if (player.hasShield()) {
        setColor(renderer, Config::COLOR_SHIELD);
        drawCircleOutline(renderer, cx, cy, static_cast<int>(player.w * 0.72f));
        drawCircleOutline(renderer, cx, cy, static_cast<int>(player.w * 0.72f) - 1);
    }
}

void Renderer::drawEnemies(SDL_Renderer* renderer, const std::vector<Enemy>& enemies) {
    for (const auto& enemy : enemies) {
        if (!enemy.active) {
            continue;
        }

        const int cx = static_cast<int>(enemy.pos.x);
        const int cy = static_cast<int>(enemy.pos.y);
        const int halfW = static_cast<int>(enemy.w * 0.5f);
        const int halfH = static_cast<int>(enemy.h * 0.5f);

        SDL_Color bodyColor = Config::COLOR_SCOUT;
        if (enemy.type == EnemyType::ZigZag) {
            bodyColor = Config::COLOR_ZIGZAG;
        } else if (enemy.type == EnemyType::Heavy) {
            bodyColor = Config::COLOR_HEAVY;
        }

        if (enemy.hitFlashTimer > 0.0f) {
            bodyColor = SDL_Color{255, 255, 255, 255};
        }

        setColor(renderer, bodyColor);

        switch (enemy.type) {
            case EnemyType::Scout: {
                drawTriangleFilled(renderer,
                                   cx - halfW, cy - halfH,
                                   cx + halfW, cy - halfH,
                                   cx, cy + halfH);
                SDL_SetRenderDrawColor(renderer, 255, 210, 220, 255);
                SDL_Rect core{cx - 4, cy - 6, 8, 8};
                SDL_RenderFillRect(renderer, &core);
                break;
            }
            case EnemyType::ZigZag: {
                drawTriangleFilled(renderer,
                                   cx - halfW, cy - 4,
                                   cx + halfW, cy - 4,
                                   cx, cy + halfH);
                drawTriangleFilled(renderer,
                                   cx - halfW + 4, cy - halfH,
                                   cx + halfW - 4, cy - halfH,
                                   cx, cy + 4);
                SDL_SetRenderDrawColor(renderer, 255, 240, 180, 255);
                SDL_Rect eye{cx - 5, cy - 4, 10, 6};
                SDL_RenderFillRect(renderer, &eye);
                break;
            }
            case EnemyType::Heavy: {
                SDL_Rect hull{cx - halfW + 4, cy - halfH + 4,
                              static_cast<int>(enemy.w) - 8, static_cast<int>(enemy.h) - 10};
                SDL_RenderFillRect(renderer, &hull);

                // Side armor pods
                SDL_Rect leftPod{cx - halfW, cy - 8, 8, 22};
                SDL_Rect rightPod{cx + halfW - 8, cy - 8, 8, 22};
                SDL_RenderFillRect(renderer, &leftPod);
                SDL_RenderFillRect(renderer, &rightPod);

                // Glowing core
                SDL_SetRenderDrawColor(renderer, 245, 200, 255, 255);
                drawFilledCircle(renderer, cx, cy, 7);

                // Health bar above heavy enemies
                if (enemy.hp < enemy.maxHp) {
                    const int barW = static_cast<int>(enemy.w);
                    const int barX = cx - barW / 2;
                    const int barY = cy - halfH - 8;
                    SDL_SetRenderDrawColor(renderer, 40, 45, 65, 220);
                    SDL_Rect bg{barX, barY, barW, 4};
                    SDL_RenderFillRect(renderer, &bg);

                    const float ratio = static_cast<float>(enemy.hp) / static_cast<float>(enemy.maxHp);
                    SDL_SetRenderDrawColor(renderer, 235, 110, 255, 255);
                    SDL_Rect fg{barX, barY, static_cast<int>(barW * ratio), 4};
                    SDL_RenderFillRect(renderer, &fg);
                }
                break;
            }
        }
    }
}

void Renderer::drawBullets(SDL_Renderer* renderer, const std::vector<Bullet>& bullets) {
    for (const auto& bullet : bullets) {
        if (!bullet.active) {
            continue;
        }

        // Soft outer glow
        SDL_SetRenderDrawColor(renderer, bullet.color.r, bullet.color.g, bullet.color.b, 95);
        SDL_Rect glow{
            static_cast<int>(bullet.pos.x - bullet.w * 0.5f) - 2,
            static_cast<int>(bullet.pos.y - bullet.h * 0.5f) - 2,
            static_cast<int>(bullet.w) + 4,
            static_cast<int>(bullet.h) + 4
        };
        SDL_RenderFillRect(renderer, &glow);

        setColor(renderer, bullet.color);
        SDL_Rect rect{
            static_cast<int>(bullet.pos.x - bullet.w * 0.5f),
            static_cast<int>(bullet.pos.y - bullet.h * 0.5f),
            static_cast<int>(bullet.w),
            static_cast<int>(bullet.h)
        };
        SDL_RenderFillRect(renderer, &rect);
    }
}

void Renderer::drawPowerUps(SDL_Renderer* renderer, const std::vector<PowerUp>& powerUps) {
    for (const auto& pu : powerUps) {
        if (!pu.active) {
            continue;
        }

        const int cx = static_cast<int>(pu.pos.x);
        const int cy = static_cast<int>(pu.pos.y);
        const int r = static_cast<int>(pu.size * 0.5f + std::sin(pu.pulseTimer * 6.0f) * 2.0f);

        SDL_Color color{100, 235, 255, 255};
        std::string label = "R";
        if (pu.type == PowerUpType::SpreadShot) {
            color = SDL_Color{255, 215, 70, 255};
            label = "W";
        } else if (pu.type == PowerUpType::Shield) {
            color = SDL_Color{90, 255, 160, 255};
            label = "S";
        }

        setColor(renderer, color);
        drawFilledCircle(renderer, cx, cy, r);

        SDL_SetRenderDrawColor(renderer, 15, 20, 35, 255);
        drawFilledCircle(renderer, cx, cy, std::max(2, r - 3));

        BitmapFont::drawText(renderer, label, cx, cy - 6, 2, color, true);
    }
}

void Renderer::drawParticles(SDL_Renderer* renderer, const std::vector<Particle>& particles) {
    for (const auto& p : particles) {
        if (!p.active || p.maxLife <= 0.0f) {
            continue;
        }

        const float lifeRatio = std::clamp(p.life / p.maxLife, 0.0f, 1.0f);
        const Uint8 alpha = static_cast<Uint8>(static_cast<float>(p.color.a) * lifeRatio);
        SDL_SetRenderDrawColor(renderer, p.color.r, p.color.g, p.color.b, alpha);

        const int s = std::max(1, static_cast<int>(p.size * (0.5f + 0.5f * lifeRatio)));
        SDL_Rect rect{
            static_cast<int>(p.pos.x - s * 0.5f),
            static_cast<int>(p.pos.y - s * 0.5f),
            s,
            s
        };
        SDL_RenderFillRect(renderer, &rect);
    }
}

void Renderer::drawHud(SDL_Renderer* renderer,
                       const Player& player,
                       int wave,
                       int highScore,
                       bool muted) {
    setColor(renderer, Config::COLOR_HUD_BG);
    SDL_Rect bar{0, 0, Config::WINDOW_WIDTH, Config::HUD_HEIGHT};
    SDL_RenderFillRect(renderer, &bar);

    setColor(renderer, Config::COLOR_HUD_BORDER);
    SDL_RenderDrawLine(renderer, 0, Config::HUD_HEIGHT, Config::WINDOW_WIDTH, Config::HUD_HEIGHT);

    BitmapFont::drawText(renderer,
                         "SCORE " + std::to_string(player.score),
                         18, 17, 2, Config::COLOR_TEXT);

    BitmapFont::drawText(renderer,
                         "BEST " + std::to_string(highScore),
                         230, 17, 2, Config::COLOR_ACCENT);

    BitmapFont::drawText(renderer,
                         "WAVE " + std::to_string(wave),
                         Config::WINDOW_WIDTH / 2, 17, 2, Config::COLOR_PLAYER, true);

    // Active power-up badges
    int badgeX = 540;
    if (player.rapidFireTimer > 0.0f) {
        BitmapFont::drawText(renderer, "RAPID", badgeX, 17, 2, SDL_Color{100, 235, 255, 255});
        badgeX += 72;
    }
    if (player.spreadShotTimer > 0.0f) {
        BitmapFont::drawText(renderer, "SPREAD", badgeX, 17, 2, Config::COLOR_ACCENT);
        badgeX += 84;
    }

    if (muted) {
        BitmapFont::drawText(renderer, "MUTE", 705, 17, 2, Config::COLOR_MUTED_TEXT);
    }

    // Lives icons on top-right
    for (int i = 0; i < player.lives; ++i) {
        drawLifeIcon(renderer, Config::WINDOW_WIDTH - 24 - i * 24, 24);
    }
}

void Renderer::drawMenuOverlay(SDL_Renderer* renderer, int highScore) {
    SDL_SetRenderDrawColor(renderer, 8, 12, 24, 175);
    SDL_Rect overlay{120, 130, Config::WINDOW_WIDTH - 240, 440};
    SDL_RenderFillRect(renderer, &overlay);

    setColor(renderer, Config::COLOR_HUD_BORDER);
    SDL_RenderDrawRect(renderer, &overlay);

    const int cx = Config::WINDOW_WIDTH / 2;
    BitmapFont::drawText(renderer, "ASTRO BLASTER", cx, 175, 5, Config::COLOR_PLAYER, true);
    BitmapFont::drawText(renderer, "2D ARCADE SPACE SHOOTER", cx, 230, 2, Config::COLOR_ACCENT, true);

    BitmapFont::drawText(renderer, "MOVE: WASD OR ARROW KEYS", cx, 295, 2, Config::COLOR_TEXT, true);
    BitmapFont::drawText(renderer, "SHOOT: SPACE", cx, 325, 2, Config::COLOR_TEXT, true);
    BitmapFont::drawText(renderer, "PAUSE: P   MUTE: M   QUIT: ESC", cx, 355, 2, Config::COLOR_MUTED_TEXT, true);

    BitmapFont::drawText(renderer,
                         "POWERUPS: [R] RAPID  [W] SPREAD  [S] SHIELD",
                         cx, 405, 2, SDL_Color{130, 240, 190, 255}, true);

    if (highScore > 0) {
        BitmapFont::drawText(renderer,
                             "HIGH SCORE: " + std::to_string(highScore),
                             cx, 448, 2, Config::COLOR_ACCENT, true);
    }

    BitmapFont::drawText(renderer, "PRESS SPACE OR ENTER TO START", cx, 500, 2, Config::COLOR_TEXT, true);
}

void Renderer::drawPausedOverlay(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 8, 12, 24, 185);
    SDL_Rect overlay{220, 235, Config::WINDOW_WIDTH - 440, 210};
    SDL_RenderFillRect(renderer, &overlay);

    setColor(renderer, Config::COLOR_HUD_BORDER);
    SDL_RenderDrawRect(renderer, &overlay);

    const int cx = Config::WINDOW_WIDTH / 2;
    BitmapFont::drawText(renderer, "PAUSED", cx, 275, 4, Config::COLOR_ACCENT, true);
    BitmapFont::drawText(renderer, "PRESS P TO RESUME", cx, 340, 2, Config::COLOR_TEXT, true);
    BitmapFont::drawText(renderer, "PRESS R TO RESTART", cx, 372, 2, Config::COLOR_MUTED_TEXT, true);
    BitmapFont::drawText(renderer, "PRESS ESC TO QUIT", cx, 404, 2, Config::COLOR_MUTED_TEXT, true);
}

void Renderer::drawGameOverOverlay(SDL_Renderer* renderer, int score, int highScore, int wave) {
    SDL_SetRenderDrawColor(renderer, 16, 10, 24, 200);
    SDL_Rect overlay{180, 195, Config::WINDOW_WIDTH - 360, 290};
    SDL_RenderFillRect(renderer, &overlay);

    setColor(renderer, Config::COLOR_SCOUT);
    SDL_RenderDrawRect(renderer, &overlay);

    const int cx = Config::WINDOW_WIDTH / 2;
    BitmapFont::drawText(renderer, "GAME OVER", cx, 235, 5, Config::COLOR_SCOUT, true);
    BitmapFont::drawText(renderer, "FINAL SCORE: " + std::to_string(score), cx, 310, 2, Config::COLOR_TEXT, true);
    BitmapFont::drawText(renderer, "BEST SCORE:  " + std::to_string(highScore), cx, 342, 2, Config::COLOR_ACCENT, true);
    BitmapFont::drawText(renderer, "WAVE REACHED: " + std::to_string(wave), cx, 374, 2, Config::COLOR_PLAYER, true);
    BitmapFont::drawText(renderer, "PRESS SPACE OR R TO PLAY AGAIN", cx, 430, 2, Config::COLOR_TEXT, true);
}

void Renderer::drawFilledCircle(SDL_Renderer* renderer, int cx, int cy, int radius) {
    for (int dy = -radius; dy <= radius; ++dy) {
        const int dx = static_cast<int>(std::sqrt(static_cast<float>(radius * radius - dy * dy)));
        SDL_RenderDrawLine(renderer, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}

void Renderer::drawCircleOutline(SDL_Renderer* renderer, int cx, int cy, int radius) {
    int x = radius;
    int y = 0;
    int err = 1 - x;

    while (x >= y) {
        SDL_RenderDrawPoint(renderer, cx + x, cy + y);
        SDL_RenderDrawPoint(renderer, cx + y, cy + x);
        SDL_RenderDrawPoint(renderer, cx - y, cy + x);
        SDL_RenderDrawPoint(renderer, cx - x, cy + y);
        SDL_RenderDrawPoint(renderer, cx - x, cy - y);
        SDL_RenderDrawPoint(renderer, cx - y, cy - x);
        SDL_RenderDrawPoint(renderer, cx + y, cy - x);
        SDL_RenderDrawPoint(renderer, cx + x, cy - y);

        ++y;
        if (err < 0) {
            err += 2 * y + 1;
        } else {
            --x;
            err += 2 * (y - x) + 1;
        }
    }
}
