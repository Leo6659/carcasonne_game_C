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
CFLAGS = -Wall -Wextra -g -I. -I$(INC_DIR) -I$(RAYLIB_DIR)/include
TEST_CFLAGS = -Wall -Wextra -g -I$(INC_DIR) -I.
TEST_VERBOSE_CFLAGS = $(TEST_CFLAGS) -fsanitize=address
TEST_VERBOSE_LDFLAGS = -fsanitize=address

LDFLAGS = $(RAYLIB_DIR)/lib/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11

TARGET = $(BIN_DIR)/carcassonne
TEST_TARGET = $(BIN_DIR)/test_runner
TEST_VERBOSE_TARGET = $(BIN_DIR)/test_runner_verbose

# Sources
ALL_SOURCES = $(sort $(SRC_DIR)/model/pioche.c \
	$(wildcard $(SRC_DIR)/model/*.c) \
	$(wildcard $(SRC_DIR)/view/*.c) \
	$(wildcard $(SRC_DIR)/controller/*.c))

SOURCES = $(filter-out $(SRC_DIR)/controller/test_runner.c,$(ALL_SOURCES))

# Objets
OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))

# ===== BUILD NORMAL =====
all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)

# ===== MODE TEST =====

TEST_MODEL_SOURCES = \
	$(SRC_DIR)/model/plateau.c \
	$(SRC_DIR)/model/plateau_validation.c \
	$(SRC_DIR)/model/tuile_operations.c \
	$(SRC_DIR)/model/tuile_parseur.c \
	$(SRC_DIR)/model/tuile_validation.c \
	$(SRC_DIR)/model/pioche.c \
	$(SRC_DIR)/model/zone.c \
	$(SRC_DIR)/model/zone_identification.c \
	$(SRC_DIR)/model/zone_placement.c

TEST_SUITE_SOURCES = \
	tests/plateau/test_plateau.c \
	tests/zones/test_zones.c \
	tests/tuile/test_tuile_compatibilite.c \
	tests/tuile/test_tuile_rotation.c \
	tests/tuile/test_tuile_id.c \
	tests/tuile/test_tuile_validation.c \
	tests/tuile/test_tuile_pioche.c

TEST_RUNNER_SOURCE = tests/test_runner.c

TEST_MODEL_OBJS = $(patsubst $(SRC_DIR)/model/%.c,$(OBJ_DIR)/tests/model/%.o,$(TEST_MODEL_SOURCES))
TEST_SUITE_OBJS = $(patsubst tests/%.c,$(OBJ_DIR)/tests/%.o,$(TEST_SUITE_SOURCES))
TEST_RUNNER_OBJ = $(patsubst tests/%.c,$(OBJ_DIR)/tests/%.o,$(TEST_RUNNER_SOURCE))
TEST_OBJS = $(TEST_MODEL_OBJS) $(TEST_SUITE_OBJS) $(TEST_RUNNER_OBJ)

TEST_VERBOSE_MODEL_OBJS = $(patsubst $(SRC_DIR)/model/%.c,$(OBJ_DIR)/tests_verbose/model/%.o,$(TEST_MODEL_SOURCES))
TEST_VERBOSE_SUITE_OBJS = $(patsubst tests/%.c,$(OBJ_DIR)/tests_verbose/%.o,$(TEST_SUITE_SOURCES))
TEST_VERBOSE_RUNNER_OBJ = $(patsubst tests/%.c,$(OBJ_DIR)/tests_verbose/%.o,$(TEST_RUNNER_SOURCE))
TEST_VERBOSE_OBJS = $(TEST_VERBOSE_MODEL_OBJS) $(TEST_VERBOSE_SUITE_OBJS) $(TEST_VERBOSE_RUNNER_OBJ)

tests: $(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(TEST_CFLAGS) -o $@ $(TEST_OBJS)

run_tests: tests
	./$(TEST_TARGET)
	@echo "Code de retour: $$?"

run_tests_verbose: $(TEST_VERBOSE_TARGET)
	./$(TEST_VERBOSE_TARGET)
	@echo "Code de retour: $$?"

$(TEST_VERBOSE_TARGET): $(TEST_VERBOSE_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(TEST_VERBOSE_CFLAGS) -o $@ $(TEST_VERBOSE_OBJS) $(TEST_VERBOSE_LDFLAGS)

# ===== COMPILATION =====

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/tests/%.o: tests/%.c
	@mkdir -p $(dir $@)
	$(CC) $(TEST_CFLAGS) -c $< -o $@

$(OBJ_DIR)/tests/model/%.o: $(SRC_DIR)/model/%.c
	@mkdir -p $(dir $@)
	$(CC) $(TEST_CFLAGS) -c $< -o $@

$(OBJ_DIR)/tests_verbose/%.o: tests/%.c
	@mkdir -p $(dir $@)
	$(CC) $(TEST_VERBOSE_CFLAGS) -c $< -o $@

$(OBJ_DIR)/tests_verbose/model/%.o: $(SRC_DIR)/model/%.c
	@mkdir -p $(dir $@)
	$(CC) $(TEST_VERBOSE_CFLAGS) -c $< -o $@

# ===== CLEAN =====

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

.PHONY: all tests run_tests run_tests_verbose clean re

re: clean all
