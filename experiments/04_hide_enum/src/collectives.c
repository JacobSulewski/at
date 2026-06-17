#include <stdlib.h>
#include <assert.h>

#include "tuning.h"
#include "autotuning.h"

// ** enums
enum ctype { COLLECTIVES (AS_KEYWORDS)  NUM_COLLECTIVE };
enum atype { ALGORITHMS  (AS_KEYWORDS)  NUM_ALGORITHM  };

// ** forward declarations

static struct collectives *create  ();
static void                destroy ();

static void                init    ();
static struct algorithm    cvar    (); 

// ** functions

void 
collectives_init (struct tuning *tuning)
{
    tuning->ops.collectives.create  = create;
    tuning->ops.collectives.destroy = destroy;
}

static struct collectives 
*create (void)
{
    struct collectives *collectives = xmalloc(sizeof(struct collectives));

    *collectives = (struct collectives) {0};

    init(&collectives->bcast,   BCAST  );
    init(&collectives->reduce,  REDUCE );
    init(&collectives->scatter, SCATTER);

    return collectives;
}

static void 
destroy (struct collectives *collectives) 
{
    collectives->bcast->dispose(collectives->bcast);
    collectives->reduce->dispose(collectives->reduce);
    collectives->scatter->dispose(collectives->scatter);
    free(collectives);
}

static void 
init (struct collective **base, enum ctype ctype) 
{
    if (likely(tuning.initialized)) {
        /* first try to read from cvar */
        struct algorithm *algorithm = *base = xmalloc(sizeof(struct algorithm));
        
        
        algorithm->ctype = ctype;
        *algorithm = cvar(*algorithm);


        if (tuning.ops.algorithm.vaild(algorithm)) {

        }
        tuning.ops.algorithm.init(algorithm, ctype, cvar(ctype));
        if (algorithm->pimpl) return;
        
        /* second try to create from a defined tuning table */
        struct table *table = *base = xrealloc(base, sizeof(struct table));
        tuning.ops.table.init(table, ctype);
        if (table->pimpl) return;
    }

    if (likely(autotuning.initialized)) {
        /* use all possible algorithms */
        struct algorithm algorithms[] = { ALGORITHMS (AS_STRUCTS) };
        for (int i = 0; i < NUM_ALGORITHM; i++) algorithms[i].ctype = ctype;

        /* third try to use a multi armed bandit approach */
        struct mab *mab = *base = xrealloc(*base, sizeof(struct mab));
        autotuning.ops.mab.init(mab, algorithms, NUM_ALGORITHM);
        if (mab->pimpl) return;
    }

    panic("collectives::init");
}


static struct algorithm 
cvar(struct algorithm algorithm) 
{
    assert(likely(tuning.initialized));
    switch (algorithm.ctype) {
        case BCAST:   return *tuning.globals.bcast;
        case REDUCE:  return *tuning.globals.reduce;
        case SCATTER: return *tuning.globals.scatter;
        default: panic("collectives::cvar");
    }
}