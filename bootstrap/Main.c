/* Generated from Algol-24.  Do not edit. */
#include "Main.h"
#include "Token.h"
#include "TokenType.h"
#include "Expr.h"
#include "Stmt.h"
#include "Environment.h"
#include "ObjFunction.h"
#include "ObjClass.h"
#include "ObjInstance.h"
#include "ObjEnum.h"
#include "ObjCollection.h"
#include "ObjBuffer.h"
#include "ObjCoroutine.h"
#include "ObjFile.h"
#include "SourceCode.h"
#include "Console.h"
#include "Release.h"
#include "Scanner.h"
#include "Parser.h"
#include "TypeChecker.h"
#include "Resolver.h"
#include "Interpreter.h"
#include "CEmitter.h"

static Value f_readsource(Value **cells, Value *args, int32_t count);
static Value f_checkscanned(Value **cells, Value *args, int32_t count);
static Value f_runtests(Value **cells, Value *args, int32_t count);
static Value f_run(Value **cells, Value *args, int32_t count);
static Value f_reportruntime(Value **cells, Value *args, int32_t count);
static Value f_argumentsfrom(Value **cells, Value *args, int32_t count);
static Value f_compile(Value **cells, Value *args, int32_t count);
static Value f_copyfile(Value **cells, Value *args, int32_t count);
static Value f_runtimefolder(Value **cells, Value *args, int32_t count);
static Value f_usage(Value **cells, Value *args, int32_t count);
static Value f_main(Value **cells, Value *args, int32_t count);
static Value fn_readsource;
static const char *t_f_readsource[] = { "Name : String" };
static Value fn_checkscanned;
static Value fn_runtests;
static const char *t_f_runtests[] = { "Source : String", "FileName : String" };
static Value fn_run;
static const char *t_f_run[] = { "Source : String", "FileName : String" };
static Value fn_reportruntime;
static const char *t_f_reportruntime[] = { "Message : String" };
static Value fn_argumentsfrom;
static const char *t_f_argumentsfrom[] = { "First : Integer" };
static Value fn_compile;
static const char *t_f_compile[] = { "Source : String", "FileName : String", "WantTests : Boolean", "OutDir : String" };
static Value fn_copyfile;
static const char *t_f_copyfile[] = { "FromPath : String", "ToPath : String" };
static Value fn_runtimefolder;
static Value fn_usage;
static Value fn_main;

static Value f_readsource(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_name = alg_param_of(args[0], "String", "ReadSource");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2444 = alg_hold_top;
    Value v_f = alg_hold(alg_text_file());
    (void)v_f;
    alg_root(&v_f, 1);
    alg_hold_top = rh_2444;
    (void)(alg_hold(alg_invoke(v_f, "Assign", (Value[]){v_name}, 1)));
    alg_hold_top = rh_2444;
    (void)(alg_hold(alg_invoke(v_f, "Reset", NULL, 0)));
    alg_hold_top = rh_2444;
    Value v_result = alg_hold(alg_buffer(alg_int(0)));
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_2444;
    {
        int32_t rh_2445 = alg_hold_top;
        while ((alg_hold_top = rh_2445, alg_truthy(alg_hold(alg_not(alg_hold(alg_property(v_f, "Eof"))))))) {
            alg_safe_point();
            {
                int32_t rh_2446 = alg_hold_top;
                (void)(alg_hold((q_0 = alg_hold(v_result), alg_invoke(q_0, "Append", (Value[]){alg_hold(alg_invoke(v_f, "ReadLn", NULL, 0))}, 1))));
                alg_hold_top = rh_2446;
                (void)(alg_hold(alg_invoke(v_result, "Append", (Value[]){alg_char_value(10)}, 1)));
                alg_hold_top = rh_2446;
            }
        }
    }
    alg_hold_top = rh_2444;
    (void)(alg_hold(alg_invoke(v_f, "Close", NULL, 0)));
    alg_hold_top = rh_2444;
    Value ret_0 = alg_hold(alg_property(v_result, "Text"));
    alg_root_top = rt_base;
    return ret_0;
    alg_hold_top = rh_2444;
    Value ret_1 = alg_nil();
    alg_root_top = rt_base;
    return ret_1;
}

static Value f_checkscanned(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    alg_arity(count, 0);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    int32_t rh_2447 = alg_hold_top;
    if (alg_truthy((alg_declared(d_haderror, "HadError"), v_haderror))) {
        alg_raise(alg_hold(alg_str((alg_declared(d_lasterror, "LastError"), v_lasterror))));
    }
    alg_hold_top = rh_2447;
    Value ret_2 = alg_nil();
    alg_root_top = rt_base;
    return ret_2;
}

