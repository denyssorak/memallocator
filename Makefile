CC = gcc
CFLAGS = -Wall -Wextra -O2
# LFLAGS = -lncurses -lm

TARGET = main

SRC_DIR = src
OBJ_DIR = obj

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

LIB_NAME = libmemalloc.a
LIB_SRCS = $(filter-out $(SRC_DIR)/main.c, $(SRCS))
LIB_OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(LIB_SRCS))

static: $(LIB_NAME)

$(LIB_NAME): $(LIB_OBJS)
	ar rcs $@ $^

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

run: $(TARGET)
	./$(TARGET)

.PHONY: clean
clean:
	rm -f $(OBJS) $(TARGET) $(LIB_NAME)
	rmdir $(OBJ_DIR) 2>/dev/null || true
