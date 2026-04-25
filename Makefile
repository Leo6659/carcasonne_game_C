# OS
OS := linux

# Compilateur
CC = gcc

# Dossiers
SRC_DIR    = src
OBJ_DIR    = obj
BIN_DIR    = bin
INC_DIR    = include
RAYLIB_DIR = lib/Raylib/$(OS)

# Flags
CFLAGS  = -Wall -Wextra -g -I. -I$(INC_DIR) -I$(RAYLIB_DIR)/include
LDFLAGS = $(RAYLIB_DIR)/lib/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11

TEST_CFLAGS          = -Wall -Wextra -g -I$(INC_DIR) -I.
TEST_VERBOSE_CFLAGS  = $(TEST_CFLAGS) -fsanitize=address -DVERBOSE
TEST_VERBOSE_LDFLAGS = -fsanitize=address

TARGET      = $(BIN_DIR)/carcassonne
TEST_TARGET = $(BIN_DIR)/test_runner

# ===== SOURCES JEU =====

ALL_SOURCES = $(sort $(SRC_DIR)/model/pioche.c \
	$(wildcard $(SRC_DIR)/model/*.c) \
	$(wildcard $(SRC_DIR)/view/*.c) \
	$(wildcard $(SRC_DIR)/controller/*.c))

SOURCES = $(filter-out $(SRC_DIR)/controller/test_runner.c, $(ALL_SOURCES))
OBJS    = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SOURCES))

# ===== SOURCES TESTS =====

TEST_MODEL_SOURCES = \
	$(SRC_DIR)/model/plateau.c \
	$(SRC_DIR)/model/plateau_validation.c \
	$(SRC_DIR)/model/tuile_operations.c \
	$(SRC_DIR)/model/tuile_parseur.c \
	$(SRC_DIR)/model/tuile_validation.c \
	$(SRC_DIR)/model/pioche.c \
	$(SRC_DIR)/model/joueur.c \
	$(SRC_DIR)/model/meeple.c \
	$(SRC_DIR)/model/zone.c \
	$(SRC_DIR)/model/zone_identification.c \
	$(SRC_DIR)/model/zone_placement.c

TEST_SUITE_SOURCES = \
	tests/plateau/test_plateau.c \
	tests/meeple/test_meeple.c \
	tests/zones/test_zones.c \
	tests/tuile/test_tuile_compatibilite.c \
	tests/tuile/test_tuile_rotation.c \
	tests/tuile/test_tuile_id.c \
	tests/tuile/test_tuile_validation.c \
	tests/tuile/test_tuile_pioche.c

TEST_ALL_SOURCES = \
	$(TEST_MODEL_SOURCES) \
	$(TEST_SUITE_SOURCES) \
	tests/test_runner.c

# ===== BUILD JEU =====

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# ===== TESTS =====

run_tests:
	@mkdir -p $(BIN_DIR)
	$(CC) $(TEST_CFLAGS) -o $(TEST_TARGET) $(TEST_ALL_SOURCES)
	./$(TEST_TARGET)

run_tests_verbose:
	@mkdir -p $(BIN_DIR)
	$(CC) $(TEST_VERBOSE_CFLAGS) -o $(TEST_TARGET) $(TEST_ALL_SOURCES) $(TEST_VERBOSE_LDFLAGS)
	./$(TEST_TARGET)

# ===== UTILITAIRES =====

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

re: clean all

.PHONY: all run_tests run_tests_verbose clean re