static Value f_runtests(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 2);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    volatile Value v_source = alg_param_of(args[0], "String", "RunTests");
    (void)v_source;
    alg_root(&v_source, 1);
    volatile Value v_filename = alg_param_of(args[1], "String", "RunTests");
    (void)v_filename;
    alg_root(&v_filename, 1);
    int32_t rh_2448 = alg_hold_top;
    volatile Value v_thescanner = alg_nil();
    (void)v_thescanner;
    alg_root(&v_thescanner, 1);
    alg_hold_top = rh_2448;
    volatile Value v_theparser = alg_nil();
    (void)v_theparser;
    alg_root(&v_theparser, 1);
    alg_hold_top = rh_2448;
    volatile Value v_theresolver = alg_nil();
    (void)v_theresolver;
    alg_root(&v_theresolver, 1);
    alg_hold_top = rh_2448;
    volatile Value v_theinterpreter = alg_nil();
    (void)v_theinterpreter;
    alg_root(&v_theinterpreter, 1);
    alg_hold_top = rh_2448;
    volatile Value v_stmts = alg_nil();
    (void)v_stmts;
    alg_root(&v_stmts, 1);
    alg_hold_top = rh_2448;
    volatile Value v_failures = alg_nil();
    (void)v_failures;
    alg_root(&v_failures, 1);
    alg_hold_top = rh_2448;
    (void)(alg_hold(alg_invoke(alg_singleton(k_sourcecode), "Begins", (Value[]){v_filename}, 1)));
    alg_hold_top = rh_2448;
    (void)((v_thescanner = alg_hold(alg_new(k_scanner, (Value[]){v_source, v_filename}, 2))));
    alg_hold_top = rh_2448;
    (void)((v_theparser = alg_hold(alg_new(k_parser, (Value[]){alg_hold(alg_invoke(v_thescanner, "ScanTokens", NULL, 0))}, 1))));
    alg_hold_top = rh_2448;
    (void)(alg_hold(f_checkscanned(NULL, NULL, 0)));
    alg_hold_top = rh_2448;
    (void)(alg_hold(alg_set_property(v_theparser, "FileName", v_filename)));
    alg_hold_top = rh_2448;
    (void)((v_stmts = alg_hold(alg_invoke(v_theparser, "Parse", NULL, 0))));
    alg_hold_top = rh_2448;
    (void)(alg_hold(f_checkscanned(NULL, NULL, 0)));
    alg_hold_top = rh_2448;
    (void)((v_theinterpreter = alg_hold(alg_new(k_interpreter, NULL, 0))));
    alg_hold_top = rh_2448;
    (void)((v_theresolver = alg_hold(alg_new(k_resolver, (Value[]){v_theinterpreter}, 1))));
    alg_hold_top = rh_2448;
    (void)(alg_hold(alg_invoke(v_theresolver, "ResolveAll", (Value[]){v_stmts}, 1)));
    alg_hold_top = rh_2448;
    (void)(alg_hold((q_0 = alg_hold(alg_new(k_typechecker, NULL, 0)), alg_invoke(q_0, "Resolve", (Value[]){v_stmts}, 1))));
    alg_hold_top = rh_2448;
    (void)((v_failures = alg_int(0)));
    alg_hold_top = rh_2448;
    {
        AlgFrame frame_3;
        alg_push_frame(&frame_3);
        if (ALG_SETJMP(frame_3.jump) == 0) {
            {
                int32_t rh_2449 = alg_hold_top;
                (void)((v_failures = alg_hold(alg_invoke(v_theinterpreter, "RunTests", (Value[]){v_stmts, v_filename}, 2))));
                alg_hold_top = rh_2449;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_3.raised)) {
                alg_raise(frame_3.raised);
            }
            else {
                static const char *names_3[] = {"String", "Any"};
                int32_t which_3 = alg_handler(frame_3.raised, names_3, 2);
                if (which_3 == 0) {
                    {
                        int32_t rt_2450 = alg_root_top;
                        volatile Value v_e = frame_3.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        (void)(alg_hold(f_reportruntime(NULL, (Value[]){v_e}, 1)));
                        alg_root_top = rt_2450;
                    }
                }
                else if (which_3 == 1) {
                    {
                        int32_t rt_2451 = alg_root_top;
                        volatile Value v_e = frame_3.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        (void)(alg_hold(f_reportruntime(NULL, (Value[]){alg_hold(alg_str(v_e))}, 1)));
                        alg_root_top = rt_2451;
                    }
                }
                else {
                    alg_raise(frame_3.raised);
                }
            }
        }
    }
    alg_hold_top = rh_2448;
    volatile Value ret_4 = v_failures;
    alg_root_top = rt_base;
    return ret_4;
    alg_hold_top = rh_2448;
    volatile Value ret_5 = alg_nil();
    alg_root_top = rt_base;
    return ret_5;
}

