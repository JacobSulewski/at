#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

#include "internal.h"
#include "table.h"

static void          init    ();
static enum error    invoke  ();
static void          dispose ();
static void          print   ();
static struct coll  *clone   ();

struct table_ops table_ops = {
        .base = {
                .invoke  = invoke, 
                .dispose = dispose, 
                .print   = print,
                .clone   = clone,
        },
        .init  = init,
};

static void
init (struct table *this, enum collective ctype) 
{
        *this = (struct table) { 
                .ops = &table_ops, 
        };

        switch (ctype) {
                case BCAST:
                        struct table tbl = (struct table) {
                                .ops = &table_ops,
                                .len = 3,
                                .type = PPN,
                                .elems = (struct elem[]) {
                                        { .threshold = 0, .coll = (struct coll *) &(struct algo) { .ops = &algo_ops, .atype = BINOMIAL }, },
                                        { .threshold = 2, .coll = (struct coll *) &(struct algo) { .ops = &algo_ops, .atype = KNOMIAL  }, },
                                        { .threshold = 4, .coll = (struct coll *) &(struct algo) { .ops = &algo_ops, .atype = DIRECT   }, },
                                },
                        };
                        *this = *(struct table *) tbl.base.ops->clone(&tbl.base);
                        break;
                case REDUCE:
                case SCATTER:
                        char *collectives[] = { COLLECTIVES (AS_STRINGS) };
                        info("table::init : no table set for %s", collectives[ctype]);
                break;
                default: panic("table::init");
        }
}

static enum error
invoke (struct coll *base, enum collective ctype, const union params params)
{
        struct table *this = (struct table *) base;

        int value;
        switch (this->type) {
                case MSIZE:
                        value = g_msize; 
                        break;
                case PPN:
                        value = g_ppn;        
                        break;
                case NPROCS: 
                        value = g_nprocs;     
                        break;
                default:     
                        panic("table::invoke"); 
                        return ERROR;
        }

        int i;
        for (i = 0; i < this->len - 1; ++i) {
                int min = this->elems[i].threshold;
                int max = this->elems[i + 1].threshold;

                if (value < min) { debug("table::invoke : ill formatted table "); }
                if (value < max) { break; } 
        }

        struct coll *c = this->elems[i].coll;
        assert(likely(c));
        return c->ops->invoke(c, ctype, params);
}

static void
dispose (struct coll *base)
{
        struct table *this = (struct table *) base;
        
        for (int i = 0; i < this->len; ++i) {
                struct coll *c = this->elems->coll;
                if (c) {
                        c->ops->dispose(c);
                        free(c);
                        this->elems->coll = NULL;
                }
        }
}

static void
print (struct coll *base)
{
        struct table *this = (struct table *) base;

        printf("(struct table) {.type=%d, .len=%d, .elems=(struct elem[]) {", this->type, this->len);
        for (int i = 0; i < this->len; ++i) {
                struct elem *elem = &this->elems[i];
                printf("{.threshold=%d, .coll=&(struct coll)", elem->threshold);
                elem->coll->ops->print(elem->coll); 
                printf("}, ");
        }
        printf("}, }");
}

static struct coll *
clone (struct coll *base) 
{
        struct table *src  = (struct table *) base;
        struct table *dest = xmalloc(sizeof(struct table));

        *dest = *src;
        dest->elems = xmalloc(dest->len * sizeof(struct elem));

        for (int i = 0; i < dest->len; ++i) {
                struct elem *s = &src->elems[i];
                struct elem *d = &dest->elems[i];

                *d = *s;
                d->coll = s->coll->ops->clone(s->coll);
        }

        return &dest->base;
}
