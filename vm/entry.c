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

/* Offered at start-up by `vm/run.a24`, the way `UseCDispatch ()` is. */
ALG_VM_EXPORTED void alg_vm_offer_handoff(void) {
    alg_vm_handoff_entry(run_handoff);
}
