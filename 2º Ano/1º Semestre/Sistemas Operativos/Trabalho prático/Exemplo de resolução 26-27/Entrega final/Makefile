CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude -pthread

.PHONY: all central estafeta gerador clean

all: central estafeta gerador

central:
	mkdir -p bin
	$(CC) $(CFLAGS) -o bin/central src/central.c src/pedidos.c src/tarifador.c src/config.c

estafeta:
	mkdir -p bin
	$(CC) $(CFLAGS) -o bin/estafeta src/estafeta.c src/config.c

gerador:
	mkdir -p bin
	$(CC) $(CFLAGS) -o bin/gerador src/gerador.c src/config.c

clean:
	rm -rf bin
