
#include "transaction.h"
#include "blockchain.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        printf("FAILED: %s (line %d)\n", #condition, __LINE__); \
        return 1; \
    } \
} while (0)

int main(void)
{
    Blockchain chain;
    Transaction *mempool = NULL;
    Transaction *detached = NULL;
    Transaction *list = NULL;

    /* 1. Initialize blockchain */
    CHECK(initBlockchain(&chain, 1) == 1);

    /* 2. Create and confirm a reward */
    Transaction *reward =
        createRewardTransaction(1, "NETWORK", "Alice", 1000);

    CHECK(reward != NULL);
    CHECK(appendBlock(&chain, reward, 1) == 1);

    /* 3. Test transaction creation */
    Transaction *tx =
        createTransaction(2, "Alice", "Bob", 200);

    CHECK(tx != NULL);
    CHECK(createTransaction(3, "Alice", "Bob", 0) == NULL);
    CHECK(createTransaction(4, "Alice|Bob", "Charlie", 10) == NULL);

    /* 4. Test adding a transaction to Mempool */
    CHECK(addTransaction(&mempool, tx) == 1);

    Transaction *duplicate =
        createTransaction(2, "Alice", "Charlie", 50);

    CHECK(duplicate != NULL);
    CHECK(addTransaction(&mempool, duplicate) == 0);
    destroyMempool(&duplicate);

    /* 5. Test balance calculation */
    int64_t balance = 0;

    CHECK(getBalance(&chain, mempool, "Alice", &balance) == 1);
    CHECK(balance == 800);

    CHECK(hasSufficientBalance(&chain, mempool, "Alice", 800) == 1);
    CHECK(hasSufficientBalance(&chain, mempool, "Alice", 801) == 0);

    /* 6. Test serialization */
    char buffer[256];

    Transaction *serialized =
        createTransaction(3, "Alice", "Bob", 25);

    CHECK(serialized != NULL);
    CHECK(serializeTransaction(serialized, buffer, sizeof(buffer)) == 1);
    CHECK(strncmp(buffer, "3|Alice|Bob|25|", 14) == 0);

    destroyMempool(&serialized);

    /* 7. Test detachTransactions */
    Transaction *a = createTransaction(10, "A", "B", 10);
    Transaction *b = createTransaction(11, "A", "B", 20);
    Transaction *c = createTransaction(12, "A", "B", 30);

    CHECK(a != NULL && b != NULL && c != NULL);
    CHECK(addTransaction(&list, a) == 1);
    CHECK(addTransaction(&list, b) == 1);
    CHECK(addTransaction(&list, c) == 1);

    int ids[] = {11};

    CHECK(detachTransactions(&list, ids, 1, &detached) == 1);
    CHECK(detached == b);
    CHECK(detached->next == NULL);
    CHECK(list == a && list->next == c);

    destroyMempool(&list);
    destroyMempool(&detached);

    /* 8. Test Mempool transfer to Blockchain */
    CHECK(appendMempoolToBlock(&chain, &mempool, 1) == 1);
    CHECK(mempool == NULL);

    CHECK(getBalance(&chain, NULL, "Alice", &balance) == 1);
    CHECK(balance == 800);

    /* 9. Test empty Mempool rejection */
    CHECK(appendMempoolToBlock(&chain, &mempool, 1) == 0);

    freeBlockchain(&chain);

    printf("All transaction tests passed!\n");
    return 0;
}
