/* Generated from Algol-24.  Do not edit. */
#include "ObjFunction.h"
#include "Environment.h"
#include "Interpreter.h"
#include "ObjBuffer.h"
#include "ObjCoroutine.h"
#include "ObjClass.h"
#include "ObjCollection.h"
#include "ObjFile.h"
#include "ObjInstance.h"
#include "Stmt.h"
#include "Token.h"

static ALG_PER_CARRIER Value or_slots[11];

Value f_typenameof(Value *cells, Value *args, int32_t count);
Value f_nameofclass(Value *cells, Value *args, int32_t count);
Value f_samesignature(Value *cells, Value *args, int32_t count);
Value f_anynamed(Value *cells, Value *args, int32_t count);
Value f_widens(Value *cells, Value *args, int32_t count);
Value f_inheritsfrom(Value *cells, Value *args, int32_t count);
Value fn_typenameof;
static const char *t_f_typenameof[] = { "Value : Any" };
Value fn_nameofclass;
static const char *t_f_nameofclass[] = { "Obj : Any" };
Value k_objoverloads;
static const char *t_objoverloads_init_1_string[] = { "Name : String" };
static const char *t_objoverloads_add_1[] = { "TheFunction : Any" };
static const char *t_objoverloads_declares_1_integer[] = { "Count : Integer" };
static const char *t_objoverloads_select_1_list[] = { "Arguments : List" };
static const char *t_objoverloads_call_2[] = { "TheInterpreter : Any", "Arguments : Any" };
Value k_numbermethod;
static const char *t_numbermethod_init_2_token[] = { "Receiver : Any", "Name : Token" };
static const char *t_numbermethod_call_2[] = { "TheInterpreter : Any", "Arguments : Any" };
Value k_objextension;
static const char *t_objextension_init_2[] = { "Receiver : Any", "Target : Any" };
static const char *t_objextension_call_2[] = { "TheInterpreter : Any", "Arguments : Any" };
Value fn_samesignature;
static const char *t_f_samesignature[] = { "Left : Any", "Right : Any" };
Value fn_anynamed;
static const char *t_f_anynamed[] = { "Names : List" };
Value v_exact;
bool d_exact;
Value v_widening;
bool d_widening;
Value v_absorbing;
bool d_absorbing;
Value fn_widens;
static const char *t_f_widens[] = { "Actual : String", "Declared : String" };
Value fn_inheritsfrom;
static const char *t_f_inheritsfrom[] = { "Value : Any", "TheName : String" };
Value k_objfunction;
static const char *t_objfunction_init_3_functionstmt_environment_boolean[] = { "Declaration : FunctionStmt", "Closure : Environment", "IsInitializer : Boolean" };
static const char *t_objfunction_bind_1_objinstance[] = { "Instance : ObjInstance" };
static const char *t_objfunction_fitsat_3_string_boolean[] = { "Argument : Any", "Declared : String", "Widening : Boolean" };
static const char *t_objfunction_fits_2_list_boolean[] = { "Arguments : List", "Widening : Boolean" };
static const char *t_objfunction_absorbs_1_list[] = { "Arguments : List" };
static const char *t_objfunction_absorb_1_list[] = { "Arguments : List" };
static const char *t_objfunction_parameterat_1_string[] = { "TheName : String" };
static const char *t_objfunction_arrange_2_list_list[] = { "Arguments : List", "Names : List" };
static const char *t_objfunction_selects_2_list_integer[] = { "Arguments : List", "Pass : Integer" };
static const char *t_objfunction_call_2[] = { "TheInterpreter : Any", "Arguments : Any" };

Value f_typenameof(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_1307 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_value, alg_nil())))) {
        Value ret_0 = alg_literal("nil");
        alg_root_top = rt_base;
        return ret_0;
    }
    alg_hold_top = rh_1307;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_BOOLEAN))) {
        Value ret_1 = alg_literal("Boolean");
        alg_root_top = rt_base;
        return ret_1;
    }
    alg_hold_top = rh_1307;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_INTEGER))) {
        Value ret_2 = alg_literal("Integer");
        alg_root_top = rt_base;
        return ret_2;
    }
    alg_hold_top = rh_1307;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_DOUBLE))) {
        Value ret_3 = alg_literal("Double");
        alg_root_top = rt_base;
        return ret_3;
    }
    alg_hold_top = rh_1307;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_STRING))) {
        Value ret_4 = alg_literal("String");
        alg_root_top = rt_base;
        return ret_4;
    }
    alg_hold_top = rh_1307;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_CHAR))) {
        Value ret_5 = alg_literal("Char");
        alg_root_top = rt_base;
        return ret_5;
    }
    alg_hold_top = rh_1307;
    if (alg_truthy(alg_is_class(v_value, k_objinstance))) {
        Value ret_6 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_value, "Klass")), "Name"))));
        alg_root_top = rt_base;
        return ret_6;
    }
    alg_hold_top = rh_1307;
    if (alg_truthy(alg_is_class(v_value, k_objcollection))) {
        Value ret_7 = alg_hold(alg_cast_kind(alg_property(v_value, "Kind"), ALG_KIND_STRING, "String"));
        alg_root_top = rt_base;
        return ret_7;
    }
    alg_hold_top = rh_1307;
    if (alg_truthy(alg_is(v_value, "ObjEnum"))) {
        Value ret_8 = alg_hold(alg_cast_kind(alg_property(v_value, "TypeName"), ALG_KIND_STRING, "String"));
        alg_root_top = rt_base;
        return ret_8;
    }
    alg_hold_top = rh_1307;
    if (alg_truthy(alg_is_class(v_value, k_objfile))) {
        Value ret_9 = alg_literal("TextFile");
        alg_root_top = rt_base;
        return ret_9;
    }
    alg_hold_top = rh_1307;
    if (alg_truthy(alg_is_class(v_value, k_objbuffer))) {
        Value ret_10 = alg_literal("Buffer");
        alg_root_top = rt_base;
        return ret_10;
    }
    alg_hold_top = rh_1307;
    if (alg_truthy(alg_is_class(v_value, k_objcoroutine))) {
        Value ret_11 = alg_literal("Coroutine");
        alg_root_top = rt_base;
        return ret_11;
    }
    alg_hold_top = rh_1307;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_POINTER))) {
        Value ret_12 = alg_literal("Pointer");
        alg_root_top = rt_base;
        return ret_12;
    }
    alg_hold_top = rh_1307;
    Value ret_13 = alg_hold(f_nameofclass(NULL, (Value[]){v_value}, 1));
    alg_root_top = rt_base;
    return ret_13;
    alg_hold_top = rh_1307;
    Value ret_14 = alg_nil();
    alg_root_top = rt_base;
    return ret_14;
}

