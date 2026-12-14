/* The redesigned arrangement: the shim makes a thread, registers it, and starts
 * GUEST code on it. Whatever resuming happens is the guest's own, in the
 * processor's own terms -- which is what a C-side resume could not do. */
#include <pthread.h>
#include <stdint.h>

extern int32_t alg_carrier_enter(void);
extern void    alg_carrier_leave(int32_t which);
extern void    alg_carrier_blocking(int32_t entering);
extern int32_t alg_carrier_call(int64_t handle);

static int64_t the_handle;
static int32_t the_answer = -1;

static void *run(void *ignored) {
    (void)ignored;

    int32_t slot = alg_carrier_enter();

    the_answer = alg_carrier_call(the_handle);

    alg_carrier_leave(slot);

    return NULL;
}

int64_t carrier_run_handle(int64_t handle) {
    the_handle = handle;
    the_answer = -1;

    pthread_t thread;

    pthread_create(&thread, NULL, run, NULL);

    alg_carrier_blocking(1);
    pthread_join(thread, NULL);
    alg_carrier_blocking(0);

    return the_answer;
}
