
#include "../include/transaction.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>

/* Creation of a transaction */
Transaction *createTransaction(
    int id,
    const char *sender,
    const char *receiver,
    int64_t amount
) {
    if (sender == NULL || receiver == NULL ||
        strlen(sender) >= ADDRESS_LENGTH ||
        strlen(receiver) >= ADDRESS_LENGTH ||
        amount <= 0) {
        return NULL;
    }

    Transaction *t = malloc(sizeof(Transaction));

    if (t == NULL) {
        return NULL;
    }

    t->tx_id = id;

    strcpy(t->sender, sender);
    strcpy(t->receiver, receiver);

    t->amount = amount;
    t->timestamp = (int64_t)time(NULL);

    t->next = NULL;

    return t;
}

/* Add a transaction to the Mempool */
int addTransaction(
    Transaction **head,
    Transaction *newTransaction
) {
    if (head == NULL || newTransaction == NULL) {
        return 0;
    }

    if (newTransaction->next != NULL) {
        return 0;
    }

    if (*head == NULL) {
        *head = newTransaction;
        return 1;
    }

    Transaction *current = *head;

    while (current->next != NULL) {
        current = current->next;
    }

    current->next = newTransaction;

    return 1;
}

/* Display all transactions */
void displayTransactions(const Transaction *head) {

    if (head == NULL) {
        printf("Mempool is empty.\n");
        return;
    }

    const Transaction *current = head;

    while (current != NULL) {

        printf("Transaction ID: %d\n", current->tx_id);
        printf("Sender: %s\n", current->sender);
        printf("Receiver: %s\n", current->receiver);
        printf("Amount: %" PRId64 " centimes\n", current->amount);
        printf("Timestamp: %" PRId64 "\n", current->timestamp);

        printf("----------------------\n");

        current = current->next;
    }
}

/* Detach selected transactions without freeing them */
int detachTransactions(
    Transaction **mempool,
    const int tx_ids[],
    size_t count,
    Transaction **detached
) {
    if (mempool == NULL || detached == NULL ||
        (count > 0 && tx_ids == NULL)) {
        return 0;
    }

    *detached = NULL;

    if (count == 0) {
        return 1;
    }

    Transaction *resultHead = NULL;
    Transaction *resultTail = NULL;

    for (size_t i = 0; i < count; i++) {

        Transaction **current = mempool;

        while (*current != NULL &&
               (*current)->tx_id != tx_ids[i]) {
            current = &((*current)->next);
        }

        if (*current == NULL) {
            /* Restore nothing: validate IDs before detaching in final version */
            return 0;
        }

        Transaction *selected = *current;

        *current = selected->next;
        selected->next = NULL;

        if (resultHead == NULL) {
            resultHead = selected;
            resultTail = selected;
        } else {
            resultTail->next = selected;
            resultTail = selected;
        }
    }

    *detached = resultHead;

    return 1;
}

/* Free all transactions in the Mempool */
void destroyMempool(Transaction **head) {

    if (head == NULL) {
        return;
    }

    Transaction *current = *head;

    while (current != NULL) {

        Transaction *temp = current;

        current = current->next;

        free(temp);
    }

    *head = NULL;
}
