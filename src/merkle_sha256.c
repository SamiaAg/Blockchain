#include <stdint.h>
#include "sha256.h"
#include "merkle_sha256.h"

void merkleSha256(
    const unsigned char *data,
    size_t length,
    char output[65]
)
{
    uint8_t hash[32];

    sha256((const uint8_t *)data, length, hash);

    static const char hex[] = "0123456789abcdef";

    for (size_t i = 0; i < 32; i++)
    {
        output[i * 2] = hex[hash[i] >> 4];
        output[i * 2 + 1] = hex[hash[i] & 0x0F];
    }

    output[64] = '\0';
}