#include <stdio.h>

#include "tuning.h"
#include "wrapper.h"


// ** struct definitions
static 
struct pimpl { enum error (*algorithm) (); enum ctype collective; };

// ** functions
void
algorithm_init (struct tuning *tuning)
{
    assert(likely(tuning));

    tuning->ops.algo.init = init;
}

static void
init (struct algo *this, enum ctype collective, enum atype algorithm) 
{
    assert(likely(this)); 

    struct pimpl *pimpl = this->pimpl = xmalloc(sizeof(struct pimpl));

    *this = (struct algo) {
        .base =  { .invoke = invoke, .dispose = dispose, },
    };

    *this->pimpl = (struct pimpl) {
        .collective = collective,
    };

    switch (collective) {
        case BCAST:
            switch (algorithm) {
                case BINOMIAL: pimpl->algorithm  = bcast_binomial;    return;
                case DIRECT:   pimpl->algorithm  = bcast_direct;      return;
                case KNOMIAL:  pimpl->algorithm  = bcast_knomial;     return;
                default: break;
            }
            break;
        case REDUCE:
            switch (algorithm) {
                case BINOMIAL: pimpl->algorithm  = reduce_binomial;   return;
                case RD:       pimpl->algorithm  = reduce_rd;         return;
                case RSA:      pimpl->algorithm  = reduce_rsa;        return;
                default: break;
            }
            break;
        case SCATTER:
            switch (algorithm) {
                case BINOMIAL: pimpl->algorithm  = scatter_binomial;  return;
                case PIPELINED:pimpl->algorithm  = scatter_pipelined; return;
                case BRUCK:    pimpl->algorithm  = scatter_bruck;     return;
                default: break;
            }
            break;
        default: panic("algo::init");
    }

    this->base.dispose(&this->base);
}

static enum error 
invoke(struct coll *base, const union params params)
{
    struct algo *this = base;

    assert(likely(this));
    assert(likely(this->pimpl));

    switch (this->pimpl->collective) {
        case BCAST:   return this->pimpl->algorithm(params.bcast.x, params.bcast.y, params.bcast.z);
        case REDUCE:  return this->pimpl->algorithm(params.reduce.x, params.reduce.y);
        case SCATTER: return this->pimpl->algorithm(params.scatter.x);
        default: panic("algo::invoke"); return ERROR;
    }
}

static void
dispose(struct coll *base)
{
    struct algo *this = base;

    assert(likely(this));
    assert(likely(this->pimpl));

    free(this->pimpl);
    this->pimpl = NULL;
}
