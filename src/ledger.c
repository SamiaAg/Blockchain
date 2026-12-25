#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

#include "ledger.h"
#include "transaction.h"

#define LEDGER_MAGIC "LEDGER01"
#define MAX_BLOCKS 100000
#define MAX_TRANSACTIONS 1000000

static int write_data(FILE *file, const void *data, size_t size)
{
    return fwrite(data, 1, size, file) == size;
}

static int read_data(FILE *file, void *data, size_t size)
{
    return fread(data, 1, size, file) == size;
}

static int save_transaction(FILE *file, const Transaction *tx)
{
    if (tx == NULL) {
        return 0;
    }

    if (memchr(tx->sender, '\0', ADDRESS_LENGTH) == NULL ||
        memchr(tx->receiver, '\0', ADDRESS_LENGTH) == NULL) {
        return 0;
    }

    if (tx->is_reward != 0 && tx->is_reward != 1) {
        return 0;
    }

    return write_data(file, &tx->tx_id, sizeof(tx->tx_id)) &&
           write_data(file, tx->sender, ADDRESS_LENGTH) &&
           write_data(file, tx->receiver, ADDRESS_LENGTH) &&
           write_data(file, &tx->amount, sizeof(tx->amount)) &&
           write_data(file, &tx->timestamp, sizeof(tx->timestamp)) &&
           write_data(file, &tx->is_reward, sizeof(tx->is_reward));
}

static Transaction *load_transaction(FILE *file)
{
    Transaction *tx = calloc(1, sizeof(Transaction));

    if (tx == NULL) {
        return NULL;
    }

    if (!read_data(file, &tx->tx_id, sizeof(tx->tx_id)) ||
        !read_data(file, tx->sender, ADDRESS_LENGTH) ||
        !read_data(file, tx->receiver, ADDRESS_LENGTH) ||
        !read_data(file, &tx->amount, sizeof(tx->amount)) ||
        !read_data(file, &tx->timestamp, sizeof(tx->timestamp)) ||
        !read_data(file, &tx->is_reward, sizeof(tx->is_reward))) {
        free(tx);
        return NULL;
    }

    if (memchr(tx->sender, '\0', ADDRESS_LENGTH) == NULL ||
        memchr(tx->receiver, '\0', ADDRESS_LENGTH) == NULL ||
        (tx->is_reward != 0 && tx->is_reward != 1)) {
        free(tx);
        return NULL;
    }

    tx->next = NULL;
    return tx;
}

static int save_block(FILE *file, const Block *block)
{
    if (block == NULL) {
        return 0;
    }

    size_t transaction_count = 0;

    for (const Transaction *tx = block->transactions;
         tx != NULL;
         tx = tx->next) {
        if (transaction_count >= MAX_TRANSACTIONS) {
            return 0;
        }
        transaction_count++;
    }

    if (!write_data(file, &block->index, sizeof(block->index)) ||
        !write_data(file, &block->timestamp, sizeof(block->timestamp)) ||
        !write_data(file, block->prev_hash, HASH_STR_LEN) ||
        !write_data(file, block->merkle_root, HASH_STR_LEN) ||
        !write_data(file, &block->nonce, sizeof(block->nonce)) ||
        !write_data(file, &block->difficulty, sizeof(block->difficulty)) ||
        !write_data(file, block->hash, HASH_STR_LEN) ||
        !write_data(file, &transaction_count, sizeof(transaction_count))) {
        return 0;
    }

    for (const Transaction *tx = block->transactions;
         tx != NULL;
         tx = tx->next) {
        if (!save_transaction(file, tx)) {
            return 0;
        }
    }

    return 1;
}

static Block *load_block(FILE *file)
{
    Block *block = calloc(1, sizeof(Block));

    if (block == NULL) {
        return NULL;
    }

    size_t transaction_count = 0;

    if (!read_data(file, &block->index, sizeof(block->index)) ||
        !read_data(file, &block->timestamp, sizeof(block->timestamp)) ||
        !read_data(file, block->prev_hash, HASH_STR_LEN) ||
        !read_data(file, block->merkle_root, HASH_STR_LEN) ||
        !read_data(file, &block->nonce, sizeof(block->nonce)) ||
        !read_data(file, &block->difficulty, sizeof(block->difficulty)) ||
        !read_data(file, block->hash, HASH_STR_LEN) ||
        !read_data(file, &transaction_count, sizeof(transaction_count))) {
        free(block);
        return NULL;
    }

    if (block->prev_hash[HASH_HEX_LEN] != '\0' ||
        block->merkle_root[HASH_HEX_LEN] != '\0' ||
        block->hash[HASH_HEX_LEN] != '\0' ||
        transaction_count > MAX_TRANSACTIONS) {
        free(block);
        return NULL;
    }

    Transaction **current = &block->transactions;

    for (size_t i = 0; i < transaction_count; i++) {
        Transaction *tx = load_transaction(file);

        if (tx == NULL) {
            destroyMempool(&block->transactions);
            free(block);
            return NULL;
        }

        *current = tx;
        current = &tx->next;
    }

    block->prev = NULL;
    block->next = NULL;

    return block;
}

int ledger_save(const Blockchain *chain, const char *filename)
{
    if (chain == NULL || filename == NULL ||
        chain->head == NULL || chain->tail == NULL) {
        return 0;
    }

    ChainValidationReport report;

    if (!validateChain(chain, &report)) {
        return 0;
    }

    size_t block_count = 0;

    for (const Block *block = chain->head;
         block != NULL;
         block = block->next) {
        if (block_count >= MAX_BLOCKS) {
            return 0;
        }
        block_count++;
    }

    if (block_count != chain->length) {
        return 0;
    }

    FILE *file = fopen(filename, "wb");

    if (file == NULL) {
        return 0;
    }

    int success =
        write_data(file, LEDGER_MAGIC, 8) &&
        write_data(file, &block_count, sizeof(block_count));

    for (const Block *block = chain->head;
         success && block != NULL;
         block = block->next) {
        success = save_block(file, block);
    }

    if (fclose(file) != 0) {
        success = 0;
    }

    return success;
}

Blockchain *ledger_load(const char *filename)
{
    if (filename == NULL) {
        return NULL;
    }

    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        return NULL;
    }

    char magic[8];
    size_t block_count = 0;

    if (!read_data(file, magic, sizeof(magic)) ||
        memcmp(magic, LEDGER_MAGIC, sizeof(magic)) != 0 ||
        !read_data(file, &block_count, sizeof(block_count)) ||
        block_count == 0 || block_count > MAX_BLOCKS) {
        fclose(file);
        return NULL;
    }

    Blockchain *chain = calloc(1, sizeof(Blockchain));

    if (chain == NULL) {
        fclose(file);
        return NULL;
    }

    int success = 1;

    for (size_t i = 0; i < block_count; i++) {
        Block *block = load_block(file);

        if (block == NULL) {
            success = 0;
            break;
        }

        if (!blockchain_append_loaded_block(chain, block)) {
            destroyMempool(&block->transactions);
            free(block);
            success = 0;
            break;
        }
    }

    if (success) {
        int extra = fgetc(file);
        if (extra != EOF || ferror(file)) {
            success = 0;
        }
    }

    fclose(file);

    if (success) {
        ChainValidationReport report;
        success = validateChain(chain, &report);
    }

    if (!success) {
        freeBlockchain(chain);
        free(chain);
        return NULL;
    }

    return chain;
}

