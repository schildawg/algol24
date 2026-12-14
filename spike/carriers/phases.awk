# Times the phases of a collection, so the barrier's share can be told from the
# sweep's.
#
# Under the segmented design the MARK needs every carrier stopped -- it reads
# every carrier's roots -- while clearing marks, sweeping and the text sweep
# are per segment and can run in parallel.  So the question is what fraction of
# a collection the mark is, and that fraction differs between a program holding
# a lot and one holding almost nothing.
#
# ⚠️ THE TIMESTAMPS ARE FUNCTION-SCOPE VARIABLES RATHER THAN BRACED BLOCKS.
# Wrapping a phase in `{ ... }` put the sweep's own `freed` inside the block and
# `return freed;` outside it, which is the kind of thing a patch over someone
# else's control flow does when it treats statements as text.
/^#include "algol.h"$/ && !d {
    print
    print "#include <time.h>"
    print "#include <stdio.h>"
    print "#include <stdlib.h>"
    print "static double phase_clear, phase_mark, phase_sweep, phase_text;"
    print "static int32_t phase_runs;"
    print "static double phase_now(void) {"
    print "    struct timespec t;"
    print "    clock_gettime(CLOCK_MONOTONIC, &t);"
    print "    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;"
    print "}"
    print "void alg_phase_report(void) {"
    print "    double all = phase_clear + phase_mark + phase_sweep + phase_text;"
    print "    if (phase_runs == 0) { fprintf(stderr, \"[phases] no collection ran\\n\"); return; }"
    print "    fprintf(stderr, \"[phases] %d collection(s), %.3f s in them\\n\", phase_runs, all);"
    print "    fprintf(stderr, \"[phases]   clear marks %7.3f s  %4.1f%%\\n\", phase_clear, phase_clear * 100 / all);"
    print "    fprintf(stderr, \"[phases]   MARK        %7.3f s  %4.1f%%   <- needs the barrier\\n\", phase_mark, phase_mark * 100 / all);"
    print "    fprintf(stderr, \"[phases]   sweep       %7.3f s  %4.1f%%\\n\", phase_sweep, phase_sweep * 100 / all);"
    print "    fprintf(stderr, \"[phases]   text sweep  %7.3f s  %4.1f%%\\n\", phase_text, phase_text * 100 / all);"
    print "}"
    d = 1
    next
}

/^int32_t alg_collect\(void\) \{$/ {
    print
    print "    double p0 = 0, p1 = 0, p2 = 0, p3 = 0, p4 = 0;"
    next
}

/^    for \(size_t i = 0; i < obj_count; i\+\+\) obj_registry\[i\]->marked = false;$/ {
    print "    p0 = phase_now();"
    print $0
    print "    p1 = phase_now();"
    print "    phase_clear += p1 - p0;"
    next
}

/^    int32_t freed = 0;$/ {
    print "    p2 = phase_now();"
    print "    phase_mark += p2 - p1;"
    print $0
    next
}

/^    renders_forget\(\);$/ {
    print "    p3 = phase_now();"
    print "    phase_sweep += p3 - p2;"
    print $0
    next
}

/^    text_sweep\(\);$/ {
    print $0
    print "    p4 = phase_now();"
    print "    phase_text += p4 - p3;"
    print "    phase_runs++;"
    next
}

{ print }
