#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "internal.h"
#include "tuning.h"

int g_ppn = 0, g_nprocs = 0, g_msize = 0, g_count = 0;

char *g_filename         = NULL;
enum algorithm g_bcast   = UNKNOWN;
enum algorithm g_reduce  = BINOMIAL;
enum algorithm g_scatter = UNKNOWN;


int main(void)
{

    struct tuning *tuning;

    managed (tuning = tuning_create(), tuning_destroy(tuning)) 
    {
                union params bcast   = { .bcast   = {.x = 0, .y = 1, .z = 2, }, };
                union params reduce  = { .reduce  = {.x = 0, .y = 1, }, };
                union params scatter = { .scatter = {.x = 0, }, };

                tuning_invoke(tuning, BCAST,   bcast);
                tuning_invoke(tuning, REDUCE,  reduce);

                for (int i = 0; i < 1000; ++i) {
                        switch (i) {
                                case 0: printf("\nBINOMIAL\n");
                                case 1 ... 199:
                                        scatter.scatter.x = BINOMIAL;
                                        break; 
                                case 200: printf("\nPIPELINED\n");
                                case 201 ... 399: 
                                        scatter.scatter.x = PIPELINED; 
                                        break;  
                                case 400: printf("\nBRUCK\n");
                                case 401 ... 599:
                                        scatter.scatter.x = BRUCK; 
                                        break;
                                case 600: printf("\nRD\n");
                                case 601 ... 699: 
                                        scatter.scatter.x = RD; 
                                        break;
                                case 700: printf("\nRSA\n");
                                case 701 ... 949: 
                                        scatter.scatter.x = RSA; 
                                        break;  
                                case 950: printf("\nBINOMIAL\n");
                                case 951 ... 1000: 
                                        scatter.scatter.x = BINOMIAL; 
                                        break;
                                default: break; 
                        }
                        printf("%d : ", i);
                        fflush(stdout);
                        tuning_invoke(tuning, SCATTER, scatter);
                }
                printf("count: %d\n", g_count);
    }

    return 0;
}