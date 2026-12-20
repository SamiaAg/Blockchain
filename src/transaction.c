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
void addTransaction(Transaction **head, Transaction *newTransaction) {
    if (head == NULL || newTransaction == NULL) {
        return;
    }

    if (*head == NULL) {
        *head = newTransaction;
        return;
    }

    Transaction *current = *head;

    while (current->next != NULL) {
        current = current->next;
    }

    current->next = newTransaction;
}
