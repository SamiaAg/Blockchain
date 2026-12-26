
#include <stdio.h>
#include <string.h>
#include "merkle.h"

void testHash(
    const unsigned char *data,
    size_t length,
    char output[65]
)
{
    unsigned int hash = 0;

    for (size_t i = 0; i < length; i++)
    {
        hash = hash * 31 + data[i];
    }

    snprintf(output, 65, "%064x", hash);
}

void afficherResultat(const char *nom, int reussi, int *failures)
{
    printf("%s -> %s\n", nom, reussi ? "REUSSI" : "ECHEC");

    if (!reussi)
    {
        (*failures)++;
    }
}

int main(void)
{
    int failures = 0;

    const char *hashes1[] = {
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    };

    const char *hashes2[] = {
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
        "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"
    };

    const char *hashes3[] = {
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
        "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb",
        "cccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc"
    };

    const char *hashes4[] = {
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
        "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb",
        "cccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc",
        "dddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddd"
    };

    const char *hashes5[] = {
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
        "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb",
        "cccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc",
        "dddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddd",
        "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee"
    };

    const char *hashes_invalid[] = {
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
        "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb",
        "abc"
    };

    const char *hashes_null[] = {
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
        NULL
    };

    /* Test 1 : une feuille */

    MerkleNode *root1 = buildMerkleTree(hashes1, 1, testHash);

    afficherResultat(
        "Test 1 : arbre avec 1 feuille",
        root1 != NULL &&
        strcmp(root1->hash, hashes1[0]) == 0 &&
        root1->left == NULL &&
        root1->right == NULL,
        &failures
    );

    freeMerkleTree(root1);

    /* Test 2 : deux feuilles */

    MerkleNode *root2 = buildMerkleTree(hashes2, 2, testHash);

    afficherResultat(
        "Test 2 : arbre avec 2 feuilles",
        root2 != NULL &&
        root2->left != NULL &&
        root2->right != NULL &&
        strcmp(root2->left->hash, hashes2[0]) == 0 &&
        strcmp(root2->right->hash, hashes2[1]) == 0,
        &failures
    );

    freeMerkleTree(root2);

    /* Test 3 : trois feuilles */

    MerkleNode *root3 = buildMerkleTree(hashes3, 3, testHash);

    afficherResultat(
        "Test 3 : arbre avec 3 feuilles",
        root3 != NULL &&
        root3->left != NULL &&
        root3->right != NULL &&
        root3->right->left != NULL &&
        root3->right->right != NULL &&
        strcmp(root3->right->left->hash, hashes3[2]) == 0 &&
        strcmp(root3->right->right->hash, hashes3[2]) == 0,
        &failures
    );

    freeMerkleTree(root3);

    /* Test 4 : quatre feuilles */

    MerkleNode *root4 = buildMerkleTree(hashes4, 4, testHash);

    afficherResultat(
        "Test 4 : arbre avec 4 feuilles",
        root4 != NULL &&
        root4->left != NULL &&
        root4->right != NULL &&
        root4->left->left != NULL &&
        root4->left->right != NULL &&
        root4->right->left != NULL &&
        root4->right->right != NULL &&
        strcmp(root4->left->left->hash, hashes4[0]) == 0 &&
        strcmp(root4->left->right->hash, hashes4[1]) == 0 &&
        strcmp(root4->right->left->hash, hashes4[2]) == 0 &&
        strcmp(root4->right->right->hash, hashes4[3]) == 0,
        &failures
    );

    freeMerkleTree(root4);

    /* Test 5 : cinq feuilles */

    MerkleNode *root5 = buildMerkleTree(hashes5, 5, testHash);

    afficherResultat(
        "Test 5 : arbre avec 5 feuilles",
        root5 != NULL &&
        root5->right != NULL &&
        root5->right->left != NULL &&
        root5->right->right != NULL &&
        root5->right->left->left != NULL &&
        root5->right->left->right != NULL &&
        strcmp(root5->right->left->left->hash, hashes5[4]) == 0 &&
        strcmp(root5->right->left->right->hash, hashes5[4]) == 0 &&
        strcmp(root5->right->left->hash,
               root5->right->right->hash) == 0,
        &failures
    );

    freeMerkleTree(root5);

    /* Test 6 : arbre vide */

    MerkleNode *root_empty = buildMerkleTree(NULL, 0, testHash);

    afficherResultat(
        "Test 6 : arbre vide",
        root_empty == NULL,
        &failures
    );

    freeMerkleTree(root_empty);

    /* Test 7 : fonction de hachage absente */

    MerkleNode *root_no_function =
        buildMerkleTree(hashes2, 2, NULL);

    afficherResultat(
        "Test 7 : fonction de hachage absente",
        root_no_function == NULL,
        &failures
    );

    freeMerkleTree(root_no_function);

    /* Test 8 : hash de longueur incorrecte */

    MerkleNode *root_invalid =
        buildMerkleTree(hashes_invalid, 3, testHash);

    afficherResultat(
        "Test 8 : hash de longueur incorrecte",
        root_invalid == NULL,
        &failures
    );

    freeMerkleTree(root_invalid);

    /* Test 9 : hash NULL */

    MerkleNode *root_null =
        buildMerkleTree(hashes_null, 2, testHash);

    afficherResultat(
        "Test 9 : hash NULL",
        root_null == NULL,
        &failures
    );

    freeMerkleTree(root_null);

    printf("\n");

    if (failures == 0)
    {
        printf("Tous les tests ont reussi !\n");
        return 0;
    }

    printf("%d test(s) ont echoue.\n", failures);

    return 1;
}
