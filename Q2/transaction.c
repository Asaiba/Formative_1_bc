#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/sha.h>

#define MAX_TRANSACTIONS 5
#define MAX_LENGTH 256

// Block structure with multiple transactions
typedef struct Block {
    int index;
    time_t timestamp;
    int transactionCount;
    char transactions[MAX_TRANSACTIONS][MAX_LENGTH];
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

// Create a new block with transactions
Block* createBlock(int index, char transactions[MAX_TRANSACTIONS][MAX_LENGTH], int transactionCount, char *prevHash) {
    Block *block = (Block*)malloc(sizeof(Block));
    block->index = index;
    block->timestamp = time(NULL);
    block->transactionCount = transactionCount;
    strcpy(block->prevHash, prevHash);

    // Copy transactions into block
    for (int i = 0; i < transactionCount; i++) {
        strcpy(block->transactions[i], transactions[i]);
    }

    // Prepare string to hash: index + all transactions + prevHash + timestamp
    char toHash[2048] = "";
    char temp[512];
    sprintf(temp, "%d%s%ld", index, prevHash, block->timestamp);
    strcat(toHash, temp);
    for (int i = 0; i < transactionCount; i++) {
        strcat(toHash, transactions[i]);
    }

    // Calculate block hash
    calculateHash(toHash, block->hash);
    block->next = NULL;
    return block;
}

// Add new block to the blockchain
Block* addBlock(Block *lastBlock, char transactions[MAX_TRANSACTIONS][MAX_LENGTH], int transactionCount) {
    Block *newBlock = createBlock(lastBlock->index + 1, transactions, transactionCount, lastBlock->hash);
    lastBlock->next = newBlock;
    return newBlock;
}

// Print entire blockchain with transactions
void printBlockchain(Block *head) {
    Block *temp = head;
    while (temp != NULL) {
        printf("\nBlock %d\n", temp->index);
        printf("Timestamp: %s", ctime(&temp->timestamp));
        printf("Transactions:\n");
        for (int i = 0; i < temp->transactionCount; i++) {
            printf("  %d. %s\n", i + 1, temp->transactions[i]);
        }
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
    // Genesis block transactions
    char genesisTransactions[MAX_TRANSACTIONS][MAX_LENGTH] = {"Genesis Block"};
    Block *head = createBlock(1, genesisTransactions, 1, "0");
    Block *last = head;

    // Block 2 transactions
    char transactions1[MAX_TRANSACTIONS][MAX_LENGTH] = {
        "Kellia pays Keny 10 BTC",
        "Keny pays Saiba 5 BTC"
    };
    last = addBlock(last, transactions1, 2);

    // Block 3 transactions
    char transactions2[MAX_TRANSACTIONS][MAX_LENGTH] = {
        "Kellia pays Keny 3 BTC",
        "Keny pays Saiba 1 BTC",
        "Saiba pays collette 0.5 BTC"
    };
    last = addBlock(last, transactions2, 3);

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
