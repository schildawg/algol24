/* What per-carrier machine state costs, in the shape the dispatch loop uses it.
 *
 * The machine keeps FIFTEEN module-level variables per execution -- `Slots`,
 * four `Frame*`, six `Try*` and the five counts -- and swaps them in `Stacks`
 * and `Standing`.  One set per process is right for a coroutine, which runs
 * alone, and wrong for a carrier, which does not.
 *
 * CLAUDE.md priced SIX separate thread-locals at +16% and one record at
 * nothing, so this asks the same question at fifteen, and in the access pattern
 * that matters: a value stack pushed and popped per instruction. */
#include <stdint.h>
#include <stdio.h>
#include <time.h>

#define ROUNDS 200000000

typedef struct {
    int64_t *slots; int32_t sp, slots_made;
    int64_t *frame_of, *frame_resume, *frame_base, *frame_cells; int32_t frames_made;
    int64_t *try_ip, *try_of, *try_frame, *try_base, *try_sp, *try_cells;
    int32_t tries_made, try_depth;
} VmState;

static int64_t slot_store[4096];

/* (A) one set for the process, which is what the machine has today */
static int64_t *g_slots = slot_store;
static int32_t  g_sp    = 0;

/* (B) fifteen separate per-carrier variables */
static _Thread_local int64_t *t_slots = slot_store;
static _Thread_local int32_t  t_sp    = 0;
static _Thread_local int64_t *t_frame_of, *t_frame_resume, *t_frame_base, *t_frame_cells;
static _Thread_local int64_t *t_try_ip, *t_try_of, *t_try_frame, *t_try_base, *t_try_sp, *t_try_cells;
static _Thread_local int32_t  t_slots_made, t_frames_made, t_tries_made, t_try_depth;

/* (C) one per-carrier RECORD, reached once per function */
static _Thread_local VmState  the_state = { slot_store, 0, 0, 0,0,0,0, 0, 0,0,0,0,0,0, 0, 0 };
static _Thread_local VmState *state_ptr;           /* set on first use, as
                                                    * `alg_stacks` is */

static double now(void) {
    struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;
}

static int64_t one_set(void) {
    int64_t total = 0;

    for (int64_t i = 0; i < ROUNDS; i++) {
        g_slots[g_sp++] = i ^ total;
        g_slots[g_sp++] = i + 1;
        total += g_slots[--g_sp];
        total ^= g_slots[--g_sp];
    }

    return total;
}

static int64_t fifteen(void) {
    (void)t_frame_of; (void)t_try_ip; (void)t_slots_made; (void)t_try_depth;

    int64_t total = 0;

    for (int64_t i = 0; i < ROUNDS; i++) {
        t_slots[t_sp++] = i ^ total;
        t_slots[t_sp++] = i + 1;
        total += t_slots[--t_sp];
        total ^= t_slots[--t_sp];
    }

    return total;
}

static int64_t one_record(void) {
    if (state_ptr == NULL) state_ptr = &the_state;

    VmState *s = state_ptr;            /* ⚠️ ONCE per function, which is the point */

    int64_t total = 0;

    for (int64_t i = 0; i < ROUNDS; i++) {
        s->slots[s->sp++] = i ^ total;
        s->slots[s->sp++] = i + 1;
        total += s->slots[--s->sp];
        total ^= s->slots[--s->sp];
    }

    return total;
}

int main(void) {
    struct { const char *name; int64_t (*run)(void); } cases[] = {
        {"one set for the process (today)", one_set},
        {"fifteen per-carrier variables  ", fifteen},
        {"one per-carrier record         ", one_record},
    };

    /* Interleaved, because this effect is smaller than run-to-run variance and
     * reading two separate runs has misled this project before. */
    double best[3] = {1e9, 1e9, 1e9};

    for (int pass = 0; pass < 5; pass++) {
        for (int c = 0; c < 3; c++) {
            double started = now();
            volatile int64_t sink = cases[c].run();
            if (pass == 0) printf("    [%d answered %lld]\n", c, (long long)sink);
            double took = now() - started;
            if (took < best[c]) best[c] = took;
        }
    }

    for (int c = 0; c < 3; c++)
        printf("  %s : %.6f s  (%.3fx)\n", cases[c].name, best[c], best[c] / best[0]);

    return 0;
}