Value f_nameofclass(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    volatile Value v_obj = args[0];
    (void)v_obj;
    alg_root(&v_obj, 1);
    int32_t rh_1308 = alg_hold_top;
    {
        AlgFrame frame_15;
        alg_push_frame(&frame_15);
        if (ALG_SETJMP(frame_15.jump) == 0) {
            {
                int32_t rh_1309 = alg_hold_top;
                volatile Value ret_16 = alg_hold(alg_cast_kind(alg_property(v_obj, "ClassName"), ALG_KIND_STRING, "String"));
                alg_pop_frame();
                alg_root_top = rt_base;
                return ret_16;
                alg_hold_top = rh_1309;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_15.raised)) {
                alg_raise(frame_15.raised);
            }
            else {
                static const char *names_15[] = {"String"};
                int32_t which_15 = alg_handler(frame_15.raised, names_15, 1);
                if (which_15 == 0) {
                    {
                        int32_t rt_1310 = alg_root_top;
                        volatile Value v_e = frame_15.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        volatile Value ret_17 = alg_literal("");
                        alg_root_top = rt_base;
                        return ret_17;
                        alg_root_top = rt_1310;
                    }
                }
                else {
                    alg_raise(frame_15.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1308;
    volatile Value ret_18 = alg_nil();
    alg_root_top = rt_base;
    return ret_18;
}

static Value i_objoverloads(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Name", alg_nil());
    alg_set_property(v_this, "Candidates", alg_nil());
    alg_set_property(v_this, "Fallback", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_objoverloads_init_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1311 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_1311;
    (void)(alg_hold((q_0 = alg_hold(v_this), alg_set_property(q_0, "Candidates", alg_hold(alg_list())))));
    alg_hold_top = rh_1311;
    (void)(alg_hold(alg_set_property(v_this, "Fallback", alg_nil())));
    alg_hold_top = rh_1311;
    Value ret_19 = alg_nil();
    alg_root_top = rt_base;
    return ret_19;
}

static Value m_objoverloads_add_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thefunction = args[0];
    (void)v_thefunction;
    alg_root(&v_thefunction, 1);
    int32_t rh_1312 = alg_hold_top;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Candidates"), "Add", (Value[]){v_thefunction}, 1)));
    alg_hold_top = rh_1312;
    Value ret_20 = alg_nil();
    alg_root_top = rt_base;
    return ret_20;
}

static Value m_objoverloads_arity_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1313 = alg_hold_top;
    Value ret_21 = alg_hold(alg_negate(alg_int(1)));
    alg_root_top = rt_base;
    return ret_21;
    alg_hold_top = rh_1313;
    Value ret_22 = alg_nil();
    alg_root_top = rt_base;
    return ret_22;
}

static Value m_objoverloads_declares_1_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_count = alg_widen(args[0], "Integer");
    (void)v_count;
    alg_root(&v_count, 1);
    int32_t rh_1314 = alg_hold_top;
    {
        int32_t rt_1315 = alg_root_top;
        Value loop_23 = alg_iterable(alg_property(v_this, "Candidates"));
        (void)loop_23;
        alg_root(&loop_23, 1);
        for (int32_t at_23 = 0; alg_iterable_more(loop_23, at_23); at_23++) {
            alg_safe_point();
            int32_t rt_1316 = alg_root_top;
            Value v_thecandidate = alg_iterable_at(loop_23, at_23);
            (void)v_thecandidate;
            alg_root(&v_thecandidate, 1);
            {
                int32_t rh_1317 = alg_hold_top;
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_invoke(v_thecandidate, "Arity", NULL, 0)), alg_equal(q_0, v_count))))) {
                    Value ret_24 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_24;
                }
                alg_hold_top = rh_1317;
                if (alg_truthy(alg_hold((or_slots[0] = alg_hold(alg_invoke(v_thecandidate, "Variadic", NULL, 0)), !alg_truthy(or_slots[0]) ? or_slots[0] : alg_hold((q_1 = alg_hold(v_count), alg_greater_equal(q_1, alg_hold(alg_subtract(alg_hold(alg_invoke(v_thecandidate, "Arity", NULL, 0)), alg_int(1)))))))))) {
                    Value ret_25 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_25;
                }
                alg_hold_top = rh_1317;
            }
            alg_root_top = rt_1316;
        }
        alg_root_top = rt_1315;
    }
    alg_hold_top = rh_1314;
    Value ret_26 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_26;
    alg_hold_top = rh_1314;
    Value ret_27 = alg_nil();
    alg_root_top = rt_base;
    return ret_27;
}

static Value m_objoverloads_select_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_arguments = alg_widen(args[0], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_1318 = alg_hold_top;
    {
        int32_t rt_1319 = alg_root_top;
        int32_t rh_1320 = alg_hold_top;
        Value v_pass = (alg_declared(d_exact, "EXACT"), v_exact);
        (void)v_pass;
        alg_root(&v_pass, 1);
        alg_hold_top = rh_1320;
        {
            int32_t rh_1321 = alg_hold_top;
            for (; (alg_hold_top = rh_1321, alg_truthy(alg_hold(alg_less_equal(v_pass, (alg_declared(d_absorbing, "ABSORBING"), v_absorbing))))); (alg_hold_top = rh_1321, (v_pass = alg_hold(alg_add(v_pass, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_1322 = alg_root_top;
                    Value loop_28 = alg_iterable(alg_property(v_this, "Candidates"));
                    (void)loop_28;
                    alg_root(&loop_28, 1);
                    for (int32_t at_28 = 0; alg_iterable_more(loop_28, at_28); at_28++) {
                        alg_safe_point();
                        int32_t rt_1323 = alg_root_top;
                        Value v_thecandidate = alg_iterable_at(loop_28, at_28);
                        (void)v_thecandidate;
                        alg_root(&v_thecandidate, 1);
                        if (alg_truthy(alg_hold(alg_invoke(v_thecandidate, "Selects", (Value[]){v_arguments, v_pass}, 2)))) {
                            Value ret_29 = v_thecandidate;
                            alg_root_top = rt_base;
                            return ret_29;
                        }
                        alg_root_top = rt_1323;
                    }
                    alg_root_top = rt_1322;
                }
            }
        }
        alg_hold_top = rh_1320;
        alg_root_top = rt_1319;
    }
    alg_hold_top = rh_1318;
    if (alg_truthy(alg_hold((or_slots[1] = alg_hold(alg_not_equal(alg_property(v_this, "Fallback"), alg_nil())), !alg_truthy(or_slots[1]) ? or_slots[1] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Declares", (Value[]){alg_hold(alg_property(v_arguments, "Length"))}, 1)))))))) {
        if (alg_truthy(alg_hold((or_slots[2] = alg_hold((q_0 = alg_hold(alg_invoke(alg_property(v_this, "Fallback"), "Arity", NULL, 0)), alg_equal(q_0, alg_hold(alg_negate(alg_int(1)))))), alg_truthy(or_slots[2]) ? or_slots[2] : alg_hold((q_1 = alg_hold(alg_invoke(alg_property(v_this, "Fallback"), "Arity", NULL, 0)), alg_equal(q_1, alg_hold(alg_property(v_arguments, "Length"))))))))) {
            Value ret_30 = alg_property(v_this, "Fallback");
            alg_root_top = rt_base;
            return ret_30;
        }
    }
    alg_hold_top = rh_1318;
    Value ret_31 = alg_nil();
    alg_root_top = rt_base;
    return ret_31;
    alg_hold_top = rh_1318;
    Value ret_32 = alg_nil();
    alg_root_top = rt_base;
    return ret_32;
}

static Value m_objoverloads_call_2(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theinterpreter = args[0];
    (void)v_theinterpreter;
    alg_root(&v_theinterpreter, 1);
    Value v_arguments = args[1];
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_1324 = alg_hold_top;
    Value v_chosen = alg_nil();
    (void)v_chosen;
    alg_root(&v_chosen, 1);
    alg_hold_top = rh_1324;
    (void)((v_chosen = alg_hold(alg_invoke(v_this, "Select", (Value[]){v_arguments}, 1))));
    alg_hold_top = rh_1324;
    if (alg_truthy(alg_hold(alg_equal(v_chosen, alg_nil())))) {
        if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Fallback"), alg_nil())))) {
            alg_raise(alg_hold((q_0 = alg_hold(alg_property(v_this, "Name")), q_1 = alg_hold(alg_property(v_this, "Candidates")), f_nomatch(NULL, (Value[]){alg_literal(""), q_0, q_1, alg_hold(alg_property(v_arguments, "Length"))}, 4))));
        } else {
            alg_raise(alg_hold((q_2 = alg_hold(alg_property(v_this, "Name")), f_nomatch(NULL, (Value[]){alg_literal(""), q_2, alg_nil(), alg_hold(alg_property(v_arguments, "Length"))}, 4))));
        }
    }
    alg_hold_top = rh_1324;
    Value ret_33 = alg_hold(alg_invoke(v_chosen, "Call", (Value[]){v_theinterpreter, v_arguments}, 2));
    alg_root_top = rt_base;
    return ret_33;
    alg_hold_top = rh_1324;
    Value ret_34 = alg_nil();
    alg_root_top = rt_base;
    return ret_34;
}

static Value m_objoverloads_tostring_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1325 = alg_hold_top;
    Value ret_35 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("<fn "), alg_property(v_this, "Name"))), alg_char_value(62)));
    alg_root_top = rt_base;
    return ret_35;
    alg_hold_top = rh_1325;
    Value ret_36 = alg_nil();
    alg_root_top = rt_base;
    return ret_36;
}

