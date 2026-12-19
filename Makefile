CC = gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude
DEBUG_CFLAGS = -Wall -Wextra -Werror -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -Iinclude
TARGET = dump
SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

debug:
	$(CC) $(DEBUG_CFLAGS) $(SRC) -o $(TARGET)-debug

install: $(TARGET)
	mkdir -p ~/.local/bin
	cp $(TARGET) ~/.local/bin/$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET)-debug $(OBJ) src/dump

.PHONY: all debug install clean
