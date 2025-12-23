#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include <stdint.h>
#include "crypto.h"
#include "types.h"

#define CHAIN_FILE "chain.dat"

typedef struct {
    uint64_t index;
    uint64_t timestamp;
    uint8_t prev_hash[32];
    tx_t txs[MAX_MEMPOOL];
    int tx_count;
    uint64_t nonce;
    uint8_t hash[32];
} block_t;

void block_hash(block_t *b);
block_t genesis_block();
int write_block(block_t *b);
int read_last_block(block_t *out);
int read_all_blocks(block_t **blocks, int *count);
int replace_chain(block_t *new_blocks, int n);
block_t new_block();
int verify_chain();

#endif