static Value f_run(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 2);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    volatile Value v_source = alg_param_of(args[0], "String", "Run");
    (void)v_source;
    alg_root(&v_source, 1);
    volatile Value v_filename = alg_param_of(args[1], "String", "Run");
    (void)v_filename;
    alg_root(&v_filename, 1);
    int32_t rh_2452 = alg_hold_top;
    volatile Value v_thescanner = alg_nil();
    (void)v_thescanner;
    alg_root(&v_thescanner, 1);
    alg_hold_top = rh_2452;
    volatile Value v_theparser = alg_nil();
    (void)v_theparser;
    alg_root(&v_theparser, 1);
    alg_hold_top = rh_2452;
    volatile Value v_theresolver = alg_nil();
    (void)v_theresolver;
    alg_root(&v_theresolver, 1);
    alg_hold_top = rh_2452;
    volatile Value v_theinterpreter = alg_nil();
    (void)v_theinterpreter;
    alg_root(&v_theinterpreter, 1);
    alg_hold_top = rh_2452;
    volatile Value v_tokens = alg_nil();
    (void)v_tokens;
    alg_root(&v_tokens, 1);
    alg_hold_top = rh_2452;
    volatile Value v_stmts = alg_nil();
    (void)v_stmts;
    alg_root(&v_stmts, 1);
    alg_hold_top = rh_2452;
    (void)(alg_hold(alg_invoke(alg_singleton(k_sourcecode), "Begins", (Value[]){v_filename}, 1)));
    alg_hold_top = rh_2452;
    (void)((v_thescanner = alg_hold(alg_new(k_scanner, (Value[]){v_source, v_filename}, 2))));
    alg_hold_top = rh_2452;
    (void)((v_tokens = alg_hold(alg_invoke(v_thescanner, "ScanTokens", NULL, 0))));
    alg_hold_top = rh_2452;
    (void)(alg_hold(f_checkscanned(NULL, NULL, 0)));
    alg_hold_top = rh_2452;
    (void)((v_theparser = alg_hold(alg_new(k_parser, (Value[]){v_tokens}, 1))));
    alg_hold_top = rh_2452;
    (void)(alg_hold(alg_set_property(v_theparser, "FileName", v_filename)));
    alg_hold_top = rh_2452;
    (void)((v_stmts = alg_hold(alg_invoke(v_theparser, "Parse", NULL, 0))));
    alg_hold_top = rh_2452;
    (void)(alg_hold(f_checkscanned(NULL, NULL, 0)));
    alg_hold_top = rh_2452;
    (void)((v_theinterpreter = alg_hold(alg_new(k_interpreter, NULL, 0))));
    alg_hold_top = rh_2452;
    (void)(alg_hold(alg_set_property(v_theinterpreter, "RootFile", v_filename)));
    alg_hold_top = rh_2452;
    (void)((v_theresolver = alg_hold(alg_new(k_resolver, (Value[]){v_theinterpreter}, 1))));
    alg_hold_top = rh_2452;
    (void)(alg_hold(alg_invoke(v_theresolver, "ResolveAll", (Value[]){v_stmts}, 1)));
    alg_hold_top = rh_2452;
    (void)(alg_hold((q_0 = alg_hold(alg_new(k_typechecker, NULL, 0)), alg_invoke(q_0, "Resolve", (Value[]){v_stmts}, 1))));
    alg_hold_top = rh_2452;
    {
        AlgFrame frame_6;
        alg_push_frame(&frame_6);
        if (ALG_SETJMP(frame_6.jump) == 0) {
            {
                int32_t rh_2453 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_theinterpreter, "Interpret", (Value[]){v_stmts}, 1)));
                alg_hold_top = rh_2453;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_6.raised)) {
                alg_raise(frame_6.raised);
            }
            else {
                static const char *names_6[] = {"String", "Any"};
                int32_t which_6 = alg_handler(frame_6.raised, names_6, 2);
                if (which_6 == 0) {
                    {
                        int32_t rt_2454 = alg_root_top;
                        volatile Value v_e = frame_6.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        (void)(alg_hold(f_reportruntime(NULL, (Value[]){v_e}, 1)));
                        alg_root_top = rt_2454;
                    }
                }
                else if (which_6 == 1) {
                    {
                        int32_t rt_2455 = alg_root_top;
                        volatile Value v_e = frame_6.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        (void)(alg_hold(f_reportruntime(NULL, (Value[]){alg_hold(alg_str(v_e))}, 1)));
                        alg_root_top = rt_2455;
                    }
                }
                else {
                    alg_raise(frame_6.raised);
                }
            }
        }
    }
    alg_hold_top = rh_2452;
    volatile Value ret_7 = alg_nil();
    alg_root_top = rt_base;
    return ret_7;
}

static Value f_reportruntime(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_message = alg_param_of(args[0], "String", "ReportRuntime");
    (void)v_message;
    alg_root(&v_message, 1);
    int32_t rh_2456 = alg_hold_top;
    (void)(alg_stderr_line(alg_hold(alg_add(alg_literal("Uncaught: "), v_message))));
    alg_hold_top = rh_2456;
    if (alg_truthy(alg_hold(alg_greater((alg_declared(d_interpVsiteVline, "INTERP_SITE_LINE"), v_interpVsiteVline), alg_int(0))))) {
        (void)(alg_stderr_line(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("       at "), alg_hold(alg_invoke(alg_singleton(k_sourcecode), "Named", (Value[]){(alg_declared(d_interpVsiteVfile, "INTERP_SITE_FILE"), v_interpVsiteVfile)}, 1)))), alg_char_value(58))), alg_add(q_0, alg_hold(alg_str((alg_declared(d_interpVsiteVline, "INTERP_SITE_LINE"), v_interpVsiteVline))))))));
    }
    alg_hold_top = rh_2456;
    (void)(alg_halt(alg_int(70)));
    alg_hold_top = rh_2456;
    Value ret_8 = alg_nil();
    alg_root_top = rt_base;
    return ret_8;
}

