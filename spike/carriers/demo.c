/* Exercises the two mechanisms rather than timing them: a stop that carriers
 * actually park for, with a collection that actually frees, and a shared
 * collection that is actually reported.
 *
 * Appended to the emitted `churn.c` by `measure.sh`, for `driver.c`'s reason:
 * the guest subprogram is static there, and a carrier has to enter it the way
 * a real one would.
 *
 * A MECHANISM THAT HAS ONLY BEEN COMPILED HAS NOT BEEN TESTED, which is this
 * repository's own finding about an assembly arm that assembled on the run
 * that first carried it and segfaulted on the run that first executed it.
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern _Thread_local int32_t carrier_id;
extern int32_t carrier_count;
extern int32_t carrier_stop_wanted;
extern void    carrier_set_count(int32_t n);
extern void    carrier_park(void);
extern void    world_stop(int32_t expect);
extern void    world_go(void);
extern int32_t carrier_race_reports(void);

#define ROUNDS  2000000
#define RUBBISH 20000

static int32_t  carriers_running = 0;
static int32_t  answers[64];
static int32_t  want_answer      = 0;
static volatile int done_flag    = 0;

/* Counted by the stopper rather than by the barrier: the release issued after
   the carriers finish is not a stop, and counting it there read 21 for 20. */
static int32_t stops_done    = 0;
static int64_t objects_freed = 0;

static void *churn_body(void *arg) {
    long which = (long)arg;
    int  i;

    carrier_id = (int32_t)which + 1;

    /* Enough passes that a stop asked for at any moment lands inside one. */
    for (i = 0; i < 8; i++) {
        Value answer = f_churn(NULL, (Value[]){ alg_int(ROUNDS) }, 1);

        answers[which] = (int32_t)answer.integer;
    }

    return NULL;
}

/* Stops the world repeatedly while the carriers run, collecting each time,
 * which is the whole point of stopping it.
 */
static void *stopper_body(void *arg) {
    int wanted = (int)(long)arg;
    int done   = 0;

    while (done < wanted && !done_flag) {
        int k;

        /* Garbage for THIS stop to free.  Made here rather than before the
           carriers start, because the warm-up call that computes the expected
           answer contains a loop -- so its own safe points collected about
           twenty times and swept all of it, and every stop then reported
           nothing freed.  A collection that frees nothing exercises neither
           the mark walk over the carriers' separate root stacks nor the sweep.

           Only this thread allocates: the carriers are allocation-free, so the
           arena still has one user at a time.  Carriers that allocate need the
           arena and the free lists made safe, which is PLAN-THREADS.md's audit
           column and not this experiment. */
        for (k = 0; k < RUBBISH; k++) {
            Value rubbish = alg_list();

            rubbish = alg_list_keep(rubbish, alg_int(k));

            (void)rubbish;   /* kept by nothing, so a sweep may take it */
        }

        world_stop(carriers_running);

        /* Every carrier is parked at a safe point here, so this is the one
           moment a collection may walk their roots. */
        objects_freed += alg_collect();

        world_go();

        done++;
        stops_done++;
    }

    return NULL;
}

static int stop_demo(int carriers, int stops) {
    pthread_t threads[64], stopper;
    int i, wrong = 0;

    carriers_running = carriers;
    carrier_set_count(carriers);
    carrier_id = 0;

    /* What one carrier's answer must be, computed before any of them run. */
    want_answer = (int32_t)f_churn(NULL, (Value[]){ alg_int(ROUNDS) }, 1).integer;

    for (i = 0; i < carriers; i++) {
        pthread_create(&threads[i], NULL, churn_body, (void *)(long)i);
    }

    pthread_create(&stopper, NULL, stopper_body, (void *)(long)stops);

    for (i = 0; i < carriers; i++) pthread_join(threads[i], NULL);

    done_flag = 1;

    /* The carriers have finished, so nobody will park again: release the
       stopper if it is waiting for a stop that can no longer be answered. */
    carrier_stop_wanted = 0;
    world_go();
    pthread_join(stopper, NULL);

    for (i = 0; i < carriers; i++) {
        if (answers[i] != want_answer) wrong++;
    }

    printf("  %d carriers, %d stop(s) completed, %lld object(s) freed in them\n",
           carriers, (int)stops_done, (long long)objects_freed);
    printf("  every carrier's answer correct: %s (%d, wanted %d)\n",
           wrong == 0 ? "yes" : "NO", answers[0], want_answer);

    return wrong == 0 ? 0 : 1;
}

/* Two carriers reaching one collection, which must be reported and name it. */
static void *toucher_body(void *arg) {
    Value *shared = (Value *)arg;
    int    i;

    carrier_id = 2;

    for (i = 0; i < 1000; i++) (void)alg_subscript_get(*shared, alg_int(0));

    return NULL;
}

static int race_demo(void) {
    pthread_t other;
    Value     shared;
    int32_t   before, after;

    carrier_set_count(2);
    carrier_id = 1;

    /* Made by carrier 1, so carrier 1 owns it. */
    shared = alg_list();
    shared = alg_list_keep(shared, alg_int(7));

    before = carrier_race_reports();

    pthread_create(&other, NULL, toucher_body, &shared);
    pthread_join(other, NULL);

    after = carrier_race_reports();

    printf("  carrier 1 made the collection, carrier 2 read it 1000 times\n");
    printf("  reports raised: %d\n", (int)(after - before));

    return after > before ? 0 : 1;
}

int main(int argc, char **argv) {
    const char *mode = argc > 1 ? argv[1] : "stop";

    alg_set_arguments(argc, argv);

    if (strcmp(mode, "race") == 0) return race_demo();

    return stop_demo(argc > 2 ? atoi(argv[2]) : 4, argc > 3 ? atoi(argv[3]) : 20);
}
