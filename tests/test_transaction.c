
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include "transaction.h"
#include "blockchain.h"

static int tests_passed = 0;
static int tests_failed = 0;

#define CHECK(condition, message) do { \
    if (condition) { \
        printf("[REUSSI] %s\n", message); \
        tests_passed++; \
    } else { \
        printf("[ECHEC] %s\n", message); \
        tests_failed++; \
    } \
} while (0)

int main(void) {
    Blockchain chain = {0};
    Transaction *mempool = NULL;
    int64_t balance = 0;

    CHECK(initBlockchain(&chain, 1),
          "Initialisation de la blockchain");

    CHECK(getBalance(&chain, NULL, "Alice", &balance) && balance == 0,
          "Solde initial egal a zero");

    Transaction *income = createRewardTransaction(
        1, "Mining", "Alice", 1000
    );

    CHECK(income != NULL && appendBlock(&chain, income, 1),
          "Ajout d'une reception confirmee");

    CHECK(getBalance(&chain, NULL, "Alice", &balance) &&
          balance == 1000,
          "Reception de 1000 unites");

    Transaction *payment = createTransaction(
        2, "Alice", "Bob", 300
    );

    CHECK(payment != NULL && appendBlock(&chain, payment, 1),
          "Ajout d'une depense confirmee");

    CHECK(getBalance(&chain, NULL, "Alice", &balance) &&
          balance == 700,
          "Solde apres depense de 300");

    /* Test double spending prevention */
    Transaction *double_spend_pool = NULL;

    Transaction *tx1 =
        createTransaction(20, "Alice", "Charlie", 500);

    Transaction *tx2 =
        createTransaction(21, "Alice", "David", 300);

    CHECK(tx1 != NULL && tx2 != NULL,
          "Creation des transactions double spending");

    CHECK(addTransactionWithBalance(
        &chain, &double_spend_pool, tx1),
        "Acceptation de la premiere transaction");

    CHECK(!addTransactionWithBalance(
        &chain, &double_spend_pool, tx2),
        "Refus du double spending");

    destroyMempool(&tx2);
    destroyMempool(&double_spend_pool);

    Transaction *pending = createTransaction(
        3, "Alice", "Charlie", 200
    );

    CHECK(pending != NULL && addTransaction(&mempool, pending),
          "Ajout d'une transaction au Mempool");

    CHECK(getBalance(&chain, mempool, "Alice", &balance) &&
          balance == 500,
          "Depense en attente deduite du solde");

    Transaction *rejected = createTransaction(
        4, "Alice", "David", 600
    );

    CHECK(rejected != NULL &&
          !addTransactionWithBalance(&chain, &mempool, rejected),
          "Refus d'une depense superieure au solde disponible");

    free(rejected);

    Transaction *accepted = createTransaction(
        5, "Alice", "David", 400
    );

    CHECK(accepted != NULL &&
          addTransactionWithBalance(&chain, &mempool, accepted),
          "Acceptation d'une depense avec solde suffisant");

    CHECK(getBalance(&chain, mempool, "Alice", &balance) &&
          balance == 100,
          "Solde restant apres les transactions en attente");

    size_t old_length = chain.length;

    CHECK(!appendMempoolToBlock(&chain, &mempool, 0) &&
          mempool != NULL && chain.length == old_length,
          "Echec d'integration : Mempool conserve");

    CHECK(appendMempoolToBlock(&chain, &mempool, 1),
          "Integration du Mempool dans un nouveau bloc");

    CHECK(mempool == NULL,
          "Mempool vide apres integration");

    CHECK(chain.length == old_length + 1,
          "Longueur de la blockchain incrementee");

    CHECK(getBalance(&chain, NULL, "Alice", &balance) &&
          balance == 100,
          "Solde Alice correct apres confirmation");

    freeBlockchain(&chain);

    printf("\n===== BILAN =====\n");
    printf("Reussis : %d\n", tests_passed);
    printf("Echoues : %d\n", tests_failed);

    return tests_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