static Value i_numbermethod(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Receiver", alg_nil());
    alg_set_property(v_this, "Name", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_numbermethod_init_2_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_receiver = args[0];
    (void)v_receiver;
    alg_root(&v_receiver, 1);
    Value v_name = alg_widen(args[1], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1326 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Receiver", v_receiver)));
    alg_hold_top = rh_1326;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_1326;
    Value ret_37 = alg_nil();
    alg_root_top = rt_base;
    return ret_37;
}

static Value m_numbermethod_arity_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1327 = alg_hold_top;
    Value ret_38 = alg_int(0);
    alg_root_top = rt_base;
    return ret_38;
    alg_hold_top = rh_1327;
    Value ret_39 = alg_nil();
    alg_root_top = rt_base;
    return ret_39;
}

static Value m_numbermethod_call_2(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theinterpreter = args[0];
    (void)v_theinterpreter;
    alg_root(&v_theinterpreter, 1);
    Value v_arguments = args[1];
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_1328 = alg_hold_top;
    Value ret_40 = alg_hold(alg_str(alg_property(v_this, "Receiver")));
    alg_root_top = rt_base;
    return ret_40;
    alg_hold_top = rh_1328;
    Value ret_41 = alg_nil();
    alg_root_top = rt_base;
    return ret_41;
}

static Value m_numbermethod_tostring_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1329 = alg_hold_top;
    Value ret_42 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("<fn "), alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Name"), "Lexeme")))))), alg_char_value(62)));
    alg_root_top = rt_base;
    return ret_42;
    alg_hold_top = rh_1329;
    Value ret_43 = alg_nil();
    alg_root_top = rt_base;
    return ret_43;
}

static Value i_objextension(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Receiver", alg_nil());
    alg_set_property(v_this, "Target", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_objextension_init_2(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_receiver = args[0];
    (void)v_receiver;
    alg_root(&v_receiver, 1);
    Value v_target = args[1];
    (void)v_target;
    alg_root(&v_target, 1);
    int32_t rh_1330 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Receiver", v_receiver)));
    alg_hold_top = rh_1330;
    (void)(alg_hold(alg_set_property(v_this, "Target", v_target)));
    alg_hold_top = rh_1330;
    Value ret_44 = alg_nil();
    alg_root_top = rt_base;
    return ret_44;
}

static Value m_objextension_arity_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1331 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_less(alg_hold(alg_invoke(alg_property(v_this, "Target"), "Arity", NULL, 0)), alg_int(0))))) {
        Value ret_45 = alg_hold(alg_negate(alg_int(1)));
        alg_root_top = rt_base;
        return ret_45;
    }
    alg_hold_top = rh_1331;
    Value ret_46 = alg_cast_kind((alg_hold(alg_subtract(alg_hold(alg_invoke(alg_property(v_this, "Target"), "Arity", NULL, 0)), alg_int(1)))), ALG_KIND_INTEGER, "Integer");
    alg_root_top = rt_base;
    return ret_46;
    alg_hold_top = rh_1331;
    Value ret_47 = alg_nil();
    alg_root_top = rt_base;
    return ret_47;
}

static Value m_objextension_call_2(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theinterpreter = args[0];
    (void)v_theinterpreter;
    alg_root(&v_theinterpreter, 1);
    Value v_arguments = args[1];
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_1332 = alg_hold_top;
    Value v_all = alg_nil();
    (void)v_all;
    alg_root(&v_all, 1);
    alg_hold_top = rh_1332;
    (void)((v_all = alg_hold(alg_list())));
    alg_hold_top = rh_1332;
    (void)(alg_hold(alg_invoke(v_all, "Add", (Value[]){alg_property(v_this, "Receiver")}, 1)));
    alg_hold_top = rh_1332;
    {
        int32_t rt_1333 = alg_root_top;
        Value loop_48 = alg_iterable(v_arguments);
        (void)loop_48;
        alg_root(&loop_48, 1);
        for (int32_t at_48 = 0; alg_iterable_more(loop_48, at_48); at_48++) {
            alg_safe_point();
            int32_t rt_1334 = alg_root_top;
            Value v_argument = alg_iterable_at(loop_48, at_48);
            (void)v_argument;
            alg_root(&v_argument, 1);
            (void)(alg_hold(alg_invoke(v_all, "Add", (Value[]){v_argument}, 1)));
            alg_root_top = rt_1334;
        }
        alg_root_top = rt_1333;
    }
    alg_hold_top = rh_1332;
    Value ret_49 = alg_hold(alg_invoke(alg_property(v_this, "Target"), "Call", (Value[]){v_theinterpreter, v_all}, 2));
    alg_root_top = rt_base;
    return ret_49;
    alg_hold_top = rh_1332;
    Value ret_50 = alg_nil();
    alg_root_top = rt_base;
    return ret_50;
}

static Value m_objextension_tostring_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1335 = alg_hold_top;
    Value ret_51 = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Target"), "ToString", NULL, 0), ALG_KIND_STRING, "String"));
    alg_root_top = rt_base;
    return ret_51;
    alg_hold_top = rh_1335;
    Value ret_52 = alg_nil();
    alg_root_top = rt_base;
    return ret_52;
}

Value f_samesignature(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    alg_arity(count, 2);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_left = args[0];
    (void)v_left;
    alg_root(&v_left, 1);
    Value v_right = args[1];
    (void)v_right;
    alg_root(&v_right, 1);
    int32_t rh_1336 = alg_hold_top;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_property(v_left, "Params")), "Length")), alg_not_equal(q_0, alg_hold(alg_property(alg_hold(alg_property(v_right, "Params")), "Length"))))))) {
        Value ret_53 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_53;
    }
    alg_hold_top = rh_1336;
    {
        int32_t rt_1337 = alg_root_top;
        int32_t rh_1338 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1338;
        {
            int32_t rh_1339 = alg_hold_top;
            for (; (alg_hold_top = rh_1339, alg_truthy(alg_hold((q_1 = alg_hold(v_i), alg_less(q_1, alg_hold(alg_property(alg_hold(alg_property(v_left, "Params")), "Length"))))))); (alg_hold_top = rh_1339, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_4 = alg_hold(f_underlyingtype(NULL, (Value[]){alg_hold((q_2 = alg_hold(alg_property(v_left, "ParamTypes")), alg_subscript_get(q_2, v_i)))}, 1)), alg_not_equal(q_4, alg_hold(f_underlyingtype(NULL, (Value[]){alg_hold((q_3 = alg_hold(alg_property(v_right, "ParamTypes")), alg_subscript_get(q_3, v_i)))}, 1))))))) {
                    Value ret_54 = alg_bool(false);
                    alg_root_top = rt_base;
                    return ret_54;
                }
            }
        }
        alg_hold_top = rh_1338;
        alg_root_top = rt_1337;
    }
    alg_hold_top = rh_1336;
    Value ret_55 = alg_bool(true);
    alg_root_top = rt_base;
    return ret_55;
    alg_hold_top = rh_1336;
    Value ret_56 = alg_nil();
    alg_root_top = rt_base;
    return ret_56;
}

