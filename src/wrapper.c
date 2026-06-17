#define _POSIX_C_SOURCE 199309L
#include <time.h> 

#include "internal.h"
#include "wrapper.h"

// * names
static const char *collectives[] = { COLLECTIVES(AS_STRINGS) };
static const char *algorithms[]  = { ALGORITHMS(AS_STRINGS) };


// * generic invoke function
enum error wrapper_invoke(enum algorithm atype, enum collective ctype, int val) 
{
    struct timespec rem, req = { .tv_sec = 0, .tv_nsec = (atype + val) * 100000000 };
    nanosleep(&req, &rem);

    return SUCCESS;
}

enum error 
scatter_binomial(int x)
{
    int sleep;
    
    switch (x) {
        case BINOMIAL  : sleep = 0; break;
        case PIPELINED : sleep = 1; break;
        case BRUCK     : sleep = 1; break;
        case RD        : sleep = 1; break;
        case RSA       : sleep = 1; break;
        default        : sleep = 1; break;
    }

    verbose("wrapper::scatter_binomial");
    info("%d BINOMIAL", sleep);
    
    nanosleep(&(struct timespec) { .tv_nsec = sleep * 10000000, }, NULL);

    g_count += sleep;

    return SUCCESS;
}
enum error 
scatter_pipelined(int x)
{
    int sleep;
    
    switch (x) {
        case BINOMIAL  : sleep = 1; break;
        case PIPELINED : sleep = 0; break;
        case BRUCK     : sleep = 1; break;
        case RD        : sleep = 1; break;
        case RSA       : sleep = 1; break;
        default        : sleep = 1; break;
    }

    verbose("wrapper::scatter_pipelined");
    info("%d PIPELINED", sleep);    
    
    nanosleep(&(struct timespec) { .tv_nsec = sleep * 10000000, }, NULL);

    g_count += sleep;

    return SUCCESS;
}
enum error 
scatter_bruck(int x)
{
    int sleep;
    
    switch (x) {
        case BINOMIAL  : sleep = 1; break;
        case PIPELINED : sleep = 1; break;
        case BRUCK     : sleep = 0; break;
        case RD        : sleep = 1; break;
        case RSA       : sleep = 1; break;
        default        : sleep = 1; break;
    }

    verbose("wrapper::scatter_bruck");
    info("%d BRUCK", sleep);    
    
    nanosleep(&(struct timespec) { .tv_nsec = sleep * 10000000, }, NULL);

    g_count += sleep;

    return SUCCESS;
}
enum error 
scatter_rd(int x)
{
    int sleep;
    
    switch (x) {
        case BINOMIAL  : sleep = 1; break;
        case PIPELINED : sleep = 1; break;
        case BRUCK     : sleep = 1; break;
        case RD        : sleep = 0; break;
        case RSA       : sleep = 1; break;
        default        : sleep = 1; break;
    }

    verbose("wrapper::scatter_rd");
    info("%d RD", sleep);    
    
    nanosleep(&(struct timespec) { .tv_nsec = sleep * 10000000, }, NULL);

    g_count += sleep;

    return SUCCESS;
}
enum error 
scatter_rsa(int x)
{
    int sleep;
    
    switch (x) {
        case BINOMIAL  : sleep = 1; break;
        case PIPELINED : sleep = 1; break;
        case BRUCK     : sleep = 1; break;
        case RD        : sleep = 1; break;
        case RSA       : sleep = 0; break;
        default        : sleep = 1; break;
    }

    verbose("wrapper::scatter_rsa");
    info("%d RSA", sleep);
    
    nanosleep(&(struct timespec) { .tv_nsec = sleep * 10000000, }, NULL);

    g_count += sleep;

    return SUCCESS;
} 