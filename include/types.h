#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>

#define MAX_MEMPOOL 100

typedef struct {
    uint8_t from[32];
    uint8_t to[32];
    uint64_t amount;
} tx_t;

#endif
