# --- Variablen ----------------------------------------------
CC     = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

# TODO - Aufgabe 3: Füge targets für "roboter", "countdown.o", "main.o" hinzu.

clean:
    rm -f *.o *.i *.s roboter
