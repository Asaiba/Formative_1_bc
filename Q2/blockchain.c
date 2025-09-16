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

// Hashing function
void calculateHash(char *input, char output[65]) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256((unsigned char *)input, strlen(input), hash);
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++)
        sprintf(output + (i * 2), "%02x", hash[i]);
    output[64] = '\0';
}

// Create a new block
Block* createBlock(int index, char *data, char *prevHash) {
    Block *block = (Block*)malloc(sizeof(Block));
    block->index = index;
    block->timestamp = time(NULL);
    strcpy(block->data, data);
    strcpy(block->prevHash, prevHash);

    // Combine data to hash
    char toHash[512];
    sprintf(toHash, "%d%s%s%ld", index, data, prevHash, block->timestamp);
    calculateHash(toHash, block->hash);

    block->next = NULL;
    return block;
}

// Add block to blockchain
Block* addBlock(Block *lastBlock, char *data) {
    Block *newBlock = createBlock(lastBlock->index + 1, data, lastBlock->hash);
    lastBlock->next = newBlock;
    return newBlock;
}

// Print the entire blockchain
void printBlockchain(Block *head) {
    Block *temp = head;
    while (temp != NULL) {
        printf("\nBlock %d\n", temp->index);
        printf("Timestamp: %s", ctime(&temp->timestamp));
        printf("Data: %s\n", temp->data);
        printf("Prev Hash: %s\n", temp->prevHash);
        printf("Hash: %s\n", temp->hash);
        temp = temp->next;
    }
}

// Validate blockchain integrity
int validateBlockchain(Block *head) {
    Block *temp = head;
    while (temp->next != NULL) {
        if (strcmp(temp->hash, temp->next->prevHash) != 0) {
            return 0; // Chain is broken
        }
        temp = temp->next;
    }
    return 1; // Chain valid
}

int main() {
    // Genesis block
    Block *head = createBlock(1, "Genesis Block", "0");
    Block *last = head;

    // Add more blocks
    last = addBlock(last, "Transaction: Alice pays Bob 10 BTC");
    last = addBlock(last, "Transaction: Bob pays Charlie 5 BTC");
    last = addBlock(last, "Transaction: Charlie pays Dave 2 BTC");

    // Print blockchain
    printBlockchain(head);

    // Validate blockchain
    if (validateBlockchain(head))
        printf("\nBlockchain is valid!\n");
    else
        printf("\nBlockchain integrity broken!\n");

    // Free memory
    Block *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
