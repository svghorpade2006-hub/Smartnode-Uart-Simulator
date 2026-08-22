CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = smartnode

all: $(TARGET)

$(TARGET): main.c smartnode.c uart.c smartnode.h
	$(CC) $(CFLAGS) -o $(TARGET) main.c smartnode.c uart.c

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
