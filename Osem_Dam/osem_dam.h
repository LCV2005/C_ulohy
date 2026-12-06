#ifndef OSEM_DAM_H
#define OSEM_DAM_H

#define VELKOST 8

typedef enum {
    REZIM_FIRST,
    REZIM_ALL,
    REZIM_COUNT
} Rezim;

typedef int (*RiesenieCallback)(const int stlpce[VELKOST], Rezim rezim, int poradie);

int damy_ries(Rezim rezim, int *pocet_rieseni, RiesenieCallback na_riesenie);

#endif