Value f_anynamed(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_names = alg_param_of(args[0], "List", "AnyNamed");
    (void)v_names;
    alg_root(&v_names, 1);
    int32_t rh_1340 = alg_hold_top;
    {
        int32_t rt_1341 = alg_root_top;
        Value loop_57 = alg_iterable(v_names);
        (void)loop_57;
        alg_root(&loop_57, 1);
        for (int32_t at_57 = 0; alg_iterable_more(loop_57, at_57); at_57++) {
            alg_safe_point();
            int32_t rt_1342 = alg_root_top;
            Value v_name = alg_iterable_at(loop_57, at_57);
            (void)v_name;
            alg_root(&v_name, 1);
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(v_name)), alg_literal(""))))) {
                Value ret_58 = alg_bool(true);
                alg_root_top = rt_base;
                return ret_58;
            }
            alg_root_top = rt_1342;
        }
        alg_root_top = rt_1341;
    }
    alg_hold_top = rh_1340;
    Value ret_59 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_59;
    alg_hold_top = rh_1340;
    Value ret_60 = alg_nil();
    alg_root_top = rt_base;
    return ret_60;
}

Value f_widens(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    alg_arity(count, 2);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_actual = alg_param_of(args[0], "String", "Widens");
    (void)v_actual;
    alg_root(&v_actual, 1);
    Value v_declared = alg_param_of(args[1], "String", "Widens");
    (void)v_declared;
    alg_root(&v_declared, 1);
    int32_t rh_1343 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[3] = alg_hold(alg_equal(v_declared, alg_literal("Double"))), !alg_truthy(or_slots[3]) ? or_slots[3] : alg_hold(alg_equal(v_actual, alg_literal("Integer"))))))) {
        Value ret_61 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_61;
    }
    alg_hold_top = rh_1343;
    if (alg_truthy(alg_hold((or_slots[4] = alg_hold(alg_equal(v_declared, alg_literal("String"))), !alg_truthy(or_slots[4]) ? or_slots[4] : alg_hold(alg_equal(v_actual, alg_literal("Char"))))))) {
        Value ret_62 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_62;
    }
    alg_hold_top = rh_1343;
    Value ret_63 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_63;
    alg_hold_top = rh_1343;
    Value ret_64 = alg_nil();
    alg_root_top = rt_base;
    return ret_64;
}

Value f_inheritsfrom(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 2);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    Value v_thename = alg_param_of(args[1], "String", "InheritsFrom");
    (void)v_thename;
    alg_root(&v_thename, 1);
    int32_t rh_1344 = alg_hold_top;
    Value v_klass = alg_nil();
    (void)v_klass;
    alg_root(&v_klass, 1);
    alg_hold_top = rh_1344;
    if (alg_truthy(alg_hold(alg_not((alg_is_class(v_value, k_objinstance)))))) {
        Value ret_65 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_65;
    }
    alg_hold_top = rh_1344;
    (void)((v_klass = alg_hold(alg_cast_class(alg_property(v_value, "Klass"), k_objclass, "ObjClass"))));
    alg_hold_top = rh_1344;
    {
        int32_t rh_1345 = alg_hold_top;
        while ((alg_hold_top = rh_1345, alg_truthy(alg_hold(alg_not_equal(v_klass, alg_nil()))))) {
            alg_safe_point();
            {
                int32_t rh_1346 = alg_hold_top;
                if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_klass, "Name"))}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_thename}, 1))))))) {
                    Value ret_66 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_66;
                }
                alg_hold_top = rh_1346;
                (void)((v_klass = alg_hold(alg_property(v_klass, "Superclass"))));
                alg_hold_top = rh_1346;
            }
        }
    }
    alg_hold_top = rh_1344;
    Value ret_67 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_67;
    alg_hold_top = rh_1344;
    Value ret_68 = alg_nil();
    alg_root_top = rt_base;
    return ret_68;
}

static Value i_objfunction(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Declaration", alg_nil());
    alg_set_property(v_this, "Closure", alg_nil());
    alg_set_property(v_this, "IsInitializer", alg_nil());
    alg_set_property(v_this, "Owner", alg_widen(alg_nil(), "ObjClass"));
    alg_set_property(v_this, "Bound", alg_widen(alg_nil(), "ObjInstance"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_objfunction_init_3_functionstmt_environment_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_declaration = alg_widen(args[0], "FunctionStmt");
    (void)v_declaration;
    alg_root(&v_declaration, 1);
    Value v_closure = alg_widen(args[1], "Environment");
    (void)v_closure;
    alg_root(&v_closure, 1);
    Value v_isinitializer = alg_widen(args[2], "Boolean");
    (void)v_isinitializer;
    alg_root(&v_isinitializer, 1);
    int32_t rh_1347 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Closure", v_closure)));
    alg_hold_top = rh_1347;
    (void)(alg_hold(alg_set_property(v_this, "Declaration", v_declaration)));
    alg_hold_top = rh_1347;
    (void)(alg_hold(alg_set_property(v_this, "IsInitializer", v_isinitializer)));
    alg_hold_top = rh_1347;
    Value ret_69 = alg_nil();
    alg_root_top = rt_base;
    return ret_69;
}

static Value m_objfunction_bind_1_objinstance(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_instance = alg_widen(args[0], "ObjInstance");
    (void)v_instance;
    alg_root(&v_instance, 1);
    int32_t rh_1348 = alg_hold_top;
    Value v_env = alg_nil();
    (void)v_env;
    alg_root(&v_env, 1);
    alg_hold_top = rh_1348;
    (void)((v_env = alg_hold(alg_new(k_environment, NULL, 0))));
    alg_hold_top = rh_1348;
    (void)(alg_hold(alg_set_property(v_env, "Enclosing", alg_property(v_this, "Closure"))));
    alg_hold_top = rh_1348;
    (void)(alg_hold(alg_invoke(v_env, "Define", (Value[]){alg_literal("this"), v_instance}, 2)));
    alg_hold_top = rh_1348;
    Value v_result = alg_hold(alg_new(k_objfunction, (Value[]){alg_property(v_this, "Declaration"), v_env, alg_property(v_this, "IsInitializer")}, 3));
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_1348;
    (void)(alg_hold(alg_set_property(v_result, "Owner", alg_property(v_this, "Owner"))));
    alg_hold_top = rh_1348;
    (void)(alg_hold(alg_set_property(v_result, "Bound", v_instance)));
    alg_hold_top = rh_1348;
    Value ret_70 = v_result;
    alg_root_top = rt_base;
    return ret_70;
    alg_hold_top = rh_1348;
    Value ret_71 = alg_nil();
    alg_root_top = rt_base;
    return ret_71;
}

static Value m_objfunction_fitsat_3_string_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_argument = args[0];
    (void)v_argument;
    alg_root(&v_argument, 1);
    Value v_declared = alg_widen(args[1], "String");
    (void)v_declared;
    alg_root(&v_declared, 1);
    Value v_widening = alg_widen(args[2], "Boolean");
    (void)v_widening;
    alg_root(&v_widening, 1);
    int32_t rh_1349 = alg_hold_top;
    Value v_wanted = alg_hold(f_underlyingtype(NULL, (Value[]){v_declared}, 1));
    (void)v_wanted;
    alg_root(&v_wanted, 1);
    alg_hold_top = rh_1349;
    if (alg_truthy(alg_hold((or_slots[5] = alg_hold(alg_equal(v_wanted, alg_literal(""))), alg_truthy(or_slots[5]) ? or_slots[5] : alg_hold(alg_equal(v_wanted, alg_literal("Any"))))))) {
        Value ret_72 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_72;
    }
    alg_hold_top = rh_1349;
    Value v_actual = alg_hold(f_typenameof(NULL, (Value[]){v_argument}, 1));
    (void)v_actual;
    alg_root(&v_actual, 1);
    alg_hold_top = rh_1349;
    if (alg_truthy(alg_hold((or_slots[7] = alg_hold((or_slots[6] = alg_hold(alg_equal(v_actual, alg_literal("nil"))), alg_truthy(or_slots[6]) ? or_slots[6] : alg_hold(alg_equal(v_actual, alg_literal("Any"))))), alg_truthy(or_slots[7]) ? or_slots[7] : alg_hold(alg_equal(v_actual, v_wanted)))))) {
        Value ret_73 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_73;
    }
    alg_hold_top = rh_1349;
    if (alg_truthy(alg_hold(f_inheritsfrom(NULL, (Value[]){v_argument, v_wanted}, 2)))) {
        Value ret_74 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_74;
    }
    alg_hold_top = rh_1349;
    Value ret_75 = alg_hold((or_slots[8] = v_widening, !alg_truthy(or_slots[8]) ? or_slots[8] : alg_hold(f_widens(NULL, (Value[]){v_actual, v_wanted}, 2))));
    alg_root_top = rt_base;
    return ret_75;
    alg_hold_top = rh_1349;
    Value ret_76 = alg_nil();
    alg_root_top = rt_base;
    return ret_76;
}

static Value m_objfunction_fits_2_list_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_arguments = alg_widen(args[0], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    Value v_widening = alg_widen(args[1], "Boolean");
    (void)v_widening;
    alg_root(&v_widening, 1);
    int32_t rh_1350 = alg_hold_top;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_invoke(v_this, "Arity", NULL, 0)), alg_not_equal(q_0, alg_hold(alg_property(v_arguments, "Length"))))))) {
        Value ret_77 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_77;
    }
    alg_hold_top = rh_1350;
    {
        int32_t rt_1351 = alg_root_top;
        int32_t rh_1352 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1352;
        {
            int32_t rh_1353 = alg_hold_top;
            for (; (alg_hold_top = rh_1353, alg_truthy(alg_hold((q_1 = alg_hold(v_i), alg_less(q_1, alg_hold(alg_property(v_arguments, "Length"))))))); (alg_hold_top = rh_1353, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold(alg_not(alg_hold((q_3 = alg_hold(alg_subscript_get(v_arguments, v_i)), q_4 = alg_hold(alg_str(alg_hold((q_2 = alg_hold(alg_property(alg_property(v_this, "Declaration"), "ParamTypes")), alg_subscript_get(q_2, v_i))))), alg_invoke(v_this, "FitsAt", (Value[]){q_3, q_4, v_widening}, 3))))))) {
                    Value ret_78 = alg_bool(false);
                    alg_root_top = rt_base;
                    return ret_78;
                }
            }
        }
        alg_hold_top = rh_1352;
        alg_root_top = rt_1351;
    }
    alg_hold_top = rh_1350;
    Value ret_79 = alg_bool(true);
    alg_root_top = rt_base;
    return ret_79;
    alg_hold_top = rh_1350;
    Value ret_80 = alg_nil();
    alg_root_top = rt_base;
    return ret_80;
}

