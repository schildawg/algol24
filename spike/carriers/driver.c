/* Runs one compiled Algol-24 subprogram on N operating-system threads.
 *
 * Appended to the emitted `fib.c` by `measure.sh`, because `f_fib` is static
 * there -- a carrier has to enter guest code the way a real one would, through
 * the emitted function rather than through a copy of it written here.
 *
 * WHAT THIS MEASURES AND WHAT IT DOES NOT.  The workload is allocation-free
 * [spike/carriers/fib.a24], so the only shared state a carrier touches is the
 * per-execution record -- the shadow stack, the holds and the frame stack. It
 * is therefore an UPPER BOUND on what carriers can buy, and says nothing about
 * the free lists, the registry, the four content-keyed caches or the arena,
 * every one of which is still one copy for the process.  A figure from it must
 * not be quoted as the speedup carriers would deliver.
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifndef CARRIER_ROUNDS
#define CARRIER_ROUNDS 4
#endif

#ifndef CARRIER_N
#define CARRIER_N 32
#endif

static void *carrier_body(void *arg) {
    long sum = 0;

    (void)arg;

    /* Each carrier needs its own per-execution record, which is what the
       _Thread_local patch gives the variants that have it.  Without it the
       shadow stack is shared and this is a race rather than a measurement --
       `measure.sh` runs the unpatched build at one thread only. */
    for (int i = 0; i < CARRIER_ROUNDS; i++) {
        Value answer = f_fib(NULL, (Value[]){ alg_int(CARRIER_N) }, 1);

        sum += (long)answer.integer;   /* VAL_INT, the workload staying inside a machine word */
    }

    return (void *)(long)sum;
}

int main(int argc, char **argv) {
    int carriers = argc > 1 ? atoi(argv[1]) : 1;
    pthread_t threads[64];
    struct timespec a, b;
    long total = 0;

    if (carriers < 1) carriers = 1;
    if (carriers > 64) carriers = 64;

    alg_set_arguments(argc, argv);

    /* The frame stack and the arena grow on first use, so one guest call here
       means the measured window allocates nothing.  A cold first round would
       otherwise be charged to the carriers. */
    (void)f_fib(NULL, (Value[]){ alg_int(10) }, 1);

    clock_gettime(CLOCK_MONOTONIC, &a);

    for (int i = 0; i < carriers; i++) {
        if (pthread_create(&threads[i], NULL, carrier_body, NULL) != 0) {
            fprintf(stderr, "could not create carrier %d\n", i);

            return 1;
        }
    }

    for (int i = 0; i < carriers; i++) {
        void *answer = NULL;

        pthread_join(threads[i], &answer);

        total += (long)answer;
    }

    clock_gettime(CLOCK_MONOTONIC, &b);

    {
        double took = (double)(b.tv_sec - a.tv_sec)
                    + (double)(b.tv_nsec - a.tv_nsec) / 1e9;

        /* One line, so `measure.sh` can take a median with awk. */
        printf("%d %.4f %ld\n", carriers, took, total);
    }

    return 0;
}
