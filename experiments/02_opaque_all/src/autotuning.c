#include <stdlib.h>

#include "tuning.h"
#include "autotuning.h"


struct autotuning
{
    enum { MAB } type;
    void *impl;
};


struct autotuning *autotuning_create(enum collective collective, enum algorithm algorithms[NUM_ALGORITHM]) 
{
    // TODO: properly implement
    struct autotuning *autotuning = malloc(sizeof(struct autotuning));

    if (!autotuning) { return NULL; }

    *autotuning = (struct autotuning) {
        .type = MAB,
        .impl = mab_create(collective, algorithms),
    };

    if (autotuning->impl) { free(autotuning); return NULL; }

    return autotuning;
}
void autotuning_destroy(struct autotuning **autotuning) 
{
    // TODO: properly implement
    free((*autotuning)->impl);
    free(*autotuning);
    *autotuning = NULL;
}
enum error autotuning_invoke(struct autotuning *autotuning, const struct params params) {
    switch (autotuning->type) {
        case MAB: return mab_invoke(autotuning->impl, params);
        default: return ERROR;
    }
}
