#pragma once

#include "tuning.h"

extern const struct autotuning {
    int initialized;
    struct {
        struct {
            void (*init)(struct mab *, struct algorithm[], int)
        } mab;
    } ops;

} autotuning;

struct mab { struct collective base; void *pimpl };

void init_mab (struct autotuning *);
void init_autotuning (void);