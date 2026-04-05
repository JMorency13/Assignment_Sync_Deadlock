# Makefile — HW3: Synchronization & Deadlock
# DO NOT MODIFY THIS FILE.

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -pedantic -g -fsanitize=address
LDFLAGS = -lpthread -fsanitize=address

.PHONY: all clean

all: prodcon detect

prodcon: part_a/prodcon.c part_a/prodcon.h
	$(CC) $(CFLAGS) -o prodcon part_a/prodcon.c $(LDFLAGS)

detect: part_b/detect.c part_b/detect.h
	$(CC) $(CFLAGS) -o detect part_b/detect.c $(LDFLAGS)

clean:
	rm -f prodcon detect
