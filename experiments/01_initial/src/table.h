#pragma once

#include "tuning.h"

#define TABLE(t, ... ) (struct table) { \
    .type = t, \
    .length = sizeof((struct element[]) { __VA_ARGS__ }) / sizeof(struct element), \
    .elements = (struct element[]) { __VA_ARGS__ }, \
}
#define SUB_TABLE(n, t, ... ) { \
    .threshold = n, \
    .type = TABLE, \
    .table = TABLE(t, __VA_ARGS__ ),\
},
#define ALGORITHM(n, a) {\
    .threshold = n,\
    .type = ALGORITHM, \
    .algorithm = a,\
},

#define SET(name, _) \
do { \
    name = malloc(sizeof(struct table) + _length(&_) * sizeof(struct element)); \
    if( name ) { *name = _; } \
} while (0)

#define BCAST_AMD                                                              \
    TABLE(                                                                     \
        MSIZE,                                                                 \
        ALGORITHM(0, BINOMIAL)                                                 \
        ALGORITHM(8, BINOMIAL)                                                 \
        ALGORITHM(16, BINOMIAL)                                                \
        SUB_TABLE(32,                                                          \
            PPN,                                                               \
            ALGORITHM(0, DIRECT)                                               \
            ALGORITHM(4, DIRECT)                                               \
            SUB_TABLE(8,                                                       \
                NPROCS,                                                        \
                ALGORITHM(0, KNOMIAL)                                          \
                ALGORITHM(2, KNOMIAL)                                          \
                ALGORITHM(4, KNOMIAL)                                          \
            )                                                                  \
            ALGORITHM(16, DIRECT)                                              \
        )                                                                      \
        ALGORITHM(64, BINOMIAL)                                                \
        ALGORITHM(80, BINOMIAL)                                                \
        ALGORITHM(1000, BINOMIAL)                                              \
    )

