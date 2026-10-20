# Compilar en la Raspberry Pi (requiere wiringPi)
CC      = gcc
CFLAGS  = -Wall -O2
LDLIBS  = -lwiringPi -lpthread
SRC     = $(wildcard src/*.c)
BIN     = $(patsubst src/%.c,bin/%,$(SRC))

all: $(BIN)

bin/%: src/%.c | bin
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

bin:
	mkdir -p bin

clean:
	rm -rf bin

.PHONY: all clean
