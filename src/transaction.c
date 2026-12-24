
#include "../include/transaction.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>

/* 1. Create a new transaction */
Transaction *createTransaction(
    int id,
    const char *sender,
    const char *receiver,
    int64_t amount
) {
    if (sender == NULL || receiver == NULL ||
        sender[0] == '\0' || receiver[0] == '\0' ||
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


/* 2. Add a transaction to the Mempool */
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

    Transaction *current = *head;

    while (current != NULL) {

        /* Avoid adding the same node twice */
        if (current == newTransaction) {
            return 0;
        }

        /* Avoid duplicate transaction IDs */
        if (current->tx_id == newTransaction->tx_id) {
            return 0;
        }

        current = current->next;
    }

    /* If the Mempool is empty */
    if (*head == NULL) {
        *head = newTransaction;
        return 1;
    }

    /* Find the last node */
    current = *head;

    while (current->next != NULL) {
        current = current->next;
    }

    /* Add the new transaction */
    current->next = newTransaction;

    return 1;
}


/* 3. Display all transactions in the Mempool */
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


/* 4. Detach selected transactions without freeing them */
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

    /* Step 1: Check that all IDs exist and are unique */
    for (size_t i = 0; i < count; i++) {

        Transaction *current = *mempool;

        while (current != NULL &&
               current->tx_id != tx_ids[i]) {
            current = current->next;
        }

        /* ID not found */
        if (current == NULL) {
            return 0;
        }

        /* Check duplicate IDs */
        for (size_t j = 0; j < i; j++) {
            if (tx_ids[i] == tx_ids[j]) {
                return 0;
            }
        }
    }

    /* Step 2: Detach the selected transactions */
    Transaction *resultHead = NULL;
    Transaction *resultTail = NULL;

    for (size_t i = 0; i < count; i++) {

        Transaction **current = mempool;

        while (*current != NULL &&
               (*current)->tx_id != tx_ids[i]) {
            current = &((*current)->next);
        }

        Transaction *selected = *current;

        /* Remove the node from the Mempool */
        *current = selected->next;

        /* Separate the selected node */
        selected->next = NULL;

        /* Add it to the detached list */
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


/* 5. Free all transactions in the Mempool */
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
