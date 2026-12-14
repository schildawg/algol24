/^} Obj;$/ && !d { print "    int32_t owner;"; d = 1 }
/^typedef enum \{$/ && !e {
    print "extern _Thread_local int32_t carrier_id;"
    print "extern int32_t carrier_count;"
    print "extern void carrier_check(int32_t owner, const char *what);"
    print "extern int32_t carrier_stop_wanted;"
    print "extern void carrier_park(void);"
    print ""
    e = 1
}
{ print }
