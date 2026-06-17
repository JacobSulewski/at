#pragma once

// ** includes
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include "tuning.h"

// ** macros
 

// ** forward declarations
struct coll;
struct colls;
struct algo;
struct table;
struct mab;
struct coll_ops;
struct colls_ops;
struct algo_ops;
struct table_ops;
struct mab_ops;

// ** enums

// ** structs
/**
 * Let me explain what is going on with the structs below.
 * 'struct coll' is the abstract type that they all inherit from.
 * 'struct coll_ops' is the interface that they all inherit from.
 * all derived structs need to have 'struct coll' as their first member,
 * this allows for dynamic dispatch.
 * all structs (that are participating in oop) need to have their vtable (*ops)
 * as their first member.
 * all derived ops need to have their 'super' (base) class ops as their first
 * member.
 * 
 * this allows the poiner for (struct algo) child == child.base == (struct coll) base.
 * this is the same thing for the ops. the first however many 'methods' (functions) of
 * that *op have the same signature of their parents ops. this is more memory efficient 
 * while still providing pure oop.
 * 
 */

struct coll {
        struct coll_ops {
                enum error    (*invoke)  (struct coll *, enum collective, const union params); 
                void          (*dispose) (struct coll *);
                void          (*print)   (struct coll *);
                struct coll * (*clone)   (struct coll *);
        } *ops;
};
struct colls {
        union {
                struct colls_ops { 
                        struct coll_ops  base;
                        void           (*init) (struct colls *);
                } *ops;
                struct coll base;
        };
        struct coll *bcast, *scatter, *reduce;
};
struct algo {
        union {
                struct algo_ops { 
                        struct coll_ops  base; 
                        void           (*init)  (struct algo *, enum algorithm);
                        int            (*valid) (enum collective, enum algorithm);
                } *ops;
                struct coll base;
        };
        enum algorithm atype;
};
struct table {
        union {
                struct table_ops { 
                        struct coll_ops  base; 
                        void           (*init) (struct table *, enum collective);
                } *ops;
                struct coll base;
        };
        enum { PPN, MSIZE, NPROCS } type;
        unsigned short len;
        struct elem {
                unsigned int threshold;
                struct coll *coll;
        } *elems;
};
struct mab { 
        union {
                struct mab_ops { 
                        struct coll_ops  base; 
                        struct arm *   (*select) (struct mab *);
                        void           (*init)   (struct mab *, struct coll *[], int);
                } *ops;
                struct coll base;
        };
        unsigned int   pulls;
        unsigned short num_arms;
        struct arm *arms[];
};

// ** unions 

// ** constants 

// ** typedefs

// ** functions

// ** extern
extern struct colls_ops colls_ops;
extern struct table_ops table_ops;
extern struct algo_ops  algo_ops;
extern struct mab_ops   mab_ops;

// ** inline functions and function macros
static inline void 
*xmalloc (size_t size) 
{
    void* p = malloc(size);
    if (p == NULL) {
        fprintf(stderr, "Out of memory \n");
        exit(EXIT_FAILURE);
    }
    return p;
}
static inline void 
*xrealloc (void *ptr, size_t size) {
        void *new_ptr = realloc(ptr, size);
        if (new_ptr == NULL) {
                fprintf(stderr, "Error: Memory reallocation failed \n");
                exit(EXIT_FAILURE);
        }
        return new_ptr;
}
// Define the logging levels
#define LOG_NONE    0
#define LOG_PANIC   1
#define LOG_DEBUG   2
#define LOG_INFO    3
#define LOG_VERBOSE 4

// Define the current logging level
#define LOG_LEVEL LOG_INFO

// Define the logging macros with conditional checks
#if LOG_LEVEL >= LOG_PANIC
#define                                                                        \
panic(message, ...)                                                            \
    do {                                                                       \
        fprintf(stderr, "Panic: " message "\n", ##__VA_ARGS__);                \
    } while (0)
#else
#define                                                                        \
panic(message, ...)                                                            \
    do {} while (0)
#endif

#if LOG_LEVEL >= LOG_DEBUG
#define                                                                        \
debug(message, ...)                                                            \
    do {                                                                       \
        fprintf(stderr, "Debug: " message "\n", ##__VA_ARGS__);                \
    } while (0)
#else
#define                                                                        \
debug(message, ...)                                                            \
    do {} while (0)
#endif

#if LOG_LEVEL >= LOG_INFO
#define                                                                        \
info(message, ...)                                                             \
    do {                                                                       \
        fprintf(stderr, "Info: " message "\n", ##__VA_ARGS__);                 \
    } while (0)
#else
#define                                                                        \
info(message, ...)                                                             \
    do {} while (0)
#endif

#if LOG_LEVEL >= LOG_VERBOSE
#define                                                                        \
verbose(message, ...)                                                          \
    do {                                                                       \
        fprintf(stderr, "Verbose: " message "\n", ##__VA_ARGS__);              \
    } while (0)
#else
#define                                                                        \
verbose(message, ...)                                                          \
    do {} while (0)
#endif
#define                                                                        \
likely(expr)   __builtin_expect(!!(expr), 1)
#define                                                                        \
unlikely(expr) __builtin_expect(!!(expr), 0)
