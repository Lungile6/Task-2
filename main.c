#include <stdio.h>
#include <string.h>
#include "blockchain.h"

int main() {
    Block chain[10];
    int size = 0;

    // Task 1: Genesis block
    chain[0] = create_genesis_block();
    size = 1;

    // Task 2: Add block 1
    strcpy(chain[size].data, "Alice pays Bob 10 BTC");
    size = add_block(chain, size);

    // Add block 2
    strcpy(chain[size].data, "Bob pays Charlie 5 BTC");
    size = add_block(chain, size);

    // Print chain
    for (int i = 0; i < size; i++) {
        printf("Block %d:\n", chain[i].index);
        printf("  Timestamp: %d\n", chain[i].timestamp);
        printf("  Data: %s\n", chain[i].data);
        printf("  Prev Hash: %s\n", chain[i].previous_hash);
        printf("  Hash: %s\n\n", chain[i].hash);
    }

    return 0;
}
