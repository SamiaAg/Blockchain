#include <stdio.h>
#include <string.h>
#include "merkle.h"
#include "merkle_sha256.h"

int main(void)
{

    const unsigned char *transactions[] = {
        (const unsigned char *)"Alice -> Bob : 10",
        (const unsigned char *)"Bob -> Sara : 5",
        (const unsigned char *)"Sara -> Ali : 2"
    };

    
    char hash1[65];
    char hash2[65];
    char hash3[65];

    merkleSha256(transactions[0],
                 strlen((const char *)transactions[0]), hash1);

    merkleSha256(transactions[1],
                 strlen((const char *)transactions[1]), hash2);

    merkleSha256(transactions[2],
                 strlen((const char *)transactions[2]), hash3);

    printf("Hash transaction 1 : %s\n", hash1);
    printf("Hash transaction 2 : %s\n", hash2);
    printf("Hash transaction 3 : %s\n", hash3);

  
    const char *leaf_hashes[] = {
        hash1,
        hash2,
        hash3
    };

    MerkleNode *root = buildMerkleTree(
        leaf_hashes,
        3,
        merkleSha256
    );

    if (root == NULL)
    {
        printf("Erreur : construction de l'arbre impossible.\n");
        return 1;
    }

   
    printf("\nRacine Merkle : %s\n", root->hash);


    freeMerkleTree(root);

    printf("\nTEST COMPLET MERKLE + SHA-256 : SUCCES\n");

    return 0;
}