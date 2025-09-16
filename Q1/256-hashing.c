#include <stdio.h>
#include <string.h>
#include <openssl/sha.h>  // OpenSSL library for SHA-256

// Function to compute SHA-256 hash
void compute_sha256(const char *input, unsigned char output[SHA256_DIGEST_LENGTH]) {
    // SHA256() computes the hash of input and stores it in output
    SHA256((unsigned char *)input, strlen(input), output);
}

// Function to print hash in hexadecimal format
void print_hash(unsigned char hash[SHA256_DIGEST_LENGTH]) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    char input[] = "Blockchain Cryptography";
    unsigned char hash[SHA256_DIGEST_LENGTH];

    // Compute hash
    compute_sha256(input, hash);

    printf("Input: %s\n", input);
    printf("SHA-256 Hash: ");
    print_hash(hash);

    return 0;
}
