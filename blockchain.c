#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "blockchain.h"

int add_block(Block *chain[], int *size, const char *data) {
    // 1. Allocate memory for the new block
    Block *new_block = (Block *)malloc(sizeof(Block));
    if (new_block == NULL) return -1;

    // 2. Set block data
    new_block->index = *size;
    new_block->timestamp = time(NULL);
    strncpy(new_block->data, data, 255);
    new_block->nonce = 0;

    // 3. Link to the previous block's hash
    // The previous block is at index (*size - 1)
    strcpy(new_block->previous_hash, chain[*size - 1]->hash);

    // 4. Generate hash for the new block (and mine if required)
    hash_block(new_block);

    // 5. Add to chain and update size
    chain[*size] = new_block;
    (*size)++;

    return 0;
}
