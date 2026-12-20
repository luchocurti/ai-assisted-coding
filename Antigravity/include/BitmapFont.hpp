#pragma once

#include <SDL.h>
#include <string>

/**
 * @brief Lightweight self-contained 5x7 bitmap font renderer using SDL_Renderer.
 *
 * Avoids external SDL2_ttf or font file dependencies while rendering crisp,
 * scalable arcade-style typography.
 */
class BitmapFont {
public:
    /**
     * @brief Draws a string on screen using 5x7 pixel glyphs.
     *
     * @param renderer Active SDL_Renderer.
     * @param text     Text to draw (case-insensitive; mapped to uppercase).
     * @param x        X coordinate (or horizontal center if centered == true).
     * @param y        Top Y coordinate.
     * @param scale    Pixel scale multiplier (minimum 1).
     * @param color    RGBA foreground color.
     * @param centered If true, centers text horizontally around x.
     */
    static void drawText(SDL_Renderer* renderer,
                         const std::string& text,
                         int x,
                         int y,
                         int scale,
                         SDL_Color color,
                         bool centered = false);

    /**
     * @brief Measures the rendered pixel width of a string at a given scale.
     */
    static int measureTextWidth(const std::string& text, int scale);

    /**
     * @brief Returns the rendered pixel height of a glyph at a given scale.
     */
    static int measureTextHeight(int scale);
};
