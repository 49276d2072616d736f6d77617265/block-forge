#include "miner.h"
#include <stdio.h>
#include <unistd.h>

int hash_meets_difficulty(uint8_t hash[32]){
    for(int i=0;i<DIFFICULTY;i++)
        if(hash[i]!=0x00) return 0;
    return 1;
}

void mine_block(block_t *b){
    b->nonce = 0;
    while(1){
        block_hash(b);
        if(hash_meets_difficulty(b->hash)) break;
        b->nonce++;
    }
}

void *miner_thread_func(void *arg){
    int blocks_to_mine = MAX_BLOCKS;
    while(blocks_to_mine-->0){
        pthread_mutex_lock(&mempool_lock);
        int has_txs = mempool_count>0;
        pthread_mutex_unlock(&mempool_lock);

        if(!has_txs){ usleep(100000); continue; }

        block_t b = new_block();
        write_block(&b);

        if(verify_chain()==0) printf("[+] Blockchain OK\n");
        else printf("[!] Blockchain CORRUPTED\n");

        broadcast_block(&b);
    }
    printf("[*] Mining thread finished, all blocks mined.\n");
    return NULL;
}
