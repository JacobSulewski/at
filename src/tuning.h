#pragma once

// ** includes

// ** macros
#define ALGORITHMS(_)                                                          \
        _(UNKNOWN)                                                             \
        _(BINOMIAL)                                                            \
        _(DIRECT)                                                              \
        _(KNOMIAL)                                                             \
        _(RSA)                                                                 \
        _(RD)                                                                  \
        _(PIPELINED)                                                           \
        _(BRUCK)
#define COLLECTIVES(_)                                                         \
        _(BCAST)                                                               \
        _(REDUCE)                                                              \
        _(SCATTER)
#define AS_KEYWORDS(x) x,
#define AS_STRINGS(x) #x, 

// ** forward declarations

// ** enums
enum error      { ERROR = 0, SUCCESS = 1 };
enum collective { COLLECTIVES (AS_KEYWORDS)  NUM_COLLECTIVE };
enum algorithm  { ALGORITHMS  (AS_KEYWORDS)  NUM_ALGORITHM  };

// ** structs

// ** unions 
union params {
        struct { int x, y, z; } bcast;
        struct { int x, y; }    reduce;
        struct { int x; }       scatter;
};

// ** constants 

// ** typedefs

// ** functions
struct tuning *tuning_create  (void);
void           tuning_destroy (struct tuning *);
enum error     tuning_invoke  (struct tuning *, enum collective, const union params);

// ** extern
extern int             g_nprocs, g_ppn, g_msize, g_count;
extern char           *g_filename;
extern enum algorithm  g_bcast, g_reduce, g_scatter;

// ** inline functions and function macros

// ** some cool extra macros
// * https://www.youtube.com/watch?v=QpAhX-gsHMs&t=3092s @18:29
#define                                                                        \
unique_var(name) name ## __LINE__ // creates random variable name
#define                                                                        \
defer(start, end)                                                              \
        for (int unique_var(_i_) = (start, 1); unique_var(_i_); (unique_var(_i_) = 0), end)
// * allocates space for a pointer and handles cleanup when it leave scope
#define                                                                        \
allocate(pointer, size)                                                        \
        managed((pointer) = malloc(size), (free(pointer), (pointer) = NULL))
// * will only call release if acquire succeeds
#define                                                                        \
managed(acquire, release)                                                      \
        if ((acquire))                                                         \
        for (int unique_var(_i_) = 1; unique_var(_i_); (unique_var(_i_) = 0), (release))
