#include <stdio.h>
#include <stdlib.h>

#include "tuning.h"
#include "table.h"


// ** struct definitions

struct table {
    int length;
    enum { PPN, MSIZE, NPROCS } type;
    struct element *elements;
};
struct element {
    int threshold;
    enum { ALGORITHM, TABLE, ADAPTIVE } type;
    union {
        enum algorithm algorithm;
        struct adaptive *adaptive;
        struct table table;
    };
};


// ** forward declarations

int _length(struct table *);
int _is_valid(struct table *, enum collective);
void _dispose(struct table *); /* cleanup internal resources only!!! */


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
    if (!*table) { return; }

    _dispose(*table); /* cleanup internal resources */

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

        if (min > value) { /* tuning table logic error */ }
        if (min < value && value < max) { break; } 
    }

    switch (table->elements[i].type) {
        case ALGORITHM:
            enum algorithm algorithm = elements[i].algorithm;
            return algorithm_invoke(algorithm, params);
        case TABLE:
            struct table *nested = &elements[i].table;
            return table_invoke(nested, params);
        case ADAPTIVE:
            struct adaptive *adaptive = elements[i].adaptive;
            return adaptive_invoke(adaptive, params);
        default:
            return ERROR;
    }
}


// ** private functions

int _length(struct table *table) {
    int length = table->length;
    for (int i = 0; i < table->length; ++i) {
        if (table->elements[i].type == TABLE) {
            struct table* nested = &table->elements[i].table;
            length += _length(nested);
        }
    }
    return length;
}
int _is_valid(struct table *table, enum collective collective) 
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
            case ADAPTIVE:
                break;
            default: 
                return 0;
        }
    }
    return valid;
}
void _dispose(struct table * table) 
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
            case ADAPTIVE:
                struct adaptive *adaptive = table->elements[i].adaptive;
                adaptive_destroy(&adaptive);
                break;
            default:;
        }
    }
}
