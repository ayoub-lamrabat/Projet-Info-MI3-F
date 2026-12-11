CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99
EXEC    = crashTech
BUILD_DIR = build

SRC     = $(wildcard *.c)
HEADERS = $(wildcard *.h)
OBJ     = $(addprefix $(BUILD_DIR)/, $(SRC:.c=.o))

DATA    = cy_crash_tech_big_sorted.csv

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $^ -o $@

$(BUILD_DIR)/%.o: %.c $(HEADERS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(EXEC)
	@test -f $(DATA) || { echo "Erreur : fichier '$(DATA)' introuvable dans ce dossier."; exit 1; }
	./$(EXEC)

valgrind: CFLAGS = -Wall -Wextra -std=c99 -g -O0
valgrind: re
	valgrind --leak-check=full --show-leak-kinds=all ./$(EXEC)

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(EXEC)

re: clean all

.PHONY: all run valgrind clean re
