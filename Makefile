CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -Iinclude

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

TARGET = blockchain

TEST_MERKLE = test_merkle
TEST_SHA256 = test_sha256
TEST_MERKLE_SHA256 = test_merkle_sha256
TEST_MERKLE_FULL = test_merkle_full

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

$(TEST_MERKLE): src/merkle.c tests/test_merkle.c include/merkle.h
	$(CC) $(CFLAGS) src/merkle.c tests/test_merkle.c -o $@

$(TEST_SHA256): src/sha256.c tests/test_sha256.c include/sha256.h
	$(CC) $(CFLAGS) src/sha256.c tests/test_sha256.c -o $@

$(TEST_MERKLE_SHA256): src/sha256.c src/merkle_sha256.c tests/test_merkle_sha256.c include/sha256.h include/merkle_sha256.h
	$(CC) $(CFLAGS) src/sha256.c src/merkle_sha256.c tests/test_merkle_sha256.c -o $@

$(TEST_MERKLE_FULL): src/sha256.c src/merkle_sha256.c src/merkle.c tests/test_merkle_full.c include/sha256.h include/merkle_sha256.h include/merkle.h
	$(CC) $(CFLAGS) src/sha256.c src/merkle_sha256.c src/merkle.c tests/test_merkle_full.c -o $@

test: $(TEST_MERKLE) $(TEST_SHA256) $(TEST_MERKLE_SHA256) $(TEST_MERKLE_FULL)
	./$(TEST_MERKLE)
	./$(TEST_SHA256)
	./$(TEST_MERKLE_SHA256)
	./$(TEST_MERKLE_FULL)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TEST_MERKLE) $(TEST_SHA256) $(TEST_MERKLE_SHA256) $(TEST_MERKLE_FULL)

fclean: clean
	rm -f $(TARGET)

.PHONY: all run test clean fclean