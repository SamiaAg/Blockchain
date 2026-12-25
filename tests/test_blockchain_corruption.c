cat << 'EOF' > tests/test_blockchain_corruption.c
#include <stdio.h>
#include <string.h>
#include "blockchain.h"

int main(void) {
    Blockchain chain;
    if (!initBlockchain(&chain, 2)) {
        fprintf(stderr, "initBlockchain a echoue\n");
        return 1;
    }

    ChainValidationReport report;
    memset(&report, 0, sizeof(report));
    int ok = validateChain(&chain, &report);
    printf("Avant corruption: valid=%d status=%d index=%zu reason=%s\n",
           ok, report.status, report.failed_index, report.reason);

    if (chain.head != NULL) {
        chain.head->hash[0] = (chain.head->hash[0] == '0') ? '1' : '0';
    }

    memset(&report, 0, sizeof(report));
    ok = validateChain(&chain, &report);
    printf("Apres corruption: valid=%d status=%d index=%zu reason=%s\n",
           ok, report.status, report.failed_index, report.reason);

    freeBlockchain(&chain);
    return 0;
}
EOF
