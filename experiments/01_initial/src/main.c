#include <stdlib.h>
#include <stdio.h>
#include "tuning.h"

const int g_ppn = 2, g_nprocs = 2;
const char *g_filename = NULL;
const enum algorithm g_bcast   = BINOMIAL;
const enum algorithm g_reduce  = BINOMIAL;
const enum algorithm g_scatter = BINOMIAL;


int main()
{
    struct tuning *tuning;
    managed (tuning = create(), destroy(&tuning)) {
        struct params bcast =
        { 
            .type = BCAST, 
            .bcast = {1, 2, 3},
        };
        struct params reduce =
        { 
            .type = REDUCE, 
            .reduce = {1, 2},
        };
        struct params scatter =
        { 
            .type = SCATTER, 
            .scatter = {1},
        };

        invoke(tuning, bcast);
        invoke(tuning, reduce);
        invoke(tuning, scatter);
    } else printf("Could not allocate resources.\n");

    return 0;
}