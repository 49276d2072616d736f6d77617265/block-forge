#include "mempool.h"
#include "p2p.h"
#include <stdio.h>
#include <string.h>

tx_t mempool[MAX_MEMPOOL];
int mempool_count = 0;
pthread_mutex_t mempool_lock = PTHREAD_MUTEX_INITIALIZER;

void add_tx_to_mempool(tx_t *tx) {
    pthread_mutex_lock(&mempool_lock);
    if (mempool_count < MAX_MEMPOOL) {
        mempool[mempool_count++] = *tx;
        printf("[*] Transaction added to mempool (%d/%d) from %s -> %s amount=%lu\n",
               mempool_count, MAX_MEMPOOL, tx->from, tx->to, tx->amount);
    } else {
        printf("[!] Mempool full, transaction rejected\n");
    }
    pthread_mutex_unlock(&mempool_lock);
}

void broadcast_tx(tx_t *tx) {
    extern int peer_count;
    extern peer_t peers[MAX_PEERS];

    for (int i=0;i<peer_count;i++){
        int sock = connect_peer(&peers[i]);
        if(sock>=0){
            msg_header_t hdr = {MSG_TX,sizeof(tx_t)};
            write(sock,&hdr,sizeof(hdr));
            write(sock,tx,sizeof(tx_t));
            close(sock);
            printf("[+] Broadcasted transaction from %s to peer %s:%d\n",tx->from,peers[i].ip,peers[i].port);
        }
    }
}
