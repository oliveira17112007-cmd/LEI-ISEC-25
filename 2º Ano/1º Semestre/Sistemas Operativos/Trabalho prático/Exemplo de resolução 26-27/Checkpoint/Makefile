CC      = gcc
CFLAGS  = -Wall -Wextra -std=gnu11 -g -Iinclude
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin


.PHONY: all clean central

all: central

central: $(BIN_DIR)/central

CENTRAL_OBJS = $(OBJ_DIR)/central.o $(OBJ_DIR)/config.o $(OBJ_DIR)/tarifador.o $(OBJ_DIR)/pedidos.o

$(BIN_DIR)/central: $(CENTRAL_OBJS) | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $(CENTRAL_OBJS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
