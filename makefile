CC      := clang
TARGET  := chip-8_emulator
SRC_DIR := src
INC_DIR := include
OBJ_DIR := build

SDL_CFLAGS := $(shell sdl2-config --cflags)
SDL_LIBS   := $(shell sdl2-config --libs)

CFLAGS  := -std=c99 -Wall -Wextra -g -I$(INC_DIR) $(SDL_CFLAGS)
LDFLAGS := $(SDL_LIBS) -lm

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

.PHONY: all clean web

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

web:
	mkdir -p docs
	emcc $(SRCS) -std=c99 -O2 -I$(INC_DIR) \
		-s USE_SDL=2 \
		-s EXPORTED_RUNTIME_METHODS='["ccall"]' \
		--preload-file roms \
		--shell-file shell.html \
		-o docs/index.html