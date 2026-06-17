#include <stdio.h>
#include <assert.h>

#include "internal.h"
#include "wrapper.h"


static void         init  ();
static int          valid ();

static enum error    invoke     ();
static void          dispose    ();
static void          print      ();
static struct coll  *clone      ();
static enum error  (*get_fn ()) ();


struct algo_ops algo_ops = {
        .base = {
                .invoke  = invoke, 
                .dispose = dispose, 
                .print   = print,
                .clone   = clone,
        },
        .init  = init,
        .valid = valid,
}; 

static void
init (struct algo *this, enum algorithm atype) 
{
        *this = (struct algo) {
                .ops = &algo_ops, 
                .atype =  atype,
        };
}

static enum error 
invoke(struct coll *base, enum collective ctype, const union params params)
{
        struct algo *this = (struct algo*) base;

        enum error (*fn)() = get_fn(ctype, this->atype); 

        assert(likely(fn));

        switch (ctype) {
                case BCAST:   return fn(params.bcast.x, params.bcast.y, params.bcast.z);
                case REDUCE:  return fn(params.reduce.x, params.reduce.y);
                case SCATTER: return fn(params.scatter.x);
                default: panic("algo::invoke"); return ERROR;
        }
}

static void
dispose(struct coll *)
{
    // no op
}

static void
print (struct coll *base)
{
    struct algo *this = (struct algo *) base;

    char *names[] = { ALGORITHMS (AS_STRINGS) };
    
    printf("(struct algorithm) {.atype=%s}", names[this->atype]);
}

static struct coll * 
clone (struct coll *base)
{
    struct algo *src  = (struct algo *) base;
    struct algo *dest = xmalloc(sizeof(struct algo));

    *dest = *src;

    return &dest->base;
}

static int
valid (enum collective ctype, enum algorithm atype)
{
        return !!(get_fn(ctype, atype));
}

static enum error (*
get_fn (enum collective ctype, enum algorithm atype)
)()
{

        switch (ctype) {
                case BCAST:
                        switch (atype) {
                                case BINOMIAL:  return bcast_binomial;
                                case DIRECT:    return bcast_direct;
                                case KNOMIAL:   return bcast_knomial;
                                default:;
                        }
                        break;
                case REDUCE:
                        switch (atype) {
                                case BINOMIAL:  return reduce_binomial;
                                case RD:        return reduce_rd;
                                case RSA:       return reduce_rsa;
                                default:;
                        }
                        break;
                case SCATTER:
                        switch (atype) {
                                case BINOMIAL:  return scatter_binomial;
                                case PIPELINED: return scatter_pipelined;
                                case BRUCK:     return scatter_bruck;
                                case RD:        return scatter_rd;
                                case RSA:       return scatter_rsa;
                                default:;
                        }
                        break;
                default:;
        }
        
        char *collectives[] = { COLLECTIVES (AS_STRINGS) };
        char *algorithms [] = { ALGORITHMS  (AS_STRINGS) };
        verbose("algo::get_fn : invalid combination %s %s", collectives[ctype], algorithms[atype]);
        
        return NULL;
}