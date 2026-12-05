#include "zasobnik_rad.h"

/* --- ZÁSOBNÍK (LIFO) --- */

void zasobnik_init(Zasobnik *z) {
    z->pocet = 0;
}

int zasobnik_vloz(Zasobnik *z, int hodnota) {
    if (z->pocet >= KAPACITA) {
        return 0; /* Plný zásobník */
    }
    z->prvky[z->pocet] = hodnota;
    z->pocet++;
    return 1;
}

int zasobnik_odober(Zasobnik *z, int *hodnota) {
    if (z->pocet <= 0) {
        return 0; /* Prázdny zásobník, *hodnota ostáva nezmenená */
    }
    z->pocet--;
    *hodnota = z->prvky[z->pocet];
    return 1;
}

int zasobnik_pocet(const Zasobnik *z) {
    return z->pocet;
}

/* --- KRUHOVÝ RAD (FIFO) --- */

void rad_init(Rad *r) {
    r->zaciatok = 0;
    r->koniec = 0;
    r->pocet = 0;
}

int rad_vloz(Rad *r, int hodnota) {
    if (r->pocet >= KAPACITA) {
        return 0; /* Plný rad */
    }
    r->prvky[r->koniec] = hodnota;
    r->koniec = (r->koniec + 1) % KAPACITA;
    r->pocet++;
    return 1;
}

int rad_odober(Rad *r, int *hodnota) {
    if (r->pocet <= 0) {
        return 0; /* Prázdny rad, *hodnota ostáva nezmenená */
    }
    *hodnota = r->prvky[r->zaciatok];
    r->zaciatok = (r->zaciatok + 1) % KAPACITA;
    r->pocet--;
    return 1;
}

int rad_pocet(const Rad *r) {
    return r->pocet;
}