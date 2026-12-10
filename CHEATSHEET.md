# 🤖 C-Cheatsheet – Tanzroboter-Workshop

> Vorschau: `Strg + Umschalt + V` · Suchen: `Strg + F` · Terminal: `Strg + Ö`

**Inhalt:** [Terminal](#terminal--bauen) · [Grundgerüst](#grundger%C3%BCst) · [Datentypen](#datentypen--printf) · [Operatoren](#operatoren) · [Bedingungen](#bedingungen) · [Schleifen](#schleifen) · [Funktionen](#funktionen) · [Dateien](#mehrere-dateien) · [Makefile](#makefile) · [Pointer](#pointer) · [Strings](#strings) · [Heap](#stack--heap) · [Structs](#structs) · [Fehler](#h%C3%A4ufige-fehlermeldungen)

---

## Terminal & Bauen

| Befehl                | Bedeutung                                           |
|-----------------------|-----------------------------------------------------|
| `ls`                  | Dateien im Ordner anzeigen                          |
| `cd ordner` · `cd ..` | in Ordner wechseln · eine Ebene hoch                |
| `↑` / `↓`             | frühere Befehle durchblättern                       |
| `Strg + C`            | laufendes Programm abbrechen (z. B. Endlosschleife) |
| `clear`               | Terminal leeren                                     |

```bash
gcc datei.c -o programm             # übersetzen
./programm                          # starten  (./ = "im aktuellen Ordner")
gcc -Wall -Wextra a.c b.c -o prog   # mehrere Dateien + alle Warnungen
make · make clean        # mit Makefile bauen / starten / aufräumen
```

---

## Grundgerüst

```c
#include <stdio.h>              // Bibliothek für printf

int main(void) {                // hier startet jedes Programm
    printf("Hallo Robo!\n");    // \n = neue Zeile
    return 0;                   // 0 = alles ok
}
```

Jede Anweisung endet mit `;` · Blöcke in `{ }` · Kommentare: `// Zeile` oder `/* Block */`

## Datentypen & printf

| Typ         | Größe\*   | Beispiel                    | printf        | Merke                                                                                                     |
|-------------|-----------|-----------------------------|---------------|-----------------------------------------------------------------------------------------------------------|
| `bool`      | 1 Byte    | `bool isDancing = true;`    | `%d` → 1 / 0  | braucht `#include <stdbool.h>`                                                                            |
| `char`      | 1 Byte    | `char move = 'L';`          | `%c` · `%d`   | ist eine Zahl (ASCII): `'L'` = 76, `'R'` = 82, `'J'` = 74, `'\0'` = 0 → `'L' + 6 == 'R'` · einfache `' '` |
| `int`       | 4 Byte    | `int position = 5;`         | `%d`          | ganze Zahl · `7 / 2` → 3                                                                                  |
| `long`      | 8 Byte    | `long steps = 1234567890L;` | `%ld`         | große ganze Zahl                                                                                          |
| `float`     | 4 Byte    | `float speed = 1.5f;`       | `%f` · `%.1f` | Kommazahl, `f` am Ende                                                                                    |
| `double`    | 8 Byte    | `double battery = 7.42;`    | `%f` · `%.2f` | genauere Kommazahl                                                                                        |
| String      | Länge + 1 | `char name[] = "Robo";`     | `%s`          | `char`-Array mit `'\0'` am Ende · doppelte `" "`                                                          |
| Pointer     | 8 Byte    | `int *p = &position;`       | `%p`          | speichert eine Adresse                                                                                    |
| `sizeof(x)` | –         | `sizeof(int)`               | `%zu`         | Größe in Byte                                                                                             |

\* 64-Bit-Linux – auf dem Arduino Uno ist `int` nur **2 Byte**! · Sonderzeichen: `\n` `\t` `\\` `\"`

```c
printf("%s steht auf Feld %d\n", name, position);   // Robo steht auf Feld 5
```

Platzhalter und Werte in **gleicher Reihenfolge** – der Typ muss passen.

## Operatoren

| Art       | Operatoren        | Merke                                                      |
|-----------|-------------------|------------------------------------------------------------|
| Rechnen   | `+ - * / %`       | `7 / 2` → **3** (!) · `7.0 / 2` → 3.5 · `7 % 2` → 1 (Rest) |
| Kurzform  | `++ -- += -=`     | `beat++` · `x += 2` (= `x = x + 2`)                        |
| Vergleich | `== != < > <= >=` | Ergebnis 1 (wahr) / 0 (falsch)                             |
| Logik     | `&&` `\\|\|` `!`  | `pos >= 0 && pos <= 10` → auf der Bühne?                   |
| Bits      | `& \\| ^ ~ << >>` | `x << 1` = mal 2 · `x >> 1` = durch 2                      |

⚠️ `=` **weist zu**, `==` **vergleicht** · `&`/`|` arbeiten mit Bits, `&&`/`||` mit wahr/falsch

**Modulo zählt den Takt** – „ist `n` durch `k` teilbar?“ ⇔ `n % k == 0`

| beat       | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|------------|---|---|---|---|---|---|---|---|
| `beat % 4` | 0 | 1 | 2 | 3 | 0 | 1 | 2 | 3 |

## Bedingungen

**if / else** – von oben nach unten geprüft, höchstens **ein** Block läuft

```c
if (bedingung) { ... } else if (andere) { ... } else { ... }

if (battery < 10) printf("Akku leer!\n");
else              printf("Weitertanzen\n");
```

**switch** – ein Wert, viele Fälle (nur `int` / `char`, keine Strings)

```c
switch (wert) { case 1: ... break;  case 2: ... break;  default: ... }

switch (level) {
    case 1:  printf("Warm-up\n"); break;   // ohne break → läuft in den nächsten case!
    default: printf("Pause\n");
}
```

## Schleifen

**for** – wenn du weißt, wie oft

```c
for (start; bedingung; schritt) { ... }

for (int i = 1; i <= 4; i++) printf("Beat %d\n", i);   // Beat 1 … Beat 4
```

**while** – solange die Bedingung wahr ist (Schritt selbst schreiben, sonst Endlosschleife!)

```c
while (bedingung) { ... }

while (battery > 0) battery--;
```

**do-while** – läuft mindestens einmal, prüft erst danach

```c
do { ... } while (bedingung);    // Semikolon gehört dazu!

do { beat++; } while (beat < 4);
```

Rückwärts zählen: Schritt `i--` · Auf `<` vs. `<=` achten – sonst fehlt der letzte Wert.

## Funktionen

```c
rückgabetyp name(typ parameter1, typ parameter2) {
    ...
    return wert;                 // bei void kein Wert
}

int add(int a, int b) { return a + b; }       // Definition
int x = add(2, 3);                            // Aufruf → x = 5

void jump(int times) { printf("Jump x%d\n", times); }   // void = gibt nichts zurück
```

Muss **vor** dem Aufruf bekannt sein: weiter oben definieren oder Prototyp `int add(int a, int b);`

---

## Mehrere Dateien

| Datei | Inhalt                                      | Beispiel                   |
|-------|---------------------------------------------|----------------------------|
| `.c`  | Code mit Rumpf                              | `void stomp(void) { ... }` |
| `.h`  | nur Prototypen („Inhaltsverzeichnis“)       | `void stomp(void);`        |
| lib   | fertig kompiliert, z. B. `printf`, `strlen` | `#include <string.h>`      |

```c
/* moves.h */
#ifndef MOVES_H             // Include-Guard: nicht doppelt einbinden
#define MOVES_H
void stomp(void);
#endif

/* main.c und moves.c */
#include "moves.h"          // "..." = eigene Datei · <...> = System
```

Nur `.h` includen, nie `.c` · **alle** `.c`-Dateien an gcc übergeben: `gcc main.c moves.c -o roboter`

### Vom Quelltext zum Programm

| Schritt        | Was passiert                       | Befehl                | Ergebnis |
|----------------|------------------------------------|-----------------------|----------|
| 1 Präprozessor | `#include` / `#define` einkopieren | `gcc -E x.c -o x.i`   | `.i`     |
| 2 Compiler     | C → Assembler (Syntaxfehler!)      | `gcc -S x.c -o x.s`   | `.s`     |
| 3 Assembler    | → Maschinencode                    | `gcc -c x.c -o x.o`   | `.o`     |
| 4 Linker       | alle `.o` + Bibliotheken verbinden | `gcc a.o b.o -o prog` | Programm |

## Makefile

```make
CC     = gcc                       # Variablen → $(CC), $(CFLAGS)
CFLAGS = -Wall -Wextra -std=c11 -g

ziel: abhängigkeit1 abhängigkeit2  # Ziel wird neu gebaut, wenn sich eine Abhängigkeit geändert hat
	befehl                         # ← beginnt mit TAB, nicht Leerzeichen!

clean:
	rm -f *.o programm

.PHONY: clean                      # clean ist keine Datei, nur ein Name
```

- `make` baut das **erste** Ziel · `make clean` baut das Ziel `clean`
- Typisch: Programm hängt an `.o`-Dateien, jede `.o` an ihrer `.c` (+ `.h`)
- make baut nur neu, was sich geändert hat (testen: `touch datei.c`, dann `make`)

---

## Pointer

```c
int beat = 3;
int *p = &beat;     // &beat = Adresse von beat   → p zeigt auf beat
*p = 4;             // *p = Wert an der Adresse   → beat ist jetzt 4
printf("%p\n", (void *)p);
```

`int *p` in der Deklaration = „p ist ein Pointer“ · `*p` im Code = „Wert dort“

**Warum Pointer?** Funktionen bekommen **Kopien**. Zum Ändern brauchen sie die Adresse:

```c
void stepRight(int *position) { *position = *position + 1; }
stepRight(&pos);    // pos in main wird verändert
```

**Pointer-Arithmetik:** `p + 1` springt `sizeof(Typ)` Byte weiter (int: 4, char: 1) · `*(p + 1)` ist dasselbe wie `p[1]` · Array-Name = Adresse des 1. Elements · `p2 - p1` = Abstand in Elementen

## Strings

Ein String ist ein `char`-Array mit `'\0'` am Ende: `"LRJ"` → `'L' 'R' 'J' '\0'` (4 Byte)

```c
const char *p = text;       // zeigt aufs erste Zeichen (const = nur lesen)
while (*p != '\0') {        // bis zum Ende-Zeichen
    /* *p ist das aktuelle Zeichen */
    p++;                    // ein Zeichen weiter
}
```

| #include <string.h>    |                                       |
|------------------------|---------------------------------------|
| `strlen(s)`            | Länge **ohne** `'\0'`                 |
| `strcpy(ziel, quelle)` | kopieren – Ziel muss groß genug sein! |
| `strcat(ziel, quelle)` | hinten anhängen                       |
| `strcmp(a, b)`         | vergleichen: `0` = gleich             |

⚠️ `char *s = "LRJ";` ist ein **String-Literal** – nicht verändern, erst kopieren.

## Stack & Heap

|                 | Stack                                  | Heap                  |
|-----------------|----------------------------------------|-----------------------|
| Was liegt da?   | lokale Variablen, Parameter            | Speicher von `malloc` |
| Lebensdauer     | bis zum Ende des Blocks / der Funktion | bis `free`            |
| Aufräumen       | automatisch                            | **du**, mit `free`    |
| Adressen (hier) | `0x7ff…`                               | `0x55…`               |

Jeder Funktionsaufruf bekommt einen **Stack-Frame** – nach `return` sind seine Variablen weg.

```c
#include <stdlib.h>

int *werte = malloc(anzahl * sizeof(int));   // Byte bestellen → Adresse oder NULL
if (werte == NULL) {                         // Null-Check!
    return 1;
}
/* ... benutzen ... */
free(werte);                                 // zurückgeben
werte = NULL;                                // danach nicht mehr benutzen
```

Die 4 Klassiker: bei Strings `+ 1` für `'\0'` vergessen · Null-Check vergessen · `free` vergessen (Speicherleck) · nach `free` weiterbenutzen

## Structs

```c
typedef struct {
    char name[16];
    int  bpm;               // Tempo
    const char *choreo;     // Pointer auf die Choreografie
} Robot;

Robot robo = { .name = "Robo", .bpm = 120, .choreo = "LRJ" };   // auf dem Stack
robo.bpm = 128;             // Variable → Punkt

Robot *r = &robo;
r->bpm = 140;               // Pointer → Pfeil   (= (*r).bpm)

Robot *h = malloc(sizeof(Robot));   // auf dem Heap (Null-Check + free!)
```

Funktionen bekommen meist `Robot *r` – so wird nichts kopiert und das Original geändert.

---

## Häufige Fehlermeldungen

| Meldung                                  | Ursache                                                                 |
|------------------------------------------|-------------------------------------------------------------------------|
| `expected ';' before ...`                | Semikolon vergessen – meist in der Zeile **davor**                      |
| `'x' undeclared`                         | Variable nicht angelegt oder vertippt                                   |
| `implicit declaration of function '...'` | `#include` oder Prototyp fehlt                                          |
| `undefined reference to '...'`           | **Linker:** `.c`-Datei beim Bauen vergessen                             |
| `suggest parentheses around assignment`  | `=` statt `==` in der Bedingung                                         |
| `unused parameter '...'`                 | Parameter wird (noch) nicht benutzt – nur Warnung                       |
| `No such file or directory`              | Name/Ordner falsch – mit `ls` prüfen                                    |
| `missing separator` (make)               | Leerzeichen statt TAB                                                   |
| `No rule to make target ...` (make)      | Regel fehlt oder Dateiname falsch                                       |
| `Segmentation fault`                     | ungültiger Speicherzugriff: `NULL`, fehlendes `'\0'`, Literal verändert |
| `make: *** [...] Error 1`                | Programm hat Wert ≠ 0 zurückgegeben (`return 1;`)                       |

**Tipp:** Immer die **erste** Meldung zuerst beheben – der Rest sind oft Folgefehler. Hängst du fest? Im nächsten Aufgabenordner steckt die Lösung der vorherigen Aufgabe.