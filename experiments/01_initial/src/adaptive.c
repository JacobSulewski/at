#include <stdlib.h>

#include "tuning.h"

struct metrics {
    struct {
            double cpu, network, io;
        } utilization;
        struct {
            struct {
                double internode, intranode;
            } latency, bandwidth, bibandwidth;
        } communication;
        struct {
            struct {
                int size;
            } l1, l2, l3, memory, cacheline;
        } architecture;
};
struct adaptive {
    // int valid;
    enum {IDLE, RUNNING, COMPLETE} status;
    enum algorithm algorithm;
    int iterations;
    struct {
        int min, max, average, total;
    } msize;
    struct {
        double start, average, total;
    } time;
    struct {
        int min, max;   
    } ppn, nprocs;
};

struct adaptive *adaptive_create    (enum collective) {return NULL;}
void             adaptive_destroy   (struct adaptive **) {}
enum error       adaptive_invoke    (struct adaptive *, const struct params){return ERROR;}
