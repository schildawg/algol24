/* N carriers running an ALLOCATING guest subprogram, which the other drivers
 * deliberately avoid.
 *
 * This is the audit column made executable: the arena, the object registry and
 * the four free lists are one copy for the process, so carriers that allocate
 * reach them at the same time.  `measure.sh` builds it with and without the
 * protection being measured, and the answer each carrier computes is checked
 * against one taken before any of them started.
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

extern _Thread_local int32_t carrier_id;
extern void carrier_set_count(int32_t n);

#ifndef ALLOC_ROUNDS
#define ALLOC_ROUNDS 300000
#endif

static int32_t answers[64];
static int32_t want = 0;

static void *alloc_body(void *arg) {
    long which = (long)arg;

    carrier_id = (int32_t)which + 1;

    answers[which] = (int32_t)f_make(NULL, (Value[]){ alg_int(ALLOC_ROUNDS) }, 1).integer;

    return NULL;
}

int main(int argc, char **argv) {
    int carriers = argc > 1 ? atoi(argv[1]) : 1;
    pthread_t threads[64];
    struct timespec a, b;
    int i, wrong = 0;

    if (carriers < 1) carriers = 1;
    if (carriers > 64) carriers = 64;

    alg_set_arguments(argc, argv);
    carrier_set_count(carriers);

    /* The answer every carrier must reach, and a warm arena. */
    want = (int32_t)f_make(NULL, (Value[]){ alg_int(ALLOC_ROUNDS) }, 1).integer;

    clock_gettime(CLOCK_MONOTONIC, &a);

    for (i = 0; i < carriers; i++) {
        pthread_create(&threads[i], NULL, alloc_body, (void *)(long)i);
    }

    for (i = 0; i < carriers; i++) pthread_join(threads[i], NULL);

    clock_gettime(CLOCK_MONOTONIC, &b);

    for (i = 0; i < carriers; i++) if (answers[i] != want) wrong++;

    printf("%d %.4f %s\n", carriers,
           (double)(b.tv_sec - a.tv_sec) + (double)(b.tv_nsec - a.tv_nsec) / 1e9,
           wrong == 0 ? "correct" : "WRONG");

    return wrong == 0 ? 0 : 1;
}
