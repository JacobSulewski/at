#include "tuning.h"

// ** global interface

struct tuning tuning = {0};


// ** forward declarations (defined in respective files)

void collectives_init (struct tuning *);
void algorithm_init   (struct tuning *);
void table_init       (struct tuning *);


// ** functions 

void 
tuning_init (void) 
{
    struct tuning temp = {
        .globals = {
            .ppn      = &g_ppn,
            .nprocs   = &g_nprocs,
            .filename = &g_filename,
            .bcast    = &g_bcast,
            .reduce   = &g_reduce,
            .scatter  = &g_scatter,
        },
    };

    tuning.globals = temp.globals;

    collectives_init(&tuning);
    algorithm_init(&tuning);
    table_init(&tuning);

    tuning.initialized = 1;
}