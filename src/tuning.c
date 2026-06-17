#include "internal.h"

struct tuning { struct coll *coll; };

struct tuning *
tuning_create  (void)
{
    struct tuning *handle = xmalloc(sizeof(struct tuning));
    struct colls *colls = xmalloc(sizeof(struct colls));

    colls_ops.init(colls);

    *handle = (struct tuning) {
        .coll = (struct coll *) colls,
    }; 

    return handle;
}

void
tuning_destroy(struct tuning *handle)
{
    assert(handle);
    assert(handle->coll);

    handle->coll->ops->dispose(handle->coll);
    
    free(handle->coll);
    handle->coll = NULL; /* this may catch potential double free issue with the assert */
    free(handle);
}

enum error     
tuning_invoke(struct tuning *handle, enum collective ctype, const union params params)
{
    assert(handle);
    assert(handle->coll);

    return handle->coll->ops->invoke(handle->coll, ctype, params);
}

