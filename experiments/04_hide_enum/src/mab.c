#include <stdlib.h>
#include <time.h>
#include <math.h>

#include "autotuning.h"

// ** struct definitions

struct arm {
    enum algorithm algorithm; /* algorithm to be invoked */
    unsigned int pulls;   /* number of pulls */
    union {
        double reward; /* cumulative */
        struct { 
            unsigned short size;
            double rewards[];
        } window;
    };
};
struct mab { /* multi armed bandit */
    struct ops ops;     /* vtable */
    unsigned int pulls;   /* total number of pulls */
    unsigned short size;    /* number of arms */
    struct arm arms[];    /* array of arms */
};
struct ops {
    struct arm *(*select)(struct mab *);
    double      (*reward)(struct arm *);
    void        (*update)(struct arm *, double);
};

// ** forward declarations
static struct arm *select_upper_confidence_bound(struct mab *);
static struct arm *select_epsilon_greedy(struct mab *);

static double reward_cumulative(struct arm *);
static double reward_sliding_window(struct arm *);

static void update_cumulative(struct arm *, double reward);
static void update_window(struct arm *, double);

// ** autotuning.h

void mab (void) 
{
    autotuning.ops.mab.create  = create;
    autotuning.ops.mab.destroy = destroy;
    autotuning.ops.mab.invoke  = invoke;
}

// ** mab.c

struct mab *create(enum collective collective, enum algorithm algorithms[NUM_ALGORITHM])
{
    /* number of valid algorithms specified to be used as arms. */
    int count = 0;
 
    /* find the number of arms that we need to create. */
    for (int i = 0; i < NUM_ALGORITHM; ++i) {
        enum algorithm algorithm = algorithms[i];
        if (algorithm_is_valid(algorithm, collective)) {
            count += 1;
        }
    }

    /* must have at least one algorithm specified. */
    if (!count) { return NULL; }

    /* allocate space for MAB and all the arms. */
    struct mab *mab = malloc(sizeof(struct mab) + count * sizeof(struct arm));

    /* NULL check. */    
    if (!mab) { return NULL; }

    /* initialize MAB. */
    // TODO, make it so that this can change at initialization
    *mab = (struct mab) {
        .ops = {
            .select = select_epsilon_greedy,
            .reward = reward_cumulative,
            .update = update_cumulative,
        },
        .size = count,
    };

    /* initialize each arm. */
    for (int i = 0; i < NUM_ALGORITHM; ++i) {
        enum algorithm algorithm = algorithms[i];
        if (algorithm_is_valid(algorithm, collective)) {
            mab->arms[--count] = (struct arm) { 
                .algorithm = algorithm, 
            };
        }
    }

    return mab;
}
void destroy(struct mab **mab)
{
    /* NULL check */
    if (!*mab) { return; }

    /* free allocation */
    free(*mab);
    *mab = NULL;
}
enum error invoke(struct mab *mab, const struct params params) 
{
    /* select the best arm to pull */    
    struct arm *arm = mab->ops.select(mab);

    /* time the execution */
    enum error error;
    clock_t start, end;

    defer (start = clock(), end = clock()) {
        error = algorithm_invoke(arm->algorithm, params);
    }

    /* calculate the time it took to run the algorithm */
    double time = ((double)(start - end)) / CLOCKS_PER_SEC;

    /* calculate using the reward function */
    double reward = (double)(1 / time);

    /* update the relavent structs */
    mab->pulls += 1;
    mab->ops.update(arm, reward);

    return error;
}


// ** select 

static struct arm *select_upper_confidence_bound(struct mab *mab) 
{
    static const float alpha = 1.0f; /* UCB exploration factor */
    static const float discount = 0.0f; /* UCB discount factor */

    /* struct to keep track of best arm and its corresponding reward. */
    struct best { struct arm *arm; double ucb; } best = {0};

    /* go through each arm and find the one with the highest UCB. */
    for (int i = 0; i < mab->size; ++i) {
        struct arm* arm = &mab->arms[i];

        /* if arm has not been pulled then select it. */
        if (!arm->pulls) {
            best = (struct best) { .arm = arm };
            continue;
        }
        
        /* find the average reward for the arm. */
        double average = mab->ops.reward(arm) / arm->pulls;
    
        /* this grows smaller as the arm is pulled more times. */
        double exploration_term = sqrt(
            /* increasing the discount factor, prioritizes recent rewards. */
            (2 * log(mab->pulls)) / (arm->pulls + discount * arm->pulls)
        );
            
        /* the UCB is the sum of the average reward and the exploration term. */
        double ucb = average + alpha * exploration_term;

        /* update if a new best is found */
        if (average > best.ucb) {
            best = (struct best) { .arm = arm, .ucb = ucb, };
        }
    }

    return best.arm;
}
static struct arm *select_epsilon_greedy(struct mab *mab) 
{
    static const float epsilon = 0.1f; /* exploration probability */

    /* decide whether to explore*/
    if ((double) rand() / RAND_MAX < epsilon) {
        return &mab->arms[rand() % mab->size];
    }

    /* struct to keep track of best arm and its corresponding reward. */
    struct best { struct arm *arm; double reward; } best = {0};

    /* go through each arm and find the one with the highest average reward. */
    for (int i = 0; i < mab->size; ++i) {
        struct arm* arm = &mab->arms[i];

        /* find the average reward for the arm. */
        double average = (arm->pulls) ? mab->ops.reward(arm) / arm->pulls : 0;

        /* update if a new best is found */
        if (average > best.reward) {
            best = (struct best) { .arm = arm, .reward = average };
        }
    }

    /* exploit */
    return best.arm;
}


// ** reward

static double reward_cumulative(struct arm *arm)
{
    return arm->reward;
}
static double reward_sliding_window(struct arm *arm)
{
    static const float decay = 0.9f; /* the rate of decay */

    double average = 0;
    double sum = 0;
    double weight = 1.0;

    /* calculate the weighted average */
    for (int i = arm->window.size - 1; i >= 0; i--)
    {
        /* more recent pulls have stronger weights */
        int index = (arm->pulls + i) % arm->window.size;
        average += weight * arm->window.rewards[index];
        sum += weight;
        weight *= decay;
    }

    return average / sum;
}


// ** update

static void update_cumulative(struct arm *arm, double reward)
{
    arm->pulls += 1;
    arm->reward += reward;
}
static void update_window(struct arm *arm, double reward)
{
    arm->pulls += 1;
    arm->window.rewards[arm->pulls % arm->window.size] = reward; 
}