
#ifndef MERKLE_H
#define MERKLE_H

#include <stddef.h>

typedef struct MerkleNode
{
    char hash[65];
    struct MerkleNode *left;
    struct MerkleNode *right;
} MerkleNode;

typedef void (*MerkleHashFunction)(
    const unsigned char *data,
    size_t length,
    char output[65]
);

MerkleNode *createMerkleNode(const char *hash);

MerkleNode *buildMerkleTree(
    const char *leaf_hashes[],
    size_t count,
    MerkleHashFunction hash_function
);

void freeMerkleTree(MerkleNode *root);

#endif
