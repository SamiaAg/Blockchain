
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
    struct Transaction *next;
} Transaction;

/* Creation */
Transaction *createTransaction(
    int id,
    const char *sender,
    const char *receiver,
    int64_t amount
);

/* Addition */
int addTransaction(
    Transaction **head,
    Transaction *newTransaction
);

/* Display */
void displayTransactions(const Transaction *head);

/* Detachment */
int detachTransactions(
    Transaction **mempool,
    const int tx_ids[],
    size_t count,
    Transaction **detached
);

/* Memory release */
void destroyMempool(Transaction **head);

#endif
