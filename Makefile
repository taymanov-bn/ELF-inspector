C= gcc
CFLAGS = -Wall -Wextra -O2
TARGET = dump
SRC = src/main.c
INCLUDE = -I include/

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

install: $(TARGET)
	mkdir -p ~/.local/bin
	cp $(TARGET) ~/.local/bin/$(TARGET)

clean:
	rm -f $(TARGET) *.o
