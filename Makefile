CC=gcc
CFLAGS=-Wall -Wextra -O2 -pthread -Iinclude
LDFLAGS=-lssl -lcrypto

SRCS=main.c core/crypto.c core/blockchain.c core/mempool.c core/p2p.c core/miner.c
TARGET=out/my-blockchain

# Cria a lista de objetos em build/, mantendo a estrutura de pastas
OBJS=$(patsubst %.c,build/%.o,$(SRCS))

all: $(TARGET)

# Linka o executável
$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(OBJS) -o $@ $(LDFLAGS)

# Compila cada .c em build/, criando diretórios se necessário
build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build/* out/*