static Value m_objfunction_variadic_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1354 = alg_hold_top;
    Value v_last = alg_nil();
    (void)v_last;
    alg_root(&v_last, 1);
    alg_hold_top = rh_1354;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "Arity", NULL, 0)), alg_int(0))))) {
        Value ret_81 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_81;
    }
    alg_hold_top = rh_1354;
    (void)((v_last = alg_hold(alg_subtract(alg_hold(alg_invoke(v_this, "Arity", NULL, 0)), alg_int(1)))));
    alg_hold_top = rh_1354;
    if (alg_truthy(alg_hold((q_0 = alg_hold(v_last), alg_greater_equal(q_0, alg_hold(alg_property(alg_hold(alg_property(alg_property(v_this, "Declaration"), "ParamTypes")), "Length"))))))) {
        Value ret_82 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_82;
    }
    alg_hold_top = rh_1354;
    if (alg_truthy(alg_hold((q_1 = alg_hold(v_last), alg_greater_equal(q_1, alg_hold(alg_property(alg_hold(alg_property(alg_property(v_this, "Declaration"), "ParamGenerics")), "Length"))))))) {
        Value ret_83 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_83;
    }
    alg_hold_top = rh_1354;
    Value ret_84 = alg_hold((or_slots[9] = alg_hold(alg_equal(alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold((q_2 = alg_hold(alg_property(alg_property(v_this, "Declaration"), "ParamTypes")), alg_subscript_get(q_2, v_last)))}, 1)), alg_literal("List"))), !alg_truthy(or_slots[9]) ? or_slots[9] : alg_hold(alg_not_equal(alg_hold(alg_str(alg_hold((q_3 = alg_hold(alg_property(alg_property(v_this, "Declaration"), "ParamGenerics")), alg_subscript_get(q_3, v_last))))), alg_literal("")))));
    alg_root_top = rt_base;
    return ret_84;
    alg_hold_top = rh_1354;
    Value ret_85 = alg_nil();
    alg_root_top = rt_base;
    return ret_85;
}

static Value m_objfunction_absorbs_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_arguments = alg_widen(args[0], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_1355 = alg_hold_top;
    Value v_fixed = alg_nil();
    (void)v_fixed;
    alg_root(&v_fixed, 1);
    alg_hold_top = rh_1355;
    Value v_element = alg_nil();
    (void)v_element;
    alg_root(&v_element, 1);
    alg_hold_top = rh_1355;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Variadic", NULL, 0)))))) {
        Value ret_86 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_86;
    }
    alg_hold_top = rh_1355;
    (void)((v_fixed = alg_hold(alg_subtract(alg_hold(alg_invoke(v_this, "Arity", NULL, 0)), alg_int(1)))));
    alg_hold_top = rh_1355;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(v_arguments, "Length")), alg_less(q_0, v_fixed))))) {
        Value ret_87 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_87;
    }
    alg_hold_top = rh_1355;
    {
        int32_t rt_1356 = alg_root_top;
        int32_t rh_1357 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1357;
        {
            int32_t rh_1358 = alg_hold_top;
            for (; (alg_hold_top = rh_1358, alg_truthy(alg_hold(alg_less(v_i, v_fixed)))); (alg_hold_top = rh_1358, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold(alg_not(alg_hold((q_2 = alg_hold(alg_subscript_get(v_arguments, v_i)), alg_invoke(v_this, "FitsAt", (Value[]){q_2, alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Declaration"), "ParamTypes")), alg_subscript_get(q_1, v_i))))), alg_bool(true)}, 3))))))) {
                    Value ret_88 = alg_bool(false);
                    alg_root_top = rt_base;
                    return ret_88;
                }
            }
        }
        alg_hold_top = rh_1357;
        alg_root_top = rt_1356;
    }
    alg_hold_top = rh_1355;
    (void)((v_element = alg_hold(alg_str(alg_hold((q_3 = alg_hold(alg_property(alg_property(v_this, "Declaration"), "ParamGenerics")), alg_subscript_get(q_3, v_fixed)))))));
    alg_hold_top = rh_1355;
    {
        int32_t rt_1359 = alg_root_top;
        int32_t rh_1360 = alg_hold_top;
        Value v_i = v_fixed;
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1360;
        {
            int32_t rh_1361 = alg_hold_top;
            for (; (alg_hold_top = rh_1361, alg_truthy(alg_hold((q_4 = alg_hold(v_i), alg_less(q_4, alg_hold(alg_property(v_arguments, "Length"))))))); (alg_hold_top = rh_1361, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold(alg_not(alg_hold((q_5 = alg_hold(alg_subscript_get(v_arguments, v_i)), alg_invoke(v_this, "FitsAt", (Value[]){q_5, v_element, alg_bool(true)}, 3))))))) {
                    Value ret_89 = alg_bool(false);
                    alg_root_top = rt_base;
                    return ret_89;
                }
            }
        }
        alg_hold_top = rh_1360;
        alg_root_top = rt_1359;
    }
    alg_hold_top = rh_1355;
    Value ret_90 = alg_bool(true);
    alg_root_top = rt_base;
    return ret_90;
    alg_hold_top = rh_1355;
    Value ret_91 = alg_nil();
    alg_root_top = rt_base;
    return ret_91;
}

static Value m_objfunction_absorb_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_arguments = alg_widen(args[0], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_1362 = alg_hold_top;
    Value v_gathered = alg_nil();
    (void)v_gathered;
    alg_root(&v_gathered, 1);
    alg_hold_top = rh_1362;
    Value v_rest = alg_nil();
    (void)v_rest;
    alg_root(&v_rest, 1);
    alg_hold_top = rh_1362;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Fits", (Value[]){v_arguments, alg_bool(true)}, 2)))) {
        Value ret_92 = v_arguments;
        alg_root_top = rt_base;
        return ret_92;
    }
    alg_hold_top = rh_1362;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Absorbs", (Value[]){v_arguments}, 1)))))) {
        Value ret_93 = v_arguments;
        alg_root_top = rt_base;
        return ret_93;
    }
    alg_hold_top = rh_1362;
    (void)((v_gathered = alg_hold(alg_list())));
    alg_hold_top = rh_1362;
    (void)((v_rest = alg_hold(alg_new(k_objcollection, (Value[]){alg_literal("List")}, 1))));
    alg_hold_top = rh_1362;
    {
        int32_t rt_1363 = alg_root_top;
        int32_t rh_1364 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1364;
        {
            int32_t rh_1365 = alg_hold_top;
            for (; (alg_hold_top = rh_1365, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_subtract(alg_hold(alg_invoke(v_this, "Arity", NULL, 0)), alg_int(1)))))))); (alg_hold_top = rh_1365, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                (void)(alg_hold((q_1 = alg_hold(v_gathered), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_subscript_get(v_arguments, v_i))}, 1))));
            }
        }
        alg_hold_top = rh_1364;
        alg_root_top = rt_1363;
    }
    alg_hold_top = rh_1362;
    {
        int32_t rt_1366 = alg_root_top;
        int32_t rh_1367 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_invoke(v_this, "Arity", NULL, 0)), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1367;
        {
            int32_t rh_1368 = alg_hold_top;
            for (; (alg_hold_top = rh_1368, alg_truthy(alg_hold((q_2 = alg_hold(v_i), alg_less(q_2, alg_hold(alg_property(v_arguments, "Length"))))))); (alg_hold_top = rh_1368, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                (void)(alg_hold((q_3 = alg_hold(alg_property(v_rest, "Items")), alg_invoke(q_3, "Add", (Value[]){alg_hold(alg_subscript_get(v_arguments, v_i))}, 1))));
            }
        }
        alg_hold_top = rh_1367;
        alg_root_top = rt_1366;
    }
    alg_hold_top = rh_1362;
    (void)(alg_hold(alg_invoke(v_gathered, "Add", (Value[]){v_rest}, 1)));
    alg_hold_top = rh_1362;
    Value ret_94 = v_gathered;
    alg_root_top = rt_base;
    return ret_94;
    alg_hold_top = rh_1362;
    Value ret_95 = alg_nil();
    alg_root_top = rt_base;
    return ret_95;
}

