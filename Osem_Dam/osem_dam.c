#include <stddef.h>
#include "osem_dam.h"


static int je_bezpecne(const int stlpce[VELKOST], int riadok, int stlpec) {
    for (int i = 0; i < riadok; i++) {
        int rozdiel_riadkov = riadok - i;
        int rozdiel_stlpcov = stlpec - stlpce[i];

        if (rozdiel_stlpcov < 0) {
            rozdiel_stlpcov = -rozdiel_stlpcov;
        }

        
        if (stlpce[i] == stlpec || rozdiel_riadkov == rozdiel_stlpcov) {
            return 0;
        }
    }
    return 1;
}

/*backtracking*/
static int hladaj_rekurzivne(int stlpce[VELKOST], int riadok, Rezim rezim,
                             int *pocet, int *chyba_zapisu,
                             RiesenieCallback na_riesenie) {
    if (riadok == VELKOST) {
        (*pocet)++;
        if (na_riesenie != NULL && !na_riesenie(stlpce, rezim, *pocet)) {
            *chyba_zapisu = 1;
            return 1;
        }
        return (rezim == REZIM_FIRST);
    }

    for (int stlpec = 0; stlpec < VELKOST; stlpec++) {
        if (je_bezpecne(stlpce, riadok, stlpec)) {
            stlpce[riadok] = stlpec;

            if (hladaj_rekurzivne(stlpce, riadok + 1, rezim, pocet, chyba_zapisu, na_riesenie)) {
                stlpce[riadok] = -1;
                return 1;
            }

            
            stlpce[riadok] = -1;
        }
    }

    return 0;
}

int damy_ries(Rezim rezim, int *pocet_rieseni, RiesenieCallback na_riesenie) {
    int stlpce[VELKOST];
    int chyba_zapisu = 0;

    for (int i = 0; i < VELKOST; i++) {
        stlpce[i] = -1;
    }

    *pocet_rieseni = 0;
    hladaj_rekurzivne(stlpce, 0, rezim, pocet_rieseni, &chyba_zapisu, na_riesenie);

    return !chyba_zapisu;
}