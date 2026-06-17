#include <stdio.h>

#include "tuning.h"
#include "wrapper.h"


// ** struct definitions
struct pimpl { enum error (*algorithm) (); };


// ** forward declarations
static void       init    ();

static void       dispose ();

static enum error bcast   ();
static enum error reduce  ();
static enum error scatter ();


// ** functions
void
algorithm_init (struct tuning *tuning)
{
    tuning->ops.algorithm.init = init;
}

static void
init (struct algorithm *this, Collective ctype, Algorithm atype) 
{
    struct pimpl *pimpl = this->pimpl = xmalloc(sizeof(struct pimpl));

    this->base.dispose                           = dispose;

    switch (ctype) {
        case BCAST:
            this->base.invoke                    = bcast;   /* invoke */
            switch (atype) {
                case BINOMIAL: pimpl->algorithm  = bcast_binomial;    return;
                case DIRECT:   pimpl->algorithm  = bcast_direct;      return;
                case KNOMIAL:  pimpl->algorithm  = bcast_knomial;     return;
                default: break;
            }
            break;
        case REDUCE:
            this->base.invoke                    = reduce;  /* invoke */
            switch (atype) {
                case BINOMIAL: pimpl->algorithm  = reduce_binomial;   return;
                case RD:       pimpl->algorithm  = reduce_rd;         return;
                case RSA:      pimpl->algorithm  = reduce_rsa;        return;
                default: break;
            }
            break;
        case SCATTER:
            this->base.invoke                    = scatter; /* invoke */
            switch (atype) {
                case BINOMIAL: pimpl->algorithm  = scatter_binomial;  return;
                case PIPELINED:pimpl->algorithm  = scatter_pipelined; return;
                case BRUCK:    pimpl->algorithm  = scatter_bruck;     return;
                default: break;
            }
            break;
        default: panic("algorithm::init");
    }

    this->base.dispose(&this->base);
}

static void
dispose(struct collective *base)
{
    struct algorithm *this = base;
    free(this->pimpl);
    this->pimpl = NULL;
}

static enum error 
bcast(struct collective *base, const union params params)
{
    struct algorithm *this = base;
    struct pimpl *pimpl = this->pimpl;
    pimpl->algorithm(params.bcast.x, params.bcast.y, params.bcast.z);
}

static enum error 
reduce(struct collective *base, const union params params)
{
    struct algorithm *this = base;
    struct pimpl *pimpl = this->pimpl;
    pimpl->algorithm(params.reduce.x, params.reduce.y);
}

static enum error 
scatter(struct collective *base, const union params params)
{
    struct algorithm *this = base;
    struct pimpl *pimpl = this->pimpl;
    pimpl->algorithm(params.scatter.x);

}