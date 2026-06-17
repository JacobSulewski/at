#pragma once

#include "tuning.h"

enum error wrapper_invoke(enum algorithm, enum collective, int);

static inline enum error bcast_binomial(int x, int y, int z) { return wrapper_invoke(BINOMIAL, BCAST, (x + y + z)); }
static inline enum error bcast_direct(int x, int y, int z)   { return wrapper_invoke(DIRECT, BCAST, (x + y + z)); }
static inline enum error bcast_knomial(int x, int y, int z)  { return wrapper_invoke(KNOMIAL, BCAST, (x + y + z)); }

static inline enum error reduce_binomial(int x, int y)       { return wrapper_invoke(BINOMIAL, REDUCE, (x + y)); }
static inline enum error reduce_rd(int x, int y)             { return wrapper_invoke(RD, REDUCE, (x + y)); }
static inline enum error reduce_rsa(int x, int y)            { return wrapper_invoke(RSA, REDUCE, (x + y)); }

enum error scatter_binomial(int x);
enum error scatter_pipelined(int x);
enum error scatter_bruck(int x);
enum error scatter_rd(int x);
enum error scatter_rsa(int x);
