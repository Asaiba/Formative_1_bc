#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/sha.h>

// Structure for a block
typedef struct Block {
    int index;
    time_t timestamp;  // Store timestamp
    char data[256];
    unsigned char prev_hash[SHA256_DIGEST_LENGTH];
    unsigned char hash[SHA256_DIGEST_LENGTH];
    struct Block *next;
} Block;

// Function to compute SHA-256 hash for a block
void compute_block_hash(Block *block) {
    char buffer[1024];
    // Combine block data: index, timestamp, data
    snprintf(buffer, sizeof(buffer), "%d%ld%s", block->index, block->timestamp, block->data);
    SHA256((unsigned char *)buffer, strlen(buffer), block->hash);
}

// Function to print hash in hex format
void print_hash(unsigned char hash[SHA256_DIGEST_LENGTH]) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
}

// Function to print timestamp in readable format
void print_timestamp(time_t timestamp) {
    char buffer[30];
    struct tm *time_info = localtime(&timestamp);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", time_info);
    printf("%s", buffer);
}

// Create a new block
Block* create_block(int index, const char *data, unsigned char prev_hash[SHA256_DIGEST_LENGTH]) {
    Block *new_block = (Block *)malloc(sizeof(Block));
    new_block->index = index;
    new_block->timestamp = time(NULL);  // Get current time
    strcpy(new_block->data, data);
    memcpy(new_block->prev_hash, prev_hash, SHA256_DIGEST_LENGTH);
    new_block->next = NULL;
    compute_block_hash(new_block);
    return new_block;
}

// Validate blockchain integrity
int validate_chain(Block *head) {
    Block *current = head;
    while (current && current->next) {
        if (memcmp(current->next->prev_hash, current->hash, SHA256_DIGEST_LENGTH) != 0) {
            return 0; // Chain broken
        }
        current = current->next;
    }
    return 1; // Chain valid
}

int main() {
    unsigned char genesis_prev[SHA256_DIGEST_LENGTH] = {0}; // Genesis block previous hash = 0
    Block *genesis = create_block(0, "Genesis Block", genesis_prev);
    Block *second = create_block(1, "Second Block", genesis->hash);
    genesis->next = second;
    Block *third = create_block(2, "Third Block", second->hash);
    second->next = third;

    // Print the blockchain
    Block *current = genesis;
    while (current) {
        printf("\nBlock %d\n", current->index);
        printf("Timestamp: ");
        print_timestamp(current->timestamp);
        printf("\nData: %s\n", current->data);

        // Show previous hash if not Genesis
        if (current->index != 0) {
            printf("Prev Hash: ");
            print_hash(current->prev_hash);
            printf("\n");
        }

        // Show current block hash
        printf("Hash: ");
        print_hash(current->hash);
        printf("\n");

        current = current->next;
    }

    // Validate blockchain
    printf("\nBlockchain Valid: %s\n", validate_chain(genesis) ? "Yes" : "No");

    // Free memory
    current = genesis;
    while (current) {
        Block *temp = current;
        current = current->next;
        free(temp);
    }

    return 0;
}
