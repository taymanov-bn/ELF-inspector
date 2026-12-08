C= gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude
TARGET = dump
SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

install: $(TARGET)
	mkdir -p ~/.local/bin
	cp $(TARGET) ~/.local/bin/$(TARGET)

clean:
	rm -f $(TARGET) $(OBJ)

.PHONY: ll install clean
