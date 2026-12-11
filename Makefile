CC=gcc
CFLAGS=-Wall -Wextra
EXEC=crashTech
BUILD_DIR=build

SRC=$(wildcard *.c)
HEADERS=$(wildcard *.h)
OBJ=$(SRC:.c=.o)
OBJ2=$(addprefix $(BUILD_DIR)/, $(OBJ))

all: $(EXEC)

$(EXEC): $(OBJ2)
	$(CC) $^ -o $@

$(BUILD_DIR)/%.o: %.c $(HEADERS)
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(EXEC)

clean:
	rm -f $(OBJ2)
	rm -f $(EXEC)
	rm -rf $(BUILD_DIR)

re: clean all

.PHONY: all run clean re
