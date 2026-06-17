#include <stdlib.h>
#include <stdio.h>

#include "tuning.h"
#include "wrapper.h"

// ** typedefs

typedef enum error (*bcast_fn)   (int, int, int);
typedef enum error (*reduce_fn)  (int, int);
typedef enum error (*scatter_fn) (int);


// ** forward declarations

static enum algorithm get_cvar       (enum collective);
static int            is_valid       (enum algorithm, enum collective);
static enum error     invoke         (enum algorithm, const struct params);

static bcast_fn       get_bcast_fn   (enum algorithm);
static reduce_fn      get_reduce_fn  (enum algorithm);
static scatter_fn     get_scatter_fn (enum algorithm);


// ** tuning.h

void algorithm (void)
{
    tuning.ops.algorithm.get_cvar = get_cvar;
    tuning.ops.algorithm.is_valid = is_valid;
    tuning.ops.algorithm.invoke   = invoke;
}

// ** algorithm.c

static enum algorithm get_cvar (enum collective collective)
{
    switch (collective) {
        case BCAST:   return g_bcast;
        case REDUCE:  return g_reduce;
        case SCATTER: return g_scatter;
        default:      return UNKNOWN;
    }
}
static int is_valid (enum algorithm algorithm, enum collective collective)
{
    /* if there is no algorithm associated with that collective return false. */
    enum error (*func)();
    switch (collective) {
        case BCAST:   func = get_bcast_fn(algorithm);   break;
        case REDUCE:  func = get_reduce_fn(algorithm);  break;
        case SCATTER: func = get_scatter_fn(algorithm); break;
        default: func = NULL;
    }
    return !!func;
}
static enum error invoke (enum algorithm algorithm, const struct params params)
{
    enum collective collective = params.type; 

    if (!is_valid(algorithm, collective)) { return ERROR; }

    /* get the proper algorithm's function and call it */
    switch (collective) {
        case BCAST:   return get_bcast_fn(algorithm)(params.bcast.x, params.bcast.y, params.bcast.z);
        case REDUCE:  return get_reduce_fn(algorithm)(params.reduce.x, params.reduce.y);
        case SCATTER: return get_scatter_fn(algorithm)(params.scatter.x); 
        default:      return ERROR;
    }
}

static bcast_fn get_bcast_fn (enum algorithm algorithm)
{
    switch (algorithm) {
        case BINOMIAL: return bcast_binomial;
        case DIRECT:   return bcast_direct;
        case KNOMIAL:  return bcast_knomial;
        default:       return NULL;
    }
}
static reduce_fn get_reduce_fn (enum algorithm algorithm)
{
    switch (algorithm) {
        case BINOMIAL: return reduce_binomial;
        case RD:       return reduce_rd;
        case RSA:      return reduce_rsa;
        default:       return NULL;
    }
}
static scatter_fn get_scatter_fn (enum algorithm algorithm)
{
    switch (algorithm) {
        case BINOMIAL:  return scatter_binomial;
        case PIPELINED: return scatter_pipelined;
        case BRUCK:     return scatter_bruck;
        default:        return NULL;
    }
}