#pragma once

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


// ** interface 

struct tuning {
    struct {
        struct {
            struct collectives *(*create)   (void);
            void                (*destroy)  (struct collectives **);
            enum error          (*invoke)   (struct collectives *, const struct params);
        } collectives;

        struct {
            enum algorithm      (*get_cvar) (enum collective);
            int                 (*is_valid) (enum algorithm, enum collective);
            enum error          (*invoke)   (enum algorithm, const struct params);
        } algorithm;

        struct {

            struct table       *(*create)   (enum collective);
            void                (*destroy)  (struct table **);
            enum error          (*invoke)   (struct table *, const struct params);
        } table;

        struct {
            struct autotuning  *(*create)   (enum collective, enum algorithm[], int);
            void                (*destroy)  (struct autotuning **);
            enum error          (*invoke)   (struct autotuning *, const struct params);
        } autotuning;
    } ops;
};


// ** initialization

void collectives (void);
void algorithm   (void);
void table       (void);

static inline void tuning_init (void) 
{
    collectives();
    algorithm();
    table();
}


// ** globals used for demonstration

extern const int             g_nprocs, g_ppn;
extern const char           *g_filename;
extern const enum algorithm  g_bcast, g_reduce, g_scatter; 

extern struct tuning tuning;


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
