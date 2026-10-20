# Compilar en la Raspberry Pi (requiere wiringPi)
CC      = gcc
CFLAGS  = -Wall -O2
LDLIBS  = -lwiringPi -lpthread
SRC     = $(wildcard *.c)
BIN     = $(patsubst %.c,bin/%,$(SRC))

all: $(BIN)

bin/%: %.c | bin
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

bin:
	mkdir -p bin

clean:
	rm -rf bin

.PHONY: all clean
