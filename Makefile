# Makefile for the Signals Lab

CC = gcc

# The default 'all' target compiles all signal-related programs
all: signalab signal1 signal2 timer

# Original lab file
signalab: signal.c
	$(CC) signal.c -o signalab

# Problem 1
signal1: signal1.c
	$(CC) signal1.c -o signal1

# Problem 2
signal2: signal2.c
	$(CC) signal2.c -o signal2

# Problem 3 (Timer)
timer: timer.c
	$(CC) timer.c -o timer

.PHONY: clean
clean:
	rm -f signalab signal1 signal2 timer