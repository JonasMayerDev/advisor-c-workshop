#include <stdio.h>
#include "countdown.h"

// TODO - Aufgabe 2: Ergänze die Funktion we_will_rock
/*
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
*/

// TODO - Aufgabe 4: Ergänze die Funktion choreografie 

// TODO - Aufgabe 5: Ergänze das struct robot und die Funktion cmon_do_something 


int main(void) {        // Hier startet jedes C-Programm
    int times = we_will_rock(9);
    printf("%d mal geklatscht.\n", times);

    return 0;           // 0 = alles hat geklappt
}