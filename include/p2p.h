#ifndef P2P_H
#define P2P_H

#include <arpa/inet.h>
#include "blockchain.h"
#include "mempool.h"

#define MAX_PEERS 10
#define PORT 3333

typedef struct {
    char ip[INET_ADDRSTRLEN];
    int port;
} peer_t;

extern peer_t peers[MAX_PEERS];
extern int peer_count;

#define MSG_CHAIN_REQUEST 1
#define MSG_CHAIN_RESPONSE 2
#define MSG_TX 3
#define MSG_BLOCK 4

typedef struct {
    uint8_t type;
    uint32_t length;
} msg_header_t;

int connect_peer(peer_t *p);
void send_chain(int sock);
int receive_chain(int sock);
void request_chain_from_peer(peer_t *p);
void broadcast_block(block_t *b);
void handle_peer_msg(int sock);
void *p2p_server_func(void *arg);

#endif
