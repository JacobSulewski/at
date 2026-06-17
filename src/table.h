#pragma once

#include "tuning.h"

#define TABLE(_type, ... ) (struct table) {                                    \
    .type = _type,                                                             \
    .length =                                                                  \
        sizeof((struct element[]) { __VA_ARGS__ }) / sizeof(struct element),   \
    .elements =                                                                \
    create_elements(                                                           \
        __VA_ARGS__,                                                           \
        sizeof((struct element[]) { __VA_ARGS__ }) / sizeof(struct element)),  \
}
#define SUB_TABLE(_threshold, _type, ... ) {                                   \
    .threshold = _threshold,                                                   \
    .type = TABLE,                                                             \
    .table = TABLE( _type, __VA_ARGS__ ),                                      \
},
#define ALGORITHM(_threshold, _algorithm) {                                    \
    .threshold = _threshold,                                                   \
    .type = ALGORITHM,                                                         \
    .algorithm = _algorithm,                                                   \
},

#if 0
do {
    struct element array[] = __VA_ARGS__;
    int length = sizeof(array) / sizeof(struct element);
    struct element *elements = malloc(length * sizeof(struct element));
    table = { .type = }

} while(0)
#endif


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

