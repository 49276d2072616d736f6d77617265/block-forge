#include <pthread.h>   // Para pthread_mutex_lock/unlock
#include "mempool.h"   // Para mempool_lock
#include "blockchain.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void block_hash(block_t *b) {
    uint8_t buf[sizeof(block_t)-32];
    memcpy(buf,b,sizeof(block_t)-32);
    sha256(buf,sizeof(buf),b->hash);
}

block_t genesis_block() {
    block_t b = {0};
    b.index = 0;
    b.timestamp = time(NULL);
    memset(b.prev_hash,0,32);
    b.tx_count = 0;
    b.nonce = 0;
    block_hash(&b);
    return b;
}

int write_block(block_t *b) {
    FILE *f = fopen(CHAIN_FILE,"ab");
    if(!f) return -1;
    fwrite(b,sizeof(block_t),1,f);
    fclose(f);
    return 0;
}

int read_last_block(block_t *out) {
    FILE *f = fopen(CHAIN_FILE,"rb");
    if(!f) return -1;
    fseek(f,0,SEEK_END);
    long sz = ftell(f);
    if(sz<(long)sizeof(block_t)) { fclose(f); return -1; }
    fseek(f,-sizeof(block_t),SEEK_END);
    fread(out,sizeof(block_t),1,f);
    fclose(f);
    return 0;
}

int read_all_blocks(block_t **blocks, int *count) {
    FILE *f = fopen(CHAIN_FILE,"rb");
    if(!f) return -1;
    fseek(f,0,SEEK_END);
    long sz = ftell(f);
    fseek(f,0,SEEK_SET);
    int n = sz / sizeof(block_t);
    *blocks = malloc(sizeof(block_t)*n);
    fread(*blocks,sizeof(block_t),n,f);
    *count = n;
    fclose(f);
    return 0;
}

int replace_chain(block_t *new_blocks,int n) {
    FILE *f = fopen(CHAIN_FILE,"wb");
    if(!f) return -1;
    fwrite(new_blocks,sizeof(block_t),n,f);
    fclose(f);
    printf("[*] Local chain replaced with new chain (%d blocks)\n",n);
    return 0;
}

block_t new_block() {
    block_t prev;
    if(read_last_block(&prev)!=0){
        block_t g = genesis_block();
        write_block(&g);
        prev = g;
    }

    block_t b = {0};
    b.index = prev.index+1;
    b.timestamp = time(NULL);
    memcpy(b.prev_hash,prev.hash,32);

    extern tx_t mempool[MAX_MEMPOOL];
    extern int mempool_count;
    extern pthread_mutex_t mempool_lock;

    pthread_mutex_lock(&mempool_lock);
    b.tx_count = mempool_count;
    for(int i=0;i<mempool_count;i++)
        b.txs[i] = mempool[i];
    mempool_count = 0;
    pthread_mutex_unlock(&mempool_lock);

    printf("[*] Mining block %lu ...\n", b.index);

    extern void mine_block(block_t*);
    mine_block(&b);

    char prev_h[65],cur_h[65];
    hex(prev.hash,32,prev_h); prev_h[64]=0;
    hex(b.hash,32,cur_h); cur_h[64]=0;

    printf("[+] Block %lu mined\n    prev_hash: %s\n    nonce: %lu\n    hash: %s\n",
           b.index,prev_h,b.nonce,cur_h);

    return b;
}

int verify_chain() {
    FILE *f = fopen(CHAIN_FILE,"rb");
    if(!f) return -1;
    block_t prev,cur;
    if(fread(&prev,sizeof(block_t),1,f)!=1){ fclose(f); return -1; }
    while(fread(&cur,sizeof(block_t),1,f)==1){
        block_hash(&cur);
        if(memcmp(cur.prev_hash,prev.hash,32)!=0){
            fclose(f);
            return -1;
        }
        prev = cur;
    }
    fclose(f);
    return 0;
}
