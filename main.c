#include <stdio.h>
#include "blockchain.h"

int main() {
    // Array of pointers to Block structs as defined in blockchain.h
    Block *chain[10]; 
    int size = 0;

    // 1. Create Genesis Block
    // create_genesis_block returns a Block*, so we assign it directly
    chain[0] = create_genesis_block();
    size++;

    // 2. Add blocks 2 and 3
    // Note: Pass &size so the function can increment the actual variable
    add_block(chain, &size, "Transaction: Alice -> Bob 5 BTC");
    add_block(chain, &size, "Transaction: Bob -> Charlie 2 BTC");

    // 3. Print the results
    // Using C99 style loop (requires -std=c99 flag)
    for (int i = 0; i < size; i++) {
        printf("--- BLOCK %d ---\n", chain[i]->index);
        printf("Data: %s\n", chain[i]->data);
        printf("Hash: %s\n", chain[i]->hash);
        printf("Prev: %s\n\n", chain[i]->previous_hash);
    }

    return 0;
}
