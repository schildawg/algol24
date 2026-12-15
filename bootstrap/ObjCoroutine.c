/* Generated from Algol-24.  Do not edit. */
#include "ObjCoroutine.h"
#include "Token.h"

static ALG_PER_CARRIER Value or_slots[4];

Value k_coroutinemethod;
static const char *t_coroutinemethod_init_3_objcoroutine_token_integer[] = { "Receiver : ObjCoroutine", "Name : Token", "TheArity : Integer" };
static const char *t_coroutinemethod_call_2[] = { "TheInterpreter : Any", "Arguments : Any" };
Value k_objcoroutine;
static const char *t_objcoroutine_init_2[] = { "Body : Any", "TheInterpreter : Any" };
static const char *t_objcoroutine_get_1_token[] = { "TheName : Token" };
static const char *t_objcoroutine_invoke_2_string_list[] = { "Member : String", "Arguments : List" };
static const char *t_objcoroutine_responds_1_string[] = { "Member : String" };

static Value i_coroutinemethod(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Receiver", alg_nil());
    alg_set_property(v_this, "Name", alg_nil());
    alg_set_property(v_this, "TheArity", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_coroutinemethod_init_3_objcoroutine_token_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_receiver = alg_widen(args[0], "ObjCoroutine");
    (void)v_receiver;
    alg_root(&v_receiver, 1);
    Value v_name = alg_widen(args[1], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_thearity = alg_widen(args[2], "Integer");
    (void)v_thearity;
    alg_root(&v_thearity, 1);
    int32_t rh_222 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Receiver", v_receiver)));
    alg_hold_top = rh_222;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_222;
    (void)(alg_hold(alg_set_property(v_this, "TheArity", v_thearity)));
    alg_hold_top = rh_222;
    Value ret_0 = alg_nil();
    alg_root_top = rt_base;
    return ret_0;
}

static Value m_coroutinemethod_arity_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_223 = alg_hold_top;
    Value ret_1 = alg_property(v_this, "TheArity");
    alg_root_top = rt_base;
    return ret_1;
    alg_hold_top = rh_223;
    Value ret_2 = alg_nil();
    alg_root_top = rt_base;
    return ret_2;
}

static Value m_coroutinemethod_call_2(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theinterpreter = args[0];
    (void)v_theinterpreter;
    alg_root(&v_theinterpreter, 1);
    Value v_arguments = args[1];
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_224 = alg_hold_top;
    Value ret_3 = alg_hold((q_0 = alg_hold(alg_property(v_this, "Receiver")), q_1 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Name"), "Lexeme"))))}, 1)), alg_invoke(q_0, "Invoke", (Value[]){q_1, v_arguments}, 2)));
    alg_root_top = rt_base;
    return ret_3;
    alg_hold_top = rh_224;
    Value ret_4 = alg_nil();
    alg_root_top = rt_base;
    return ret_4;
}

static Value m_coroutinemethod_tostring_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_225 = alg_hold_top;
    Value ret_5 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("<fn "), alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Name"), "Lexeme")))))), alg_char_value(62)));
    alg_root_top = rt_base;
    return ret_5;
    alg_hold_top = rh_225;
    Value ret_6 = alg_nil();
    alg_root_top = rt_base;
    return ret_6;
}

static Value i_objcoroutine(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Handle", alg_nil());
    alg_set_property(v_this, "Walker", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value f_enter_in_m_objcoroutine_init_2(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    alg_root(&cells[0], 1);
    alg_root(&cells[1], 1);
    alg_root(&cells[2], 1);
    alg_root(&cells[3], 1);
    int32_t rh_227 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_cell_get(cells[1])), q_1 = alg_hold(alg_cell_get(cells[2])), alg_invoke(q_0, "Call", (Value[]){q_1, alg_hold(alg_list())}, 2))));
    alg_hold_top = rh_227;
    Value ret_7 = alg_nil();
    alg_root_top = rt_base;
    return ret_7;
}

