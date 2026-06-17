#define _POSIX_C_SOURCE 199309L
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include "internal.h"


// ** structs
struct arm {
        struct arm_ops { 
                double       (*reward)  (struct arm *);
                void         (*update)  (struct arm *, double);
                struct arm * (*clone)   (struct arm *);
                void         (*print)   (struct arm *);
                void         (*dispose) (struct arm *);
        } *ops;
        struct coll  *coll;
        unsigned int  pulls;
};


// ** forward declarations
static void         init                  ();
static enum error   invoke                ();
static void         dispose               ();
static void         print                 ();
static struct coll *clone                 ();

static struct arm  *ucb_select            (); /* upper confidence bound */
static struct arm  *eg_select             (); /* epsilon greedy */

static void         arm_dispose           (); 

static struct arm  *cumulative_create     ();
static double       cumulative_reward     ();
static void         cumulative_update     ();
static struct arm  *cumulative_clone      ();
static void         cumulative_print      ();

static struct arm  *sliding_window_create ();
static double       sliding_window_reward ();
static void         sliding_window_update ();
static struct arm  *sliding_window_clone  ();
static void         sliding_window_print  ();
        

// ** multi armed bandit
struct mab_ops mab_ops = {
        .base = {
                .invoke  = invoke, 
                .dispose = dispose, 
                .print   = print,
                .clone   = clone,
        },
        .init   = init,
        .select = eg_select, /* exploration/exploitation strategy */
}; 

static void
init (struct mab *this, struct coll *colls[], int len) 
{
        *this = (struct mab) {
                .ops = &mab_ops, 
                .pulls = 0,
                .num_arms = len,
        };

        for (int i = 0; i < len; ++i)
                //this->arms[i] = cumulative_create(colls[i]);
                this->arms[i] = sliding_window_create(colls[i], 1);
}

static enum error 
invoke(struct coll *base, enum collective ctype, const union params params)
{
        struct mab *this = (struct mab *) base;
        struct arm *arm = this->ops->select(this);

        assert(likely(arm));
        assert(likely(arm->ops)); /* do not put ".base.coll = coll" in struct initializer */
        assert(likely(arm->coll));

        /* time the execution */
        enum error error;
        struct timespec start, end;

        defer (clock_gettime(CLOCK_MONOTONIC, &start), clock_gettime(CLOCK_MONOTONIC, &end))
                error = arm->coll->ops->invoke(arm->coll, ctype, params);

        /* calculate the time it took to run the algorithm */
        double time = (double)(end.tv_sec - start.tv_sec) + (double)(end.tv_nsec - start.tv_nsec) / 1.0e9;
        verbose("mab::invoke : time %f seconds", time);

        /* calculate using the reward function */
        double reward = -time;

        /* update the relavent structs */
        this->pulls += 1;
        arm->ops->update(arm, reward);
        return error;
}

static void
dispose(struct coll *base)
{
        struct mab *this = (struct mab *) base;

        for (int i = 0; i < this->num_arms; ++i) {
                this->arms[i]->ops->dispose(this->arms[i]);
                free(this->arms[i]);
                this->arms[i] = NULL;
        }
}

static void
print (struct coll *base)
{
        struct mab *this = (struct mab *) base;
        // todo
}

static struct coll * 
clone (struct coll *base)
{
        struct mab *src  = (struct mab *) base;
        struct mab *dest = xmalloc(sizeof(struct mab) + src->num_arms * (sizeof(struct arm *)));

        *dest = *src;

        for (int i = 0; i < dest->num_arms; ++i) {
                struct arm  *s =  src->arms[i];
                struct arm **d = &dest->arms[i];

                *d = s->ops->clone(s);
                assert(likely(d));
        }

        return &dest->base;
}

static struct arm * // ! discriminative retesting of algorithms :(, does not account for change very well
ucb_select (struct mab *this) 
{
        static const float alpha    = 0.5f; /* UCB exploration factor: promotes exploration */
        static const float discount = 0.5f; /* UCB discount factor: adjusts the weight of exploration term */

        /* struct to keep track of best arm and its corresponding reward. */
        struct best { struct arm *arm; double ucb; } best = { .arm = NULL, .ucb = -HUGE_VALF, };

        /* go through each arm and find the one with the highest UCB. */
        for (int i = 0; i < this->num_arms; ++i) {
                struct arm *arm = this->arms[i];

                /* if arm has not been pulled then select it. */
                if (unlikely(!arm->pulls)) return arm;
                
                /* find the average reward for the arm. */
                double average = arm->ops->reward(arm) / arm->pulls;

                /* this grows smaller as the arm is pulled more times. */
                double exploration_term = sqrt(
                        /* increasing the discount factor, prioritizes recent rewards. */
                        (2 * log(this->pulls)) / (arm->pulls + discount * arm->pulls)
                );
                
                /* the UCB is the sum of the average reward and the exploration term. */
                double ucb = average + alpha * exploration_term;

                /* update if a new best is found */
                if (ucb > best.ucb)
                        best = (struct best) { .arm = arm, .ucb = ucb, };
        }

        return best.arm;
}

