# The production shape of a per-carrier record: one struct, one thread-local
# POINTER to it, and macros so that neither the runtime's own code nor the
# emitted C changes a character.
#
# ⚠️ THIS IS WHY NO EMITTER CHANGE IS NEEDED.  Generated code writes
# `alg_root_top = r;` at every block boundary, and a macro expanding to
# `alg_exec()->root_top` compiles to the same instructions -- measured, by
# comparing the assembly: the descriptor lookup is hoisted once per function by
# the compiler, and each access is then a load from a slot in L1.  Qualifying
# each field `_Thread_local` instead costs a descriptor access per FIELD per
# use, which is the +15% the first experiment measured.
#
# ⚠️ AND WITH CARRIERS OFF IT IS THE SAME CODE AS TODAY.  `alg_exec()` returns
# the address of the one execution, the struct offset folds into the addressing
# mode, and the instruction sequence is identical to a direct global access --
# same opcodes, same registers, same count, only the symbol differs.
#
# Only the five scalars touched on every allocation are moved here: the arena's
# bump pair and the registry triple.  The free lists want the same treatment
# and their array sizes are not known this early in the file, which is a
# placement problem rather than a design one.
BEGIN {
    split("arena_next arena_left obj_registry obj_count obj_room", own, " ")
}

# Drop the original declarations; the struct replaces them.
{
    dropped = 0

    for (i in own) {
        n = own[i]

        if (!gone[n] && /;$/ && !/\(/ && $0 ~ ("^static [A-Za-z_][^;]*[^A-Za-z0-9_]" n " *=")) {
            gone[n] = 1
            dropped = 1
            break
        }
    }

    if (dropped) next
}

# Put the record where the first of them used to be declared.
!placed && /^static ArenaChunk \*arena_chunks = NULL;$/ {
    print
    print ""
    print "/* The state a carrier owns, reached through one pointer. */"
    print "typedef struct {"
    print "    char   *arena_next;"
    print "    size_t  arena_left;"
    print "    Obj   **obj_registry;"
    print "    size_t  obj_count;"
    print "    size_t  obj_room;"
    print "} AlgCarrierHeap;"
    print ""
    print "#ifdef ALG_CARRIERS"
    print "static _Thread_local AlgCarrierHeap *alg_heap_of_carrier;"
    print "static _Thread_local AlgCarrierHeap  alg_heap_storage;"
    print ""
    print "static inline AlgCarrierHeap *alg_heap(void) {"
    print "    if (alg_heap_of_carrier == NULL) alg_heap_of_carrier = &alg_heap_storage;"
    print ""
    print "    return alg_heap_of_carrier;"
    print "}"
    print "#else"
    print "static AlgCarrierHeap alg_only_heap;"
    print ""
    print "static inline AlgCarrierHeap *alg_heap(void) { return &alg_only_heap; }"
    print "#endif"
    print ""
    print "#define arena_next   (alg_heap()->arena_next)"
    print "#define arena_left   (alg_heap()->arena_left)"
    print "#define obj_registry (alg_heap()->obj_registry)"
    print "#define obj_count    (alg_heap()->obj_count)"
    print "#define obj_room     (alg_heap()->obj_room)"
    placed = 1
    next
}

{ print }