static Value f_argumentsfrom(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0, q_1;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_first = alg_param_of(args[0], "Integer", "ArgumentsFrom");
    (void)v_first;
    alg_root(&v_first, 1);
    int32_t rh_2457 = alg_hold_top;
    Value v_result = alg_hold(alg_hold(alg_list()));
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_2457;
    {
        int32_t rt_2458 = alg_root_top;
        int32_t rh_2459 = alg_hold_top;
        Value v_i = v_first;
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2459;
        {
            int32_t rh_2460 = alg_hold_top;
            for (; (alg_hold_top = rh_2460, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less_equal(q_0, alg_hold(alg_param_count())))))); (alg_hold_top = rh_2460, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                (void)(alg_hold((q_1 = alg_hold(v_result), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_param_str(v_i))}, 1))));
            }
        }
        alg_hold_top = rh_2459;
        alg_root_top = rt_2458;
    }
    alg_hold_top = rh_2457;
    Value ret_9 = v_result;
    alg_root_top = rt_base;
    return ret_9;
    alg_hold_top = rh_2457;
    Value ret_10 = alg_nil();
    alg_root_top = rt_base;
    return ret_10;
}

static Value f_compile(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8;
    alg_arity(count, 4);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    volatile Value v_source = alg_param_of(args[0], "String", "Compile");
    (void)v_source;
    alg_root(&v_source, 1);
    volatile Value v_filename = alg_param_of(args[1], "String", "Compile");
    (void)v_filename;
    alg_root(&v_filename, 1);
    volatile Value v_wanttests = alg_param_of(args[2], "Boolean", "Compile");
    (void)v_wanttests;
    alg_root(&v_wanttests, 1);
    volatile Value v_outdir = alg_param_of(args[3], "String", "Compile");
    (void)v_outdir;
    alg_root(&v_outdir, 1);
    int32_t rh_2461 = alg_hold_top;
    volatile Value v_thescanner = alg_nil();
    (void)v_thescanner;
    alg_root(&v_thescanner, 1);
    alg_hold_top = rh_2461;
    volatile Value v_theparser = alg_nil();
    (void)v_theparser;
    alg_root(&v_theparser, 1);
    alg_hold_top = rh_2461;
    volatile Value v_stmts = alg_nil();
    (void)v_stmts;
    alg_root(&v_stmts, 1);
    alg_hold_top = rh_2461;
    (void)(alg_hold(alg_invoke(alg_singleton(k_sourcecode), "Begins", (Value[]){v_filename}, 1)));
    alg_hold_top = rh_2461;
    (void)((v_thescanner = alg_hold(alg_new(k_scanner, (Value[]){v_source, v_filename}, 2))));
    alg_hold_top = rh_2461;
    (void)((v_theparser = alg_hold(alg_new(k_parser, (Value[]){alg_hold(alg_invoke(v_thescanner, "ScanTokens", NULL, 0))}, 1))));
    alg_hold_top = rh_2461;
    (void)(alg_hold(f_checkscanned(NULL, NULL, 0)));
    alg_hold_top = rh_2461;
    (void)(alg_hold(alg_set_property(v_theparser, "FileName", v_filename)));
    alg_hold_top = rh_2461;
    (void)((v_stmts = alg_hold(alg_invoke(v_theparser, "Parse", NULL, 0))));
    alg_hold_top = rh_2461;
    (void)(alg_hold(f_checkscanned(NULL, NULL, 0)));
    alg_hold_top = rh_2461;
    volatile Value v_theinterpreter = alg_hold(alg_new(k_interpreter, NULL, 0));
    (void)v_theinterpreter;
    alg_root(&v_theinterpreter, 1);
    alg_hold_top = rh_2461;
    (void)(alg_hold((q_0 = alg_hold(alg_new(k_resolver, (Value[]){v_theinterpreter}, 1)), alg_invoke(q_0, "ResolveAll", (Value[]){v_stmts}, 1))));
    alg_hold_top = rh_2461;
    (void)(alg_hold((q_1 = alg_hold(alg_new(k_typechecker, NULL, 0)), alg_invoke(q_1, "Resolve", (Value[]){v_stmts}, 1))));
    alg_hold_top = rh_2461;
    volatile Value v_theemitter = alg_hold(alg_new(k_cemitter, NULL, 0));
    (void)v_theemitter;
    alg_root(&v_theemitter, 1);
    alg_hold_top = rh_2461;
    (void)(alg_hold(alg_invoke(v_theemitter, "CompilingFile", (Value[]){v_filename}, 1)));
    alg_hold_top = rh_2461;
    if (alg_truthy(v_wanttests)) {
        (void)(alg_hold(alg_invoke(v_theemitter, "WithTests", NULL, 0)));
    }
    alg_hold_top = rh_2461;
    volatile Value v_thefiles = alg_hold((q_2 = alg_hold(v_theemitter), q_3 = alg_hold(v_stmts), alg_invoke(q_2, "Emit", (Value[]){q_3, alg_hold(alg_invoke(v_theemitter, "UnitNameOf", (Value[]){v_filename}, 1))}, 2)));
    (void)v_thefiles;
    alg_root(&v_thefiles, 1);
    alg_hold_top = rh_2461;
    {
        int32_t rt_2462 = alg_root_top;
        volatile Value loop_11 = alg_iterable(alg_hold(alg_invoke(v_thefiles, "Keys", NULL, 0)));
        (void)loop_11;
        alg_root(&loop_11, 1);
        for (volatile int32_t at_11 = 0; alg_iterable_more(loop_11, at_11); at_11++) {
            alg_safe_point();
            int32_t rt_2463 = alg_root_top;
            volatile Value v_name = alg_iterable_at(loop_11, at_11);
            (void)v_name;
            alg_root(&v_name, 1);
            {
                int32_t rt_2464 = alg_root_top;
                int32_t rh_2465 = alg_hold_top;
                volatile Value v_out = alg_hold(alg_text_file());
                (void)v_out;
                alg_root(&v_out, 1);
                alg_hold_top = rh_2465;
                (void)(alg_hold((q_5 = alg_hold(v_out), alg_invoke(q_5, "Assign", (Value[]){alg_hold((q_4 = alg_hold(alg_add(v_outdir, alg_char_value(47))), alg_add(q_4, alg_hold(alg_str(v_name)))))}, 1))));
                alg_hold_top = rh_2465;
                {
                    AlgFrame frame_12;
                    alg_push_frame(&frame_12);
                    if (ALG_SETJMP(frame_12.jump) == 0) {
                        {
                            int32_t rh_2466 = alg_hold_top;
                            (void)(alg_hold(alg_invoke(v_out, "Rewrite", NULL, 0)));
                            alg_hold_top = rh_2466;
                        }
                        alg_pop_frame();
                    }
                    else {
                        if (alg_closing(frame_12.raised)) {
                            alg_raise(frame_12.raised);
                        }
                        else {
                            static const char *names_12[] = {"String"};
                            int32_t which_12 = alg_handler(frame_12.raised, names_12, 1);
                            if (which_12 == 0) {
                                {
                                    int32_t rt_2467 = alg_root_top;
                                    volatile Value v_e = frame_12.raised;
                                    (void)v_e;
                                    alg_root(&v_e, 1);
                                    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("algc: cannot write into '"), v_outdir)), alg_literal("'. Does the directory exist?"))));
                                    alg_root_top = rt_2467;
                                }
                            }
                            else {
                                alg_raise(frame_12.raised);
                            }
                        }
                    }
                }
                alg_hold_top = rh_2465;
                (void)(alg_hold((q_6 = alg_hold(v_out), alg_invoke(q_6, "Write", (Value[]){alg_hold(alg_str(alg_hold(alg_invoke(v_thefiles, "Get", (Value[]){v_name}, 1))))}, 1))));
                alg_hold_top = rh_2465;
                (void)(alg_hold(alg_invoke(v_out, "Close", NULL, 0)));
                alg_hold_top = rh_2465;
                alg_root_top = rt_2464;
            }
            alg_root_top = rt_2463;
        }
        alg_root_top = rt_2462;
    }
    alg_hold_top = rh_2461;
    volatile Value v_runtime = alg_hold(f_runtimefolder(NULL, NULL, 0));
    (void)v_runtime;
    alg_root(&v_runtime, 1);
    alg_hold_top = rh_2461;
    if (alg_truthy(alg_hold(alg_equal(v_runtime, alg_literal(""))))) {
        (void)(alg_stderr_line(alg_hold(alg_add(alg_hold(alg_add(alg_literal("[WARN] algol.c and algol.h were not found, so "), v_outdir)), alg_literal(" will not compile on its own.")))));
    } else {
        {
            int32_t rh_2468 = alg_hold_top;
            (void)(alg_hold((q_7 = alg_hold(alg_add(v_runtime, alg_literal("/algol.c"))), f_copyfile(NULL, (Value[]){q_7, alg_hold(alg_add(v_outdir, alg_literal("/algol.c")))}, 2))));
            alg_hold_top = rh_2468;
            (void)(alg_hold((q_8 = alg_hold(alg_add(v_runtime, alg_literal("/algol.h"))), f_copyfile(NULL, (Value[]){q_8, alg_hold(alg_add(v_outdir, alg_literal("/algol.h")))}, 2))));
            alg_hold_top = rh_2468;
        }
    }
    alg_hold_top = rh_2461;
    volatile Value ret_13 = alg_nil();
    alg_root_top = rt_base;
    return ret_13;
}

