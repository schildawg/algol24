/* One carrier at a time, running one parked piece of work and ending. */
#include <pthread.h>
#include <stdint.h>
extern int32_t alg_carrier_enter(void); extern void alg_carrier_leave(int32_t); extern void alg_carrier_blocking(int32_t); extern int32_t alg_carrier_call(int64_t);
static pthread_t t;
static void *go(void *h){ int32_t s=alg_carrier_enter(); alg_carrier_call((int64_t)(intptr_t)h); alg_carrier_leave(s); return 0; }
void start_carrier(int64_t h){ pthread_attr_t a; pthread_attr_init(&a); pthread_attr_setstacksize(&a,8<<20); pthread_create(&t,&a,go,(void*)(intptr_t)h); }
void join_carrier(void){ alg_carrier_blocking(1); pthread_join(t,0); alg_carrier_blocking(0); }
