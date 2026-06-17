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
#define AS_STRUCTS(x) {x},

// ** define enums

enum error      { ERROR = 0, SUCCESS = 1 };

// ** define 'params' struct to hold all the various signatures for the tuning
union params {           // * structs to hold the parameters for the various tuning
    struct { int x, y, z; } bcast;
    struct { int x, y; }    reduce;
    struct { int x; }       scatter;
};


// ** interface 

extern const struct tuning {
    int initialized;
    struct {

        struct {
            struct collectives *(*create)  (void);
            void                (*destroy) (struct collectives *);
        } collectives;

        struct {
            void                (*invoke)  (struct algorithm *, const union params);
            int                 (*vaild)   (struct algorithm *);
        } algorithm;

        struct {
            void                (*init)    (struct table *);
        } table;

    } ops;

    struct {
        
        int   *nprocs, *ppn;
        char  **filename;
        struct algorithm *bcast, *reduce, *scatter;

    } globals;
    
} tuning;

struct collective  { 
    enum error (*invoke)  (struct collective *, const union params); 
    void       (*dispose) (struct collective *);
    void *pimpl;
};

struct algorithm { 
    enum { ALGORITHMS  (AS_KEYWORDS) } atype;
    enum { COLLECTIVES (AS_KEYWORDS) } ctype;
};
struct table { 
    struct collective base; 
    enum { COLLECTIVES (AS_KEYWORDS) } ctype; 
};

struct collectives { struct collective *bcast, *scatter, *reduce; };


// ** initialization for 'struct tuning' interface

void tuning_init      (void);


// ** globals used for demonstration

extern const int             g_nprocs, g_ppn;
extern const char           *g_filename;
extern const struct algorithm  g_bcast, g_reduce, g_scatter; 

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