static Value f_copyfile(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 2);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    volatile Value v_frompath = alg_param_of(args[0], "String", "CopyFile");
    (void)v_frompath;
    alg_root(&v_frompath, 1);
    volatile Value v_topath = alg_param_of(args[1], "String", "CopyFile");
    (void)v_topath;
    alg_root(&v_topath, 1);
    int32_t rh_2469 = alg_hold_top;
    volatile Value v_source = alg_nil();
    (void)v_source;
    alg_root(&v_source, 1);
    alg_hold_top = rh_2469;
    volatile Value v_target = alg_nil();
    (void)v_target;
    alg_root(&v_target, 1);
    alg_hold_top = rh_2469;
    (void)((v_source = alg_hold(alg_text_file())));
    alg_hold_top = rh_2469;
    (void)(alg_hold(alg_invoke(v_source, "Assign", (Value[]){v_frompath}, 1)));
    alg_hold_top = rh_2469;
    {
        AlgFrame frame_14;
        alg_push_frame(&frame_14);
        if (ALG_SETJMP(frame_14.jump) == 0) {
            {
                int32_t rh_2470 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_source, "Reset", NULL, 0)));
                alg_hold_top = rh_2470;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_14.raised)) {
                alg_raise(frame_14.raised);
            }
            else {
                static const char *names_14[] = {"String"};
                int32_t which_14 = alg_handler(frame_14.raised, names_14, 1);
                if (which_14 == 0) {
                    {
                        int32_t rt_2471 = alg_root_top;
                        volatile Value v_e = frame_14.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        volatile Value ret_15 = alg_bool(false);
                        alg_root_top = rt_base;
                        return ret_15;
                        alg_root_top = rt_2471;
                    }
                }
                else {
                    alg_raise(frame_14.raised);
                }
            }
        }
    }
    alg_hold_top = rh_2469;
    (void)((v_target = alg_hold(alg_text_file())));
    alg_hold_top = rh_2469;
    (void)(alg_hold(alg_invoke(v_target, "Assign", (Value[]){v_topath}, 1)));
    alg_hold_top = rh_2469;
    (void)(alg_hold(alg_invoke(v_target, "Rewrite", NULL, 0)));
    alg_hold_top = rh_2469;
    {
        int32_t rh_2472 = alg_hold_top;
        while ((alg_hold_top = rh_2472, alg_truthy(alg_hold(alg_not(alg_hold(alg_property(v_source, "Eof"))))))) {
            alg_safe_point();
            (void)(alg_hold((q_0 = alg_hold(v_target), alg_invoke(q_0, "WriteLn", (Value[]){alg_hold(alg_invoke(v_source, "ReadLn", NULL, 0))}, 1))));
        }
    }
    alg_hold_top = rh_2469;
    (void)(alg_hold(alg_invoke(v_source, "Close", NULL, 0)));
    alg_hold_top = rh_2469;
    (void)(alg_hold(alg_invoke(v_target, "Close", NULL, 0)));
    alg_hold_top = rh_2469;
    volatile Value ret_16 = alg_bool(true);
    alg_root_top = rt_base;
    return ret_16;
    alg_hold_top = rh_2469;
    volatile Value ret_17 = alg_nil();
    alg_root_top = rt_base;
    return ret_17;
}

