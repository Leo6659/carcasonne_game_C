# =========================
# Détection OS
# =========================
UNAME_S := $(shell uname -s 2>/dev/null)

ifeq ($(OS),Windows_NT)
    OS := windows
endif

ifeq ($(UNAME_S),Linux)
    OS := linux
endif

ifeq ($(UNAME_S),Darwin)
    OS := macOS
endif

ifeq ($(OS),)
    OS := windows
endif


# =========================
# Windows -> CMake (override build system)
# =========================
ifeq ($(OS),windows)

.PHONY: all test clean re

all:
	cmake -S . -B build
	cmake --build build

test:
	cmake -S . -B build
	cmake --build build --target test_runner

clean:
	rm -rf build

re: clean all


else


# =========================
# Compilateur
# =========================
CC = gcc


# =========================
# Dossiers
# =========================
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin
INC_DIR = include
RAYLIB_DIR = lib/Raylib/$(OS)


# =========================
# Flags communs
# =========================
CFLAGS = -Wall -Wextra -g -I$(INC_DIR) -I$(RAYLIB_DIR)/include


# =========================
# Link flags par OS
# =========================
ifeq ($(OS),linux)
    LDFLAGS = $(RAYLIB_DIR)/lib/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11
    TARGET = $(BIN_DIR)/carcassonne
    TEST_TARGET = $(BIN_DIR)/test_runner
endif

ifeq ($(OS),macOS)
    LDFLAGS = $(RAYLIB_DIR)/lib/libraylib.a \
              -framework OpenGL -framework Cocoa -framework IOKit \
              -framework CoreAudio -framework CoreVideo -lm
    TARGET = $(BIN_DIR)/carcassonne
    TEST_TARGET = $(BIN_DIR)/test_runner
endif


# =========================
# Windows natif (si jamais Make utilisé hors CMake)
# =========================
ifeq ($(OS),windows)
    LDFLAGS = $(RAYLIB_DIR)/lib/libraylib.a \
              -lgdi32 -lopengl32 -lwinmm -ldxguid -lole32 -luuid -lcomctl32
    TARGET = $(BIN_DIR)/carcassonne.exe
    TEST_TARGET = $(BIN_DIR)/test_runner.exe
endif


# =========================
# Sources
# =========================
ALL_SOURCES = $(wildcard $(SRC_DIR)/*.c)

SOURCES = $(filter-out $(SRC_DIR)/test_runner.c,$(ALL_SOURCES))
OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))


# =========================
# BUILD NORMAL
# =========================
all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)


# =========================
# MODE TEST
# =========================
TEST_SOURCES = $(filter-out $(SRC_DIR)/main.c,$(ALL_SOURCES))
TEST_OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(TEST_SOURCES))

test: $(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $(TEST_OBJS) $(LDFLAGS)


# =========================
# Compilation objets
# =========================
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@


# =========================
# Nettoyage
# =========================
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)


re: clean all


endif