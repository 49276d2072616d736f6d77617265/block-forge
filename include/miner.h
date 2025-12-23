#ifndef MINER_H
#define MINER_H

#include "blockchain.h"
#include "mempool.h"
#include "p2p.h"
#include <pthread.h>

#define DIFFICULTY 2
#define MAX_BLOCKS 20

int hash_meets_difficulty(uint8_t hash[32]);
void mine_block(block_t *b);
void *miner_thread_func(void *arg);

#endif
