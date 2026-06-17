#include <stdlib.h>
#include <stdio.h>

#include "tuning.h"


// ** struct definitions

struct tuning {
    enum {ALGORITHM, TABLE, ADAPTIVE } type;
    union {
        enum algorithm   algorithm;
        struct table    *table;
        struct adaptive *adaptive;
    };
};

// ** forward declarations

static enum error  _init         (struct tuning *, enum collective);
static void        _dispose      (struct tuning *);

static enum error _init_cvar     (struct tuning *, enum collective);
static enum error _init_table    (struct tuning *, enum collective);
static enum error _init_adaptive (struct tuning *, enum collective);


// ** tuning.h functions

struct tuning *create()
{
    char *names[] = { COLLECTIVES(AS_STRINGS) };
    enum collective collectives[] = { COLLECTIVES(AS_KEYWORDS) };

    struct tuning *tuning = malloc(NUM_COLLECTIVE * sizeof(struct tuning));

    /* NULL check */
    if (!tuning) { return NULL; }

    /* try to initialize */
    for (int i = 0; i < NUM_COLLECTIVE; ++i) {
        enum error error;

        printf("Creating tuning for %s. \n", names[collectives[i]]);
        error = _init(&tuning[i], collectives[i]);

        if (SUCCESS != error) {
            /* initialization failed, cleanup resources */
            while (i--) { _dispose(&tuning[i]); }

            free(tuning);
            printf("Failed.\n");
            return NULL;
        }
    }

    return tuning;
}
void destroy(struct tuning **tuning) 
{
    /* NULL check */
    if (!*tuning) { return; }

    /* cleanup internal resources */
    for (int i = 0; i < NUM_COLLECTIVE; ++i) {
        _dispose(&(*tuning)[i]);
    }

    /* destroy handle */
    free(*tuning);
    *tuning = NULL;
}
enum error invoke(struct tuning *tuning, const struct params params)
{
    enum collective collective = params.type;
    
    switch (tuning[collective].type) {
        case ALGORITHM: return algorithm_invoke(tuning[collective].algorithm, params);
        case TABLE:     return table_invoke(tuning[collective].table, params);
        case ADAPTIVE:  return adaptive_invoke(tuning[collective].adaptive, params);
        default:        return ERROR;
    }
}


// ** private functions

static enum error _init(struct tuning *tuning, enum collective collective) 
{
    printf("\t Using CVAR.\n");
    if (SUCCESS == _init_cvar(tuning, collective))     { return SUCCESS; }
    printf("\t Using table.\n");
    if (SUCCESS == _init_table(tuning, collective))    { return SUCCESS; }
    printf("\t Using adaptive.\n");
    if (SUCCESS == _init_adaptive(tuning, collective)) { return SUCCESS; }

    return ERROR;
}
static void _dispose(struct tuning *tuning)
{
    switch (tuning->type) {
        case ALGORITHM:                                     break;
        case TABLE: table_destroy(&tuning->table);          break;
        case ADAPTIVE: adaptive_destroy(&tuning->adaptive); break;
        default:;
    }
}

static enum error _init_cvar(struct tuning *tuning, enum collective collective) 
{
    enum algorithm cvar = algorithm_get_cvar(collective);  

    if (!algorithm_is_valid(cvar, collective)) { return ERROR; }

    *tuning = (struct tuning) {
        .type = ALGORITHM,
        .algorithm = cvar,
    };

    return SUCCESS;
}
static enum error _init_table    (struct tuning *tuning, enum collective collective) 
{
    struct table *table = table_create(collective);

    if (!table) { return ERROR; }

    *tuning = (struct tuning) {
        .type = TABLE,
        .table = table,
    }; 
    
    return SUCCESS;
}
static enum error _init_adaptive (struct tuning *tuning, enum collective collective)
{
    struct adaptive *adaptive = adaptive_create(collective);

    if (!adaptive) { return ERROR; }

    *tuning = (struct tuning) {
        .type = ADAPTIVE,
        .adaptive = adaptive,
    }; 
    
    return SUCCESS;
}