static Value m_objfunction_parameterat_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thename = alg_widen(args[0], "String");
    (void)v_thename;
    alg_root(&v_thename, 1);
    int32_t rh_1369 = alg_hold_top;
    {
        int32_t rt_1370 = alg_root_top;
        int32_t rh_1371 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1371;
        {
            int32_t rh_1372 = alg_hold_top;
            for (; (alg_hold_top = rh_1372, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(alg_hold(alg_property(alg_property(v_this, "Declaration"), "Params")), "Length"))))))); (alg_hold_top = rh_1372, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_2 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Declaration"), "Params")), alg_subscript_get(q_1, v_i))), "Lexeme"))))}, 1)), alg_equal(q_2, alg_hold(f_foldcase(NULL, (Value[]){v_thename}, 1))))))) {
                    Value ret_96 = v_i;
                    alg_root_top = rt_base;
                    return ret_96;
                }
            }
        }
        alg_hold_top = rh_1371;
        alg_root_top = rt_1370;
    }
    alg_hold_top = rh_1369;
    Value ret_97 = alg_hold(alg_negate(alg_int(1)));
    alg_root_top = rt_base;
    return ret_97;
    alg_hold_top = rh_1369;
    Value ret_98 = alg_nil();
    alg_root_top = rt_base;
    return ret_98;
}

static Value m_objfunction_arrange_2_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_arguments = alg_widen(args[0], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    Value v_names = alg_widen(args[1], "List");
    (void)v_names;
    alg_root(&v_names, 1);
    int32_t rh_1373 = alg_hold_top;
    Value v_slots = alg_nil();
    (void)v_slots;
    alg_root(&v_slots, 1);
    alg_hold_top = rh_1373;
    Value v_filled = alg_nil();
    (void)v_filled;
    alg_root(&v_filled, 1);
    alg_hold_top = rh_1373;
    if (alg_truthy(alg_hold(alg_not(alg_hold(f_anynamed(NULL, (Value[]){v_names}, 1)))))) {
        Value ret_99 = v_arguments;
        alg_root_top = rt_base;
        return ret_99;
    }
    alg_hold_top = rh_1373;
    (void)((v_slots = alg_hold(alg_list())));
    alg_hold_top = rh_1373;
    (void)((v_filled = alg_hold(alg_list())));
    alg_hold_top = rh_1373;
    {
        int32_t rt_1374 = alg_root_top;
        int32_t rh_1375 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1375;
        {
            int32_t rh_1376 = alg_hold_top;
            for (; (alg_hold_top = rh_1376, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_invoke(v_this, "Arity", NULL, 0))))))); (alg_hold_top = rh_1376, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_1377 = alg_hold_top;
                    (void)(alg_hold(alg_invoke(v_slots, "Add", (Value[]){alg_nil()}, 1)));
                    alg_hold_top = rh_1377;
                    (void)(alg_hold(alg_invoke(v_filled, "Add", (Value[]){alg_bool(false)}, 1)));
                    alg_hold_top = rh_1377;
                }
            }
        }
        alg_hold_top = rh_1375;
        alg_root_top = rt_1374;
    }
    alg_hold_top = rh_1373;
    {
        int32_t rt_1378 = alg_root_top;
        int32_t rh_1379 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1379;
        {
            int32_t rh_1380 = alg_hold_top;
            for (; (alg_hold_top = rh_1380, alg_truthy(alg_hold((q_1 = alg_hold(v_i), alg_less(q_1, alg_hold(alg_property(v_arguments, "Length"))))))); (alg_hold_top = rh_1380, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_1381 = alg_root_top;
                    int32_t rh_1382 = alg_hold_top;
                    Value v_thename = alg_literal("");
                    (void)v_thename;
                    alg_root(&v_thename, 1);
                    alg_hold_top = rh_1382;
                    if (alg_truthy(alg_hold((q_2 = alg_hold(v_i), alg_less(q_2, alg_hold(alg_property(v_names, "Length"))))))) {
                        (void)((v_thename = alg_hold(alg_str(alg_hold(alg_subscript_get(v_names, v_i))))));
                    }
                    alg_hold_top = rh_1382;
                    Value v_at = v_i;
                    (void)v_at;
                    alg_root(&v_at, 1);
                    alg_hold_top = rh_1382;
                    if (alg_truthy(alg_hold(alg_not_equal(v_thename, alg_literal(""))))) {
                        (void)((v_at = alg_hold(alg_invoke(v_this, "ParameterAt", (Value[]){v_thename}, 1))));
                    }
                    alg_hold_top = rh_1382;
                    if (alg_truthy(alg_hold((or_slots[10] = alg_hold(alg_less(v_at, alg_int(0))), alg_truthy(or_slots[10]) ? or_slots[10] : alg_hold((q_3 = alg_hold(v_at), alg_greater_equal(q_3, alg_hold(alg_property(v_slots, "Length"))))))))) {
                        Value ret_100 = alg_nil();
                        alg_root_top = rt_base;
                        return ret_100;
                    }
                    alg_hold_top = rh_1382;
                    if (alg_truthy(alg_hold(alg_subscript_get(v_filled, v_at)))) {
                        Value ret_101 = alg_nil();
                        alg_root_top = rt_base;
                        return ret_101;
                    }
                    alg_hold_top = rh_1382;
                    (void)(alg_hold((q_4 = alg_hold(v_slots), q_5 = alg_hold(v_at), alg_subscript_set(q_4, q_5, alg_hold(alg_subscript_get(v_arguments, v_i))))));
                    alg_hold_top = rh_1382;
                    (void)(alg_hold(alg_subscript_set(v_filled, v_at, alg_bool(true))));
                    alg_hold_top = rh_1382;
                    alg_root_top = rt_1381;
                }
            }
        }
        alg_hold_top = rh_1379;
        alg_root_top = rt_1378;
    }
    alg_hold_top = rh_1373;
    {
        int32_t rt_1383 = alg_root_top;
        Value loop_102 = alg_iterable(v_filled);
        (void)loop_102;
        alg_root(&loop_102, 1);
        for (int32_t at_102 = 0; alg_iterable_more(loop_102, at_102); at_102++) {
            alg_safe_point();
            int32_t rt_1384 = alg_root_top;
            Value v_each = alg_iterable_at(loop_102, at_102);
            (void)v_each;
            alg_root(&v_each, 1);
            if (alg_truthy(alg_hold(alg_not(v_each)))) {
                Value ret_103 = alg_nil();
                alg_root_top = rt_base;
                return ret_103;
            }
            alg_root_top = rt_1384;
        }
        alg_root_top = rt_1383;
    }
    alg_hold_top = rh_1373;
    Value ret_104 = v_slots;
    alg_root_top = rt_base;
    return ret_104;
    alg_hold_top = rh_1373;
    Value ret_105 = alg_nil();
    alg_root_top = rt_base;
    return ret_105;
}

