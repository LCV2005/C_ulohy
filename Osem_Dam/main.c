#include <stdio.h>
#include "osem_dam.h"

static int rovnake_retazce(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;
        }
        i++;
    }
    return a[i] == b[i];
}

/*Výpis šachovnice*/
static int vypis_sachovnicu(const int stlpce[VELKOST], Rezim rezim, int poradie) {
    if (rezim == REZIM_COUNT) {
        return 1;
    }

    if (rezim == REZIM_ALL && poradie > 1) {
        if (putchar('\n') == EOF) {
            return 0;
        }
    }

    for (int r = 0; r < VELKOST; r++) {
        for (int s = 0; s < VELKOST; s++) {
            char znak = '.';
            if (stlpce[r] == s) {
                znak = 'Q';
            }
            if (putchar(znak) == EOF) {
                return 0;
            }
        }
        if (putchar('\n') == EOF) {
            return 0;
        }
    }

    return 1;
}

int main(int argc, char *argv[]) {
    
    if (argc != 2) {
        fprintf(stderr, "Chyba: Zadajte prave jeden rezim (--first, --all alebo --count).\n");
        return 1;
    }

    
    Rezim rezim;
    if (rovnake_retazce(argv[1], "--first")) {
        rezim = REZIM_FIRST;
    } else if (rovnake_retazce(argv[1], "--all")) {
        rezim = REZIM_ALL;
    } else if (rovnake_retazce(argv[1], "--count")) {
        rezim = REZIM_COUNT;
    } else {
        fprintf(stderr, "Chyba: Neznamy rezim '%s'.\n", argv[1]);
        return 1;
    }

    
    int pocet = 0;
    if (!damy_ries(rezim, &pocet, vypis_sachovnicu)) {
        fprintf(stderr, "Chyba: Zlyhal zapis na vystup.\n");
        return 1;
    }

    
    if (rezim == REZIM_ALL) {
        if (printf("\npocet: %d\n", pocet) < 0) {
            fprintf(stderr, "Chyba: Zlyhal zapis na vystup.\n");
            return 1;
        }
    } else if (rezim == REZIM_COUNT) {
        if (printf("%d\n", pocet) < 0) {
            fprintf(stderr, "Chyba: Zlyhal zapis na vystup.\n");
            return 1;
        }
    }

    if (fflush(stdout) != 0) {
        fprintf(stderr, "Chyba: Zlyhal zapis na vystup.\n");
        return 1;
    }

    return 0;
}