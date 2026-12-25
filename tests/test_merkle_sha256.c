#include <stdio.h>
#include <string.h>
#include "merkle_sha256.h"

int main(void)
{
    const unsigned char message[] = "abc";
    char result[65];

    const char expected[] =
        "ba7816bf8f01cfea414140de5dae2223"
        "b00361a396177a9cb410ff61f20015ad";

    merkleSha256(message, 3, result);

    printf("Hash obtenu : %s\n", result);

    if (strcmp(result, expected) == 0)
    {
        printf("TEST MERKLE + SHA-256 : SUCCES\n");
        return 0;
    }

    printf("TEST MERKLE + SHA-256 : ECHEC\n");
    return 1;
}