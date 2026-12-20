# Astro Blaster

> A fast-paced 2D arcade space shooter written in modern **C++17** using **SDL2**, built cleanly from modular `.hpp` / `.cpp` components with zero external asset or extension-library dependencies.

---

## Table of Contents

- [Features](#features)
- [Project Structure](#project-structure)
- [Prerequisites & Installation (Ubuntu 24.04 LTS)](#prerequisites--installation-ubuntu-2404-lts)
- [Build, Run & Clean (`Makefile`)](#build-run--clean-makefile)
- [Controls](#controls)
- [Gameplay Guide](#gameplay-guide)
- [File Details](#file-details)

---

## Features

- **Pure SDL2 2D Graphics**: Smooth 60 FPS rendering with a multi-layer parallax starfield, custom geometric/vector ships, glowing lasers, thruster flames, and particle explosions.
- **Self-Contained Bitmap Typography**: Built-in `5x7` pixel font renderer (`BitmapFont`) for crisp HUD text, wave banners, and overlays — no `SDL2_ttf` or external `.ttf` files required.
- **Procedural Retro Sound Engine**: Real-time synthesized chiptune SFX (square, triangle, and noise waveforms) via `SDL_AudioDeviceID` (`SoundEngine`), with mute toggle and graceful silent fallback if no audio device is available.
- **Wave Progression & Variety**: Three distinct enemy classes (*Scout*, *ZigZag*, *Heavy*) that scale across waves, complete with hit flashes and heavy-ship health bars.
- **Power-Up System**: Collect dropped **Rapid Fire**, **Spread Shot**, and **Energy Shield** upgrades.
- **Clean Modular Architecture**: Separated into `include/` (`*.hpp`) and `src/` (`*.cpp`) with automatic header dependency tracking (`-MMD -MP`) in the `Makefile`.

---

## Project Structure

```text
.
├── Makefile                # Build, run, debug, and clean automation
├── README.md               # Project documentation
├── include/                # Public header files (*.hpp)
│   ├── BitmapFont.hpp      # 5x7 pixel font renderer declarations
│   ├── Config.hpp          # Window, gameplay, and color constants
│   ├── Entities.hpp        # Data structures for Player, Enemies, Bullets, PowerUps, Particles
│   ├── Game.hpp            # Main game loop, state machine, and gameplay logic
│   ├── Renderer.hpp        # 2D rendering pipeline & UI overlays
│   └── SoundEngine.hpp     # Procedural SDL2 audio synthesizer
├── src/                    # Implementation files (*.cpp)
│   ├── BitmapFont.cpp
│   ├── Entities.cpp
│   ├── Game.cpp
│   ├── Renderer.cpp
│   ├── SoundEngine.cpp
│   └── main.cpp            # Application entry point
├── build/                  # Generated object (.o) and dependency (.d) files (after build)
└── bin/                    # Generated executable (bin/astro_blaster) (after build)
```

---

## Prerequisites & Installation (Ubuntu 24.04 LTS)

You need a C++17-capable compiler (`g++`), `make`, `pkg-config`, and the **SDL2** development library (`libsdl2-dev`).

1. Update your package index and install the required packages:

   ```bash
   sudo apt update
   sudo apt install -y build-essential pkg-config libsdl2-dev
   ```

2. Verify the tools and SDL2 headers are available:

   ```bash
   g++ --version
   make --version
   pkg-config --modversion sdl2
   ```

---

## Build, Run & Clean (`Makefile`)

Run any of the following commands from the project root directory:

| Command        | Description                                                             |
| -------------- | ----------------------------------------------------------------------- |
| `make`         | Compiles all sources into `build/` and links `bin/astro_blaster`.       |
| `make run`     | Builds the project (if needed) and launches `./bin/astro_blaster`.      |
| `make debug`   | Cleans and rebuilds with debug symbols (`-g -O0 -DDEBUG`).              |
| `make clean`   | Removes all generated `build/` and `bin/` files.                        |
| `make rebuild` | Runs `clean` followed by `all`.                                         |
| `make help`    | Displays available `Makefile` targets.                                  |

Quick start:

```bash
make run
```

---

## Controls

| Key(s)                | Action                                         |
| --------------------- | ---------------------------------------------- |
| `W` `A` `S` `D`       | Move ship (up, left, down, right)              |
| `Arrow Keys`          | Move ship (alternative to `WASD`)              |
| `Space`               | Fire lasers (hold for continuous fire) / Start |
| `Enter`               | Start game from the main menu                  |
| `P`                   | Pause / Resume gameplay                        |
| `M`                   | Mute / Unmute synthesized sound effects        |
| `R`                   | Restart game (from Pause or Game Over screen)  |
| `Esc`                 | Quit the game                                  |

---

## Gameplay Guide

### Enemy Classes

| Enemy    | Appearance      | Behavior                                    | HP        | Score |
| -------- | --------------- | ------------------------------------------- | --------- | ----- |
| **Scout**  | Crimson dart    | Fast downward descent with standard lasers  | `1`       | `100` |
| **ZigZag** | Amber twin-wing | Sine-wave lateral weaving                   | `2`       | `200` |
| **Heavy**  | Purple cruiser  | High armor, HP bar, fires aimed projectiles | `5 + wave/2` | `450` |

### Power-Ups

Destroyed enemies have an 18% chance to drop a glowing power-up badge (lasts **8 seconds**, +50 bonus points):

- **`[R]` Rapid Fire** *(Cyan)* — Doubles your firing rate.
- **`[W]` Spread Shot** *(Gold)* — Upgrades cannons to a 3-way spread pattern.
- **`[S]` Energy Shield** *(Green)* — Surrounds your ship with a protective energy barrier that absorbs one hit.

### Lives & Scoring

- You start with **3 lives** (displayed as ship icons in the top-right HUD).
- Taking a hit without a shield deducts 1 life and grants brief invulnerability frames (indicated by ship blinking).
- Your session **Best Score** is tracked in the HUD and on the Game Over screen.

---

## File Details

### Headers (`include/`)

- **[Config.hpp](include/Config.hpp)**: Centralizes compile-time constants (`WINDOW_WIDTH`, `WINDOW_HEIGHT`, `TARGET_FPS`, `HUD_HEIGHT`, player/bullet/power-up parameters, and the RGBA color palette).
- **[Entities.hpp](include/Entities.hpp)**: Defines `Vec2`, `Rect` (with AABB `intersects()`), `Star`, `Particle`, `Bullet`, `EnemyType`, `Enemy`, `PowerUpType`, `PowerUp`, and `Player`.
- **[BitmapFont.hpp](include/BitmapFont.hpp)**: Declares `BitmapFont`, a static utility class for measuring and drawing scalable `5x7` pixel bitmap text directly onto an `SDL_Renderer`.
- **[SoundEngine.hpp](include/SoundEngine.hpp)**: Declares `SoundEngine`, a thread-safe procedural audio mixer using SDL2's audio callback (`Square`, `Triangle`, and `Noise` voices).
- **[Renderer.hpp](include/Renderer.hpp)**: Declares `GameState` (`Menu`, `Playing`, `Paused`, `GameOver`) and `Renderer::renderScene()` plus helper routines for drawing ships, particles, HUD, and state overlays.
- **[Game.hpp](include/Game.hpp)**: Declares the `Game` class, encapsulating the SDL window/renderer lifecycle, 60 FPS loop, input handling, wave spawning, collision detection, and state transitions.

### Sources (`src/`)

- **[main.cpp](src/main.cpp)**: Entry point that instantiates `Game`, initializes subsystems, and runs the main loop.
- **[Game.cpp](src/Game.cpp)**: Implements `Game::init()`, `Game::run()`, `Game::shutdown()`, event dispatch, delta-time updates, wave scaling, collisions, particle bursts, and power-up drops.
- **[Renderer.cpp](src/Renderer.cpp)**: Implements scanline triangle fills, midpoint circles, ship/enemy silhouettes, HUD bar rendering, and Menu/Paused/Game Over overlays.
- **[Entities.cpp](src/Entities.cpp)**: Implements entity bounding-box (`bounds()`) calculations, collision intersection (`Rect::intersects`), and `Player::reset()`.
- **[BitmapFont.cpp](src/BitmapFont.cpp)**: Contains the `5x7` glyph bitmasks (`A-Z`, `0-9`, punctuation) and `SDL_RenderFillRect`-based text drawing logic.
- **[SoundEngine.cpp](src/SoundEngine.cpp)**: Implements SDL2 audio initialization, active voice mixing, frequency sweeps, and xorshift noise generation for explosions.