static Value f_runtimefolder(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    alg_arity(count, 0);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    int32_t rh_2473 = alg_hold_top;
    Value v_own = alg_nil();
    (void)v_own;
    alg_root(&v_own, 1);
    alg_hold_top = rh_2473;
    (void)((v_own = alg_hold(f_folderof(NULL, (Value[]){alg_hold(alg_param_str(alg_int(0)))}, 1))));
    alg_hold_top = rh_2473;
    if (alg_truthy(alg_hold(alg_not_equal(v_own, alg_literal(""))))) {
        {
            int32_t rh_2474 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_file_exists(alg_hold(alg_add(v_own, alg_literal("/algol.h"))))))) {
                Value ret_18 = v_own;
                alg_root_top = rt_base;
                return ret_18;
            }
            alg_hold_top = rh_2474;
            if (alg_truthy(alg_hold(alg_file_exists(alg_hold(alg_add(v_own, alg_literal("/../share/algol24/algol.h"))))))) {
                Value ret_19 = alg_hold(alg_add(v_own, alg_literal("/../share/algol24")));
                alg_root_top = rt_base;
                return ret_19;
            }
            alg_hold_top = rh_2474;
        }
    }
    alg_hold_top = rh_2473;
    if (alg_truthy(alg_hold(alg_file_exists(alg_literal("bootstrap/algol.h"))))) {
        Value ret_20 = alg_literal("bootstrap");
        alg_root_top = rt_base;
        return ret_20;
    }
    alg_hold_top = rh_2473;
    Value ret_21 = alg_literal("");
    alg_root_top = rt_base;
    return ret_21;
    alg_hold_top = rh_2473;
    Value ret_22 = alg_nil();
    alg_root_top = rt_base;
    return ret_22;
}

static Value f_usage(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    alg_arity(count, 0);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    int32_t rh_2475 = alg_hold_top;
    (void)(alg_writeln(alg_literal("algc -- the Algol-24 compiler.")));
    alg_hold_top = rh_2475;
    (void)(alg_writeln(alg_literal("")));
    alg_hold_top = rh_2475;
    (void)(alg_writeln(alg_literal("Usage:")));
    alg_hold_top = rh_2475;
    (void)(alg_writeln(alg_literal("  algc <file.a24>                    run a program")));
    alg_hold_top = rh_2475;
    (void)(alg_writeln(alg_literal("  algc --test <file.a24>             run its test blocks")));
    alg_hold_top = rh_2475;
    (void)(alg_writeln(alg_literal("  algc --compile [--out=DIR] <file>  emit C into DIR (default: out)")));
    alg_hold_top = rh_2475;
    (void)(alg_writeln(alg_literal("  algc --compile --test <file>       emit the tests and a runner")));
    alg_hold_top = rh_2475;
    (void)(alg_writeln(alg_literal("  algc --version                     the version")));
    alg_hold_top = rh_2475;
    (void)(alg_writeln(alg_literal("  algc --help                        this")));
    alg_hold_top = rh_2475;
    (void)(alg_writeln(alg_literal("")));
    alg_hold_top = rh_2475;
    (void)(alg_writeln(alg_literal("The emitted directory carries the runtime with it, so:")));
    alg_hold_top = rh_2475;
    (void)(alg_writeln(alg_literal("  cc -std=c11 -O2 -o <name> <dir>/*.c")));
    alg_hold_top = rh_2475;
    Value ret_23 = alg_nil();
    alg_root_top = rt_base;
    return ret_23;
}

