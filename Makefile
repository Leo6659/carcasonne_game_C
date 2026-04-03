# Détection OS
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

CC = gcc
CFLAGS = -Wall -Wextra -g -I./view -I./Raylib/$(OS)/include

ifeq ($(OS),linux)
    LDFLAGS = ./Raylib/linux/lib/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11
endif
ifeq ($(OS),macOS)
    LDFLAGS = ./Raylib/macOS/lib/libraylib.a -framework OpenGL -framework Cocoa -framework IOKit -framework CoreAudio -framework CoreVideo -lm
endif
ifeq ($(OS),windows)
    LDFLAGS = ./Raylib/windows/lib/libraylib.a -lgdi32 -lopengl32 -lwinmm -ldxguid -lole32 -luuid -lcomctl32
endif

OBJ_DIR = obj

# Liste des sources
SOURCES = main.c tuile_parseur.c tuile_operations.c tuile_validation.c \
          view/base.c view/button.c view/menu.c view/acceuil.c view/ecran_selection.c \
          view/text.c view/ecran_jeu.c

# Objets dans obj/ en conservant la hiérarchie
ifeq ($(OS),windows)
    OBJS = $(patsubst %.c,$(OBJ_DIR)/%.o,$(notdir $(SOURCES)))
else
    OBJS = $(patsubst %.c,$(OBJ_DIR)/%.o,$(SOURCES))
endif

TARGET = carcassonne

all: $(TARGET)

# Lien final
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)

# Compilation des .o en créant les dossiers parent si nécessaire
$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage
clean:
	rm -rf $(OBJ_DIR) $(TARGET)