static struct arm *
eg_select (struct mab *this) 
{
        static const float delta   = 0.0f; /* discriminative explorationn probability */
        static const float epsilon = 0.3f; /* indiscriminate exploration probability */

        /* decide whether to explore indiscriminately */
        if ((double) rand() / RAND_MAX < epsilon) {
                return this->arms[rand() % this->num_arms];
        }

        /* struct to keep track of best arm and its corresponding reward. */
        struct best { struct arm *arm; double reward; } 
                best   = { .arm = NULL, .reward = -HUGE_VALF, },
                second = { .arm = NULL, .reward = -HUGE_VALF, };

        /* go through each arm and find the one with the highest average reward. */
        for (int i = 0; i < this->num_arms; ++i) {
                struct arm *arm = this->arms[i];

                /* if arm has not been pulled then select it. */
                if (unlikely(!arm->pulls)) return arm;

                /* find the average reward for the arm. */
                double average = arm->ops->reward(arm) / arm->pulls;

                /* update if a new best is found */
                if (average > best.reward) {
                        second = best;
                        best = (struct best) { .arm = arm, .reward = average };
                } else if (average > second.reward) {
                        second = (struct best) { .arm = arm, .reward = average };  
                }
        }

        /* decide whether to explore discriminately */
        if ((double) rand() / RAND_MAX < delta) {
                if (likely(second.arm)) return second.arm;
                else panic("mab::eg_select : only one arm ");
        }

        assert(likely(best.arm));

        /* exploit */
        return best.arm;
}


// ** arm
static void
arm_dispose (struct arm *this)
{
        this->coll->ops->dispose(this->coll);
        free(this->coll);
        this->coll = NULL;
}


// * cumulative 
struct cumulative {
        union {
                struct cumulative_ops {
                        struct arm_ops base;
                } *ops;
                struct arm base; 
        };
        double reward;
};

static struct cumulative_ops cumulative_ops = {
        .base = {
                .reward  = cumulative_reward,
                .update  = cumulative_update,
                .clone   = cumulative_clone,
                .print   = cumulative_print,
                .dispose = arm_dispose,
        },
};

static struct arm *
cumulative_create (struct coll *coll)
{
        assert(likely(coll));
        struct cumulative *this = xmalloc(sizeof(struct cumulative));

        *this = (struct cumulative) {
                .ops = &cumulative_ops,
                .reward = 0,
        };
        
        /* this cannot be in the struct initializer or it will cause issues */ 
        this->base.coll = coll;

        return &this->base;
}

static double
cumulative_reward (struct arm *base)
{
        struct cumulative *this = (struct cumulative *) base;

        return this->reward;
}

static void
cumulative_update (struct arm *base, double reward)
{
        struct cumulative *this = (struct cumulative *) base;

        this->base.pulls += 1;
        this->reward     += reward;
}

static struct arm *
cumulative_clone (struct arm *base) 
{
        struct cumulative *src = (struct cumulative *) base;
        struct cumulative *dest = xmalloc(sizeof(struct cumulative));

        *dest = *src;

        struct coll *c = src->base.coll;
        dest->base.coll = c->ops->clone(c);
        assert(likely(dest->base.coll));

        return &dest->base;
}

static void
cumulative_print (struct arm *base)
{
        struct cumulative *this = (struct cumulative *) base;

        // todo 
}


// * sliding window
struct sliding_window {
        union {
                struct sliding_window_ops {
                        struct arm_ops base;
                } *ops;
                struct arm base; 
        };
        unsigned int size;
        double rewards[];
};

static struct sliding_window_ops sliding_window_ops = {
        .base = {
                .reward  = sliding_window_reward,
                .update  = sliding_window_update,
                .clone   = sliding_window_clone,
                .print   = sliding_window_print,
                .dispose = arm_dispose,
        },
};

static struct arm *
sliding_window_create (struct coll *coll, unsigned int size)
{
        assert(likely(coll));
        struct sliding_window *this = xmalloc(sizeof(struct sliding_window) + size * sizeof(double));

        *this = (struct sliding_window) {
                .ops = &sliding_window_ops,
                .size = size,
        };

        /* this cannot be in the struct initializer or it will cuase issues */
        this->base.coll = coll;

        for (unsigned int i = 0; i < size; ++i) 
                this->rewards[i] = 0.0f;

        return &this->base;
}

static double
sliding_window_reward (struct arm *base)
{
        static const float decay = 0.3f; /* the rate of decay */

        struct sliding_window *this = (struct sliding_window *) base;

        int     pulls   = this->base.pulls;
        int     size    = this->size;
        double *rewards = this->rewards;

        double average = 0;
        double sum     = 0;
        double weight  = 1.0;

        /* calculate the weighted average */
        for (int i = size - 1; i >= 0; i--)
        {
                /* more recent pulls have stronger weights */
                int index = (pulls + i) % size;
                average += weight * rewards[index];
                sum += weight;
                weight *= decay;
        }

        return average / sum;
}

static void
sliding_window_update (struct arm *base, double reward)
{
        struct sliding_window *this = (struct sliding_window *) base;

        this->base.pulls += 1;
        this->rewards[this->base.pulls % this->size] = reward;
}

static struct arm *
sliding_window_clone (struct arm *base) 
{
        struct sliding_window *src = (struct sliding_window *) base;
        struct sliding_window *dest = xmalloc(sizeof(struct sliding_window) + src->size * sizeof(double)); 

        *dest = *src;

        struct coll *c = src->base.coll;
        dest->base.coll = c->ops->clone(c);
        assert(likely(dest->base.coll));

        for (unsigned int i = 0; i < dest->size; ++i)
                dest->rewards[i] = src->rewards[i];

        return &dest->base;
}

static void
sliding_window_print (struct arm *base)
{
        struct sliding_window *this = (struct sliding_window *) base;

        // todo 
}