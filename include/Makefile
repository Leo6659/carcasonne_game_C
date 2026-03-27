# Makefile multi-OS portable pour Carcassonne
# Détection de l'OS
UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Linux)
    OS := linux
endif
ifeq ($(UNAME_S),Darwin)
    OS := macOS
endif
ifeq ($(OS),)
    OS := windows
endif

# Compilateur et options
CC = gcc
CFLAGS = -Wall -Wextra -g -Iview -IRaylib/$(OS)/include

# Librairies à linker selon l'OS
ifeq ($(OS),linux)
    LDFLAGS = Raylib/linux/lib/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11
endif
ifeq ($(OS),macOS)
    LDFLAGS = Raylib/macOS/lib/libraylib.a -framework OpenGL -framework Cocoa -framework IOKit -framework CoreAudio -framework CoreVideo -lm
endif
ifeq ($(OS),windows)
    LDFLAGS = Raylib/windows/lib/raylib.lib -lgdi32 -lopengl32 -lwinmm -ldxguid -lole32 -luuid -lcomctl32
endif

# Modules et fichiers
VIEW_DIR = view
MODULES = tuile_parseur.c tuile_operations.c tuile_validation.c \
          $(VIEW_DIR)/base.c $(VIEW_DIR)/button.c $(VIEW_DIR)/menu.c
OBJS_MODULES = $(MODULES:.c=.o)

TARGET = carcassonne
TARGET_TEST = test_carcassonne

# Règles Make
all: $(TARGET)

$(TARGET): main.o $(OBJS_MODULES)
	$(CC) $(CFLAGS) -o $(TARGET) main.o $(OBJS_MODULES) $(LDFLAGS)

test: test_runner.o $(OBJS_MODULES)
	$(CC) $(CFLAGS) -o $(TARGET_TEST) test_runner.o $(OBJS_MODULES) $(LDFLAGS)
	./$(TARGET_TEST)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET) $(TARGET_TEST) $(VIEW_DIR)/*.o