CC = gcc
CFLAGS = -Wall -Wextra -g

# Les modules du jeu (tout sauf le main)
MODULES = tuile_parseur.c tuile_operations.c tuile_validation.c
OBJS_MODULES = $(MODULES:.c=.o)

# La cible principale (le jeu)
TARGET = carcassonne
# La cible de test
TARGET_TEST = test_carcassonne

# Règle par défaut : on compile le jeu
all: $(TARGET)

# Compilation du jeu (main.o + modules.o)
$(TARGET): main.o $(OBJS_MODULES)
	$(CC) $(CFLAGS) -o $(TARGET) main.o $(OBJS_MODULES)

# Compilation des tests (test_runner.o + modules.o)
test: test_runner.o $(OBJS_MODULES)
	$(CC) $(CFLAGS) -o $(TARGET_TEST) test_runner.o $(OBJS_MODULES)
# Execution du fichier de test
	./$(TARGET_TEST)

# Règle pour compiler les .c en .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage
clean:
	rm -f *.o $(TARGET) $(TARGET_TEST)