/* How a carrier's thread gets into the machine.
 *
 * `alg_carrier_call` runs parked work through `alg_call`, which runs what the
 * HOST can call: a compiled subprogram.  The machine's callable is a
 * `VmClosure`, a guest instance of one of the machine's own classes, so only the
 * machine can enter it -- its per-carrier stacks are what make that safe, and
 * `RunHandoff` is the entry.
 *
 * ⚠️ REGISTERED RATHER THAN LOOKED UP, and the reason is a build without
 * foreign calls.  `dlfcn.h` is included under ALG_FFI alone, so this runtime
 * cannot resolve a symbol by name in a default build -- and it must not depend
 * on the machine existing at all, being the runtime every compiled program
 * links.  So the machine OFFERS its entry and the runtime remembers it.
 *
 * ⚠️ AND IT IS OFFERED FROM HERE RATHER THAN FROM `vm/dispatch.c`, which would
 * have been one line shorter and wrong: `CDISPATCH=0 ./vm/build.sh` leaves that
 * file out of the binary entirely, so a machine built without the C loop would
 * have had no entry and no diagnostic saying why.
 *
 * This file is hand-written and always compiled, which is what dispatch.c is
 * not on both counts. */
#include <stdio.h>
#include <string.h>

#include "algol.h"
#include "Vm.h"

/* ⚠️ ANNOTATED, OR THE BUILD REFUSES IT -- which is `vm/build.sh`'s own audit,
 * and it caught this file on its first run.  A no-library `external` the machine
 * calls must be exported by name, because `-flto` on MinGW otherwise resolves
 * the name to the wrong address: the symbol is found, the pointer is not the
 * function, and the call lands in the middle of nowhere.  `used` is what stops
 * the LTO plugin discarding a function nothing references. */
#if defined(_WIN32)
#  define ALG_VM_EXPORTED __declspec(dllexport)
#else
#  define ALG_VM_EXPORTED __attribute__((used, visibility("default")))
#endif

/* Runs the work a handle names, on the calling carrier. 0 returned, 2 raised. */
static int32_t run_handoff(int64_t handle) {
    Value work = alg_handed(handle);
    Value args[1];

    args[0] = work;

    /* The emitted calling convention, which is how vm/dispatch.c already
       reaches every handler.  Frozen, and this is a third caller of it. */
    Value answer = f_runhandoff(NULL, args, 1);

    return answer.type == VAL_INT ? (int32_t)answer.integer : 2;
}

/* The calling carrier's frames, for a profile: each caller's chunk and where it
   resumes, then the chunk running and where it is.  Read, and nothing made:
   this runs at a safe point, and on the way back from a call that reached
   none, where an instruction may be part way through.  `EnterFrame` writes a
   frame before it counts it, so the depth never names one half written. */
static int32_t profile_walk(AlgProfileFrame *into, int32_t room) {
    if (v_running.type != VAL_OBJ || v_framedepth.type != VAL_INT) return 0;
    if (v_frameof.type != VAL_OBJ || v_frameresume.type != VAL_OBJ) return 0;

    int32_t depth  = (int32_t)v_framedepth.integer;
    int32_t from   = depth + 1 > room ? depth + 1 - room : 0;
    int32_t made   = 0;
    Value  *of     = alg_array_slots(v_frameof);
    Value  *resume = alg_array_slots(v_frameresume);

    for (int32_t i = from; i < depth; i++) {
        into[made].where = of[i];
        into[made].at    = resume[i].type == VAL_INT ? resume[i].integer : 0;
        made++;
    }

    into[made].where = v_running;
    into[made].at    = v_ip.type == VAL_INT ? v_ip.integer : 0;

    return made + 1;
}

/* What a chunk is called and where an offset in it is, which the machine's own
   code answers: `ProfileNamed` in Vm.a24, as a name, a tab and a place. */
static void profile_name(Value where, int64_t at, char *name, char *place, int32_t room) {
    Value args[2];

    args[0] = where;
    args[1] = alg_int(at);

    Value said = f_profilenamed(NULL, args, 2);

    if (said.type != VAL_STRING || said.string == NULL) return;

    const char *tab  = strchr(said.string, '\t');
    size_t      size = tab != NULL ? (size_t)(tab - said.string) : strlen(said.string);

    if (size >= (size_t)room) size = (size_t)room - 1;

    memcpy(name, said.string, size);
    name[size] = '\0';

    if (tab != NULL) snprintf(place, (size_t)room, "%s", tab + 1);
}

/* Offered at start-up by `vm/run.a24`, the way `UseCDispatch ()` is: the entry
   for handed work, and what a profile needs to read this machine's stack. */
ALG_VM_EXPORTED void alg_vm_offer_handoff(void) {
    alg_vm_handoff_entry(run_handoff);
    alg_profile_offer(profile_walk, profile_name);
}
