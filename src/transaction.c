#include "../include/transaction.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
Transaction *createTransaction(int id, const char *sender,
                               const char *receiver, double amount) {
    Transaction *t = malloc(sizeof(Transaction));

    if (t == NULL) {
        return NULL;
    }

    t->tx_id = id;
    strcpy(t->sender, sender);
    strcpy(t->receiver, receiver);
    t->amount = amount;
    t->timestamp = time(NULL);
    t->next = NULL;

    return t;
}
