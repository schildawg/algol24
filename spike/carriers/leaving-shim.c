/* A carrier that collects while the main execution reads a file.
 *
 * Before the runtime declared its own I/O blocking, the collection here waited
 * for a thread sitting in `fgetc`, which reaches no safe point -- so this
 * hangs, with no diagnostic and no partial output. */
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>

extern int32_t alg_carrier_enter(void);
extern void    alg_carrier_leave(int32_t which);
extern int32_t alg_collect(void);
extern void    alg_carrier_blocking(int32_t entering);

static volatile int running = 1;
static volatile int rounds  = 0;

static void *collecting(void *ignored) {
    (void)ignored;

    int32_t slot = alg_carrier_enter();

    while (running) { alg_collect(); rounds++; }

    alg_carrier_leave(slot);

    return NULL;
}

static pthread_t thread;

void start_collector(void) { running = 1; pthread_create(&thread, NULL, collecting, NULL); }

int64_t stop_collector(void) {
    running = 0;

    /* ⚠️ THE JOIN REACHES NO SAFE POINT, so it must say so -- the very rule this
       probe exists to exercise, and the one I skipped while writing it. */
    alg_carrier_blocking(1);
    pthread_join(thread, NULL);
    alg_carrier_blocking(0);
    return rounds;
}
