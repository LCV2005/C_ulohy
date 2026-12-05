#ifndef ZASOBNIK_RAD_H
#define ZASOBNIK_RAD_H

#define KAPACITA 16

/* Štruktúra pre zásobník (LIFO) */
typedef struct {
    int prvky[KAPACITA];
    int pocet;
} Zasobnik;

/* Štruktúra pre kruhový rad (FIFO) */
typedef struct {
    int prvky[KAPACITA];
    int zaciatok;
    int koniec;
    int pocet;
} Rad;

/* Funkcie pre zásobník */
void zasobnik_init(Zasobnik *z);
int zasobnik_vloz(Zasobnik *z, int hodnota);
int zasobnik_odober(Zasobnik *z, int *hodnota);
int zasobnik_pocet(const Zasobnik *z);

/* Funkcie pre rad */
void rad_init(Rad *r);
int rad_vloz(Rad *r, int hodnota);
int rad_odober(Rad *r, int *hodnota);
int rad_pocet(const Rad *r);

#endif