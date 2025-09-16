#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/sha.h>

#define MAX_TRANSACTIONS 5
#define MAX_LENGTH 256
#define FILE_NAME "blockchain_data.txt"

// Block structure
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

// Create a new block
Block* createBlock(int index, char transactions[MAX_TRANSACTIONS][MAX_LENGTH], int transactionCount, char *prevHash) {
    Block *block = (Block*)malloc(sizeof(Block));
    block->index = index;
    block->timestamp = time(NULL);
    block->transactionCount = transactionCount;
    strcpy(block->prevHash, prevHash);

    // Copy transactions
    for (int i = 0; i < transactionCount; i++) {
        strcpy(block->transactions[i], transactions[i]);
    }

    // Prepare string to hash
    char toHash[2048] = "";
    char temp[512];
    sprintf(temp, "%d%s%ld", index, prevHash, block->timestamp);
    strcat(toHash, temp);
    for (int i = 0; i < transactionCount; i++) {
        strcat(toHash, transactions[i]);
    }

    // Generate hash
    calculateHash(toHash, block->hash);
    block->next = NULL;
    return block;
}

// Add a block to the chain
Block* addBlock(Block *lastBlock, char transactions[MAX_TRANSACTIONS][MAX_LENGTH], int transactionCount) {
    Block *newBlock = createBlock(lastBlock->index + 1, transactions, transactionCount, lastBlock->hash);
    lastBlock->next = newBlock;
    return newBlock;
}

// Print the blockchain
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
            return 0;
        }
        temp = temp->next;
    }
    return 1;
}

// Save blockchain to file
void saveBlockchain(Block *head) {
    FILE *file = fopen(FILE_NAME, "w");
    if (!file) {
        printf("Error saving blockchain!\n");
        return;
    }

    Block *temp = head;
    while (temp != NULL) {
        fprintf(file, "%d %ld %d %s %s\n", temp->index, temp->timestamp, temp->transactionCount, temp->prevHash, temp->hash);
        for (int i = 0; i < temp->transactionCount; i++) {
            fprintf(file, "%s\n", temp->transactions[i]);
        }
        fprintf(file, "---\n"); // Separator between blocks
        temp = temp->next;
    }
    fclose(file);
    printf("\nBlockchain saved to %s\n", FILE_NAME);
}

// Load blockchain from file
Block* loadBlockchain() {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) {
        printf("No blockchain file found!\n");
        return NULL;
    }

    Block *head = NULL, *last = NULL;
    int index, transactionCount;
    long timestamp;
    char prevHash[65], hash[65];
    char transactions[MAX_TRANSACTIONS][MAX_LENGTH];
    char line[512];

    while (fscanf(file, "%d %ld %d %64s %64s\n", &index, &timestamp, &transactionCount, prevHash, hash) == 5) {
        for (int i = 0; i < transactionCount; i++) {
            fgets(line, sizeof(line), file);
            line[strcspn(line, "\n")] = 0; // Remove newline
            strcpy(transactions[i], line);
        }
        fgets(line, sizeof(line), file); // Read separator "---"

        // Recreate block
        Block *block = (Block*)malloc(sizeof(Block));
        block->index = index;
        block->timestamp = timestamp;
        block->transactionCount = transactionCount;
        strcpy(block->prevHash, prevHash);
        strcpy(block->hash, hash);
        for (int i = 0; i < transactionCount; i++) {
            strcpy(block->transactions[i], transactions[i]);
        }
        block->next = NULL;

        if (!head) {
            head = block;
        } else {
            last->next = block;
        }
        last = block;
    }

    fclose(file);
    printf("\nBlockchain loaded from %s\n", FILE_NAME);
    return head;
}

int main() {
    // Genesis block
    char genesisTransactions[MAX_TRANSACTIONS][MAX_LENGTH] = {"Genesis Block"};
    Block *head = createBlock(1, genesisTransactions, 1, "0");
    Block *last = head;

    // Add more blocks
    char transactions1[MAX_TRANSACTIONS][MAX_LENGTH] = {"Alice pays Bob 10 BTC", "Bob pays Charlie 5 BTC"};
    last = addBlock(last, transactions1, 2);

    char transactions2[MAX_TRANSACTIONS][MAX_LENGTH] = {"Charlie pays Dave 3 BTC", "Dave pays Eve 1 BTC"};
    last = addBlock(last, transactions2, 2);

    // Print blockchain
    printBlockchain(head);

    // Save blockchain to file
    saveBlockchain(head);

    // Load blockchain from file
    Block *loadedChain = loadBlockchain();
    printBlockchain(loadedChain);

    // Validate blockchain integrity
    if (validateBlockchain(loadedChain))
        printf("\nBlockchain is valid after loading!\n");
    else
        printf("\nBlockchain integrity broken after loading!\n");

    // Free memory
    Block *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
    while (loadedChain != NULL) {
        temp = loadedChain;
        loadedChain = loadedChain->next;
        free(temp);
    }

    return 0;
}
