#include <stdio.h>
/* Does a collection make progress while the main execution sits in one slow
 * read?  That is the whole question the declaration answers, and it cannot be
 * asked with a fast read: the emitter puts a safe point at the top of every
 * loop body, so a program reading short lines parks there constantly and the
 * collector never has to wait at all.
 *
 * So: a FIFO with a writer that waits three seconds, and a count of the
 * collections that ran DURING the read. */
#include <pthread.h>
#include <stdint.h>
#include <unistd.h>

extern int32_t alg_carrier_enter(void);
extern void    alg_carrier_leave(int32_t which);
extern void    alg_carrier_blocking(int32_t entering);
extern int32_t alg_collect(void);

static volatile int     running = 1;
static volatile int64_t rounds  = 0;
static pthread_t        collector;

static void *collecting(void *ignored) {
    (void)ignored;

    int32_t slot = alg_carrier_enter();

    while (running) { alg_collect(); rounds++; usleep(1000); }

    alg_carrier_leave(slot);

    return NULL;
}

void    start_collector(void) { running = 1; rounds = 0; pthread_create(&collector, NULL, collecting, NULL); }
int64_t rounds_so_far(void)   { return rounds; }

int64_t stop_collector(void) {
    running = 0;

    alg_carrier_blocking(1);
    pthread_join(collector, NULL);
    alg_carrier_blocking(0);

    return rounds;
}

/* Opens the FIFO for writing after a delay, from a thread of its own that is
 * NOT a carrier -- it runs no guest code and holds nothing of the heap. */
static void *feeding(void *path) {
    sleep(3);

    FILE *out = fopen((const char *)path, "w");

    if (out != NULL) { fputs("the line that was waited for\n", out); fclose(out); }

    return NULL;
}

void feed_after_delay(const char *path) {
    pthread_t feeder;

    pthread_create(&feeder, NULL, feeding, (void *)path);
    pthread_detach(feeder);
}
