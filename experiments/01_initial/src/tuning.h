#pragma once

#include "tuning.def"


// ** define enums

enum error      { ERROR = 0, SUCCESS = 1 };
enum collective { COLLECTIVES(AS_KEYWORDS) NUM_COLLECTIVE };
enum algorithm  { ALGORITHMS(AS_KEYWORDS)  NUM_ALGORITHM };


// ** define 'params' struct to hold all the various signatures for the tuning
struct params {   
    int msize;        // * runtime variable
    enum collective type;  // * type of object requested to be invoked
    union {           // * structs to hold the parameters for the various tuning
        struct { int x, y, z; } bcast;
        struct { int x, y; }    reduce;
        struct { int x; }       scatter;
    };
};

// ** globals used for demonstration

extern const int             g_nprocs, g_ppn;
extern const char           *g_filename;
extern const enum algorithm  g_bcast, g_reduce, g_scatter; 


// ** function declarations

struct tuning   *create             (void);
void             destroy            (struct tuning **);
enum error       invoke             (struct tuning *, const struct params);

enum algorithm   algorithm_get_cvar (enum collective);
int              algorithm_is_valid (enum algorithm, enum collective);
enum error       algorithm_invoke   (enum algorithm, const struct params);

struct table    *table_create       (enum collective);
void             table_destroy      (struct table **);
enum error       table_invoke       (struct table *, const struct params);

struct adaptive *adaptive_create    (enum collective);
void             adaptive_destroy   (struct adaptive **);
enum error       adaptive_invoke    (struct adaptive *, const struct params);


// ** some cool extra macros
// * https://www.youtube.com/watch?v=QpAhX-gsHMs&t=3092s @18:29
#define unique_var(name) name ## __LINE__ // creates random variable name
#define defer(start, end)                                                       \
    for (int unique_var(_i_) = (start, 1); unique_var(_i_); (unique_var(_i_) = 0), end)

// * allocates space for a pointer and handles cleanup when it leave scope
#define allocate(pointer, size)                                                 \
    managed((pointer) = malloc(size), (free(pointer), (pointer) = NULL))

// * will only call release if acquire succeeds
#define managed(acquire, release)                                               \
    if ((acquire))                                                                \
    for (int unique_var(_i_) = 1; unique_var(_i_); (unique_var(_i_) = 0), (release))
