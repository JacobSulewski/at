#include <stdlib.h>
#include <stdio.h>

#include "tuning.h"
#include "wrapper.h"

// ** typedefs

typedef enum error (*bcast_fn)   (int, int, int);
typedef enum error (*reduce_fn)  (int, int);
typedef enum error (*scatter_fn) (int);


// ** forward declarations

static bcast_fn   _get_bcast_fn   (enum algorithm);
static reduce_fn  _get_reduce_fn  (enum algorithm);
static scatter_fn _get_scatter_fn (enum algorithm);


// ** tuning.h

enum algorithm algorithm_get_cvar(enum collective collective)
{
    switch (collective) {
        BCAST:   return g_bcast;
        REDUCE:  return g_reduce;
        SCATTER: return g_scatter;
        default: return UNKNOWN;
    }
}
int algorithm_is_valid(enum algorithm algorithm, enum collective collective)
{
    /* if there is no algorithm associated with that collective return false. */
    enum error (*func)();
    switch (collective) {
        BCAST:   func = _get_bcast_fn(algorithm);   break;
        REDUCE:  func = _get_reduce_fn(algorithm);  break;
        SCATTER: func = _get_scatter_fn(algorithm); break;
        default: func = NULL;
    }
    return func != NULL;
}
enum error algorithm_invoke(enum algorithm algorithm, const struct params params)
{
    enum collective collective = params.type; 

    if (!algorithm_is_valid(algorithm, collective)) { return ERROR; }

    /* get the proper algorithm's function and call it */
    switch (collective) {
        BCAST:   return _get_bcast_fn(algorithm)(params.bcast.x, params.bcast.y, params.bcast.z);
        REDUCE:  return _get_reduce_fn(algorithm)(params.reduce.x, params.reduce.y);
        SCATTER: return _get_scatter_fn(algorithm)(params.scatter.x); 
        default: return ERROR;
    }
}


// ** private functions

static bcast_fn _get_bcast_fn(enum algorithm algorithm)
{
    printf("finding bcast function\n");
    switch (algorithm) {
        case BINOMIAL: return bcast_binomial;
        case DIRECT:   return bcast_direct;
        case KNOMIAL:  return bcast_knomial;
        default:       return NULL;
    }
}
static reduce_fn _get_reduce_fn(enum algorithm algorithm)
{
    switch (algorithm) {
        case BINOMIAL: return reduce_binomial;
        case RD:       return reduce_rd;
        case RSA:      return reduce_rsa;
        default:       return NULL;
    }
}
static scatter_fn _get_scatter_fn(enum algorithm algorithm)
{
    switch (algorithm) {
        case BINOMIAL:  return scatter_binomial;
        case PIPELINED: return scatter_pipelined;
        case BRUCK:     return scatter_bruck;
        default:        return NULL;
    }
}