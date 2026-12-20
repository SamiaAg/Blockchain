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
void displayTransactions(Transaction *head) {
    Transaction *current = head;

    if (current == NULL) {
        printf("Mempool is empty.\n");
        return;
    }

    while (current != NULL) {
        printf("Transaction ID: %d\n", current->tx_id);
        printf("Sender: %s\n", current->sender);
        printf("Receiver: %s\n", current->receiver);
        printf("Amount: %.2f\n", current->amount);
        printf("Timestamp: %ld\n", current->timestamp);

        printf("----------------------\n");

        current = current->next;
    }
}
void destroyMempool(Transaction **head) {
    Transaction *current = *head;

    while (current != NULL) {
        Transaction *temp = current;
        current = current->next;
        free(temp);
    }

    *head = NULL;
}
