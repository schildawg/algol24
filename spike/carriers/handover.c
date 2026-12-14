/* What happens to a value a carrier hands back, when each carrier collects its
 * own heap.
 *
 * This is the last design question the experiments leave open, and it is not an
 * exotic one: a carrier that computes something and returns it is the ordinary
 * pattern -- prism's mesher building a chunk and handing it to the main
 * carrier is exactly this shape.
 *
 * The hazard: the handed-back object lives in the CARRIER's registry, and the
 * carrier's next collection marks from the CARRIER's roots.  The main
 * execution holding the only remaining reference is invisible to that walk, so
 * the object is swept while it is still in use.  Run under ALG_POISON=1 the
 * released body is withheld and filled, which is what makes the failure
 * visible rather than probabilistic.
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern _Thread_local int32_t carrier_id;
extern void carrier_set_count(int32_t n);

static Value handed_back;          /* what the carrier gives the main thread */
static volatile int handed = 0;

static void *producer(void *arg) {
    int churn = (int)(long)arg;

    carrier_id = 1;

    /* The result: a small List the main execution will read later. */
    handed_back = alg_list();
    handed_back = alg_list_keep(handed_back, alg_int(11));
    handed_back = alg_list_keep(handed_back, alg_int(22));
    handed      = 1;

    /* Then ordinary work, which reaches this carrier's own safe points and so
       collects this carrier's own registry -- where `handed_back` lives, and
       from which it is unreachable.

       ⚠️ THROUGH THE COMPILED FUNCTION AND NOT A C LOOP.  `alg_safe_point()` is
       emitted into ALGOL-24 loop bodies, so a hand-written loop here reaches no
       safe point and the carrier never collects -- which is exactly how the
       first version of this demonstration reported three green rows while
       measuring nothing at all. */
    (void)f_make(NULL, (Value[]){ alg_int(churn) }, 1);

    return NULL;
}

int main(int argc, char **argv) {
    pthread_t maker;
    int churn = argc > 1 ? atoi(argv[1]) : 400000;

    alg_set_arguments(argc, argv);
    carrier_set_count(2);
    carrier_id = 0;

    pthread_create(&maker, NULL, producer, (void *)(long)churn);
    pthread_join(maker, NULL);

    if (!handed) { printf("  the carrier handed nothing back\n"); return 1; }

    /* The main execution reads what the carrier gave it.  If the carrier's own
       collection swept it, this reads a released body. */
    {
        Value first  = alg_subscript_get(handed_back, alg_int(0));
        Value second = alg_subscript_get(handed_back, alg_int(1));

        printf("  handed back: [%lld, %lld]  (want [11, 22])%s\n",
               (long long)first.integer, (long long)second.integer,
               (first.integer == 11 && second.integer == 22) ? "" : "   <-- WRONG");
    }

    return 0;
}