static Value m_objcoroutine_init_2(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value c_this = alg_cell(v_this);
    (void)c_this;
    alg_root(&c_this, 1);
    Value c_body = alg_cell(args[0]);
    (void)c_body;
    alg_root(&c_body, 1);
    Value c_theinterpreter = alg_cell(args[1]);
    (void)c_theinterpreter;
    alg_root(&c_theinterpreter, 1);
    Value c_enter = alg_cell(alg_nil());
    (void)c_enter;
    alg_root(&c_enter, 1);
    int32_t rh_226 = alg_hold_top;
    (void)alg_cell_put(c_enter, alg_closure("Enter", f_enter_in_m_objcoroutine_init_2, (Value[]){c_this, c_body, c_theinterpreter, c_enter}, 4, 0, NULL));
    alg_hold_top = rh_226;
    (void)(alg_hold(alg_set_property(v_this, "Walker", alg_cell_get(c_theinterpreter))));
    alg_hold_top = rh_226;
    (void)(alg_hold((q_0 = alg_hold(v_this), alg_set_property(q_0, "Handle", alg_hold(alg_coroutine(alg_cell_get(c_enter)))))));
    alg_hold_top = rh_226;
    Value ret_8 = alg_nil();
    alg_root_top = rt_base;
    return ret_8;
}

static Value m_objcoroutine_get_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thename = alg_widen(args[0], "Token");
    (void)v_thename;
    alg_root(&v_thename, 1);
    int32_t rh_228 = alg_hold_top;
    Value v_member = alg_nil();
    (void)v_member;
    alg_root(&v_member, 1);
    alg_hold_top = rh_228;
    (void)((v_member = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_thename, "Lexeme"))}, 1))));
    alg_hold_top = rh_228;
    if (alg_truthy(alg_hold(alg_equal(v_member, alg_literal("current"))))) {
        Value ret_9 = alg_hold(alg_property(alg_property(v_this, "Handle"), "Current"));
        alg_root_top = rt_base;
        return ret_9;
    }
    alg_hold_top = rh_228;
    if (alg_truthy(alg_hold(alg_equal(v_member, alg_literal("done"))))) {
        Value ret_10 = alg_hold(alg_property(alg_property(v_this, "Handle"), "Done"));
        alg_root_top = rt_base;
        return ret_10;
    }
    alg_hold_top = rh_228;
    if (alg_truthy(alg_hold(alg_equal(v_member, alg_literal("resume"))))) {
        Value ret_11 = alg_hold(alg_new(k_coroutinemethod, (Value[]){v_this, v_thename, alg_int(0)}, 3));
        alg_root_top = rt_base;
        return ret_11;
    }
    alg_hold_top = rh_228;
    if (alg_truthy(alg_hold(alg_equal(v_member, alg_literal("close"))))) {
        Value ret_12 = alg_hold(alg_new(k_coroutinemethod, (Value[]){v_this, v_thename, alg_int(0)}, 3));
        alg_root_top = rt_base;
        return ret_12;
    }
    alg_hold_top = rh_228;
    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined property '"), alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme")))))), alg_literal("'."))));
    alg_hold_top = rh_228;
    Value ret_13 = alg_nil();
    alg_root_top = rt_base;
    return ret_13;
}

static Value m_objcoroutine_invoke_2_string_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_member = alg_widen(args[0], "String");
    (void)v_member;
    alg_root(&v_member, 1);
    Value v_arguments = alg_widen(args[1], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_229 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[0] = alg_hold(alg_equal(v_member, alg_literal("resume"))), alg_truthy(or_slots[0]) ? or_slots[0] : alg_hold(alg_equal(v_member, alg_literal("close"))))))) {
        Value ret_14 = alg_hold(alg_invoke(alg_property(v_this, "Walker"), "Across", (Value[]){alg_property(v_this, "Handle"), v_member}, 2));
        alg_root_top = rt_base;
        return ret_14;
    }
    alg_hold_top = rh_229;
    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined method '"), v_member)), alg_literal("'."))));
    alg_hold_top = rh_229;
    Value ret_15 = alg_nil();
    alg_root_top = rt_base;
    return ret_15;
}

