#include <stdlib.h>
#include <assert.h>

#include "tuning.h"
#include "autotuning.h"

// ** functions
void 
colls_init (struct tuning *tuning)
{
    tuning->ops.colls.create  = create;
    tuning->ops.colls.destroy = destroy;
}

static struct colls 
*create (void)
{
    struct colls *colls = xmalloc(sizeof(struct colls));

    *colls = (struct colls) {0};

    init(&colls->bcast,   BCAST);
    init(&colls->reduce,  REDUCE);
    init(&colls->scatter, SCATTER);

    return colls;
}

static void 
destroy (struct colls *colls) 
{
    colls->bcast->dispose(colls->bcast);
    colls->reduce->dispose(colls->reduce);
    colls->scatter->dispose(colls->scatter);
    free(colls);
}

static void 
init (struct coll **coll, enum ctype collective) 
{
    if (likely(tuning.initialized)) {
        /* first try to read from cvar */
        struct algo *algo = *coll = xmalloc(sizeof(struct algo));
        tuning.ops.algo.init(algo, collective, cvar(collective));
        if (algo->pimpl) return;
        
        /* second try to create from a defined tuning table */
        struct table *table = *coll = xrealloc(coll, sizeof(struct table));
        tuning.ops.table.init(table, collective);
        if (table->pimpl) return;
    }

    if (likely(autotuning.initialized)) {
        /* third try to use a multi armed bandit approach */
        struct mab *mab = *coll = xrealloc(*coll, sizeof(struct mab));
        autotuning.ops.mab.init(mab, collective, (enum atype []) { ALGORITHMS(AS_KEYWORDS) }, NUM_ALGORITHM);
        if (mab->pimpl) return;
    }

    panic("colls::init");
}

static enum atype 
cvar(enum ctype collective) 
{
    assert(likely(tuning.initialized));
    switch (collective) {
        case BCAST:   return *tuning.globals.bcast;
        case REDUCE:  return *tuning.globals.reduce;
        case SCATTER: return *tuning.globals.scatter;
        default: panic("colls::cvar"); return UNKNOWN;
    }
}