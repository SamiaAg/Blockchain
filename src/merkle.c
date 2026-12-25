
#include <stdlib.h>
#include <string.h>
#include "merkle.h"

MerkleNode *createMerkleNode(const char *hash)
{
    if (hash == NULL || strlen(hash) != 64)
    {
        return NULL;
    }

    MerkleNode *node = malloc(sizeof(MerkleNode));

    if (node == NULL)
    {
        return NULL;
    }

    strcpy(node->hash, hash);
    node->left = NULL;
    node->right = NULL;

    return node;
}

void freeMerkleTree(MerkleNode *root)
{
    if (root == NULL)
    {
        return;
    }

    freeMerkleTree(root->left);
    freeMerkleTree(root->right);
    free(root);
}

static void freeForest(MerkleNode **nodes, size_t count)
{
    if (nodes == NULL)
    {
        return;
    }

    for (size_t i = 0; i < count; i++)
    {
        freeMerkleTree(nodes[i]);
    }

    free(nodes);
}

MerkleNode *buildMerkleTree(
    const char *leaf_hashes[],
    size_t count,
    MerkleHashFunction hash_function
)
{
    if (leaf_hashes == NULL || count == 0 || hash_function == NULL)
    {
        return NULL;
    }

    for (size_t i = 0; i < count; i++)
    {
        if (leaf_hashes[i] == NULL || strlen(leaf_hashes[i]) != 64)
        {
            return NULL;
        }
    }

    MerkleNode **current = malloc(count * sizeof(MerkleNode *));

    if (current == NULL)
    {
        return NULL;
    }

    for (size_t i = 0; i < count; i++)
    {
        current[i] = createMerkleNode(leaf_hashes[i]);

        if (current[i] == NULL)
        {
            freeForest(current, i);
            return NULL;
        }
    }

    size_t current_count = count;

    while (current_count > 1)
    {
        size_t next_count = current_count / 2 + current_count % 2;

        MerkleNode **next = malloc(next_count * sizeof(MerkleNode *));

        if (next == NULL)
        {
            freeForest(current, current_count);
            return NULL;
        }

        size_t i = 0;

        for (; i < next_count; i++)
        {
            size_t left_index = 2 * i;
            size_t right_index = left_index + 1;

            MerkleNode *left = current[left_index];
            MerkleNode *right;

            if (right_index < current_count)
            {
                right = current[right_index];
            }
            else
            {
                right = left;
            }

            char combined[129];

            memcpy(combined, left->hash, 64);
            memcpy(combined + 64, right->hash, 64);
            combined[128] = '\0';

            char parent_hash[65];

            hash_function(
                (const unsigned char *)combined,
                128,
                parent_hash
            );

            parent_hash[64] = '\0';

            MerkleNode *parent = createMerkleNode(parent_hash);

            if (parent == NULL)
            {
                break;
            }

            parent->left = left;

            if (right_index < current_count)
            {
                parent->right = right;
            }
            else
            {
                parent->right = createMerkleNode(left->hash);

                if (parent->right == NULL)
                {
                    free(parent);
                    break;
                }
            }

            next[i] = parent;
        }

        if (i != next_count)
        {
            for (size_t j = 0; j < i; j++)
            {
                freeMerkleTree(next[j]);
            }

            size_t consumed = 2 * i;

            for (size_t j = consumed; j < current_count; j++)
            {
                freeMerkleTree(current[j]);
            }

            free(next);
            free(current);

            return NULL;
        }

        free(current);

        current = next;
        current_count = next_count;
    }

    MerkleNode *root = current[0];

    free(current);

    return root;
}
