# Per-carrier allocation: the scheme PLAN-THREADS.md names, built far enough to
# measure whether it delivers.
#
# `arena_alloc` is already shaped for it -- `arena_next` and `arena_left` are a
# bump pointer, and only the REFILL touches the shared chunk list.  So the bump
# becomes per carrier and the lock is taken once per ARENA_CHUNK instead of
# once per allocation.
#
# ⚠️ THE FREE LISTS AND THE REGISTRY GO WITH IT, because `obj_register` runs on
# every allocation and `obj_spare`/`seq_spare` are consulted before the arena.
# A per-carrier arena alone would leave a shared lock on the same path, which
# is the finding the previous experiment produced.
#
# ⚠️ AND A PER-CARRIER REGISTRY MEANS THE SWEEP MUST WALK EVERY ONE OF THEM.
# That is not built here: this measures the ALLOCATION path, and the stop
# demonstration is where a collection happens.  A registry of registries is
# the piece level 3 would have to add, and naming it is the point.
BEGIN {
    # The text heap goes with them: `alg_collect` ends in `text_sweep`, which
    # walks `text_chunks` and the two spare tables -- so a carrier collecting
    # its own registry still reached shared state through the text sweep, and
    # that was measured as the scaling getting WORSE when carriers collected.
    split("arena_next arena_left obj_registry obj_count obj_room obj_spares seq_spares text_chunks text_spares text_big_spares text_live_bytes text_sweeps", own, " ")
}

# One declaration per name becomes thread-local.
{
    for (i in own) {
        n = own[i]

        if (!done[n] && $0 ~ ("^static [A-Za-z_][^;]*[^A-Za-z0-9_]" n " *(\\[|=|;)") &&
            $0 ~ /;$/ && $0 !~ /\(/) {
            sub(/^static /, "static _Thread_local ")
            done[n] = 1
            break
        }
    }
}

# The refill, and only the refill, takes the lock.
/^    if \(bytes > arena_left\) \{$/ {
    print
    print "        /* The shared chunk list, reached once per ARENA_CHUNK rather than"
    print "           once per allocation.  An alg_error inside leaves the lock held,"
    print "           which is survivable only because the program is dying. */"
    print "        heap_enter();"
    next
}
/^        arena_total \+= ARENA_HEADER \+ body;$/ {
    print
    print ""
    print "        heap_leave();"
    next
}

{ print }
