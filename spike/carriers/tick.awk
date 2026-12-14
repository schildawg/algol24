/^void alg_tick_over\(void\) \{$/ {
    print
    print "    /* A STOP IS A PARK AND NOT A COLLECTION, and falling through to the"
    print "       collection below is what faulted: a carrier reaches this at its own"
    print "       safe points, so several of them swept the shared registry at once and"
    print "       the same body was freed twice.  Stop-the-world means ONE collector"
    print "       under the barrier, so a carrier parks here and returns. */"
    print "    if (carrier_stop_wanted) { carrier_park(); return; }"
    print ""
    print "    /* And a carrier does not collect on its own account either: it would be"
    print "       sweeping while the others run, with their roots in thread-local"
    print "       records this walk cannot see.  In the real thing it would ASK for a"
    print "       stop; here only the requester collects. */"
    print "    if (carrier_id != 0) { alg_tick = 0; return; }"
    print ""
    next
}
{ print }
