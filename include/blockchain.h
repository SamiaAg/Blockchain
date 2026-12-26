#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include <stddef.h>
#include <stdint.h>
#include "transaction.h"
#include "merkle.h"

#define HASH_HEX_LEN 64
#define HASH_STR_LEN 65
#define BLOCK_MIN_DIFFICULTY 1
#define BLOCK_MAX_DIFFICULTY 5

typedef struct Block {
    uint64_t index;
    int64_t timestamp;
    char prev_hash[HASH_STR_LEN];
    char merkle_root[HASH_STR_LEN];
    uint64_t nonce;
    int difficulty;
    char hash[HASH_STR_LEN];
    Transaction *transactions;
    struct Block *prev;
    struct Block *next;
} Block;

typedef struct Blockchain {
    Block *head;
    Block *tail;
    size_t length;
    int default_difficulty;
} Blockchain;

typedef enum ChainValidationStatus {
    CHAIN_VALID = 0,
    CHAIN_ERR_NULL,
    CHAIN_ERR_GENESIS_PREV_HASH,
    CHAIN_ERR_PREV_HASH_MISMATCH,
    CHAIN_ERR_MERKLE_MISMATCH,
    CHAIN_ERR_BLOCK_HASH_MISMATCH,
    CHAIN_ERR_POW_INVALID
} ChainValidationStatus;

typedef struct ChainValidationReport {
    ChainValidationStatus status;
    size_t failed_index;
    char reason[128];
} ChainValidationReport;

int initBlockchain(Blockchain *chain, int difficulty);
void freeBlockchain(Blockchain *chain);

Block *createGenesisBlock(int difficulty);
int computeBlockMerkleRoot(const Transaction *tx_head, char out_root[HASH_STR_LEN]);
int computeBlockHash(const Block *block, char out_hash[HASH_STR_LEN]);
int meetsDifficulty(const char hash[HASH_STR_LEN], int difficulty);
int mineBlock(Block *block, int difficulty);
int appendBlock(Blockchain *chain, Transaction *transactions, int difficulty);

int blockchain_append_loaded_block(Blockchain *chain, Block *block);

int validateChain(const Blockchain *chain, ChainValidationReport *report);
int isRewardTransaction(const Transaction *tx);

#endif
