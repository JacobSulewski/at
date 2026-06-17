CC = gcc
CFLAGS = -Wall -Wextra -Wno-unused-label -Wno-unused-function -Wno-unused-variable -Wno-unused-parameter -std=c11 -lm -g
SRC_DIR = src/
BIN_DIR = bin/
EXEC = main

SRC = $(wildcard $(SRC_DIR)*.c)
OBJ = $(patsubst $(SRC_DIR)%.c,$(BIN_DIR)%.o,$(SRC))

.PHONY: all clean run

all: $(BIN_DIR)$(EXEC)

$(BIN_DIR)$(EXEC): $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)

$(BIN_DIR)%.o: $(SRC_DIR)%.c
	@mkdir -p $(BIN_DIR)
	$(CC) -c -o $@ $< $(CFLAGS)

clean:
	rm -rf $(BIN_DIR)

run: $(BIN_DIR)$(EXEC)
	./$<

