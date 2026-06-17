#include <stdlib.h>
#include <stdio.h>
#include "tuning.h"

const int g_ppn = 8, g_nprocs = 3;
const char *g_filename = NULL;
const enum atype g_bcast   = UNKNOWN;
const enum atype g_reduce  = BINOMIAL;
const enum atype g_scatter = BINOMIAL;


int main(void)
{
    tuning_init();
    
    struct collectives *collectives;
    managed (collectives = tuning.ops.collectives.create(), tuning.ops.collectives.destroy(&collectives)) {

        union params bcast   = { .bcast   = {1, 2, 3}, };
        union params reduce  = { .reduce  = {1, 2}, };
        union params scatter = { .scatter = {1}, };

        collectives->bcast->invoke(collectives->bcast, bcast);
        collectives->reduce->invoke(collectives->reduce, reduce);
        collectives->scatter->invoke(collectives->scatter, scatter);

    } else printf("Could not allocate resources.\n");

    return 0;
}