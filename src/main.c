#include <stdio.h>
#include "blockchain.h"
#include "transaction.h"

int main(void)
{
    Blockchain chain;

    printf("===== DEMONSTRATION BLOCKCHAIN =====\n\n");

    if (!initBlockchain(&chain, 1)) {
        printf("Erreur : initialisation impossible.\n");
        return 1;
    }

    printf("1. Blockchain initialisee.\n");

    Transaction *tx = createTransaction(1, "Alice", "Bob", 100);

    if (tx == NULL) {
        printf("Erreur : creation de transaction impossible.\n");
        freeBlockchain(&chain);
        return 1;
    }

    printf("2. Transaction creee : Alice -> Bob (100).\n");

    if (!appendBlock(&chain, tx, 1)) {
        printf("Erreur : ajout du bloc impossible.\n");
        destroyMempool(&tx);
        freeBlockchain(&chain);
        return 1;
    }

    printf("3. Bloc ajoute et mine.\n");

    ChainValidationReport report;

    if (validateChain(&chain, &report)) {
        printf("4. Blockchain validee.\n");
    } else {
        printf("4. Blockchain invalide : %s\n", report.reason);
    }

    printf("\nNombre de blocs : %zu\n", chain.length);

    freeBlockchain(&chain);

    printf("\nMemoire liberee.\n");
    printf("===== FIN DE LA DEMONSTRATION =====\n");

    return 0;
}
