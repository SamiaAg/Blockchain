
CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -Iinclude

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

TARGET = blockchain

TEST_MERKLE = test_merkle
TEST_SHA256 = test_sha256
TEST_MERKLE_SHA256 = test_merkle_sha256
TEST_MERKLE_FULL = test_merkle_full
TEST_LEDGER = test_ledger
TEST_INTEGRATION = test_integration
TEST_CORRUPTION = test_blockchain_corruption
TEST_TRANSACTION = test_transaction

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

$(TEST_MERKLE): src/merkle.c tests/test_merkle.c include/merkle.h
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_SHA256): src/sha256.c tests/test_sha256.c include/sha256.h
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_MERKLE_SHA256): src/sha256.c src/merkle_sha256.c tests/test_merkle_sha256.c
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_MERKLE_FULL): src/sha256.c src/merkle_sha256.c src/merkle.c tests/test_merkle_full.c
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_LEDGER): src/sha256.c src/merkle_sha256.c src/merkle.c src/transaction.c src/blockchain.c src/ledger.c tests/test_ledger.c
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_INTEGRATION): src/sha256.c src/merkle_sha256.c src/merkle.c src/transaction.c src/blockchain.c src/ledger.c tests/test_integration.c
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_CORRUPTION): src/sha256.c src/merkle_sha256.c src/merkle.c src/transaction.c src/blockchain.c tests/test_blockchain_corruption.c
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_TRANSACTION): src/sha256.c src/merkle_sha256.c src/merkle.c src/transaction.c src/blockchain.c tests/test_transaction.c
	$(CC) $(CFLAGS) $^ -o $@

test: $(TEST_MERKLE) $(TEST_SHA256) $(TEST_MERKLE_SHA256) $(TEST_MERKLE_FULL) $(TEST_LEDGER) $(TEST_INTEGRATION) $(TEST_CORRUPTION) $(TEST_TRANSACTION)
	./$(TEST_MERKLE)
	./$(TEST_SHA256)
	./$(TEST_MERKLE_SHA256)
	./$(TEST_MERKLE_FULL)
	mkdir -p data
	./$(TEST_LEDGER)
	./$(TEST_INTEGRATION)
	./$(TEST_CORRUPTION)
	./$(TEST_TRANSACTION)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TEST_MERKLE) $(TEST_SHA256) $(TEST_MERKLE_SHA256) $(TEST_MERKLE_FULL) $(TEST_LEDGER) $(TEST_INTEGRATION) $(TEST_CORRUPTION) $(TEST_TRANSACTION)

fclean: clean
	rm -f $(TARGET)

.PHONY: all run test clean fclean
