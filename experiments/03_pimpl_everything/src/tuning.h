#pragma once

#include <stdlib.h>
#include <stdio.h>

// ** x macros

#define ALGORITHMS(_)                                                          \
    _(UNKNOWN)                                                                 \
    _(BINOMIAL)                                                                \
    _(DIRECT)                                                                  \
    _(KNOMIAL)                                                                 \
    _(RSA)                                                                     \
    _(RD)                                                                      \
    _(PIPELINED)                                                               \
    _(BRUCK)

#define COLLECTIVES(_)                                                         \
    _(BCAST)                                                                   \
    _(REDUCE)                                                                  \
    _(SCATTER)


// ** helper macros

#define AS_KEYWORDS(x) x,
#define AS_STRINGS(x) #x,

// ** define enums

static enum error { ERROR = 0, SUCCESS = 1 };
static enum ctype { COLLECTIVES (AS_KEYWORDS)  NUM_COLLECTIVE };
static enum atype { ALGORITHMS  (AS_KEYWORDS)  NUM_ALGORITHM  };


// ** define 'params' struct to hold all the various signatures for the tuning
static union params {           // * structs to hold the parameters for the various tuning
    struct { int x, y, z; } bcast;
    struct { int x, y; }    reduce;
    struct { int x; }       scatter;
};


// ** interface 

extern const struct tuning {
    int initialized;
    struct {

        struct {
            struct colls *(*create)  (void);
            void                (*destroy) (struct colls *);
        } colls;

        struct {
            void (*init) (struct algo *, enum ctype, enum atype);
        } algo;

        struct {
            void (*init) (struct table *, enum ctype);
        } table;

    } ops;

    struct {
        
        int   *nprocs, *ppn, *msize;
        char  **filename;
        enum atype *bcast, *reduce, *scatter;

    } globals;
    
} tuning;

static struct coll  { 
    enum error (*invoke)  (struct coll *, const union params); 
    void       (*dispose) (struct coll *);
};

static struct algo  { struct coll base; struct pimpl *pimpl; };
static struct table { struct coll base; struct pimpl *pimpl; };

static struct colls { struct coll *bcast, *scatter, *reduce; };


// ** initialization for 'struct tuning' interface

void tuning_init      (void);


// ** globals used for demonstration

extern const int             g_nprocs, g_ppn;
extern const char           *g_filename;
extern const enum atype      g_bcast, g_reduce, g_scatter; 

// ** helper functions (DO NOT USE IN FINAL DRAFT)

static inline void 
*xmalloc (size_t size) 
{
    void* p = malloc(size);
    if (p == NULL) {
        fprintf(stderr, "Out of memory\n");
        exit(EXIT_FAILURE);
    }
    return p;
}

static inline void 
*xrealloc (void *ptr, size_t size) {
    void *new_ptr = realloc(ptr, size);
    if (new_ptr == NULL) {
        fprintf(stderr, "Error: Memory reallocation failed\n");
        exit(EXIT_FAILURE);
    }
    return new_ptr;
}

static inline void 
panic (const char* message) {
    fprintf(stderr, "Panic: %s\n", message);
    exit(EXIT_FAILURE);
}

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
