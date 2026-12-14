#include <pthread.h>
#include <stdio.h>
#include "algol.h"
static Value held;
static volatile int ready = 0, go = 0;
static void *carrier(void *arg) {
    (void)arg;
    int me = alg_carrier_enter();
    /* A List only this thread's shadow stack knows about. */
    volatile Value mine = alg_list();
    mine = alg_list_keep(mine, alg_int(1234));
    alg_root(&mine, 1);
    held = mine;
    ready = 1;
    while (!go) { }
    printf("  after the main execution collected: %lld (want 1234)\n",
           (long long)alg_subscript_get(held, alg_int(0)).integer);
    alg_carrier_leave(me);
    return NULL;
}
int main(int argc, char **argv) {
    pthread_t t;
    alg_set_arguments(argc, argv);
    (void)alg_carrier_enter();
    pthread_create(&t, NULL, carrier, NULL);
    while (!ready) { }
    printf("  carriers on the roster, then a collection from the main one\n");
    for (int i = 0; i < 20000; i++) { Value r = alg_list(); r = alg_list_keep(r, alg_int(i)); (void)r; }
    printf("  freed: %d\n", (int)alg_collect());
    go = 1;
    pthread_join(t, NULL);
    return 0;
}
