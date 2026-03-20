CC = gcc
CFLAGS = -Wall -Wextra -g
TARGET = carcassonne

# La liste des fichiers sources (.c)
SRCS = main.c lecteur_csv.c fonctions_tuiles.c verif_tuiles.c
# Les fichiers objets générés (.o)
OBJS = $(SRCS:.c=.o)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)