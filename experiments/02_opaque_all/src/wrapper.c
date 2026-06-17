#include <stdio.h>  // printf
#include <unistd.h> // sleep

#include "wrapper.h"

// * names
static const char *collectives[] = { COLLECTIVES(AS_STRINGS) };
static const char *algorithms[]  = { ALGORITHMS(AS_STRINGS) };


// * generic invoke function
enum error wrapper_invoke(enum algorithm algorithm, enum collective collective, int val) 
{
    printf("Collective %s, Algorithm: %s \n", collectives[collective], algorithms[algorithm]);
    sleep((algorithm * 1000 + val) / 1000000 );
    return SUCCESS;
}