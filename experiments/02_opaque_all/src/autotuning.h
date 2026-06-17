#pragma once

#include "tuning.h"


extern struct autotuning {

    struct {
        struct {
            struct mab *(*create)(enum collective, enum algorithm[], int);
            void (*destroy)(struct mab **);
            enum error (*invoke)(struct mab *, const struct param);
        } mab;
    } ops;

} autotuning;

void mab (void);

static inline void autotuning_init (void)
{
    tuning_init();
    mab();
}