static Value f_main(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6;
    alg_arity(count, 0);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    int32_t rh_2476 = alg_hold_top;
    Value v_name = alg_nil();
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_2476;
    (void)(alg_hold(f_setmodulefolders(NULL, (Value[]){alg_hold(f_libraryfolders(NULL, NULL, 0))}, 1)));
    alg_hold_top = rh_2476;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_param_count()), alg_int(0))))) {
        {
            int32_t rh_2477 = alg_hold_top;
            (void)(alg_hold(f_usage(NULL, NULL, 0)));
            alg_hold_top = rh_2477;
            Value ret_24 = alg_nil();
            alg_root_top = rt_base;
            return ret_24;
            alg_hold_top = rh_2477;
        }
    }
    alg_hold_top = rh_2476;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_param_str(alg_int(1))), alg_literal("--help"))))) {
        {
            int32_t rh_2478 = alg_hold_top;
            (void)(alg_hold(f_usage(NULL, NULL, 0)));
            alg_hold_top = rh_2478;
            Value ret_25 = alg_nil();
            alg_root_top = rt_base;
            return ret_25;
            alg_hold_top = rh_2478;
        }
    }
    alg_hold_top = rh_2476;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_param_str(alg_int(1))), alg_literal("-h"))))) {
        {
            int32_t rh_2479 = alg_hold_top;
            (void)(alg_hold(f_usage(NULL, NULL, 0)));
            alg_hold_top = rh_2479;
            Value ret_26 = alg_nil();
            alg_root_top = rt_base;
            return ret_26;
            alg_hold_top = rh_2479;
        }
    }
    alg_hold_top = rh_2476;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_param_str(alg_int(1))), alg_literal("--version"))))) {
        {
            int32_t rh_2480 = alg_hold_top;
            (void)(alg_writeln(alg_hold(alg_add(alg_literal("algc "), (alg_declared(d_version, "VERSION"), v_version)))));
            alg_hold_top = rh_2480;
            Value ret_27 = alg_nil();
            alg_root_top = rt_base;
            return ret_27;
            alg_hold_top = rh_2480;
        }
    }
    alg_hold_top = rh_2476;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_param_str(alg_int(1))), alg_literal("--compile"))))) {
        {
            int32_t rt_2481 = alg_root_top;
            int32_t rh_2482 = alg_hold_top;
            Value v_wanttests = alg_bool(false);
            (void)v_wanttests;
            alg_root(&v_wanttests, 1);
            alg_hold_top = rh_2482;
            Value v_outdir = alg_literal("out");
            (void)v_outdir;
            alg_root(&v_outdir, 1);
            alg_hold_top = rh_2482;
            (void)((v_name = alg_literal("")));
            alg_hold_top = rh_2482;
            {
                int32_t rt_2483 = alg_root_top;
                int32_t rh_2484 = alg_hold_top;
                Value v_i = alg_int(2);
                (void)v_i;
                alg_root(&v_i, 1);
                alg_hold_top = rh_2484;
                {
                    int32_t rh_2485 = alg_hold_top;
                    for (; (alg_hold_top = rh_2485, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less_equal(q_0, alg_hold(alg_param_count())))))); (alg_hold_top = rh_2485, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                        alg_safe_point();
                        {
                            int32_t rt_2486 = alg_root_top;
                            int32_t rh_2487 = alg_hold_top;
                            Value v_arg = alg_hold(alg_param_str(v_i));
                            (void)v_arg;
                            alg_root(&v_arg, 1);
                            alg_hold_top = rh_2487;
                            if (alg_truthy(alg_hold(alg_equal(v_arg, alg_literal("--test"))))) {
                                (void)((v_wanttests = alg_bool(true)));
                            } else {
                                {
                                    int32_t rh_2488 = alg_hold_top;
                                    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_copy(v_arg, alg_int(0), alg_int(6))), alg_literal("--out="))))) {
                                        (void)((v_outdir = alg_hold((q_1 = alg_hold(v_arg), alg_copy(q_1, alg_int(6), alg_hold(alg_subtract(alg_hold(alg_text_length(v_arg)), alg_int(6))))))));
                                    } else {
                                        (void)((v_name = v_arg));
                                    }
                                    alg_hold_top = rh_2488;
                                }
                            }
                            alg_hold_top = rh_2487;
                            alg_root_top = rt_2486;
                        }
                    }
                }
                alg_hold_top = rh_2484;
                alg_root_top = rt_2483;
            }
            alg_hold_top = rh_2482;
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_file_exists(v_name)))))) {
                {
                    int32_t rh_2489 = alg_hold_top;
                    alg_raise(alg_hold(alg_add(alg_literal("algc: cannot open "), v_name)));
                    alg_hold_top = rh_2489;
                }
            }
            alg_hold_top = rh_2482;
            (void)(alg_hold((q_2 = alg_hold(f_readsource(NULL, (Value[]){v_name}, 1)), q_3 = alg_hold(v_name), q_4 = alg_hold(v_wanttests), f_compile(NULL, (Value[]){q_2, q_3, q_4, v_outdir}, 4))));
            alg_hold_top = rh_2482;
            Value ret_28 = alg_nil();
            alg_root_top = rt_base;
            return ret_28;
            alg_hold_top = rh_2482;
            alg_root_top = rt_2481;
        }
    }
    alg_hold_top = rh_2476;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_param_str(alg_int(1))), alg_literal("--test"))))) {
        {
            int32_t rh_2490 = alg_hold_top;
            (void)((v_name = alg_hold(alg_param_str(alg_int(2)))));
            alg_hold_top = rh_2490;
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_file_exists(v_name)))))) {
                {
                    int32_t rh_2491 = alg_hold_top;
                    alg_raise(alg_hold(alg_add(alg_literal("algc: cannot open "), v_name)));
                    alg_hold_top = rh_2491;
                }
            }
            alg_hold_top = rh_2490;
            (void)(alg_hold(f_setprogramarguments(NULL, (Value[]){alg_hold(f_argumentsfrom(NULL, (Value[]){alg_int(2)}, 1))}, 1)));
            alg_hold_top = rh_2490;
            if (alg_truthy(alg_hold(alg_greater(alg_hold((q_5 = alg_hold(f_readsource(NULL, (Value[]){v_name}, 1)), f_runtests(NULL, (Value[]){q_5, v_name}, 2))), alg_int(0))))) {
                (void)(alg_halt(alg_int(70)));
            }
            alg_hold_top = rh_2490;
            Value ret_29 = alg_nil();
            alg_root_top = rt_base;
            return ret_29;
            alg_hold_top = rh_2490;
        }
    }
    alg_hold_top = rh_2476;
    (void)((v_name = alg_hold(alg_param_str(alg_int(1)))));
    alg_hold_top = rh_2476;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_file_exists(v_name)))))) {
        {
            int32_t rh_2492 = alg_hold_top;
            alg_raise(alg_hold(alg_add(alg_literal("algc: cannot open "), v_name)));
            alg_hold_top = rh_2492;
        }
    }
    alg_hold_top = rh_2476;
    (void)(alg_hold(f_setprogramarguments(NULL, (Value[]){alg_hold(f_argumentsfrom(NULL, (Value[]){alg_int(1)}, 1))}, 1)));
    alg_hold_top = rh_2476;
    (void)(alg_hold((q_6 = alg_hold(f_readsource(NULL, (Value[]){v_name}, 1)), f_run(NULL, (Value[]){q_6, v_name}, 2))));
    alg_hold_top = rh_2476;
    Value ret_30 = alg_nil();
    alg_root_top = rt_base;
    return ret_30;
}

