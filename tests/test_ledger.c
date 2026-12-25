
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ledger.h"
#include "transaction.h"

int main(void)
{
    Blockchain chain = {0};

    printf("Test 1 : Initialisation de la blockchain...\n");

    if (!initBlockchain(&chain, 1)) {
        printf("ECHEC : initialisation\n");
        return 1;
    }

    printf("OK : blockchain initialisee\n");

    printf("Test 2 : Ajout d'une transaction...\n");

    Transaction *tx = createTransaction(1, "Alice", "Bob", 100);

    if (tx == NULL) {
        freeBlockchain(&chain);
        return 1;
    }

    if (!appendBlock(&chain, tx, 1)) {
        destroyMempool(&tx);
        freeBlockchain(&chain);
        printf("ECHEC : ajout du bloc\n");
        return 1;
    }

    printf("OK : transaction ajoutee\n");

    printf("Test 3 : Sauvegarde du Ledger...\n");

    if (!ledger_save(&chain, "data/test_ledger.bin")) {
        freeBlockchain(&chain);
        printf("ECHEC : sauvegarde\n");
        return 1;
    }

    printf("OK : sauvegarde reussie\n");

    printf("Test 4 : Chargement du Ledger...\n");

    Blockchain *loaded = ledger_load("data/test_ledger.bin");

    if (loaded == NULL) {
        freeBlockchain(&chain);
        printf("ECHEC : chargement\n");
        return 1;
    }

    printf("OK : chargement reussi\n");

    printf("Test 5 : Verification des donnees...\n");

    Transaction *loaded_tx = loaded->head->next->transactions;

    if (loaded->length != 2 ||
        loaded_tx == NULL ||
        loaded_tx->tx_id != 1 ||
        strcmp(loaded_tx->sender, "Alice") != 0 ||
        strcmp(loaded_tx->receiver, "Bob") != 0 ||
        loaded_tx->amount != 100) {

        printf("ECHEC : donnees incorrectes\n");
        freeBlockchain(&chain);
        freeBlockchain(loaded);
        free(loaded);
        return 1;
    }

    printf("OK : donnees conservees\n");

    freeBlockchain(&chain);
    freeBlockchain(loaded);
    free(loaded);

    remove("data/test_ledger.bin");

    printf("\nTOUS LES TESTS SONT REUSSIS !\n");

    return 0;
}
