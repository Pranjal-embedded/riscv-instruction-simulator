CC     ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -std=c11
SRC     = $(wildcard src/*.c)
OBJ     = $(SRC:.c=.o)
TARGET  = rv32i-sim

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TARGET)
	./tests/run_tests.sh

clean:
	rm -f $(OBJ) $(TARGET) tests/build/*

.PHONY: all test clean
