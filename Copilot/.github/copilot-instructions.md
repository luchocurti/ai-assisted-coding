# Copilot instructions for this repository

## Project overview

This repository contains a small C++ command-line to-do application. The active app lives in `todo.cpp`; it defines a `TodoApp` that keeps tasks in memory and supports `add`, `remove`, `list`, and `exit` commands. `demo.cpp` is not part of the active build and appears to be a scratch/example file.

The build is driven by the top-level `Makefile`, which auto-discovers every `*.cpp` in the project root and produces object files under `build/` and the executable at `bin/main`.

## Build, test, and lint commands

Build the project:

- `make`

Run the app:

- `make run`

Clean generated artifacts:

- `make clean`

There is no dedicated test suite or linter configured in this repository today. Validate changes by compiling and exercising the CLI manually:

- `make`
- `./bin/main`
- Then try `add`, `list`, `remove`, and `exit` at the prompt

## Architecture

- `todo.cpp` is the main application entry point and contains the in-memory task model and CLI loop.
- `Makefile` is the canonical build path; it uses `g++` with C++20 and strict warning flags (`-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow -Wdouble-promotion`).
- `build/` and `bin/` are generated output directories and should not be edited by hand.
- The repository is intentionally minimal: a single top-level app with a small build script rather than a larger framework or multi-module layout.

## Key conventions

- Keep changes small and consistent with the current single-file style instead of introducing a new build system or project layout.
- Preserve the CLI behavior and command names: `add`, `remove`, `list`, and `exit` are part of the app contract.
- Treat `TodoApp` as the primary abstraction for task storage and command handling; changes should remain compatible with the existing `std::vector<Task>` model.
- New `.cpp` files are picked up automatically by the Makefile wildcard, but `bin/main` remains the default target; avoid adding a second `main` entry point unless the build is intentionally updated.
- Do not add external runtime dependencies; this project is intentionally lightweight and standard-library-based.

## Notes for future Copilot sessions

- Prefer editing the existing app in place unless a change clearly requires a new module.
- Keep examples and scratch code separate from the active build path; `demo.cpp` should not be treated as canonical implementation.
- When modifying the task model or CLI behavior, verify by rebuilding and manually checking a small round-trip such as add/list/remove.
