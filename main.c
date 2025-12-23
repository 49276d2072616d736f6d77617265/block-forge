#include "crypto.h"
#include "blockchain.h"
#include "mempool.h"
#include "p2p.h"
#include "miner.h"
#include <stdio.h>
#include <string.h>
#include <pthread.h>

int main(){
    pthread_t server_thread,miner_thread_tid;

    // peers: exemplo para teste local
    peer_count=8;
    strcpy(peers[0].ip,"127.0.0.1");
    peers[0].port=3333;

    pthread_create(&server_thread,NULL,p2p_server_func,NULL);
    pthread_detach(server_thread);

    // transações iniciais
    tx_t tx1={0}; memcpy(tx1.from,"wallet_A",8); memcpy(tx1.to,"wallet_B",8); tx1.amount=10;
    tx_t tx2={0}; memcpy(tx2.from,"wallet_C",8); memcpy(tx2.to,"wallet_D",8); tx2.amount=20;

    add_tx_to_mempool(&tx1);
    add_tx_to_mempool(&tx2);

    broadcast_tx(&tx1);
    broadcast_tx(&tx2);

    pthread_create(&miner_thread_tid,NULL,miner_thread_func,NULL);
    pthread_join(miner_thread_tid,NULL);

    printf("[*] Node exiting.\n");
    return 0;
}
