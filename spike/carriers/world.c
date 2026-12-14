/* The two mechanisms level 3 needs besides a per-execution record: an
 * ownership check that makes a race FATAL, and a stop-the-world barrier over
 * the safe points that already exist.
 *
 * Compiled beside a patched runtime by `measure.sh`, which puts the calls in
 * `obj_alloc`, `alg_subscript_get`/`_set` and `alg_tick_over`.  Nothing here
 * is proposed as the implementation -- it is the cheapest thing that answers
 * what the mechanisms COST and whether they work.
 */
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* ---- Which carrier is running ------------------------------------------ */

/* Thread-local, which is affordable here for the reason the per-execution
 * record is not: this is read once per COLLECTION ACCESS, not at every block
 * boundary, and never by generated code.
 */
_Thread_local int32_t carrier_id = 0;

/* Not static: the patched runtime reads it to skip the check while there is
   only one carrier, which is the whole cost question. */
int32_t carrier_count = 1;

void carrier_set_count(int32_t n) { carrier_count = n; }

/* ---- Go's answer to a shared collection -------------------------------- */

/* A collection belongs to the carrier that made it, and a second carrier
 * touching it is fatal and names the collection -- which is Go's answer to a
 * concurrently-accessed map, and PLAN-THREADS.md's.
 *
 * ⚠️ THE GATE IS THE WHOLE COST QUESTION.  With one carrier there is nobody to
 * race, so the check can be skipped on a single `carrier_count` test -- one
 * load of a hot global and a branch that always goes the same way.  Scheme (a)
 * below pays the owner load as well, on every access; scheme (b) does not.
 * The difference is what `measure.sh` reports, because it is the difference
 * between carriers costing a program that never makes one and not.
 */
static int32_t race_reports = 0;

void carrier_owns(int32_t *owner) { *owner = carrier_id; }

void carrier_check(int32_t owner, const char *what) {
    if (owner == carrier_id) return;

    /* Fatal, and it names the collection.  Counted rather than exiting under
       the measurement, so a run that provokes one can report how many it saw;
       the real thing would be `alg_error`. */
    race_reports++;

    fprintf(stderr, "A %s is reached from carrier %d and belongs to carrier %d.\n",
            what, (int)carrier_id, (int)owner);
}

int32_t carrier_race_reports(void) { return race_reports; }

/* ---- Stop the world ---------------------------------------------------- */

/* A collection has to stop every carrier, and the safe points to stop them at
 * already exist: the top of a compiled loop body, the machine's instruction
 * boundary, the walker's statement boundary.  This parks a carrier at one and
 * lets the requester run when all of them have arrived.
 */
static pthread_mutex_t world_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  world_wake = PTHREAD_COND_INITIALIZER;
static pthread_cond_t  world_full = PTHREAD_COND_INITIALIZER;

static int32_t world_wanted = 0;    /* a stop has been asked for */
static int32_t world_parked = 0;    /* how many carriers have arrived */
static int32_t world_stops  = 0;    /* how many stops have completed */

int32_t carrier_stop_wanted = 0;    /* read at the safe point */

/* Called from a safe point.  The fast path is the test in the caller, so this
 * is only reached when a stop is actually being asked for. */
void carrier_park(void) {
    pthread_mutex_lock(&world_lock);

    world_parked++;

    if (world_parked == carrier_count) pthread_cond_signal(&world_full);

    while (world_wanted) pthread_cond_wait(&world_wake, &world_lock);

    world_parked--;

    pthread_mutex_unlock(&world_lock);
}

/* Asks every carrier to stop and returns once `expect` of them have parked.
 *
 * `expect` is a parameter because the requester may or may not be a carrier
 * itself: a carrier that wants to collect waits for the OTHERS and then
 * collects on its own stack, while an outside requester waits for all of
 * them.  Passing the wrong one deadlocks, which is why it is not implied. */
void world_stop(int32_t expect) {
    pthread_mutex_lock(&world_lock);

    world_wanted         = 1;
    carrier_stop_wanted  = 1;

    while (world_parked < expect) {
        pthread_cond_wait(&world_full, &world_lock);
    }

    pthread_mutex_unlock(&world_lock);
}

/* Lets them go again. */
void world_go(void) {
    pthread_mutex_lock(&world_lock);

    world_wanted        = 0;
    carrier_stop_wanted = 0;
    world_stops++;

    pthread_cond_broadcast(&world_wake);
    pthread_mutex_unlock(&world_lock);
}

int32_t world_stop_count(void) { return world_stops; }

/* ---- One lock on the heap ----------------------------------------------- */

/* The arena, the object registry and the four free lists are one copy for the
 * process, so carriers that allocate reach them at the same time.  This is the
 * cheap answer PLAN-THREADS.md names in order to reject it -- "a per-carrier
 * buffer, so the arena is not a lock on every allocation" -- and measuring the
 * lock is how that rejection gets a number rather than an assumption.
 *
 * ⚠️ RECURSIVE, AND THAT MAKES THE FIGURE PESSIMISTIC.  `obj_alloc` calls
 * `obj_spare` and then `arena_alloc`, so a plain mutex would deadlock on the
 * nesting unless every site were rearranged to take it exactly once.  A
 * recursive mutex costs more than a plain one, so the cost reported here is an
 * upper bound on what a carefully-placed single lock would cost.
 */
static pthread_mutex_t heap_lock;
static int             heap_lock_ready = 0;

void heap_enter(void) {
    if (!heap_lock_ready) {
        pthread_mutexattr_t attr;

        pthread_mutexattr_init(&attr);
        pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
        pthread_mutex_init(&heap_lock, &attr);

        heap_lock_ready = 1;
    }

    pthread_mutex_lock(&heap_lock);
}

void heap_leave(void) { pthread_mutex_unlock(&heap_lock); }
