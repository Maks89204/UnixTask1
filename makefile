#Makefile
CC = gcc
CFLAGS = -Wall -Wextra
TARGET = myprogram

all: $(TARGET)

$(TARGET): myprogram.c
	$(CC) $(CFLAGS) -o $(TARGET) myprogram.c

clean:
	rm -f $(TARGET)

.PHONY: all clean
