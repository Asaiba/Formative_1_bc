#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/sha.h>

// Block structure
typedef struct Block {
    int index;
    time_t timestamp;
    char data[256];
    char prevHash[65];
    char hash[65];
    struct Block *next;
} Block;

// SHA-256 hashing function
void calculateHash(char *input, char output[65]) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256((unsigned char *)input, strlen(input), hash);
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++)
        sprintf(output + (i * 2), "%02x", hash[i]);
    output[64] = '\0';
}

// Create a single block
Block* createBlock(int index, char *data, char *prevHash) {
    Block *block = (Block*)malloc(sizeof(Block));
    block->index = index;
    block->timestamp = time(NULL);
    strcpy(block->data, data);
    strcpy(block->prevHash, prevHash);

    // Concatenate values to hash
    char toHash[512];
    sprintf(toHash, "%d%s%s%ld", index, data, prevHash, block->timestamp);
    calculateHash(toHash, block->hash);

    block->next = NULL;
    return block;
}

// Display block information
void displayBlock(Block *block) {
    printf("\nBlock %d\n", block->index);
    printf("Timestamp: %s", ctime(&block->timestamp));
    printf("Data: %s\n", block->data);
    printf("Previous Hash: %s\n", block->prevHash);
    printf("Hash: %s\n", block->hash);
}

int main() {
    // Genesis block
    Block *genesis = createBlock(1, "Genesis Block", "0");
    displayBlock(genesis);

    free(genesis);
    return 0;
}
