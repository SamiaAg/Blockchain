
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <stdint.h>
#include <stddef.h>

#define ADDRESS_LENGTH 50

typedef struct Transaction {
    int tx_id;
    char sender[ADDRESS_LENGTH];
    char receiver[ADDRESS_LENGTH];
    int64_t amount;
    int64_t timestamp;
    int is_reward;
    struct Transaction *next;
} Transaction;

/* Creation of a normal transaction */
Transaction *createTransaction(
    int id,
    const char *sender,
    const char *receiver,
    int64_t amount
);

/* Creation of a reward transaction */
Transaction *createRewardTransaction(
    int id,
    const char *sender,
    const char *receiver,
    int64_t amount
);

/* Addition to Mempool */
int addTransaction(
    Transaction **head,
    Transaction *newTransaction
);

/* Display transactions */
void displayTransactions(const Transaction *head);

/* Detach selected transactions without freeing them */
int detachTransactions(
    Transaction **mempool,
    const int tx_ids[],
    size_t count,
    Transaction **detached
);

/* Serialize a transaction for hashing */
int serializeTransaction(
    const Transaction *t,
    char *buffer,
    size_t bufferSize
);

/* Free transactions */
void destroyMempool(Transaction **head);

#endif
