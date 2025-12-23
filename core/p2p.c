#include "p2p.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdlib.h>

peer_t peers[MAX_PEERS];
int peer_count=0;

int connect_peer(peer_t *p){
    int sock = socket(AF_INET,SOCK_STREAM,0);
    if(sock<0) return -1;
    struct sockaddr_in addr;
    addr.sin_family=AF_INET;
    addr.sin_port=htons(p->port);
    inet_pton(AF_INET,p->ip,&addr.sin_addr);
    if(connect(sock,(struct sockaddr*)&addr,sizeof(addr))<0){
        close(sock);
        return -1;
    }
    return sock;
}

void send_chain(int sock){
    block_t *blocks;
    int count;
    if(read_all_blocks(&blocks,&count)!=0) return;
    msg_header_t hdr = {MSG_CHAIN_RESPONSE,count*sizeof(block_t)};
    write(sock,&hdr,sizeof(hdr));
    write(sock,blocks,count*sizeof(block_t));
    free(blocks);
}

int receive_chain(int sock){
    msg_header_t hdr;
    if(read(sock,&hdr,sizeof(hdr))!=sizeof(hdr)) return -1;
    if(hdr.type!=MSG_CHAIN_RESPONSE) return -1;
    int nblocks = hdr.length/sizeof(block_t);
    block_t *blocks = malloc(sizeof(block_t)*nblocks);
    if(read(sock,blocks,hdr.length)!=hdr.length){ free(blocks); return -1; }

    // validar chain completa
    for(int i=1;i<nblocks;i++){
        block_hash(&blocks[i-1]);
        if(memcmp(blocks[i].prev_hash,blocks[i-1].hash,32)!=0){
            free(blocks);
            printf("[!] Received invalid chain from peer\n");
            return -1;
        }
        block_hash(&blocks[i]);
    }

    replace_chain(blocks,nblocks);
    free(blocks);
    return 0;
}

void request_chain_from_peer(peer_t *p){
    int sock = connect_peer(p);
    if(sock<0) return;
    msg_header_t hdr={MSG_CHAIN_REQUEST,0};
    write(sock,&hdr,sizeof(hdr));
    receive_chain(sock);
    close(sock);
}

void broadcast_block(block_t *b){
    for(int i=0;i<peer_count;i++){
        int sock = connect_peer(&peers[i]);
        if(sock>=0){
            msg_header_t hdr={MSG_BLOCK,sizeof(block_t)};
            write(sock,&hdr,sizeof(hdr));
            write(sock,b,sizeof(block_t));
            close(sock);
            printf("[+] Broadcasted block %lu to peer %s:%d\n",b->index,peers[i].ip,peers[i].port);
        }
    }
}

void handle_peer_msg(int sock){
    msg_header_t hdr;
    if(read(sock,&hdr,sizeof(hdr))!=sizeof(hdr)) return;

    if(hdr.type==MSG_CHAIN_REQUEST){
        send_chain(sock);
    }else if(hdr.type==MSG_CHAIN_RESPONSE){
        receive_chain(sock);
    }else if(hdr.type==MSG_TX){
        tx_t tx;
        if(read(sock,&tx,sizeof(tx_t))==sizeof(tx_t)){
            add_tx_to_mempool(&tx);
            printf("[+] Received TX from peer %s\n","peer");
        }
    }else if(hdr.type==MSG_BLOCK){
        block_t b;
        if(read(sock,&b,sizeof(block_t))==sizeof(block_t)){
            block_t last;
            if(read_last_block(&last)==0){
                if(memcmp(b.prev_hash,last.hash,32)==0){
                    write_block(&b);
                    printf("[+] Accepted block %lu from peer\n",b.index);
                }else if(b.index>last.index){
                    printf("[*] Peer has longer chain, requesting full chain...\n");
                    request_chain_from_peer(&peers[0]);
                }
            }else{
                write_block(&b);
                printf("[+] Accepted first block from peer\n");
            }
        }
    }
}

void *p2p_server_func(void *arg){
    int sockfd,new_sock;
    struct sockaddr_in serv_addr,cli_addr;
    socklen_t clilen=sizeof(cli_addr);

    sockfd=socket(AF_INET,SOCK_STREAM,0);
    if(sockfd<0){ perror("socket"); return NULL; }

    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=INADDR_ANY;
    serv_addr.sin_port=htons(PORT);

    if(bind(sockfd,(struct sockaddr*)&serv_addr,sizeof(serv_addr))<0){ perror("bind"); return NULL; }
    if(listen(sockfd,5)<0){ perror("listen"); return NULL; }

    printf("[*] P2P server listening on port %d\n",PORT);

    while(1){
        new_sock=accept(sockfd,(struct sockaddr*)&cli_addr,&clilen);
        if(new_sock>=0){
            char client_ip[INET_ADDRSTRLEN];
            inet_ntop(AF_INET,&cli_addr.sin_addr,client_ip,sizeof(client_ip));
            printf("[*] Connection from %s\n",client_ip);

            handle_peer_msg(new_sock);
            close(new_sock);
        }
    }
    return NULL;
}
