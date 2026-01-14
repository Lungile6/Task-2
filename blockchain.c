#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/sha.h>
#include "blockchain.h"

/* ---------------- HASH FUNCTION ---------------- */
void hash_block(Block *block) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    char input[1024];
    int i;  // declare loop variable at top for pre-C99

    // Combine block fields to generate hash
    snprintf(input, sizeof(input), "%d%ld%s%s%d",
             block->index,
             block->timestamp,
             block->data,
             block->previous_hash,
             block->nonce);

    SHA256((unsigned char *)input, strlen(input), hash);

    // Convert hash bytes to hex string
    for (i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        sprintf(block->hash + (i * 2), "%02x", hash[i]);
    }

    block->hash[64] = '\0';
}

/* ---------------- CREATE GENESIS BLOCK ---------------- */
Block* create_genesis_block() {
    Block *genesis = malloc(sizeof(Block));
    genesis->index = 0;
    genesis->timestamp = time(NULL);
    strcpy(genesis->data, "Genesis Block");
    strcpy(genesis->previous_hash, "0");
    genesis->nonce = 0;

    hash_block(genesis);
    return genesis;
}

/* ---------------- ADD BLOCK ---------------- */
int add_block(Block *chain[], int *size, const char *data) {
    if (*size >= 100) return -1; // max size for demo
    int i; // declare loop variable for pre-C99 (if needed later)

    Block *last_block = chain[*size - 1];
    Block *new_block = malloc(sizeof(Block));

    new_block->index = last_block->index + 1;
    new_block->timestamp = time(NULL);
    strcpy(new_block->data, data);
    strcpy(new_block->previous_hash, last_block->hash);
    new_block->nonce = 0;

    hash_block(new_block);

    chain[*size] = new_block;
    (*size)++;

    return 0; // success
}

/* ---------------- VALIDATE CHAIN ---------------- */
int is_chain_valid(Block *chain[], int size) {
    int i; // pre-C99
    for (i = 1; i < size; i++) {
        Block *current = chain[i];
        Block *previous = chain[i - 1];

        char temp_hash[65];
        memcpy(temp_hash, current->hash, 65);
        hash_block(current);

        if (strcmp(current->hash, temp_hash) != 0) return 0;          // block hash invalid
        if (strcmp(current->previous_hash, previous->hash) != 0) return 0; // chain broken
    }
    return 1; // valid
}

/* ---------------- MINE BLOCK ---------------- */
void mine_block(Block *block, int difficulty) {
    int i; // pre-C99
    char target[65];
    for (i = 0; i < difficulty; i++) target[i] = '0';
    target[difficulty] = '\0';

    while (1) {
        hash_block(block);
        if (strncmp(block->hash, target, difficulty) == 0) break;
        block->nonce++;
    }
}

/* ---------------- MAIN ---------------- */
int main() {
    int i; // pre-C99
    int chain_size = 1;
    Block *chain[100]; // simple array
    chain[0] = create_genesis_block();

    add_block(chain, &chain_size, "First block data");
    add_block(chain, &chain_size, "Second block data");

    // Mine the second block for demo
    mine_block(chain[1], 4);

    // Print the blockchain
    for (i = 0; i < chain_size; i++) {
        printf("Block %d\n", chain[i]->index);
        printf("Timestamp: %ld\n", chain[i]->timestamp);
        printf("Data: %s\n", chain[i]->data);
        printf("Nonce: %d\n", chain[i]->nonce);
        printf("Hash: %s\n", chain[i]->hash);
        printf("Previous Hash: %s\n\n", chain[i]->previous_hash);
    }

    // Validate chain
    if (is_chain_valid(chain, chain_size))
        printf("Blockchain is valid!\n");
    else
        printf("Blockchain is invalid!\n");

    return 0;
}

