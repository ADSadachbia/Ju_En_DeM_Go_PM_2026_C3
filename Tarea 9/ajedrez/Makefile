CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I../vendor/ncurses -I../vendor/ncurses/ncursesw
LDFLAGS = -l:libncursesw.so.6 -l:libtinfo.so.6

SRC_DIR = src
OBJ_DIR = build
TARGET = ajedrez

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

run: all
	./$(TARGET)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)
