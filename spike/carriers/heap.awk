# One lock around every entry to the shared heap: the arena, the object
# registry and the free lists.
#
# ⚠️ RENAMED AND WRAPPED RATHER THAN EDITED, which is the whole reason this is
# safe.  The first attempt inserted `heap_enter()` at the top of each body and
# rewrote every `return` to drop the lock -- and four of the seven functions
# have a return nested deeper than the pattern matched, so the lock would have
# been held for ever and the next carrier would have blocked on it.  A wrapper
# cannot miss an exit, however the body is written.
#
# The mutex is RECURSIVE because the originals nest: obj_alloc calls obj_spare
# and arena_alloc.  That makes the measurement pessimistic, a recursive mutex
# costing more than a plain one.
BEGIN {
    sig["arena_alloc"]  = "static void *arena_alloc(size_t bytes) {"
    ret["arena_alloc"]  = "void *"
    call["arena_alloc"] = "arena_alloc__inner(bytes)"

    sig["obj_alloc"]  = "static void *obj_alloc(size_t bytes, ObjType type) {"
    ret["obj_alloc"]  = "void *"
    call["obj_alloc"] = "obj_alloc__inner(bytes, type)"

    sig["obj_register"]  = "static void obj_register(Obj *obj) {"
    ret["obj_register"]  = "void"
    call["obj_register"] = "obj_register__inner(obj)"

    sig["obj_spare"]  = "static Obj *obj_spare(size_t bytes) {"
    ret["obj_spare"]  = "Obj *"
    call["obj_spare"] = "obj_spare__inner(bytes)"

    sig["seq_spare"]  = "static Value *seq_spare(int32_t capacity) {"
    ret["seq_spare"]  = "Value *"
    call["seq_spare"] = "seq_spare__inner(capacity)"

    sig["seq_recycle"]  = "static void seq_recycle(Value *block, int32_t capacity) {"
    ret["seq_recycle"]  = "void"
    call["seq_recycle"] = "seq_recycle__inner(block, capacity)"

    sig["text_release"]  = "static void text_release(char *payload) {"
    ret["text_release"]  = "void"
    call["text_release"] = "text_release__inner(payload)"
}

# The DEFINITION of one of them: rename it and remember to append the wrapper.
!wrapping {
    for (name in sig) {
        if ($0 == sig[name]) {
            line = $0
            sub(name "\\(", name "__inner(", line)
            print line
            wrapping = name
            next
        }
    }
}

wrapping && $0 == "}" {
    print "}"
    print ""
    print "/* The locked entry point; the body above is untouched. */"

    header = sig[wrapping]
    sub(/ \{$/, "", header)

    print header " {"

    if (ret[wrapping] == "void") {
        print "    heap_enter();"
        print "    " call[wrapping] ";"
        print "    heap_leave();"
    } else {
        print "    " ret[wrapping] "answered;"
        print ""
        print "    heap_enter();"
        print "    answered = " call[wrapping] ";"
        print "    heap_leave();"
        print ""
        print "    return answered;"
    }

    print "}"

    wrapping = ""
    next
}

{ print }
