
#include "transaction.h"
#include "blockchain.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>
#include <limits.h>

/* Internal creation helper */
static Transaction *createTransactionInternal(
    int id,
    const char *sender,
    const char *receiver,
    int64_t amount,
    int is_reward
) {
    if (sender == NULL || receiver == NULL ||
        sender[0] == '\0' || receiver[0] == '\0' ||
        strlen(sender) >= ADDRESS_LENGTH ||
        strlen(receiver) >= ADDRESS_LENGTH ||
        strchr(sender, '|') != NULL ||
        strchr(receiver, '|') != NULL ||
        id < 0 || amount <= 0 ||
        (is_reward != 0 && is_reward != 1)) {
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
    t->is_reward = is_reward;
    t->next = NULL;

    return t;
}

/* Normal transaction */
Transaction *createTransaction(
    int id,
    const char *sender,
    const char *receiver,
    int64_t amount
) {
    return createTransactionInternal(
        id, sender, receiver, amount, 0
    );
}

/* Reward transaction */
Transaction *createRewardTransaction(
    int id,
    const char *sender,
    const char *receiver,
    int64_t amount
) {
    return createTransactionInternal(
        id, sender, receiver, amount, 1
    );
}

/* Add a transaction to Mempool */
int addTransaction(
    Transaction **head,
    Transaction *newTransaction
) {
    if (head == NULL || newTransaction == NULL ||
        newTransaction->next != NULL) {
        return 0;
    }

    Transaction *current = *head;

    while (current != NULL) {
        if (current == newTransaction ||
            current->tx_id == newTransaction->tx_id) {
            return 0;
        }

        current = current->next;
    }

    if (*head == NULL) {
        *head = newTransaction;
        return 1;
    }

    current = *head;

    while (current->next != NULL) {
        current = current->next;
    }

    current->next = newTransaction;
    return 1;
}

/* Safe balance addition */
static int addAmount(int64_t *balance, int64_t amount) {
    if (amount <= 0 || *balance > INT64_MAX - amount) {
        return 0;
    }

    *balance += amount;
    return 1;
}

/* Safe balance subtraction */
static int subtractAmount(int64_t *balance, int64_t amount) {
    if (amount <= 0 || *balance < INT64_MIN + amount) {
        return 0;
    }

    *balance -= amount;
    return 1;
}

/*
 * Calculate confirmed balance from Blockchain,
 * then subtract pending outgoing normal transactions.
 *
 * Pending incoming transactions are NOT counted.
 */
int getBalance(
    const struct Blockchain *chain,
    const Transaction *mempool,
    const char *address,
    int64_t *balance
) {
    if (chain == NULL || address == NULL ||
        address[0] == '\0' || balance == NULL ||
        strlen(address) >= ADDRESS_LENGTH) {
        return 0;
    }

    *balance = 0;

    /* Confirmed transactions in blocks */
    for (const Block *block = chain->head;
         block != NULL;
         block = block->next) {

        for (const Transaction *tx = block->transactions;
             tx != NULL;
             tx = tx->next) {

            if (tx->amount <= 0) {
                return 0;
            }

            /* Receiver receives the amount */
            if (strcmp(tx->receiver, address) == 0) {
                if (!addAmount(balance, tx->amount)) {
                    return 0;
                }
            }

            /* Normal sender pays the amount */
            if (!isRewardTransaction(tx) &&
                strcmp(tx->sender, address) == 0) {

                if (!subtractAmount(balance, tx->amount)) {
                    return 0;
                }
            }
        }
    }

    /* Pending outgoing transactions */
    for (const Transaction *tx = mempool;
         tx != NULL;
         tx = tx->next) {

        if (tx->amount <= 0) {
            return 0;
        }

        if (!isRewardTransaction(tx) &&
            strcmp(tx->sender, address) == 0) {

            if (!subtractAmount(balance, tx->amount)) {
                return 0;
            }
        }
    }

    return 1;
}

/* Check whether a sender has enough available funds */
int hasSufficientBalance(
    const struct Blockchain *chain,
    const Transaction *mempool,
    const char *sender,
    int64_t amount
) {
    if (chain == NULL || sender == NULL ||
        sender[0] == '\0' || amount <= 0) {
        return 0;
    }

    int64_t balance;

    if (!getBalance(chain, mempool, sender, &balance)) {
        return 0;
    }

    return balance >= amount;
}

/*
 * Validate balance before adding a normal transaction.
 * Reward transactions are exempt from normal balance checks.
 */
int addTransactionWithBalance(
    const struct Blockchain *chain,
    Transaction **head,
    Transaction *newTransaction
) {
    if (head == NULL || newTransaction == NULL) {
        return 0;
    }

    if (!isRewardTransaction(newTransaction)) {
        if (!hasSufficientBalance(
                chain,
                *head,
                newTransaction->sender,
                newTransaction->amount)) {
            return 0;
        }
    }

    return addTransaction(head, newTransaction);
}

/* Display Mempool */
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
        printf("Amount: %" PRId64 "\n", current->amount);
        printf("Timestamp: %" PRId64 "\n", current->timestamp);
        printf("Reward: %s\n",
               current->is_reward ? "Yes" : "No");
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

    /* Check that all IDs exist and are unique */
    for (size_t i = 0; i < count; i++) {
        Transaction *current = *mempool;

        while (current != NULL &&
               current->tx_id != tx_ids[i]) {
            current = current->next;
        }

        if (current == NULL) {
            return 0;
        }

        for (size_t j = 0; j < i; j++) {
            if (tx_ids[i] == tx_ids[j]) {
                return 0;
            }
        }
    }

    Transaction *resultHead = NULL;
    Transaction *resultTail = NULL;

    for (size_t i = 0; i < count; i++) {
        Transaction **current = mempool;

        while (*current != NULL &&
               (*current)->tx_id != tx_ids[i]) {
            current = &((*current)->next);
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

/*
 * Transfer the complete Mempool list to a new block.
 *
 * Success: Blockchain owns the transactions.
 * Failure: Mempool keeps ownership.
 */
int appendMempoolToBlock(
    struct Blockchain *chain,
    Transaction **mempool,
    int difficulty
) {
    if (chain == NULL || mempool == NULL ||
        *mempool == NULL) {
        return 0;
    }

    if (appendBlock(chain, *mempool, difficulty)) {
        /* Do not free the transactions.
           Blockchain now owns them. */
        *mempool = NULL;
        return 1;
    }

    /* On failure, Mempool remains unchanged. */
    return 0;
}

/* Serialize a transaction */
int serializeTransaction(
    const Transaction *t,
    char *buffer,
    size_t bufferSize
) {
    if (t == NULL || buffer == NULL || bufferSize == 0 ||
        (t->is_reward != 0 && t->is_reward != 1)) {
        return 0;
    }

    int written = snprintf(
        buffer,
        bufferSize,
        "%d|%s|%s|%" PRId64 "|%" PRId64 "|%d",
        t->tx_id,
        t->sender,
        t->receiver,
        t->amount,
        t->timestamp,
        t->is_reward
    );

    if (written < 0 || (size_t)written >= bufferSize) {
        return 0;
    }

    return 1;
}

/* Free a linked list of transactions */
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