static Value m_objfunction_selects_2_list_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_arguments = alg_widen(args[0], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    Value v_pass = alg_widen(args[1], "Integer");
    (void)v_pass;
    alg_root(&v_pass, 1);
    int32_t rh_1385 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_pass, (alg_declared(d_absorbing, "ABSORBING"), v_absorbing))))) {
        Value ret_106 = alg_hold(alg_invoke(v_this, "Absorbs", (Value[]){v_arguments}, 1));
        alg_root_top = rt_base;
        return ret_106;
    }
    alg_hold_top = rh_1385;
    Value ret_107 = alg_hold((q_0 = alg_hold(v_arguments), alg_invoke(v_this, "Fits", (Value[]){q_0, alg_hold(alg_equal(v_pass, (alg_declared(d_widening, "WIDENING"), v_widening)))}, 2)));
    alg_root_top = rt_base;
    return ret_107;
    alg_hold_top = rh_1385;
    Value ret_108 = alg_nil();
    alg_root_top = rt_base;
    return ret_108;
}

static Value m_objfunction_arity_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1386 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(alg_property(v_this, "Declaration"), "Params")), alg_nil())))) {
        Value ret_109 = alg_int(0);
        alg_root_top = rt_base;
        return ret_109;
    }
    alg_hold_top = rh_1386;
    Value ret_110 = alg_hold(alg_property(alg_hold(alg_property(alg_property(v_this, "Declaration"), "Params")), "Length"));
    alg_root_top = rt_base;
    return ret_110;
    alg_hold_top = rh_1386;
    Value ret_111 = alg_nil();
    alg_root_top = rt_base;
    return ret_111;
}

static Value m_objfunction_tostring_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1387 = alg_hold_top;
    Value ret_112 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("<fn "), alg_hold(alg_property(alg_hold(alg_property(alg_property(v_this, "Declaration"), "Name")), "Lexeme")))), alg_char_value(62)));
    alg_root_top = rt_base;
    return ret_112;
    alg_hold_top = rh_1387;
    Value ret_113 = alg_nil();
    alg_root_top = rt_base;
    return ret_113;
}

