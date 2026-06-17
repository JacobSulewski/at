#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "tuning.h"
#include "autotuning.h"
#include "table.h"

// ** structs

static 
struct elem {
    unsigned int threshold;
    struct coll coll;
};

static 
struct pimpl {
    enum { PPN, MSIZE, NPROCS } type;
    unsigned short length;
    struct elem *elems;
};

// ** functions

void
table_init (struct tuning tuning) 
{
    assert(likely(tuning));
    tuning.ops.table.init = init;
}

static void
init (struct table *this, enum ctype collective) 
{
    assert(likely(this));
    struct pimpl *pimpl = this->pimpl = xmalloc(sizeof(struct pimpl)); 

    *this = (struct table) {
        .base = { .invoke = invoke, .dispose = dispose, },
    };

    struct pimpl pimpl;
    do {
        // ! do your macro magic
        struct elem {
            enum { ALGORITHM, TABLE, MAB, } type;
            unsigned int threshold;
            union {
                struct { enum atype algorithm; } algorithm;
                struct pimpl table;
                struct { enum atype *algorithms; unsigned short length; } mab;
            } params;
        };
        pimpl->elems = (struct elem[]) { {.params.algorithm.algorithm = BINOMIAL}};
    } while(0);
    pimpl->elems[0].
}

static enum error
invoke (struct coll *base, const union params params)
{
    struct table *this = base;
    assert(likely(this));

    struct pimpl *pimpl = this->pimpl;
    assert(likely(pimpl));

    struct elem *elems  = pimpl->elems;
    assert(likely(elems));

    int value;
    switch (pimpl->type) {
        case MSIZE:
            assert(likely(tuning.globals.msize));
            value = *tuning.globals.msize; 
            break;
        case PPN:
            assert(likely(tuning.globals.ppn));
            value = *tuning.globals.ppn;        
            break;
        case NPROCS: 
            assert(likely(tuning.globals.nprocs));
            value = *tuning.globals.nprocs;     
            break;
        default:     
        panic("table::invoke"); 
        return ERROR;
    }

    int i;
    for (i = 0; i < pimpl->length - 1; ++i) {
        int min = elems[i].threshold;
        int max = elems[i + 1].threshold;

        if (value > min) { panic("table::invoke"); }
        if (value < max) { break; } 
    }

    return elems[i].coll.invoke(&elems[i].coll, params);
}

static void
dispose (struct coll *base)
{
    struct table *this = base;
    assert(likely(this));

    struct pimpl *pimpl = this->pimpl;
    assert(likely(pimpl));

    struct elem *elems = pimpl->elems;
    assert(likely(elems));

    for (int i = 0; i < pimpl->length; ++i) {
        elems[i].coll.dispose(&elems[i].coll);
    }

    free(this->pimpl);
    this->pimpl = NULL;
}