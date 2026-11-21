CC = gcc
CFLAGS = -Wall -Wextra -std=c99

SHARED = rover.c maps.c input.c display.c save.c
HEADERS = rover.h maps.h input.h display.h save.h

all: game tests

game: main.c $(SHARED) $(HEADERS)
	$(CC) $(CFLAGS) main.c $(SHARED) -o game

tests: tests.c $(SHARED) $(HEADERS)
	$(CC) $(CFLAGS) tests.c $(SHARED) -o tests

test: tests
	./tests

clean:
	rm -f game tests

.PHONY: all test clean
