#pragma once

#include "tuning.h"

extern const struct autotuning {
    int initialized;
    struct {
        struct {
            void (*init)(struct mab *, enum ctype, enum atype[], int)
        } mab;
    } ops;

} autotuning;

struct mab { struct collective base; struct pimpl *pimpl };

void init_mab (void);
void init_autotuning (void);