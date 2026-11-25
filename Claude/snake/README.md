# 🐍 Snake

A classic **Snake** game written in modern **C++17** with **SDL2**.
Guide the snake, eat the food, grow longer, and try not to crash into the walls or yourself!

---

## 📋 Table of Contents

- [Features](#-features)
- [Requirements](#-requirements)
- [Installation](#-installation)
- [Build and Run](#-build-and-run)
- [Controls](#-controls)
- [How to Play](#-how-to-play)
- [Project Structure](#-project-structure)
- [File Details](#-file-details)
- [Makefile Targets](#-makefile-targets)
- [Customization](#-customization)
- [Troubleshooting](#-troubleshooting)
- [Ideas for Improvement](#-ideas-for-improvement)

---

## ✨ Features

- 2D graphical interface powered by SDL2
- Smooth, grid-based gameplay with a fixed step speed
- Score and best score displayed in the window title
- Game-over overlay with instant restart
- Input protection: the snake can't reverse into itself, even with fast key presses
- Clean code split into `.cpp` / `.hpp` files
- Incremental builds with automatic header dependency tracking

---

## 🧰 Requirements

| Requirement | Details |
|-------------|---------|
| **OS** | Ubuntu 24.04 LTS (should work on other Linux distributions too) |
| **Compiler** | `g++` with C++17 support |
| **Build tool** | `make` |
| **Libraries** | SDL2 development files (`libsdl2-dev`) |
| **Helper** | `pkg-config` |

---

## 📦 Installation

Install the required packages:

```bash
sudo apt update
sudo apt install build-essential pkg-config libsdl2-dev
```

Then get the project and enter its folder:

```bash
unzip snake.zip
cd snake
```

---

## 🔨 Build and Run

```bash
make        # build the game
make run    # build (if needed) and launch the game
make clean  # remove generated files
```

You can also run the executable directly after building:

```bash
./snake
```

---

## 🎮 Controls

| Key | Action |
|-----|--------|
| `↑` / `W` | Move up |
| `↓` / `S` | Move down |
| `←` / `A` | Move left |
| `→` / `D` | Move right |
| `R` | Restart the game |
| `Esc` | Quit |

You can also close the window to quit.

---

## 🕹️ How to Play

1. The snake starts in the middle of the board, moving to the right.
2. Steer it toward the **red** square (the food).
3. Every piece of food you eat gives **+1 point** and makes the snake **longer**.
4. The game ends if the snake hits a **wall** or **its own body**.
5. Press `R` to try again and beat your **best score**!

> 💡 The current score and best score are shown in the window title bar.

---

## 🗂️ Project Structure

```
snake/
├── Makefile
├── README.md
└── src/
    ├── Config.hpp
    ├── Snake.hpp
    ├── Snake.cpp
    ├── Game.hpp
    ├── Game.cpp
    └── main.cpp
```

After building, two extra items appear (and are removed by `make clean`):

```
├── build/     # object files (.o) and dependency files (.d)
└── snake      # the executable
```

---

## 📄 File Details

| File | Description |
|------|-------------|
| `src/Config.hpp` | Central place for constants: cell size, grid dimensions, window size and game speed. |
| `src/Snake.hpp` / `src/Snake.cpp` | The `Snake` class: body storage, direction handling, movement, growth and collision queries. Also defines `Point` and `Direction`. |
| `src/Game.hpp` / `src/Game.cpp` | The `Game` class: SDL initialization, main loop, event handling, game logic (food, score, game over) and rendering. |
| `src/main.cpp` | Program entry point: creates the `Game`, initializes it and runs it. |
| `Makefile` | Build script with `all`, `run` and `clean` targets. |

### Architecture at a glance

```
main.cpp ──► Game ──► Snake
              │
              └──► SDL2 (window, renderer, input)
```

- **`Game`** owns the window, the renderer and a `Snake` object.
- **`Snake`** knows nothing about SDL: it only manages positions and direction, which keeps game logic separate from graphics.

---

## 🛠️ Makefile Targets

| Command | What it does |
|---------|--------------|
| `make` or `make all` | Compiles all sources in `src/` into `build/` and links the `snake` executable. |
| `make run` | Builds the project if needed, then runs `./snake`. |
| `make clean` | Deletes the `build/` folder and the `snake` executable. |

Compiler flags in use: `-std=c++17 -Wall -Wextra -O2`.

---

## ⚙️ Customization

Open `src/Config.hpp` and tweak the values, then run `make` again:

| Constant | Meaning | Default |
|----------|---------|---------|
| `CELL_SIZE` | Size of each grid cell in pixels | `24` |
| `GRID_WIDTH` | Number of columns | `30` |
| `GRID_HEIGHT` | Number of rows | `22` |
| `STEP_DELAY_MS` | Milliseconds between moves (lower = faster) | `110` |

Colors are set in `Game::render()` in `src/Game.cpp`.

---

## 🩺 Troubleshooting

**`SDL.h: No such file or directory`**
SDL2 development files are missing. Install them:
```bash
sudo apt install libsdl2-dev
```

**`pkg-config: command not found`**
```bash
sudo apt install pkg-config
```

**`make: command not found` or `g++: command not found`**
```bash
sudo apt install build-essential
```

**The window doesn't open (no display)**
SDL2 needs a graphical session. Run the game from a desktop session, not from a plain SSH terminal without display forwarding.

**Strange behavior after changing a header**
Do a clean rebuild:
```bash
make clean && make
```

---

## 🚀 Ideas for Improvement

- Show the score as on-screen text (with `SDL2_ttf`)
- Add sound effects (with `SDL2_mixer`)
- Increase speed as the score grows
- Add a pause key
- Optional "wrap-around" mode where walls teleport the snake to the other side
- Save the best score to a file
- Add obstacles or different food types

---

## 📜 License

Free to use, modify and share. Have fun! 🎉
