# OS
OS := linux

# Compilateur
CC = gcc

# Dossiers
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin
INC_DIR = include
RAYLIB_DIR = lib/Raylib/$(OS)

# Flags
CFLAGS = -Wall -Wextra -g -I$(INC_DIR) -I$(RAYLIB_DIR)/include

LDFLAGS = $(RAYLIB_DIR)/lib/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11
TARGET = $(BIN_DIR)/carcassonne
TEST_TARGET = $(BIN_DIR)/test_runner

# Toutes les sources
ALL_SOURCES = $(wildcard $(SRC_DIR)/*.c)

# Mode normal : on enlève test_runner.c
SOURCES = $(filter-out $(SRC_DIR)/test_runner.c,$(ALL_SOURCES))

# Objets
OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))

# ===== BUILD NORMAL =====
all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)

# ===== MODE TEST =====
TEST_SOURCES = $(filter-out $(SRC_DIR)/main.c,$(ALL_SOURCES))
TEST_OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(TEST_SOURCES))

test: $(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $(TEST_OBJS) $(LDFLAGS)

# Compilation
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage
clean:
	rm -f obj/*.o
	rm -f bin/*

.PHONY: clean

re: clean all