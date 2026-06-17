CC = gcc
CFLAGS = -Wall -Wextra -Wno-unused-label -std=c11
SRC = src/
OBJ = $(SRC)main.o $(SRC)tuning.o $(SRC)table.o $(SRC)algorithm.o $(SRC)adaptive.o $(SRC)wrapper.o
EXEC = main

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)

%.o: %.c
	$(CC) -c -o $@ $< $(CFLAGS)

clean:
	rm -f $(OBJ) $(EXEC)
