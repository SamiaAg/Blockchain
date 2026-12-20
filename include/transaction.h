#ifndef TRANSACTION_H
#define TRANSACTION_H

#define ADDRESS_LENGTH 50

typedef struct Transaction {
    int tx_id;
    char sender[ADDRESS_LENGTH];
    char receiver[ADDRESS_LENGTH];
    double amount;
    long timestamp;
    struct Transaction *next;
} Transaction;

#endif
