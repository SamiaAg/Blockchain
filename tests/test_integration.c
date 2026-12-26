#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "blockchain.h"
#include "transaction.h"
#include "ledger.h"

int main(void)
{
    Blockchain chain = {0};
    Blockchain *loaded = NULL;
    ChainValidationReport report;

    Transaction *mempool = NULL;
    Transaction *detached = NULL;

    Transaction *tx1 = NULL;
    Transaction *tx2 = NULL;
    Transaction *loaded_tx = NULL;

    const int tx_ids[] = {1, 2};

    if (!initBlockchain(&chain, 1))
        goto error;

    tx1 = createTransaction(1, "Alice", "Bob", 100);
    tx2 = createTransaction(2, "Sara", "Ali", 200);

    if (tx1 == NULL || tx2 == NULL)
        goto error;

    if (!addTransaction(&mempool, tx1))
        goto error;

    tx1 = NULL;

    if (!addTransaction(&mempool, tx2))
        goto error;

    tx2 = NULL;

    if (!detachTransactions(&mempool, tx_ids, 2, &detached))
        goto error;

    if (!appendBlock(&chain, detached, 1))
        goto error;

    detached = NULL;

    if (!validateChain(&chain, &report))
        goto error;

    if (!ledger_save(&chain, "data/test_integration.bin"))
        goto error;

    loaded = ledger_load("data/test_integration.bin");

    if (loaded == NULL)
        goto error;

    if (loaded->length != 2 || loaded->head == NULL ||
        loaded->head->next == NULL)
        goto error;

    loaded_tx = loaded->head->next->transactions;

    if (loaded_tx == NULL || loaded_tx->next == NULL)
        goto error;

    if (loaded_tx->tx_id != 1 ||
        strcmp(loaded_tx->sender, "Alice") != 0 ||
        strcmp(loaded_tx->receiver, "Bob") != 0 ||
        loaded_tx->amount != 100)
        goto error;

    loaded_tx = loaded_tx->next;

    if (loaded_tx->tx_id != 2 ||
        strcmp(loaded_tx->sender, "Sara") != 0 ||
        strcmp(loaded_tx->receiver, "Ali") != 0 ||
        loaded_tx->amount != 200)
        goto error;

    if (!validateChain(loaded, &report))
        goto error;

    printf("Test d'integration : REUSSI\n");

    freeBlockchain(&chain);
    freeBlockchain(loaded);
    free(loaded);
    destroyMempool(&mempool);
    remove("data/test_integration.bin");

    return EXIT_SUCCESS;

error:
    printf("Test d'integration : ECHEC\n");

    free(tx1);
    free(tx2);
    destroyMempool(&mempool);
    destroyMempool(&detached);
    freeBlockchain(&chain);

    if (loaded != NULL)
    {
        freeBlockchain(loaded);
        free(loaded);
    }

    remove("data/test_integration.bin");

    return EXIT_FAILURE;
}
