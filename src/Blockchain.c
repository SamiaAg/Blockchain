#include "blockchain.h"
#include "merkle_sha256.h"
#include "sha256.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void digestToHex(const uint8_t digest[32], char out_hex[HASH_STR_LEN]) {
    static const char HEX[] = "0123456789abcdef";
    for (size_t i = 0; i < 32; i++) {
        out_hex[i * 2]     = HEX[(digest[i] >> 4) & 0x0F];
        out_hex[i * 2 + 1] = HEX[digest[i] & 0x0F];
    }
    out_hex[HASH_HEX_LEN] = '\0';
}

static size_t countTransactions(const Transaction *head) {
    size_t count = 0;
    for (const Transaction *cur = head; cur != NULL; cur = cur->next) {
        count++;
    }
    return count;
}

static int computeTxLeafHash(const Transaction *tx, char out_hex[HASH_STR_LEN]) {
    char serialized[1024];
    if (!serializeTransaction(tx, serialized, sizeof(serialized))) {
        return 0;
    }
    uint8_t digest[32];
    sha256((const uint8_t *)serialized, strlen(serialized), digest);
    digestToHex(digest, out_hex);
    return 1;
}

static void setReport(ChainValidationReport *report, ChainValidationStatus status,
                      size_t idx, const char *reason) {
    if (report == NULL) {
        return;
    }
    report->status = status;
    report->failed_index = idx;
    snprintf(report->reason, sizeof(report->reason), "%s", reason);
}

int isRewardTransaction(const Transaction *tx) {
    if (tx == NULL) {
        return 0;
    }
    return tx->is_reward != 0;
}

int meetsDifficulty(const char hash[HASH_STR_LEN], int difficulty) {
    if (hash == NULL || difficulty < BLOCK_MIN_DIFFICULTY || difficulty > BLOCK_MAX_DIFFICULTY) {
        return 0;
    }
    if (strlen(hash) != HASH_HEX_LEN) {
        return 0;
    }
    for (int i = 0; i < difficulty; i++) {
        if (hash[i] != '0') {
            return 0;
        }
    }
    return 1;
}

int computeBlockMerkleRoot(const Transaction *tx_head, char out_root[HASH_STR_LEN]) {
    if (out_root == NULL) {
        return 0;
    }

    size_t count = countTransactions(tx_head);
    if (count == 0) {
        uint8_t digest[32];
        sha256((const uint8_t *)"", 0, digest);
        digestToHex(digest, out_root);
        return 1;
    }

    const char **leaves = calloc(count, sizeof(char *));
    char (*leaf_bufs)[HASH_STR_LEN] = calloc(count, sizeof(*leaf_bufs));
    if (leaves == NULL || leaf_bufs == NULL) {
        free(leaves);
        free(leaf_bufs);
        return 0;
    }

    const Transaction *cur = tx_head;
    for (size_t i = 0; i < count; i++) {
        if (!computeTxLeafHash(cur, leaf_bufs[i])) {
            free(leaves);
            free(leaf_bufs);
            return 0;
        }
        leaves[i] = leaf_bufs[i];
        cur = cur->next;
    }

    MerkleNode *tree = buildMerkleTree(leaves, count, merkleSha256);
    free(leaves);
    free(leaf_bufs);

    if (tree == NULL) {
        return 0;
    }

    memcpy(out_root, tree->hash, HASH_STR_LEN);
    freeMerkleTree(tree);
    return 1;
}

int computeBlockHash(const Block *block, char out_hash[HASH_STR_LEN]) {
    if (block == NULL || out_hash == NULL) {
        return 0;
    }

    char payload[1024];
    int written = snprintf(
        payload,
        sizeof(payload),
        "%" PRIu64 "|%" PRId64 "|%s|%s|%" PRIu64 "|%d",
        block->index,
        block->timestamp,
        block->prev_hash,
        block->merkle_root,
        block->nonce,
        block->difficulty
    );
    if (written < 0 || (size_t)written >= sizeof(payload)) {
        return 0;
    }

    uint8_t digest[32];
    sha256((const uint8_t *)payload, strlen(payload), digest);
    digestToHex(digest, out_hash);
    return 1;
}

int mineBlock(Block *block, int difficulty) {
    if (block == NULL || difficulty < BLOCK_MIN_DIFFICULTY || difficulty > BLOCK_MAX_DIFFICULTY) {
        return 0;
    }

    block->difficulty = difficulty;
    block->nonce = 0;

    while (1) {
        if (!computeBlockHash(block, block->hash)) {
            return 0;
        }
        if (meetsDifficulty(block->hash, block->difficulty)) {
            return 1;
        }
        if (block->nonce == UINT64_MAX) {
            return 0;
        }
        block->nonce++;
    }
}

Block *createGenesisBlock(int difficulty) {
    if (difficulty < BLOCK_MIN_DIFFICULTY || difficulty > BLOCK_MAX_DIFFICULTY) {
        return NULL;
    }

    Block *genesis = calloc(1, sizeof(Block));
    if (genesis == NULL) {
        return NULL;
    }

    genesis->index = 0;
    genesis->timestamp = (int64_t)time(NULL);
    memset(genesis->prev_hash, '0', HASH_HEX_LEN);
    genesis->prev_hash[HASH_HEX_LEN] = '\0';
    genesis->transactions = NULL;

    if (!computeBlockMerkleRoot(NULL, genesis->merkle_root)) {
        free(genesis);
        return NULL;
    }

    if (!mineBlock(genesis, difficulty)) {
        free(genesis);
        return NULL;
    }

    return genesis;
}

