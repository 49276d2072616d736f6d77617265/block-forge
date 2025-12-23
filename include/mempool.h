#ifndef MEMPOOL_H
#define MEMPOOL_H

#include "blockchain.h"
#include <unistd.h>
#include "types.h"
#include <pthread.h>

#define MAX_MEMPOOL 100

// typedef struct {
//     uint8_t from[32];
//     uint8_t to[32];
//     uint64_t amount;
// } tx_t;

extern tx_t mempool[MAX_MEMPOOL];
extern int mempool_count;
extern pthread_mutex_t mempool_lock;

void add_tx_to_mempool(tx_t *tx);
void broadcast_tx(tx_t *tx);

#endif
