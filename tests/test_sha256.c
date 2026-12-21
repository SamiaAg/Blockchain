
#include "sha256.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

int test_sha256(const uint8_t *message, size_t length, const char *expected)
{
    uint8_t hash[32];
    char result[65];

    sha256(message, length, hash);

    for (int i = 0; i < 32; i++) {
        sprintf(&result[i * 2], "%02x", hash[i]);
    }

    result[64] = '\0';

    printf("Longueur : %zu octets\n", length);
    printf("Hash obtenu : %s\n", result);

    if (strcmp(result, expected) == 0) {
        printf("Resultat : SUCCES\n\n");
        return 0;
    }

    printf("Resultat : ECHEC\n\n");
    return 1;
}

int main(void)
{
    int failed_tests = 0;
    uint8_t message[65];
    uint8_t hash[32];
    uint8_t zero_hash[32] = {0};

    memset(message, 'a', sizeof(message));

    printf("===== TESTS SHA-256 =====\n\n");

    if (test_sha256(
        (const uint8_t *)"",
        0,
        "e3b0c44298fc1c149afbf4c8996fb924"
        "27ae41e4649b934ca495991b7852b855"
    )) failed_tests++;

    if (test_sha256(
        (const uint8_t *)"abc",
        3,
        "ba7816bf8f01cfea414140de5dae2223"
        "b00361a396177a9cb410ff61f20015ad"
    )) failed_tests++;

    if (test_sha256(
        (const uint8_t *)"abcdbcdecdefdefgefghfghighijhijk"
        "ijkljklmklmnlmnomnopnopq",
        56,
        "248d6a61d20638b8e5c026930c3e6039"
        "a33ce45964ff2167f6ecedd419db06c1"
    )) failed_tests++;

    if (test_sha256(
        message, 55,
        "9f4390f8d30c2dd92ec9f095b65e2b9a"
        "e9b0a925a5258e241c9f1e910f734318"
    )) failed_tests++;

    if (test_sha256(
        message, 56,
        "b35439a4ac6f0948b6d6f9e3c6af0f5f"
        "590ce20f1bde7090ef7970686ec6738a"
    )) failed_tests++;

    if (test_sha256(
        message, 63,
        "7d3e74a05d7db15bce4ad9ec0658ea98"
        "e3f06eeecf16b4c6fff2da457ddc2f34"
    )) failed_tests++;

    if (test_sha256(
        message, 64,
        "ffe054fe7ae0cb6dc65c3af9b61d5209"
        "f439851db43d0ba5997337df154668eb"
    )) failed_tests++;

    if (test_sha256(
        message, 65,
        "635361c48bb9eab14198e76ea8ab7f1a"
        "41685d6ad62aa9146d301d4f17eb0ae0"
    )) failed_tests++;

    sha256(NULL, 0, hash);

    if (memcmp(hash, (uint8_t[]){
        0xe3, 0xb0, 0xc4, 0x42, 0x98, 0xfc, 0x1c, 0x14,
        0x9a, 0xfb, 0xf4, 0xc8, 0x99, 0x6f, 0xb9, 0x24,
        0x27, 0xae, 0x41, 0xe4, 0x64, 0x9b, 0x93, 0x4c,
        0xa4, 0x95, 0x99, 0x1b, 0x78, 0x52, 0xb8, 0x55
    }, 32) == 0) {
        printf("Test NULL message avec longueur 0 : SUCCES\n\n");
    } else {
        printf("Test NULL message avec longueur 0 : ECHEC\n\n");
        failed_tests++;
    }

    sha256(NULL, 1, hash);

    if (memcmp(hash, zero_hash, 32) == 0) {
        printf("Test NULL message avec longueur positive : SUCCES\n\n");
    } else {
        printf("Test NULL message avec longueur positive : ECHEC\n\n");
        failed_tests++;
    }

    sha256(message, sizeof(message), NULL);
    printf("Test hash NULL : SUCCES\n\n");

    printf("===== BILAN =====\n");
    printf("Tests echoues : %d\n", failed_tests);

    if (failed_tests > 0) {
        printf("Certains tests ont echoue.\n");
        return 1;
    }

    printf("Tous les tests ont reussi.\n");
    return 0;
}
