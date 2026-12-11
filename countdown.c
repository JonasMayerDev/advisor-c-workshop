#include <stdio.h>
#include "countdown.h"

// TODO - Aufgabe 3: Ergänze die implementierung der Funktion we_will_rock
int we_will_rock() {
    int start;
    scanf("%d", &start);
    if (start < 0) return 0;

    for (int i = start; i >= 0; i--) {
        if (i % 3 == 0) printf("Clap!\n");
        else printf("Stomp\n");
    }
    printf("We will Rock YOU!\n");

    return start / 3 + 1;
}