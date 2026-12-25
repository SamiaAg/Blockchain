#ifndef MERKLE_SHA256_H
#define MERKLE_SHA256_H

#include <stddef.h>

void merkleSha256(
    const unsigned char *data,
    size_t length,
    char output[65]
);

#endif