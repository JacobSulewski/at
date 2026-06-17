#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "tuning.h"
#include "autotuning.h"
#include "table.h"

// ** struct definitions

struct element { /* 8 bytes  */ 
    unsigned int threshold;
    enum { ALGORITHM, TABLE, MAB } type;
    union {
        struct table *table;
        struct mab *mab;
        enum algorithm algorithm;
    };
};

struct table { /* 4 bytes */
    enum { PPN, MSIZE, NPROCS } type;
    unsigned short length;
    struct element *elements;
};


// ** forward declarations
static struct table *create (enum collective);
static void destroy (struct table **);
static enum error invoke (struct table *, const struct params);

static struct element *create_elements(struct element[], int);
static struct table *create_subtable(struct table, struct element[]);

static struct table *create (enum collective collective) 
{
    /* allocate space for the table */
    struct table *table = malloc(sizeof(struct table));

    /* NULL check. */
    if (!table) { return NULL; }

    /* initialize table using tuning tables. */
    switch (collective) {
        case BCAST:  *table = BCAST_AMD; break;
        case REDUCE:  free(table); return NULL;
        case SCATTER: free(table); return NULL;
        default:      free(table); return NULL;
    }

    /* validate that the table was initialized correctly. */
    if (!valid(table, collective)) { 
        tuning.ops.table.destroy(table); 
        return NULL; 
    }

    return table;
}

static struct table *create_subtable(struct table table, struct element elements[]) {
    struct element *elements = create_elements(elements, 3);
}

// ! fdoasdfoashdfoiasdhfiusahdfioasdhgfiohasdofighsadoifhgasoidfghoiasdghfbioabgvcoiuagbshoierf

static int _count(struct element *, int);
static void _copy(struct table *, const struct table *, struct element **avail);
static int _is_valid(struct table *, enum collective);
static void _dispose(struct table *); /* cleanup internal resources only!!! */


// ** tuning.h

struct table *table_create(enum collective collective)
{
    struct table *table;
    switch (collective) {
        case BCAST:   SET(table, BCAST_AMD); break;
        case REDUCE:  table  = NULL;         break;
        case SCATTER: table  = NULL;         break;
        default:      table  = NULL;         break;
    }

    /* NULL check */
    if (!table) { return NULL; }

    /* empty tables are no fun */
    if(table->length < 1) { table_destroy(&table); return NULL; }

    /* table must contain only valid algorithms */
    if (!_is_valid(table, collective)) { table_destroy(&table); return NULL; }
        
    return table;
}
void table_destroy(struct table **table)
{
    /* NULL check */
    if (!*table) { return; }

    /* cleanup internal resources */
    _dispose(*table); 

    /* destroy handle */
    free(*table);
    *table = NULL;
}
enum error table_invoke(struct table *table, const struct params params) 
{
    struct element *elements = table->elements;
    int length = table->length;

    int value;
    switch (table->type) {
        case MSIZE:  value = params.msize; break;
        case PPN:    value = g_ppn;        break;
        case NPROCS: value = g_nprocs;     break;
        default:     return ERROR;
    }

    int i;
    for (i = 0; i < length - 1; ++i) {
        int min = elements[i].threshold;
        int max = elements[i + 1].threshold;

        printf("[%d] %d - %d type:%d\n", i, min, max, elements[i].type);

        if (min > value) { /* ill formatted 'struct table' */ }
        if (min <= value && value < max) { break; } 
    }

    switch (elements[i].type) {
        case ALGORITHM:
            printf("invoking\n\n");
            enum algorithm algorithm = elements[i].algorithm;
            return algorithm_invoke(algorithm, params);
        case TABLE:
            printf("entering table\n\n");
            struct table *nested = &elements[i].table;
            return table_invoke(nested, params);
        case AUTOTUNING:
            struct autotuning *autotuning = elements[i].autotuning;
            return autotuning_invoke(autotuning, params);
        default:
            return ERROR;
    }
}


// ** private functions
static int _count(struct element *elements, int length) {
    int count = length;
    for (int i = 0; i < length; ++i) {
        if (elements[i].type == TABLE) {
            struct table *table = &elements[i].table;
            count += _count(table->elements, table->length);
        }
    }
    return count;
}
static void _copy(struct table * restrict dest, const struct table * restrict src, struct element **avail)
{
    int length = src->length;

    /* shallow copy between 'struct table's */
    *dest = *src;

    /* set 'struct element *' to next available chunk of allocated memory */
    dest->elements = *avail;

    /* pointer arithmetic to next available space in memory */
    *avail += length;

    /* deep copy */
    for (int i = 0; i < length; ++i) {
        struct element *d = &dest->elements[i];
        struct element  s =  src->elements[i];
        
        /* copy individual elements */
        *d = s;

        /* copy nested tables */
        if (s.type == TABLE) {
            _copy(&d->table, &s.table, avail);
        }
    }  
}
static int _is_valid(struct table *table, enum collective collective) 
{
    int valid = 1;
    for (int i = 0; valid && i < table->length; ++i) {
        switch (table->elements[i].type) {
            case ALGORITHM:
                enum algorithm algorithm = table->elements[i].algorithm;
                valid &= algorithm_is_valid(algorithm, collective);
                break;
            case TABLE:
                struct table* nested = &table->elements[i].table;
                valid &= _is_valid(nested, collective);
                break;
            case AUTOTUNING:
                break;
            default: 
                return 0;
        }
    }
    return valid;
}
static void _dispose(struct table * table) 
{
    for (int i = 0; i < table->length; ++i) {
        switch (table->elements[i].type) {
            case ALGORITHM:
                break;
            case TABLE:
                struct table *nested = &table->elements[i].table;
                /* the nested table is not its own object, do not 'destroy' it */
                _dispose(nested);
                break;
            case AUTOTUNING:
                struct autotuning *autotuning = table->elements[i].autotuning;
                autotuning_destroy(&autotuning);
                break;
            default:;
        }
    }
}
