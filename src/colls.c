#include <stdlib.h>
#include <assert.h>

#include "internal.h"

static void            init         ();
static enum error      invoke       ();
static void            dispose      ();
static void            print        ();
static struct coll    *clone        ();

static enum algorithm  cvar         ();
static struct coll    *create_coll  ();
static struct algo    *create_algo  ();
static struct table   *create_table ();
static struct mab     *create_mab   ();

struct colls_ops colls_ops = {
        .base = {
                .invoke  = invoke, 
                .dispose = dispose, 
                .print   = print,
                .clone   = clone,
        },
        .init  = init,
};

static void 
init (struct colls *this) 
{
        *this = (struct colls) {
                .ops     = &colls_ops, 
                .bcast   = create_coll(BCAST),
                .reduce  = create_coll(REDUCE),
                .scatter = create_coll(SCATTER),                
        };

        assert(this->bcast);
        assert(this->reduce);
        assert(this->scatter);
}

static enum error
invoke (struct coll *base, enum collective ctype, const union params params)
{
        struct colls *this = (struct colls *) base;

        struct coll *coll;
        switch (ctype) {
                case BCAST:   coll = this->bcast;   break;
                case REDUCE:  coll = this->reduce;  break;
                case SCATTER: coll = this->scatter; break;
                default: panic("colls:invoke");  return ERROR;
        }

        return coll->ops->invoke(coll, ctype, params);
}

static void 
dispose (struct coll *base)
{
        struct colls *this = (struct colls *) base;

        if (this->bcast) {
                this->bcast->ops->dispose(this->bcast);
                free(this->bcast);
                this->bcast = NULL;
        }

        if (this->reduce) {
                this->reduce->ops->dispose(this->reduce);
                free(this->reduce);
                this->reduce = NULL;
        }

        if (this->scatter) {
                this->scatter->ops->dispose(this->scatter);
                free(this->scatter);
                this->scatter = NULL;
        }
}

static void 
print (struct coll *base)
{
        struct colls *this = (struct colls *) base;

        printf("(struct colls) { .bcast=(struct coll)");
        this->bcast->ops->print(this->bcast); 
        printf(", ");
        
        printf("(struct colls) { .reduce=(struct coll)");
        this->reduce->ops->print(this->reduce); 
        printf(", ");
        
        printf("(struct colls) { .scatter=(struct coll)");
        this->scatter->ops->print(this->scatter);
        printf(", ");
        
        
        printf("}");
}

static struct coll *
clone (struct coll *base)
{
        struct colls *src  = (struct colls *) base;
        struct colls *dest = xmalloc(sizeof(struct colls));

        assert(src->bcast);
        assert(src->reduce);
        assert(src->scatter);

        *dest = *src;
        dest->bcast   = src->bcast->ops->clone(src->bcast);
        dest->reduce  = src->reduce->ops->clone(src->reduce);
        dest->scatter = src->scatter->ops->clone(src->scatter);

        return &dest->base;
}

static enum algorithm 
cvar (enum collective ctype) 
{
        switch (ctype) {
                case BCAST:   return g_bcast;
                case REDUCE:  return g_reduce;
                case SCATTER: return g_scatter;
                default: 
                        char *names[] = { COLLECTIVES (AS_STRINGS) };
                        info("colls::cvar : no cvar set for %s", names[ctype]);
                        return UNKNOWN;
        }
}

static struct coll *
create_coll (enum collective ctype) {

        struct coll *c;

        c = (struct coll *) create_algo(ctype, cvar(ctype));
        if (c) return c;

        c = (struct coll *) create_table(ctype);
        if (c) return c;

        c = (struct coll *) create_mab(ctype);
        if (c) return c;

        assert(c);
        return NULL;
}

static struct algo *
create_algo (enum collective ctype, enum algorithm atype)
{
        if (!algo_ops.valid(ctype, atype)) return NULL;

        struct algo *algo = xmalloc(sizeof(struct algo));
        algo_ops.init(algo, atype);

        return algo;
}

static struct table *
create_table (enum collective ctype)
{
        struct table *tbl = xmalloc(sizeof(struct table));
        table_ops.init(tbl, ctype);

        if (tbl->len > 0) return tbl;

        tbl->ops->base.dispose(&tbl->base);

        return NULL;
}

static struct mab *
create_mab (enum collective ctype)
{
        struct coll *colls[NUM_ALGORITHM];
        enum algorithm atypes[] = { ALGORITHMS (AS_KEYWORDS) };

        int len = 0;
        for (int i = 0; i < NUM_ALGORITHM; ++i) {
                struct algo *algo = create_algo(ctype, atypes[i]);
                if (algo) colls[len++] = (struct coll *) algo;
        }

        if (len < 1) return NULL;

        struct mab *mab = xmalloc(sizeof(struct mab) + len * sizeof(struct arm *));
        mab_ops.init(mab, colls, len);

        return mab;
}