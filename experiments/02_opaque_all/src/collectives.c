#include <stdlib.h>
#include <stdio.h>

#include "tuning.h"


// ** struct definitions

struct collectives {
    enum { ALGORITHM, TABLE, AUTOTUNING } type : 2;
    union {
        enum algorithm     algorithm;
        struct table      *table;
        struct autotuning *autotuning;
    };
};


// ** forward declarations

static struct collectives *create        (void);
static void                destroy       (struct collectives **collectives);
static enum error          invoke        (struct collectives *collectives, const struct params params);

static enum error          init          (struct collectives *, enum collective);
static void                dispose       (struct collectives *);

static enum error          init_cvar     (struct collectives *, enum collective);
static enum error          init_table    (struct collectives *, enum collective);
static enum error          init_adaptive (struct collectives *, enum collective);


// ** tuning.ops.h

void collectives(void)
{
    tuning.ops.collectives.create  = create;
    tuning.ops.collectives.destroy = destroy;
    tuning.ops.collectives.invoke  = invoke;
}


// ** collectives.c

static struct collectives *create (void)
{
    enum collective collectives[] = { COLLECTIVES(AS_KEYWORDS) };

    /* create an array of collectives, one for each collective. */
    struct collectives *collectives = malloc(NUM_COLLECTIVE * sizeof(struct collectives));

    /* NULL check */
    if (!collectives) { return NULL; }

    /* try to initialize */
    for (int i = 0; i < NUM_COLLECTIVE; ++i) {
        enum error error;

        error = _init(&collectives[i], collectives[i]);

        if (SUCCESS != error) {
            /* initialization failed, cleanup resources */
            while (i--) { dispose(&collectives[i]); }

            free(collectives);

            return NULL;
        }
    }

    return collectives;
}
static void destroy (struct collectives **collectives) 
{
    /* NULL check */
    if (!*collectives) { return; }

    /* cleanup internal resources for each collective */
    for (int i = 0; i < NUM_COLLECTIVE; ++i) {
        dispose(&(*collectives)[i]);
    }

    /* destroy handle */
    free(*collectives);
    *collectives = NULL;
}
static enum error invoke (struct collectives *collectives, const struct params params)
{
    enum collective collective = params.type;
    
    switch (collectives[collective].type) {
        case ALGORITHM: 
            return tuning.ops.algorithm.invoke(collectives[collective].algorithm, params);
        case TABLE:     
            return tuning.ops.table.invoke(collectives[collective].table, params);
        case AUTOTUNING:  
            return tuning.ops.autotuning.invoke(collectives[collective].autotuning, params);
        default:        
            return ERROR;
    }
}

static enum error init (struct collectives *collectives, enum collective collective) 
{
    if (SUCCESS == _init_cvar(collectives, collective))     { return SUCCESS; }
    if (SUCCESS == _init_table(collectives, collective))    { return SUCCESS; }
    if (SUCCESS == _init_adaptive(collectives, collective)) { return SUCCESS; }

    return ERROR;
}
static void dispose (struct collectives *collectives)
{
    switch (collectives->type) {
        case ALGORITHM:                                     
            break;
        case TABLE: 
            tuning.ops.table.destroy(&collectives->table);          
            break;
        case AUTOTUNING: 
            tuning.ops.autotuning.destroy(&collectives->autotuning); 
            break;
        default:                                            
            break;
    }
}

static enum error init_cvar (struct collectives *collectives, enum collective collective) 
{
    enum algorithm cvar = tuning.ops.algorithm.get_cvar(collective);  

    if (!tuning.ops.algorithm.is_valid(cvar, collective)) { return ERROR; }

    *collectives = (struct collectives) {
        .type = ALGORITHM,
        .algorithm = cvar,
    };

    return SUCCESS;
}
static enum error init_table (struct collectives *collectives, enum collective collective) 
{
    struct table *table = tuning.ops.table.create(collective);

    if (!table) { return ERROR; }

    *collectives = (struct collectives) {
        .type = TABLE,
        .table = table,
    }; 
    
    return SUCCESS;
}
static enum error init_adaptive (struct collectives *collectives, enum collective collective)
{
    struct autotuning *autotuning = 
    tuning.ops.autotuning.create(
        collective, (enum algorithm []) { ALGORITHMS(AS_KEYWORDS) }, NUM_ALGORITHM
    );

    if (!autotuning) { return ERROR; }

    *collectives = (struct collectives) {
        .type = AUTOTUNING,
        .autotuning  = autotuning,
    }; 
    
    return SUCCESS;
}