static Value m_objfunction_call_2(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_theinterpreter = args[0];
    (void)v_theinterpreter;
    alg_root(&v_theinterpreter, 1);
    volatile Value v_arguments = args[1];
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_1388 = alg_hold_top;
    volatile Value v_env = alg_nil();
    (void)v_env;
    alg_root(&v_env, 1);
    alg_hold_top = rh_1388;
    volatile Value v_count = alg_nil();
    (void)v_count;
    alg_root(&v_count, 1);
    alg_hold_top = rh_1388;
    (void)((v_env = alg_hold(alg_new(k_environment, NULL, 0))));
    alg_hold_top = rh_1388;
    (void)(alg_hold(alg_set_property(v_env, "Enclosing", alg_property(v_this, "Closure"))));
    alg_hold_top = rh_1388;
    (void)((v_arguments = alg_hold(alg_invoke(v_this, "Absorb", (Value[]){v_arguments}, 1))));
    alg_hold_top = rh_1388;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_property(v_this, "Declaration"), "Symbol")), alg_literal(""))))) {
        volatile Value ret_114 = alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Declaration"), "Symbol")), q_1 = alg_hold(alg_property(alg_property(v_this, "Declaration"), "Library")), q_2 = alg_hold(alg_property(alg_property(v_this, "Declaration"), "ParamTypes")), q_3 = alg_hold(alg_property(alg_property(v_this, "Declaration"), "ReturnType")), alg_foreign_call(q_0, q_1, q_2, q_3, v_arguments)));
        alg_root_top = rt_base;
        return ret_114;
    }
    alg_hold_top = rh_1388;
    {
        int32_t rt_1389 = alg_root_top;
        int32_t rh_1390 = alg_hold_top;
        volatile Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1390;
        {
            int32_t rh_1391 = alg_hold_top;
            for (; (alg_hold_top = rh_1391, alg_truthy(alg_hold((q_4 = alg_hold(v_i), alg_less(q_4, alg_hold(alg_property(alg_hold(alg_property(alg_property(v_this, "Declaration"), "Params")), "Length"))))))); (alg_hold_top = rh_1391, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_1392 = alg_root_top;
                    int32_t rh_1393 = alg_hold_top;
                    volatile Value v_declared = alg_literal("");
                    (void)v_declared;
                    alg_root(&v_declared, 1);
                    alg_hold_top = rh_1393;
                    if (alg_truthy(alg_hold((q_5 = alg_hold(v_i), alg_less(q_5, alg_hold(alg_property(alg_hold(alg_property(alg_property(v_this, "Declaration"), "ParamTypes")), "Length"))))))) {
                        (void)((v_declared = alg_hold(alg_str(alg_hold((q_6 = alg_hold(alg_property(alg_property(v_this, "Declaration"), "ParamTypes")), alg_subscript_get(q_6, v_i)))))));
                    }
                    alg_hold_top = rh_1393;
                    (void)(alg_hold((q_10 = alg_hold(v_env), q_11 = alg_hold(alg_property(alg_hold((q_7 = alg_hold(alg_property(alg_property(v_this, "Declaration"), "Params")), alg_subscript_get(q_7, v_i))), "Lexeme")), alg_invoke(q_10, "Define", (Value[]){q_11, alg_hold((q_8 = alg_hold(v_theinterpreter), q_9 = alg_hold(alg_subscript_get(v_arguments, v_i)), alg_invoke(q_8, "Widen", (Value[]){q_9, v_declared}, 2)))}, 2))));
                    alg_hold_top = rh_1393;
                    alg_root_top = rt_1392;
                }
            }
        }
        alg_hold_top = rh_1390;
        alg_root_top = rt_1389;
    }
    alg_hold_top = rh_1388;
    {
        AlgFrame frame_115;
        alg_push_frame(&frame_115);
        if (ALG_SETJMP(frame_115.jump) == 0) {
            {
                int32_t rh_1394 = alg_hold_top;
                (void)(alg_hold((q_12 = alg_hold(v_theinterpreter), q_13 = alg_hold(alg_property(alg_property(v_this, "Declaration"), "Body")), alg_invoke(q_12, "ExecuteBlock", (Value[]){q_13, v_env}, 2))));
                alg_hold_top = rh_1394;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_115.raised)) {
                alg_raise(frame_115.raised);
            }
            else {
                static const char *names_115[] = {"Return"};
                int32_t which_115 = alg_handler(frame_115.raised, names_115, 1);
                if (which_115 == 0) {
                    {
                        int32_t rt_1395 = alg_root_top;
                        volatile Value v_e = frame_115.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        {
                            int32_t rh_1396 = alg_hold_top;
                            if (alg_truthy(alg_property(v_this, "IsInitializer"))) {
                                volatile Value ret_116 = alg_hold(alg_invoke(alg_property(v_this, "Closure"), "GetAt", (Value[]){alg_int(0), alg_literal("this")}, 2));
                                alg_root_top = rt_base;
                                return ret_116;
                            }
                            alg_hold_top = rh_1396;
                            volatile Value ret_117 = alg_hold((q_14 = alg_hold(v_theinterpreter), q_15 = alg_hold(alg_property(v_e, "Value")), alg_invoke(q_14, "Widen", (Value[]){q_15, alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Declaration"), "ReturnType"))))}, 2)));
                            alg_root_top = rt_base;
                            return ret_117;
                            alg_hold_top = rh_1396;
                        }
                        alg_root_top = rt_1395;
                    }
                }
                else {
                    alg_raise(frame_115.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1388;
    if (alg_truthy(alg_property(v_this, "IsInitializer"))) {
        volatile Value ret_118 = alg_hold(alg_invoke(alg_property(v_this, "Closure"), "GetAt", (Value[]){alg_int(0), alg_literal("this")}, 2));
        alg_root_top = rt_base;
        return ret_118;
    }
    alg_hold_top = rh_1388;
    volatile Value ret_119 = alg_nil();
    alg_root_top = rt_base;
    return ret_119;
}

static Value *roots_ObjFunction[] = {
    &fn_typenameof,
    &fn_nameofclass,
    &k_objoverloads,
    &k_numbermethod,
    &k_objextension,
    &fn_samesignature,
    &fn_anynamed,
    &v_exact,
    &v_widening,
    &v_absorbing,
    &fn_widens,
    &fn_inheritsfrom,
    &k_objfunction,
};

void init_ObjFunction(void) {
    alg_roots(roots_ObjFunction, 13);
    k_objoverloads = alg_class("ObjOverloads", alg_nil());
    k_numbermethod = alg_class("NumberMethod", alg_nil());
    k_objextension = alg_class("ObjExtension", alg_nil());
    k_objfunction = alg_class("ObjFunction", alg_nil());
    fn_typenameof = alg_closure("TypeNameOf", f_typenameof, NULL, 0, 1, t_f_typenameof);
    fn_nameofclass = alg_closure("NameOfClass", f_nameofclass, NULL, 0, 1, t_f_nameofclass);
    alg_class_field(k_objoverloads, "Name", "String");
    alg_class_field(k_objoverloads, "Candidates", "List");
    alg_class_field(k_objoverloads, "Fallback", "Any");
    alg_class_initializer(k_objoverloads, i_objoverloads);
    alg_class_method(k_objoverloads, "Init", m_objoverloads_init_1_string, 1, t_objoverloads_init_1_string);
    alg_class_method(k_objoverloads, "Add", m_objoverloads_add_1, 1, t_objoverloads_add_1);
    alg_class_method(k_objoverloads, "Arity", m_objoverloads_arity_0, 0, NULL);
    alg_class_method(k_objoverloads, "Declares", m_objoverloads_declares_1_integer, 1, t_objoverloads_declares_1_integer);
    alg_class_method(k_objoverloads, "Select", m_objoverloads_select_1_list, 1, t_objoverloads_select_1_list);
    alg_class_method(k_objoverloads, "Call", m_objoverloads_call_2, 2, t_objoverloads_call_2);
    alg_class_method(k_objoverloads, "ToString", m_objoverloads_tostring_0, 0, NULL);
    alg_class_field(k_numbermethod, "Receiver", "Any");
    alg_class_field(k_numbermethod, "Name", "Token");
    alg_class_initializer(k_numbermethod, i_numbermethod);
    alg_class_method(k_numbermethod, "Init", m_numbermethod_init_2_token, 2, t_numbermethod_init_2_token);
    alg_class_method(k_numbermethod, "Arity", m_numbermethod_arity_0, 0, NULL);
    alg_class_method(k_numbermethod, "Call", m_numbermethod_call_2, 2, t_numbermethod_call_2);
    alg_class_method(k_numbermethod, "ToString", m_numbermethod_tostring_0, 0, NULL);
    alg_class_field(k_objextension, "Receiver", "Any");
    alg_class_field(k_objextension, "Target", "Any");
    alg_class_initializer(k_objextension, i_objextension);
    alg_class_method(k_objextension, "Init", m_objextension_init_2, 2, t_objextension_init_2);
    alg_class_method(k_objextension, "Arity", m_objextension_arity_0, 0, NULL);
    alg_class_method(k_objextension, "Call", m_objextension_call_2, 2, t_objextension_call_2);
    alg_class_method(k_objextension, "ToString", m_objextension_tostring_0, 0, NULL);
    fn_samesignature = alg_closure("SameSignature", f_samesignature, NULL, 0, 2, t_f_samesignature);
    fn_anynamed = alg_closure("AnyNamed", f_anynamed, NULL, 0, 1, t_f_anynamed);
    fn_widens = alg_closure("Widens", f_widens, NULL, 0, 2, t_f_widens);
    fn_inheritsfrom = alg_closure("InheritsFrom", f_inheritsfrom, NULL, 0, 2, t_f_inheritsfrom);
    alg_class_field(k_objfunction, "Declaration", "FunctionStmt");
    alg_class_field(k_objfunction, "Closure", "Environment");
    alg_class_field(k_objfunction, "IsInitializer", "Boolean");
    alg_class_field(k_objfunction, "Owner", "ObjClass");
    alg_class_field(k_objfunction, "Bound", "ObjInstance");
    alg_class_initializer(k_objfunction, i_objfunction);
    alg_class_method(k_objfunction, "Init", m_objfunction_init_3_functionstmt_environment_boolean, 3, t_objfunction_init_3_functionstmt_environment_boolean);
    alg_class_method(k_objfunction, "Bind", m_objfunction_bind_1_objinstance, 1, t_objfunction_bind_1_objinstance);
    alg_class_method(k_objfunction, "FitsAt", m_objfunction_fitsat_3_string_boolean, 3, t_objfunction_fitsat_3_string_boolean);
    alg_class_method(k_objfunction, "Fits", m_objfunction_fits_2_list_boolean, 2, t_objfunction_fits_2_list_boolean);
    alg_class_method(k_objfunction, "Variadic", m_objfunction_variadic_0, 0, NULL);
    alg_class_method(k_objfunction, "Absorbs", m_objfunction_absorbs_1_list, 1, t_objfunction_absorbs_1_list);
    alg_class_method(k_objfunction, "Absorb", m_objfunction_absorb_1_list, 1, t_objfunction_absorb_1_list);
    alg_class_method(k_objfunction, "ParameterAt", m_objfunction_parameterat_1_string, 1, t_objfunction_parameterat_1_string);
    alg_class_method(k_objfunction, "Arrange", m_objfunction_arrange_2_list_list, 2, t_objfunction_arrange_2_list_list);
    alg_class_method(k_objfunction, "Selects", m_objfunction_selects_2_list_integer, 2, t_objfunction_selects_2_list_integer);
    alg_class_method(k_objfunction, "Arity", m_objfunction_arity_0, 0, NULL);
    alg_class_method(k_objfunction, "ToString", m_objfunction_tostring_0, 0, NULL);
    alg_class_method(k_objfunction, "Call", m_objfunction_call_2, 2, t_objfunction_call_2);
    int32_t rh_1306 = alg_hold_top;
    alg_hold_top = rh_1306;
    init_Interpreter();
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    v_exact = alg_int(0);
    d_exact = true;
    alg_hold_top = rh_1306;
    v_widening = alg_int(1);
    d_widening = true;
    alg_hold_top = rh_1306;
    v_absorbing = alg_int(2);
    d_absorbing = true;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
    alg_hold_top = rh_1306;
}
