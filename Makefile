# --- Variablen ----------------------------------------------
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

# TODO - Aufgabe 3: Füge targets für "roboter", "countdown.o", "main.o" hinzu.
roboter: main.o countdown.o
	$(CC) $(CFLAGS) -o roboter main.o countdown.o

countdown.o: countdown.c countdown.h
	$(CC) $(CFLAGS) -c countdown.c -o countdown.o

main.o: main.c countdown.h
	$(CC) $(CFLAGS) -c main.c -o main.o

clean:
	rm -f *.o *.i *.s roboter
