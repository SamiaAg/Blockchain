
#include "sha256.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

/* Tester un message et comparer son resultat */
void test_sha256(const char *message, const char *expected)
{
    uint8_t hash[32];
    char result[65];

    sha256((const uint8_t *)message, strlen(message), hash);

    /* Convertir les 32 octets en 64 caracteres hexadecimaux */
    for (int i = 0; i < 32; i++) {
        sprintf(&result[i * 2], "%02x", hash[i]);
    }

    result[64] = '\0';

    printf("Message : %s\n", message);
    printf("Hash obtenu : %s\n", result);

    if (strcmp(result, expected) == 0) {
        printf("Resultat : SUCCES\n\n");
    } else {
        printf("Resultat : ECHEC\n\n");
    }
}

int main(void)
{
    printf("===== TESTS SHA-256 =====\n\n");

    /* Test 1 : message vide */
    test_sha256(
        "",
        "e3b0c44298fc1c149afbf4c8996fb924"
        "27ae41e4649b934ca495991b7852b855"
    );

    /* Test 2 : message abc */
    test_sha256(
        "abc",
        "ba7816bf8f01cfea414140de5dae2223"
        "b00361a396177a9cb410ff61f20015ad"
    );

    /* Test 3 : message long */
    test_sha256(
        "abcdbcdecdefdefgefghfghighijhijk"
        "ijkljklmklmnlmnomnopnopq",
        "248d6a61d20638b8e5c026930c3e6039"
        "a33ce45964ff2167f6ecedd419db06c1"
    );

    return 0;
}