static Value m_objcoroutine_responds_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_member = alg_widen(args[0], "String");
    (void)v_member;
    alg_root(&v_member, 1);
    int32_t rh_230 = alg_hold_top;
    Value ret_16 = alg_hold((or_slots[3] = alg_hold((or_slots[2] = alg_hold((or_slots[1] = alg_hold(alg_equal(v_member, alg_literal("current"))), alg_truthy(or_slots[1]) ? or_slots[1] : alg_hold(alg_equal(v_member, alg_literal("done"))))), alg_truthy(or_slots[2]) ? or_slots[2] : alg_hold(alg_equal(v_member, alg_literal("resume"))))), alg_truthy(or_slots[3]) ? or_slots[3] : alg_hold(alg_equal(v_member, alg_literal("close")))));
    alg_root_top = rt_base;
    return ret_16;
    alg_hold_top = rh_230;
    Value ret_17 = alg_nil();
    alg_root_top = rt_base;
    return ret_17;
}

static Value m_objcoroutine_tostring_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_231 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_property(alg_property(v_this, "Handle"), "Done")))) {
        Value ret_18 = alg_literal("<coroutine done>");
        alg_root_top = rt_base;
        return ret_18;
    }
    alg_hold_top = rh_231;
    Value ret_19 = alg_literal("<coroutine>");
    alg_root_top = rt_base;
    return ret_19;
    alg_hold_top = rh_231;
    Value ret_20 = alg_nil();
    alg_root_top = rt_base;
    return ret_20;
}

static Value *roots_ObjCoroutine[] = {
    &k_coroutinemethod,
    &k_objcoroutine,
};

void init_ObjCoroutine(void) {
    alg_roots(roots_ObjCoroutine, 2);
    k_coroutinemethod = alg_class("CoroutineMethod", alg_nil());
    k_objcoroutine = alg_class("ObjCoroutine", alg_nil());
    alg_class_field(k_coroutinemethod, "Receiver", "ObjCoroutine");
    alg_class_field(k_coroutinemethod, "Name", "Token");
    alg_class_field(k_coroutinemethod, "TheArity", "Integer");
    alg_class_initializer(k_coroutinemethod, i_coroutinemethod);
    alg_class_method(k_coroutinemethod, "Init", m_coroutinemethod_init_3_objcoroutine_token_integer, 3, t_coroutinemethod_init_3_objcoroutine_token_integer);
    alg_class_method(k_coroutinemethod, "Arity", m_coroutinemethod_arity_0, 0, NULL);
    alg_class_method(k_coroutinemethod, "Call", m_coroutinemethod_call_2, 2, t_coroutinemethod_call_2);
    alg_class_method(k_coroutinemethod, "ToString", m_coroutinemethod_tostring_0, 0, NULL);
    alg_class_field(k_objcoroutine, "Handle", "Any");
    alg_class_field(k_objcoroutine, "Walker", "Any");
    alg_class_initializer(k_objcoroutine, i_objcoroutine);
    alg_class_method(k_objcoroutine, "Init", m_objcoroutine_init_2, 2, t_objcoroutine_init_2);
    alg_class_method(k_objcoroutine, "Get", m_objcoroutine_get_1_token, 1, t_objcoroutine_get_1_token);
    alg_class_method(k_objcoroutine, "Invoke", m_objcoroutine_invoke_2_string_list, 2, t_objcoroutine_invoke_2_string_list);
    alg_class_method(k_objcoroutine, "Responds", m_objcoroutine_responds_1_string, 1, t_objcoroutine_responds_1_string);
    alg_class_method(k_objcoroutine, "ToString", m_objcoroutine_tostring_0, 0, NULL);
    int32_t rh_221 = alg_hold_top;
    alg_hold_top = rh_221;
    alg_hold_top = rh_221;
    alg_hold_top = rh_221;
}