static Value *roots_Main[] = {
    &fn_readsource,
    &fn_checkscanned,
    &fn_runtests,
    &fn_run,
    &fn_reportruntime,
    &fn_argumentsfrom,
    &fn_compile,
    &fn_copyfile,
    &fn_runtimefolder,
    &fn_usage,
    &fn_main,
};

void init_Main(void) {
    alg_roots(roots_Main, 11);
    alg_subrange("byte", "0", "255");
    alg_subrange("word", "0", "65535");
    alg_subrange("short", "-32768", "32767");
    fn_readsource = alg_closure("ReadSource", f_readsource, NULL, 0, 1, t_f_readsource);
    fn_checkscanned = alg_closure("CheckScanned", f_checkscanned, NULL, 0, 0, NULL);
    fn_runtests = alg_closure("RunTests", f_runtests, NULL, 0, 2, t_f_runtests);
    fn_run = alg_closure("Run", f_run, NULL, 0, 2, t_f_run);
    fn_reportruntime = alg_closure("ReportRuntime", f_reportruntime, NULL, 0, 1, t_f_reportruntime);
    fn_argumentsfrom = alg_closure("ArgumentsFrom", f_argumentsfrom, NULL, 0, 1, t_f_argumentsfrom);
    fn_compile = alg_closure("Compile", f_compile, NULL, 0, 4, t_f_compile);
    fn_copyfile = alg_closure("CopyFile", f_copyfile, NULL, 0, 2, t_f_copyfile);
    fn_runtimefolder = alg_closure("RuntimeFolder", f_runtimefolder, NULL, 0, 0, NULL);
    fn_usage = alg_closure("Usage", f_usage, NULL, 0, 0, NULL);
    fn_main = alg_closure("Main", f_main, NULL, 0, 0, NULL);
    int32_t rh_2443 = alg_hold_top;
    init_Token();
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    init_Expr();
    alg_hold_top = rh_2443;
    init_Stmt();
    alg_hold_top = rh_2443;
    init_Environment();
    alg_hold_top = rh_2443;
    init_ObjFunction();
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    init_Release();
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    init_TypeChecker();
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    init_CEmitter();
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    alg_hold_top = rh_2443;
    (void)(alg_hold(f_main(NULL, NULL, 0)));
    alg_hold_top = rh_2443;
}

int main(int argc, char **argv) {
    alg_set_arguments(argc, argv);
    init_Main();
    return 0;
}
