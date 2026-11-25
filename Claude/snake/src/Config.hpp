#ifndef CONFIG_HPP
#define CONFIG_HPP

namespace Config {

constexpr int CELL_SIZE = 24;
constexpr int GRID_WIDTH = 30;
constexpr int GRID_HEIGHT = 22;
constexpr int WINDOW_WIDTH = CELL_SIZE * GRID_WIDTH;
constexpr int WINDOW_HEIGHT = CELL_SIZE * GRID_HEIGHT;

// Milliseconds between snake moves (lower = faster)
constexpr int STEP_DELAY_MS = 110;

} // namespace Config

#endif // CONFIG_HPP
