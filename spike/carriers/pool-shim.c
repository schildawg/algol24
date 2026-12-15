#include <pthread.h>
#include <stdint.h>
#include <stdatomic.h>

extern int32_t alg_carrier_enter(void);
extern void    alg_carrier_leave(int32_t which);
extern int32_t alg_carrier_call(int64_t handle);
extern void    alg_carrier_blocking(int32_t entering);

#define JOBS_MOST 4096
static int64_t          jobs[JOBS_MOST];
static int32_t          job_count  = 0;
static atomic_int       next_job   = 0;
static atomic_int       raised     = 0;
static atomic_int       refused    = 0;

int64_t add_job (int64_t handle) {
    if (job_count >= JOBS_MOST) return -1;
    jobs[job_count++] = handle;
    return job_count;
}

static void *worker (void *p) {
    (void)p;
    int32_t which = alg_carrier_enter();
    if (which < 0) return 0;

    for (;;) {
        int i = atomic_fetch_add(&next_job, 1);
        if (i >= job_count) break;

        int32_t how = alg_carrier_call(jobs[i]);
        if (how == 2) atomic_fetch_add(&raised, 1);
        if (how == 3) atomic_fetch_add(&refused, 1);
    }

    alg_carrier_leave(which);
    return 0;
}

int64_t run_all (int64_t threads) {
    pthread_t t[64];
    if (threads < 1 || threads > 64) return -1;
    atomic_store(&next_job, 0);
    for (int64_t i = 0; i < threads; i++)
        if (pthread_create(&t[i], 0, worker, 0) != 0) return -1;
    /* ⚠️ THE JOIN IS A BLOCKING SPAN AND MUST SAY SO.  Main is inside a foreign
       call here, so a collector on a worker waits for main to reach a safe
       point -- which it cannot, being in `pthread_join`.  Without this the
       program hangs with every worker parked and main in the join for ever,
       and it reads exactly like a runtime deadlock. */
    alg_carrier_blocking(1);
    for (int64_t i = 0; i < threads; i++) pthread_join(t[i], 0);
    alg_carrier_blocking(0);
    job_count = 0;
    return 1;
}

int64_t raised_count  (void) { return atomic_load(&raised); }
int64_t refused_count (void) { return atomic_load(&refused); }
