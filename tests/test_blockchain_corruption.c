#include <stdio.h>
#include <string.h>
#include "blockchain.h"

int main(void) {
    Blockchain chain;

    if (!initBlockchain(&chain, 2)) {
        fprintf(stderr, "ERREUR : initialisation impossible\n");
        return 1;
    }

    ChainValidationReport report;

    if (!validateChain(&chain, &report)) {
        fprintf(stderr, "ERREUR : blockchain invalide avant corruption\n");
        freeBlockchain(&chain);
        return 1;
    }

    printf("Avant corruption : chaine valide\n");

    chain.head->hash[0] =
        (chain.head->hash[0] == '0') ? '1' : '0';

    int valid = validateChain(&chain, &report);

    printf("Apres corruption : valid=%d, status=%d, reason=%s\n",
           valid, report.status, report.reason);

    if (valid || report.status != CHAIN_ERR_BLOCK_HASH_MISMATCH) {
        fprintf(stderr, "TEST ECHOUE : corruption non detectee correctement\n");
        freeBlockchain(&chain);
        return 1;
    }

    printf("TEST CORRUPTION : REUSSI\n");

    freeBlockchain(&chain);
    return 0;
}
