
CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -Iinclude

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

TARGET = blockchain
TEST_MERKLE = test_merkle

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

$(TEST_MERKLE): src/merkle.c tests/test_merkle.c include/merkle.h
	$(CC) $(CFLAGS) src/merkle.c tests/test_merkle.c -o $(TEST_MERKLE)

test: $(TEST_MERKLE)
	./$(TEST_MERKLE)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TEST_MERKLE)

fclean: clean
	rm -f $(TARGET)

.PHONY: all run test clean fclean