int initBlockchain(Blockchain *chain, int difficulty) {
    if (chain == NULL || difficulty < BLOCK_MIN_DIFFICULTY || difficulty > BLOCK_MAX_DIFFICULTY) {
        return 0;
    }

    Block *genesis = createGenesisBlock(difficulty);
    if (genesis == NULL) {
        return 0;
    }

    chain->head = genesis;
    chain->tail = genesis;
    chain->length = 1;
    chain->default_difficulty = difficulty;
    return 1;
}

int appendBlock(Blockchain *chain, Transaction *transactions, int difficulty) {
    if (chain == NULL || chain->tail == NULL) {
        return 0;
    }
    if (difficulty < BLOCK_MIN_DIFFICULTY || difficulty > BLOCK_MAX_DIFFICULTY) {
        return 0;
    }

    Block *block = calloc(1, sizeof(Block));
    if (block == NULL) {
        return 0;
    }

    block->index = chain->tail->index + 1;
    block->timestamp = (int64_t)time(NULL);
    memcpy(block->prev_hash, chain->tail->hash, HASH_STR_LEN);
    block->transactions = transactions;

    if (!computeBlockMerkleRoot(transactions, block->merkle_root)) {
        free(block);
        return 0;
    }

    if (!mineBlock(block, difficulty)) {
        free(block);
        return 0;
    }

    block->prev = chain->tail;
    block->next = NULL;
    chain->tail->next = block;
    chain->tail = block;
    chain->length++;
    return 1;
}

int blockchain_append_loaded_block(Blockchain *chain, Block *block) {
    if (chain == NULL || block == NULL) {
        return 0;
    }
    if (block->prev != NULL || block->next != NULL) {
        return 0;
    }

    if (chain->head == NULL) {
        if (block->index != 0) {
            return 0;
        }
        chain->head = block;
        chain->tail = block;
        chain->length = 1;
        if (block->difficulty >= BLOCK_MIN_DIFFICULTY &&
            block->difficulty <= BLOCK_MAX_DIFFICULTY) {
            chain->default_difficulty = block->difficulty;
        }
        return 1;
    }

    if (chain->tail == NULL) {
        return 0;
    }
    if (block->index != chain->tail->index + 1) {
        return 0;
    }
    if (strcmp(block->prev_hash, chain->tail->hash) != 0) {
        return 0;
    }

    block->prev = chain->tail;
    block->next = NULL;
    chain->tail->next = block;
    chain->tail = block;
    chain->length++;
    return 1;
}

int validateChain(const Blockchain *chain, ChainValidationReport *report) {
    if (chain == NULL || chain->head == NULL) {
        setReport(report, CHAIN_ERR_NULL, 0, "Blockchain vide ou NULL");
        return 0;
    }

    char expected_genesis_prev[HASH_STR_LEN];
    memset(expected_genesis_prev, '0', HASH_HEX_LEN);
    expected_genesis_prev[HASH_HEX_LEN] = '\0';

    size_t idx = 0;
    const Block *prev = NULL;

    for (const Block *cur = chain->head; cur != NULL; cur = cur->next, idx++) {
        if (cur->index != idx) {
            setReport(report, CHAIN_ERR_BLOCK_HASH_MISMATCH, idx, "Index de bloc incoherent");
            return 0;
        }

        if (prev == NULL) {
            if (strcmp(cur->prev_hash, expected_genesis_prev) != 0) {
                setReport(report, CHAIN_ERR_GENESIS_PREV_HASH, idx, "prev_hash du Genesis invalide");
                return 0;
            }
        } else if (strcmp(cur->prev_hash, prev->hash) != 0) {
            setReport(report, CHAIN_ERR_PREV_HASH_MISMATCH, idx, "Lien prev_hash casse");
            return 0;
        }

        char expected_merkle[HASH_STR_LEN];
        if (!computeBlockMerkleRoot(cur->transactions, expected_merkle) ||
            strcmp(cur->merkle_root, expected_merkle) != 0) {
            setReport(report, CHAIN_ERR_MERKLE_MISMATCH, idx, "Merkle root invalide (transactions alterees)");
            return 0;
        }

        char expected_hash[HASH_STR_LEN];
        if (!computeBlockHash(cur, expected_hash) ||
            strcmp(cur->hash, expected_hash) != 0) {
            setReport(report, CHAIN_ERR_BLOCK_HASH_MISMATCH, idx, "Hash de bloc invalide");
            return 0;
        }

        if (!meetsDifficulty(cur->hash, cur->difficulty)) {
            setReport(report, CHAIN_ERR_POW_INVALID, idx, "Cible Proof of Work non respectee");
            return 0;
        }

        prev = cur;
    }

    setReport(report, CHAIN_VALID, 0, "Chaine valide");
    return 1;
}

void freeBlockchain(Blockchain *chain) {
    if (chain == NULL) {
        return;
    }

    Block *cur = chain->head;
    while (cur != NULL) {
        Block *next = cur->next;
        if (cur->transactions != NULL) {
            destroyMempool(&cur->transactions);
        }
        free(cur);
        cur = next;
    }

    chain->head = NULL;
    chain->tail = NULL;
    chain->length = 0;
}
