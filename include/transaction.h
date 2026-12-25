
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <stdint.h>
#include <stddef.h>

#define ADDRESS_LENGTH 50

struct Blockchain;

typedef struct Transaction {
    int tx_id;
    char sender[ADDRESS_LENGTH];
    char receiver[ADDRESS_LENGTH];
    int64_t amount;
    int64_t timestamp;
    int is_reward;
    struct Transaction *next;
} Transaction;

/* Creation */
Transaction *createTransaction(
    int id,
    const char *sender,
    const char *receiver,
    int64_t amount
);

Transaction *createRewardTransaction(
    int id,
    const char *sender,
    const char *receiver,
    int64_t amount
);

/* Mempool */
int addTransaction(
    Transaction **head,
    Transaction *newTransaction
);

int addTransactionWithBalance(
    const struct Blockchain *chain,
    Transaction **head,
    Transaction *newTransaction
);

void displayTransactions(const Transaction *head);

int detachTransactions(
    Transaction **mempool,
    const int tx_ids[],
    size_t count,
    Transaction **detached
);

/* Balance and validation */
int getBalance(
    const struct Blockchain *chain,
    const Transaction *mempool,
    const char *address,
    int64_t *balance
);

int hasSufficientBalance(
    const struct Blockchain *chain,
    const Transaction *mempool,
    const char *sender,
    int64_t amount
);

/* Blockchain integration */
int appendMempoolToBlock(
    struct Blockchain *chain,
    Transaction **mempool,
    int difficulty
);

/* Serialization and memory */
int serializeTransaction(
    const Transaction *t,
    char *buffer,
    size_t bufferSize
);

void destroyMempool(Transaction **head);

#endif

