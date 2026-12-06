CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = dump

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET)

install: $(TARGET)
	mkdir -p ~/.local/bin
	cp $(TARGET) ~/.local/bin/$(TARGET)

clean:
	rm -f $(TARGET) *.o
