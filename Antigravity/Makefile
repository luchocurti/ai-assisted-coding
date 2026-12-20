CXX      := g++
STD      := -std=c++17
WARNINGS := -Wall -Wextra -Wpedantic
OPT      := -O2

SRC_DIR   := src
INC_DIR   := include
BUILD_DIR := build
BIN_DIR   := bin

TARGET    := $(BIN_DIR)/astro_blaster

SDL_CFLAGS := $(shell pkg-config --cflags sdl2)
SDL_LIBS   := $(shell pkg-config --libs sdl2)

CXXFLAGS := $(STD) $(WARNINGS) $(OPT) -I$(INC_DIR) -MMD -MP $(SDL_CFLAGS)
LDFLAGS  := $(SDL_LIBS)

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all run debug clean rebuild help

all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

run: $(TARGET)
	./$(TARGET)

debug: OPT := -g -O0 -DDEBUG
debug: clean all

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

rebuild: clean all

help:
	@echo "Astro Blaster - Makefile targets:"
	@echo "  make          Build the project (outputs $(TARGET))"
	@echo "  make run      Build (if needed) and launch the game"
	@echo "  make debug    Rebuild with debug symbols (-g -O0 -DDEBUG)"
	@echo "  make clean    Remove generated build/ and bin/ directories"
	@echo "  make rebuild  Clean and rebuild from scratch"
	@echo "  make help     Show this help message"

-include $(DEPS)
