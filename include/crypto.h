#ifndef CRYPTO_H
#define CRYPTO_H

#include <stdint.h>
#include <stddef.h>

void sha256(const uint8_t *data, size_t len, uint8_t out[32]);
void hex(const uint8_t *in, size_t len, char *out);

#endif
