CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic

main: main.c
	$(CC) $(CFLAGS) main.c -o main

clean:
	rm -f main

.PHONY: clean