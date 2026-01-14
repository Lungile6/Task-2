nclude <string.h>
#include <time.h>
#include "blockchain.h"

// Task 1: Hashing engine (assumed implemented)
extern void hash_block(Block *block);

// Task 1: Genesis block (assumed implemented)
extern Block create_genesis_block();

// Task 2: Add block to chain
int add_block(Block *chain, int size) {
    Block *prev = &chain[size - 1];
    Block *new_block = &chain[size];

    new_block->index = size;
    new_block->timestamp = (int)time(NULL);
    strcpy(new_block->previous_hash, prev->hash);
    new_block->nonce = 0;

    hash_block(new_block);  // Task 1 function
    return size + 1;
}
