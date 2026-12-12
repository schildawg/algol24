/* Generated from Algol-24.  Do not edit. */
#include "TypeChecker.h"
#include "Console.h"
#include "Interpreter.h"
#include "Parser.h"
#include "Scanner.h"
#include "SourceCode.h"
#include "Token.h"
#include "TokenType.h"

Value f_foldedbuiltins(Value **cells, Value *args, int32_t count);
Value f_rejects(Value **cells, Value *args, int32_t count);
Value f_candidates(Value **cells, Value *args, int32_t count);
Value f_memberwarnings(Value **cells, Value *args, int32_t count);
Value k_typelookup;
static const char *t_typelookup_settype_2_string_string[] = { "Symbol : String", "TheType : String" };
static const char *t_typelookup_gettype_1_string[] = { "Symbol : String" };
static const char *t_typelookup_inscope_1_string[] = { "Symbol : String" };
static const char *t_typelookup_inlocalscope_1_string[] = { "Symbol : String" };
static const char *t_typelookup_endunitscope_1_integer[] = { "Floor : Integer" };
Value fn_foldedbuiltins;
Value v_builtinVnames;
bool d_builtinVnames;
Value k_typechecker;
static Value or_0;
static Value or_1;
static Value or_2;
static Value or_3;
static Value or_4;
static Value or_5;
static Value or_6;
static Value or_7;
static Value or_8;
static Value or_9;
static Value or_10;
static Value or_11;
static Value or_12;
static Value or_13;
static Value or_14;
static Value or_15;
static Value or_16;
static Value or_17;
static Value or_18;
static Value or_19;
static Value or_20;
static Value or_21;
static Value or_22;
static Value or_23;
static Value or_24;
static Value or_25;
static Value or_26;
static Value or_27;
static Value or_28;
static Value or_29;
static Value or_30;
static Value or_31;
static Value or_32;
static Value or_33;
static Value or_34;
static Value or_35;
static Value or_36;
static Value or_37;
static Value or_38;
static Value or_39;
static Value or_40;
static Value or_41;
static Value or_42;
static Value or_43;
static Value or_44;
static Value or_45;
static Value or_46;
static Value or_47;
static Value or_48;
static Value or_49;
static Value or_50;
static Value or_51;
static Value or_52;
static Value or_53;
static Value or_54;
static const char *t_typechecker_hiddenby_2_string_string[] = { "TheType : String", "Member : String" };
static const char *t_typechecker_typeofreceiver_1[] = { "Obj : Any" };
static const char *t_typechecker_propertiesof_1[] = { "TheStmt : Any" };
static const char *t_typechecker_membersof_1[] = { "TheStmt : Any" };
static const char *t_typechecker_declaresmember_2_string_string[] = { "TheType : String", "Member : String" };
static const char *t_typechecker_declaresproperty_2_string_string[] = { "TheType : String", "Member : String" };
static const char *t_typechecker_elementof_1[] = { "Obj : Any" };
static const char *t_typechecker_checkelement_3_string_string_token[] = { "Element : String", "Actual : String", "Where : Token" };
static const char *t_typechecker_insertedat_1_string[] = { "Member : String" };
static const char *t_typechecker_checkliteral_3_string_token[] = { "Element : String", "Initializer : Any", "Where : Token" };
static const char *t_typechecker_checkvisibility_2_token[] = { "Obj : Any", "Member : Token" };
static const char *t_typechecker_assignable_2_string_string[] = { "Expected : String", "Actual : String" };
static const char *t_typechecker_mismatch_3_token_string_string[] = { "Where : Token", "Expected : String", "Actual : String" };
static const char *t_typechecker_resolve_1_list[] = { "Statements : List" };
static const char *t_typechecker_ownsubprogram_2_list_string[] = { "Statements : List", "Folded : String" };
static const char *t_typechecker_subprogramsvisiblein_1_list[] = { "Statements : List" };
static const char *t_typechecker_claiminferred_1[] = { "TheStmt : Any" };
static const char *t_typechecker_adoptinferred_1_string[] = { "Unit : String" };
static const char *t_typechecker_unreachablesubprogram_1_string[] = { "Name : String" };
static const char *t_typechecker_maptype_1[] = { "TheStmt : Any" };
static const char *t_typechecker_check_1[] = { "TheStmt : Any" };
static const char *t_typechecker_checkfunction_1[] = { "TheFunction : Any" };
static const char *t_typechecker_recordarity_2_string[] = { "TheStmt : Any", "Folded : String" };
static const char *t_typechecker_candidatesfor_2_string_integer[] = { "Folded : String", "Count : Integer" };
static const char *t_typechecker_warnifdynamic_1[] = { "TheExpr : Any" };
static const char *t_typechecker_warnifnoarity_1[] = { "TheExpr : Any" };
static const char *t_typechecker_warnifmemberpassedover_1[] = { "TheExpr : Any" };
static const char *t_typechecker_warnifbitwisemeant_2_token_string[] = { "Op : Token", "TheType : String" };
static const char *t_typechecker_warnifshadowed_2_string[] = { "TheExpr : Any", "Owner : String" };
static const char *t_typechecker_reduce_1[] = { "TheExpr : Any" };
static const char *t_typechecker_reducebinary_1[] = { "TheExpr : Any" };
static const char *t_typechecker_istexttype_1_string[] = { "TheType : String" };
static const char *t_typechecker_typeofvalue_1[] = { "Value : Any" };
static const char *t_typechecker_classnameof_1[] = { "Obj : Any" };
Value fn_rejects;
static const char *t_f_rejects[] = { "Source : String" };
Value fn_candidates;
static const char *t_f_candidates[] = { "Source : String", "Name : String", "Count : Integer" };
Value fn_memberwarnings;
static const char *t_f_memberwarnings[] = { "Source : String" };
Value v_hider;
bool d_hider;

static Value i_typelookup(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Scopes", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_set_property(v_this, "LocalFloor", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "Types", alg_widen(alg_hold(alg_hold(alg_map())), "Map"));
    alg_set_property(v_this, "Parents", alg_widen(alg_hold(alg_hold(alg_map())), "Map"));
    alg_set_property(v_this, "Inferred", alg_widen(alg_nil(), "TypeLookup"));
    alg_set_property(v_this, "DeclaredTypes", alg_widen(alg_hold(alg_set()), "Set"));
    alg_set_property(v_this, "Generics", alg_widen(alg_nil(), "TypeLookup"));
    alg_set_property(v_this, "CurrentClassName", alg_widen(alg_literal(""), "String"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_typelookup_settype_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_symbol = alg_widen(args[0], "String");
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    Value v_thetype = alg_widen(args[1], "String");
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    int32_t rh_1318 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_property(alg_property(v_this, "Scopes"), "IsEmpty")))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Types"), "Put", (Value[]){v_symbol, v_thetype}, 2)));
    } else {
        (void)(alg_hold((q_1 = alg_hold((q_0 = alg_hold(alg_property(v_this, "Scopes")), alg_subscript_get(q_0, alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)))))), q_2 = alg_hold(v_symbol), alg_invoke(q_1, "Put", (Value[]){q_2, v_thetype}, 2))));
    }
    alg_hold_top = rh_1318;
    Value ret_0 = alg_nil();
    alg_root_top = rt_base;
    return ret_0;
}

static Value m_typelookup_gettype_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_symbol = alg_widen(args[0], "String");
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    int32_t rh_1319 = alg_hold_top;
    {
        int32_t rt_1320 = alg_root_top;
        int32_t rh_1321 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1321;
        {
            int32_t rh_1322 = alg_hold_top;
            for (; (alg_hold_top = rh_1322, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_1322, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_0, "Contains", (Value[]){v_symbol}, 1))))) {
                    Value ret_1 = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_1, "Get", (Value[]){v_symbol}, 1)))));
                    alg_root_top = rt_base;
                    return ret_1;
                }
            }
        }
        alg_hold_top = rh_1321;
        alg_root_top = rt_1320;
    }
    alg_hold_top = rh_1319;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Types"), "Contains", (Value[]){v_symbol}, 1)))) {
        Value ret_2 = alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "Types"), "Get", (Value[]){v_symbol}, 1))));
        alg_root_top = rt_base;
        return ret_2;
    }
    alg_hold_top = rh_1319;
    Value ret_3 = alg_literal("");
    alg_root_top = rt_base;
    return ret_3;
    alg_hold_top = rh_1319;
    Value ret_4 = alg_nil();
    alg_root_top = rt_base;
    return ret_4;
}

static Value m_typelookup_inscope_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_symbol = alg_widen(args[0], "String");
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    int32_t rh_1323 = alg_hold_top;
    {
        int32_t rt_1324 = alg_root_top;
        int32_t rh_1325 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1325;
        {
            int32_t rh_1326 = alg_hold_top;
            for (; (alg_hold_top = rh_1326, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_1326, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_0, "Contains", (Value[]){v_symbol}, 1))))) {
                    Value ret_5 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_5;
                }
            }
        }
        alg_hold_top = rh_1325;
        alg_root_top = rt_1324;
    }
    alg_hold_top = rh_1323;
    Value ret_6 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_6;
    alg_hold_top = rh_1323;
    Value ret_7 = alg_nil();
    alg_root_top = rt_base;
    return ret_7;
}

static Value m_typelookup_inlocalscope_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_symbol = alg_widen(args[0], "String");
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    int32_t rh_1327 = alg_hold_top;
    {
        int32_t rt_1328 = alg_root_top;
        int32_t rh_1329 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1329;
        {
            int32_t rh_1330 = alg_hold_top;
            for (; (alg_hold_top = rh_1330, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_property(v_this, "LocalFloor"))))); (alg_hold_top = rh_1330, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_0, "Contains", (Value[]){v_symbol}, 1))))) {
                    Value ret_8 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_8;
                }
            }
        }
        alg_hold_top = rh_1329;
        alg_root_top = rt_1328;
    }
    alg_hold_top = rh_1327;
    Value ret_9 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_9;
    alg_hold_top = rh_1327;
    Value ret_10 = alg_nil();
    alg_root_top = rt_base;
    return ret_10;
}

static Value m_typelookup_beginscope_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1331 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Scopes")), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_hold(alg_map()))}, 1))));
    alg_hold_top = rh_1331;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Generics"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Generics"), "BeginScope", NULL, 0)));
    }
    alg_hold_top = rh_1331;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Inferred"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Inferred"), "BeginScope", NULL, 0)));
    }
    alg_hold_top = rh_1331;
    Value ret_11 = alg_nil();
    alg_root_top = rt_base;
    return ret_11;
}

static Value m_typelookup_beginunitscope_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1332 = alg_hold_top;
    Value v_enclosing = alg_nil();
    (void)v_enclosing;
    alg_root(&v_enclosing, 1);
    alg_hold_top = rh_1332;
    (void)(alg_hold(alg_invoke(v_this, "BeginScope", NULL, 0)));
    alg_hold_top = rh_1332;
    (void)((v_enclosing = alg_property(v_this, "LocalFloor")));
    alg_hold_top = rh_1332;
    (void)(alg_set_property(v_this, "LocalFloor", alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length"))));
    alg_hold_top = rh_1332;
    Value ret_12 = v_enclosing;
    alg_root_top = rt_base;
    return ret_12;
    alg_hold_top = rh_1332;
    Value ret_13 = alg_nil();
    alg_root_top = rt_base;
    return ret_13;
}

static Value m_typelookup_endunitscope_1_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_floor = alg_widen(args[0], "Integer");
    (void)v_floor;
    alg_root(&v_floor, 1);
    int32_t rh_1333 = alg_hold_top;
    (void)(alg_set_property(v_this, "LocalFloor", v_floor));
    alg_hold_top = rh_1333;
    (void)(alg_hold(alg_invoke(v_this, "EndScope", NULL, 0)));
    alg_hold_top = rh_1333;
    Value ret_14 = alg_nil();
    alg_root_top = rt_base;
    return ret_14;
}

static Value m_typelookup_endscope_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1334 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Scopes")), alg_invoke(q_0, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_1334;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Generics"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Generics"), "EndScope", NULL, 0)));
    }
    alg_hold_top = rh_1334;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Inferred"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Inferred"), "EndScope", NULL, 0)));
    }
    alg_hold_top = rh_1334;
    Value ret_15 = alg_nil();
    alg_root_top = rt_base;
    return ret_15;
}

Value f_foldedbuiltins(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 0);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    int32_t rh_1335 = alg_hold_top;
    Value v_names = alg_nil();
    (void)v_names;
    alg_root(&v_names, 1);
    alg_hold_top = rh_1335;
    (void)((v_names = alg_hold(alg_set())));
    alg_hold_top = rh_1335;
    {
        int32_t rt_1336 = alg_root_top;
        Value loop_16 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("Array")), alg_literal("AssertEqual")), alg_literal("AssertTrue")), alg_literal("Buffer")), alg_literal("ChDir")), alg_literal("Char")), alg_literal("clock")), alg_literal("Collect")), alg_literal("Copy")), alg_literal("Entries")), alg_literal("ErrorLn")), alg_literal("Fail")), alg_literal("Fields")), alg_literal("FileExists")), alg_literal("Foreign")), alg_literal("GetDir")), alg_literal("Halt")), alg_literal("Invoke")), alg_literal("Member")), alg_literal("New")), alg_literal("SetMember")), alg_literal("Length")), alg_literal("List")), alg_literal("Map")), alg_literal("MkDir")), alg_literal("Ord")), alg_literal("ParamCount")), alg_literal("ParamStr")), alg_literal("Pos")), alg_literal("Pred")), alg_literal("RmDir")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Str")), alg_literal("Succ")), alg_literal("TextFile")), alg_literal("ToLower")), alg_literal("ToUpper")), alg_literal("TypeOf")), alg_literal("Val")), alg_literal("Write")), alg_literal("WriteLn"))));
        (void)loop_16;
        alg_root(&loop_16, 1);
        for (int32_t at_16 = 0; at_16 < alg_iterable_count(loop_16); at_16++) {
            alg_safe_point();
            int32_t rt_1337 = alg_root_top;
            Value v_name = alg_iterable_at(loop_16, at_16);
            (void)v_name;
            alg_root(&v_name, 1);
            (void)(alg_hold((q_0 = alg_hold(v_names), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_name))}, 1))}, 1))));
            alg_root_top = rt_1337;
        }
        alg_root_top = rt_1336;
    }
    alg_hold_top = rh_1335;
    Value ret_17 = v_names;
    alg_root_top = rt_base;
    return ret_17;
    alg_hold_top = rh_1335;
    Value ret_18 = alg_nil();
    alg_root_top = rt_base;
    return ret_18;
}

static Value i_typechecker(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Lookup", alg_nil());
    alg_set_property(v_this, "CurrentReturn", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "PrivateMembers", alg_widen(alg_hold(alg_hold(alg_map())), "Map"));
    alg_set_property(v_this, "PropertyMembers", alg_widen(alg_hold(alg_hold(alg_map())), "Map"));
    alg_set_property(v_this, "Members", alg_widen(alg_hold(alg_hold(alg_map())), "Map"));
    alg_set_property(v_this, "BuiltinTypes", alg_widen(alg_hold(alg_hold(alg_map())), "Map"));
    alg_set_property(v_this, "Overloads", alg_widen(alg_hold(alg_hold(alg_map())), "Map"));
    alg_set_property(v_this, "Subprograms", alg_widen(alg_hold(alg_set()), "Set"));
    alg_set_property(v_this, "PublicSubprograms", alg_widen(alg_hold(alg_hold(alg_map())), "Map"));
    alg_set_property(v_this, "ExportedInferred", alg_widen(alg_hold(alg_hold(alg_map())), "Map"));
    alg_set_property(v_this, "VisibleSubprograms", alg_widen(alg_hold(alg_set()), "Set"));
    alg_set_property(v_this, "Arities", alg_widen(alg_hold(alg_hold(alg_map())), "Map"));
    alg_set_property(v_this, "Variadics", alg_widen(alg_hold(alg_hold(alg_map())), "Map"));
    alg_set_property(v_this, "Signatures", alg_widen(alg_hold(alg_hold(alg_list())), "Set"));
    alg_set_property(v_this, "Warned", alg_widen(alg_hold(alg_hold(alg_list())), "Set"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_typechecker_init_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1338 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(v_this), alg_set_property(q_0, "Lookup", alg_hold(alg_new(k_typelookup, NULL, 0))))));
    alg_hold_top = rh_1338;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Lookup")), alg_set_property(q_1, "Generics", alg_hold(alg_new(k_typelookup, NULL, 0))))));
    alg_hold_top = rh_1338;
    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Lookup")), alg_set_property(q_2, "Inferred", alg_hold(alg_new(k_typelookup, NULL, 0))))));
    alg_hold_top = rh_1338;
    {
        int32_t rt_1339 = alg_root_top;
        Value loop_19 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("List")), alg_literal("Map")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Array"))));
        (void)loop_19;
        alg_root(&loop_19, 1);
        for (int32_t at_19 = 0; at_19 < alg_iterable_count(loop_19); at_19++) {
            alg_safe_point();
            int32_t rt_1340 = alg_root_top;
            Value v_kind = alg_iterable_at(loop_19, at_19);
            (void)v_kind;
            alg_root(&v_kind, 1);
            {
                int32_t rh_1341 = alg_hold_top;
                (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_3, "SetType", (Value[]){alg_hold(alg_add(v_kind, alg_literal("::Length"))), alg_literal("Integer")}, 2))));
                alg_hold_top = rh_1341;
                (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_4, "SetType", (Value[]){alg_hold(alg_add(v_kind, alg_literal("::IsEmpty"))), alg_literal("Boolean")}, 2))));
                alg_hold_top = rh_1341;
                (void)(alg_hold((q_5 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_5, "SetType", (Value[]){alg_hold(alg_add(v_kind, alg_literal("::Contains"))), alg_literal("Boolean")}, 2))));
                alg_hold_top = rh_1341;
            }
            alg_root_top = rt_1340;
        }
        alg_root_top = rt_1339;
    }
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("List::IndexOf"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Array::IndexOf"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Map::Keys"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Map::Values"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Set::ToList"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("TextFile::ReadLn"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("TextFile::Eof"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::Text"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::Length"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::IsEmpty"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::GetInt"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Length"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Pos"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Copy"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Str"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Array"), alg_literal("Array")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("List"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Map"), alg_literal("Map")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Set"), alg_literal("Set")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Stack"), alg_literal("Stack")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer"), alg_literal("Buffer")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("TextFile"), alg_literal("TextFile")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("FileExists"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamCount"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamStr"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Write"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("WriteLn"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("MkDir"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("RmDir"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ChDir"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("GetDir"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Entries"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Ord"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Char"), alg_literal("Char")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("clock"), alg_literal("Double")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Copy"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Str"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamStr"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Length"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Pos"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Ord"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamCount"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1338;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("FileExists"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1338;
    {
        int32_t rt_1342 = alg_root_top;
        Value loop_20 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("Length")), alg_literal("Pos")), alg_literal("Copy")), alg_literal("Str")), alg_literal("Array")), alg_literal("List")), alg_literal("Map")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Buffer")), alg_literal("TextFile")), alg_literal("FileExists")), alg_literal("ParamCount")), alg_literal("ParamStr")), alg_literal("Write")), alg_literal("WriteLn")), alg_literal("Ord")), alg_literal("Val")), alg_literal("Char")), alg_literal("clock")), alg_literal("ToUpper")), alg_literal("ToLower")), alg_literal("MkDir")), alg_literal("RmDir")), alg_literal("ChDir")), alg_literal("GetDir")), alg_literal("Entries"))));
        (void)loop_20;
        alg_root(&loop_20, 1);
        for (int32_t at_20 = 0; at_20 < alg_iterable_count(loop_20); at_20++) {
            alg_safe_point();
            int32_t rt_1343 = alg_root_top;
            Value v_name = alg_iterable_at(loop_20, at_20);
            (void)v_name;
            alg_root(&v_name, 1);
            (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "BuiltinTypes")), q_7 = alg_hold(v_name), alg_invoke(q_6, "Put", (Value[]){q_7, alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "GetType", (Value[]){v_name}, 1))}, 2))));
            alg_root_top = rt_1343;
        }
        alg_root_top = rt_1342;
    }
    alg_hold_top = rh_1338;
    {
        int32_t rt_1344 = alg_root_top;
        Value loop_21 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("Any")), alg_literal("Boolean")), alg_literal("Integer")), alg_literal("Double")), alg_literal("String")), alg_literal("Char")), alg_literal("List")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Array")), alg_literal("Map")), alg_literal("TextFile")), alg_literal("Buffer")), alg_literal("Pointer")), alg_literal("Byte")), alg_literal("Word")), alg_literal("Short"))));
        (void)loop_21;
        alg_root(&loop_21, 1);
        for (int32_t at_21 = 0; at_21 < alg_iterable_count(loop_21); at_21++) {
            alg_safe_point();
            int32_t rt_1345 = alg_root_top;
            Value v_name = alg_iterable_at(loop_21, at_21);
            (void)v_name;
            alg_root(&v_name, 1);
            (void)(alg_hold((q_8 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_8, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))));
            alg_root_top = rt_1345;
        }
        alg_root_top = rt_1344;
    }
    alg_hold_top = rh_1338;
    Value ret_22 = alg_nil();
    alg_root_top = rt_base;
    return ret_22;
}

static Value m_typechecker_hiddenby_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thetype = alg_widen(args[0], "String");
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    Value v_member = alg_widen(args[1], "String");
    (void)v_member;
    alg_root(&v_member, 1);
    int32_t rh_1346 = alg_hold_top;
    Value v_at = alg_nil();
    (void)v_at;
    alg_root(&v_at, 1);
    alg_hold_top = rh_1346;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1346;
    (void)((v_at = v_thetype));
    alg_hold_top = rh_1346;
    (void)((v_seen = alg_hold(alg_list())));
    alg_hold_top = rh_1346;
    {
        int32_t rh_1347 = alg_hold_top;
        while ((alg_hold_top = rh_1347, alg_truthy(alg_hold((or_1 = alg_hold((or_0 = alg_hold(alg_not_equal(v_at, alg_literal(""))), !alg_truthy(or_0) ? or_0 : alg_hold(alg_not_equal(v_at, alg_literal("Any"))))), !alg_truthy(or_1) ? or_1 : alg_hold(alg_not(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_at}, 1))))))))) {
            alg_safe_point();
            {
                int32_t rh_1348 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_at}, 1)));
                alg_hold_top = rh_1348;
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "PrivateMembers"), "Contains", (Value[]){v_at}, 1)))) {
                    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_invoke(alg_property(v_this, "PrivateMembers"), "Get", (Value[]){v_at}, 1)), alg_invoke(q_0, "Contains", (Value[]){v_member}, 1))))) {
                        Value ret_23 = v_at;
                        alg_root_top = rt_base;
                        return ret_23;
                    }
                }
                alg_hold_top = rh_1348;
                (void)((v_at = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_at}, 1)))))));
                alg_hold_top = rh_1348;
                if (alg_truthy(alg_hold(alg_equal(v_at, alg_literal("nil"))))) {
                    (void)((v_at = alg_literal("")));
                }
                alg_hold_top = rh_1348;
            }
        }
    }
    alg_hold_top = rh_1346;
    Value ret_24 = alg_literal("");
    alg_root_top = rt_base;
    return ret_24;
    alg_hold_top = rh_1346;
    Value ret_25 = alg_nil();
    alg_root_top = rt_base;
    return ret_25;
}

static Value m_typechecker_typeofreceiver_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_obj = args[0];
    (void)v_obj;
    alg_root(&v_obj, 1);
    int32_t rh_1349 = alg_hold_top;
    Value v_thetype = alg_nil();
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    alg_hold_top = rh_1349;
    (void)((v_thetype = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_obj}, 1))));
    alg_hold_top = rh_1349;
    if (alg_truthy(alg_hold((or_3 = (alg_hold((or_2 = alg_hold(alg_equal(v_thetype, alg_literal(""))), alg_truthy(or_2) ? or_2 : alg_hold(alg_equal(v_thetype, alg_literal("Any")))))), !alg_truthy(or_3) ? or_3 : alg_is(v_obj, "VariableExpr"))))) {
        {
            int32_t rt_1350 = alg_root_top;
            int32_t rh_1351 = alg_hold_top;
            Value v_deduced = alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_0, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_obj, "Name")), "Lexeme"))))}, 1)));
            (void)v_deduced;
            alg_root(&v_deduced, 1);
            alg_hold_top = rh_1351;
            if (alg_truthy(alg_hold(alg_not_equal(v_deduced, alg_literal(""))))) {
                Value ret_26 = v_deduced;
                alg_root_top = rt_base;
                return ret_26;
            }
            alg_hold_top = rh_1351;
            alg_root_top = rt_1350;
        }
    }
    alg_hold_top = rh_1349;
    Value ret_27 = v_thetype;
    alg_root_top = rt_base;
    return ret_27;
    alg_hold_top = rh_1349;
    Value ret_28 = alg_nil();
    alg_root_top = rt_base;
    return ret_28;
}

static Value m_typechecker_propertiesof_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1352 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1352;
    (void)((v_found = alg_hold(alg_list())));
    alg_hold_top = rh_1352;
    {
        int32_t rt_1353 = alg_root_top;
        Value loop_29 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
        (void)loop_29;
        alg_root(&loop_29, 1);
        for (int32_t at_29 = 0; at_29 < alg_iterable_count(loop_29); at_29++) {
            alg_safe_point();
            int32_t rt_1354 = alg_root_top;
            Value v_method = alg_iterable_at(loop_29, at_29);
            (void)v_method;
            alg_root(&v_method, 1);
            if (alg_truthy(alg_hold(alg_property(v_method, "IsProperty")))) {
                (void)(alg_hold((q_0 = alg_hold(v_found), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))))}, 1))));
            }
            alg_root_top = rt_1354;
        }
        alg_root_top = rt_1353;
    }
    alg_hold_top = rh_1352;
    Value ret_30 = v_found;
    alg_root_top = rt_base;
    return ret_30;
    alg_hold_top = rh_1352;
    Value ret_31 = alg_nil();
    alg_root_top = rt_base;
    return ret_31;
}

static Value m_typechecker_membersof_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1355 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1355;
    (void)((v_found = alg_hold(alg_list())));
    alg_hold_top = rh_1355;
    {
        int32_t rt_1356 = alg_root_top;
        Value loop_32 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
        (void)loop_32;
        alg_root(&loop_32, 1);
        for (int32_t at_32 = 0; at_32 < alg_iterable_count(loop_32); at_32++) {
            alg_safe_point();
            int32_t rt_1357 = alg_root_top;
            Value v_field = alg_iterable_at(loop_32, at_32);
            (void)v_field;
            alg_root(&v_field, 1);
            {
                int32_t rh_1358 = alg_hold_top;
                (void)(alg_hold((q_0 = alg_hold(v_found), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme"))))}, 1))));
                alg_hold_top = rh_1358;
            }
            alg_root_top = rt_1357;
        }
        alg_root_top = rt_1356;
    }
    alg_hold_top = rh_1355;
    {
        int32_t rt_1359 = alg_root_top;
        Value loop_33 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
        (void)loop_33;
        alg_root(&loop_33, 1);
        for (int32_t at_33 = 0; at_33 < alg_iterable_count(loop_33); at_33++) {
            alg_safe_point();
            int32_t rt_1360 = alg_root_top;
            Value v_method = alg_iterable_at(loop_33, at_33);
            (void)v_method;
            alg_root(&v_method, 1);
            {
                int32_t rh_1361 = alg_hold_top;
                (void)(alg_hold((q_1 = alg_hold(v_found), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))))}, 1))));
                alg_hold_top = rh_1361;
            }
            alg_root_top = rt_1360;
        }
        alg_root_top = rt_1359;
    }
    alg_hold_top = rh_1355;
    Value ret_34 = v_found;
    alg_root_top = rt_base;
    return ret_34;
    alg_hold_top = rh_1355;
    Value ret_35 = alg_nil();
    alg_root_top = rt_base;
    return ret_35;
}

static Value m_typechecker_declaresmember_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thetype = alg_widen(args[0], "String");
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    Value v_member = alg_widen(args[1], "String");
    (void)v_member;
    alg_root(&v_member, 1);
    int32_t rh_1362 = alg_hold_top;
    Value v_at = alg_nil();
    (void)v_at;
    alg_root(&v_at, 1);
    alg_hold_top = rh_1362;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1362;
    (void)((v_at = v_thetype));
    alg_hold_top = rh_1362;
    (void)((v_seen = alg_hold(alg_list())));
    alg_hold_top = rh_1362;
    {
        int32_t rh_1363 = alg_hold_top;
        while ((alg_hold_top = rh_1363, alg_truthy(alg_hold((or_5 = alg_hold((or_4 = alg_hold(alg_not_equal(v_at, alg_literal(""))), !alg_truthy(or_4) ? or_4 : alg_hold(alg_not_equal(v_at, alg_literal("Any"))))), !alg_truthy(or_5) ? or_5 : alg_hold(alg_not(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_at}, 1))))))))) {
            alg_safe_point();
            {
                int32_t rh_1364 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_at}, 1)));
                alg_hold_top = rh_1364;
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Members"), "Contains", (Value[]){v_at}, 1)))) {
                    {
                        int32_t rh_1365 = alg_hold_top;
                        {
                            int32_t rt_1366 = alg_root_top;
                            Value loop_36 = alg_iterable(alg_hold(alg_invoke(alg_property(v_this, "Members"), "Get", (Value[]){v_at}, 1)));
                            (void)loop_36;
                            alg_root(&loop_36, 1);
                            for (int32_t at_36 = 0; at_36 < alg_iterable_count(loop_36); at_36++) {
                                alg_safe_point();
                                int32_t rt_1367 = alg_root_top;
                                Value v_each = alg_iterable_at(loop_36, at_36);
                                (void)v_each;
                                alg_root(&v_each, 1);
                                {
                                    int32_t rh_1368 = alg_hold_top;
                                    if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_each))}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_member}, 1))))))) {
                                        Value ret_37 = v_at;
                                        alg_root_top = rt_base;
                                        return ret_37;
                                    }
                                    alg_hold_top = rh_1368;
                                }
                                alg_root_top = rt_1367;
                            }
                            alg_root_top = rt_1366;
                        }
                        alg_hold_top = rh_1365;
                    }
                }
                alg_hold_top = rh_1364;
                (void)((v_at = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_at}, 1)))))));
                alg_hold_top = rh_1364;
                if (alg_truthy(alg_hold(alg_equal(v_at, alg_literal("nil"))))) {
                    (void)((v_at = alg_literal("")));
                }
                alg_hold_top = rh_1364;
            }
        }
    }
    alg_hold_top = rh_1362;
    Value ret_38 = alg_literal("");
    alg_root_top = rt_base;
    return ret_38;
    alg_hold_top = rh_1362;
    Value ret_39 = alg_nil();
    alg_root_top = rt_base;
    return ret_39;
}

static Value m_typechecker_declaresproperty_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thetype = alg_widen(args[0], "String");
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    Value v_member = alg_widen(args[1], "String");
    (void)v_member;
    alg_root(&v_member, 1);
    int32_t rh_1369 = alg_hold_top;
    Value v_at = alg_nil();
    (void)v_at;
    alg_root(&v_at, 1);
    alg_hold_top = rh_1369;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1369;
    (void)((v_at = v_thetype));
    alg_hold_top = rh_1369;
    (void)((v_seen = alg_hold(alg_list())));
    alg_hold_top = rh_1369;
    {
        int32_t rh_1370 = alg_hold_top;
        while ((alg_hold_top = rh_1370, alg_truthy(alg_hold((or_7 = alg_hold((or_6 = alg_hold(alg_not_equal(v_at, alg_literal(""))), !alg_truthy(or_6) ? or_6 : alg_hold(alg_not_equal(v_at, alg_literal("Any"))))), !alg_truthy(or_7) ? or_7 : alg_hold(alg_not(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_at}, 1))))))))) {
            alg_safe_point();
            {
                int32_t rh_1371 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_at}, 1)));
                alg_hold_top = rh_1371;
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "PropertyMembers"), "Contains", (Value[]){v_at}, 1)))) {
                    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_invoke(alg_property(v_this, "PropertyMembers"), "Get", (Value[]){v_at}, 1)), alg_invoke(q_0, "Contains", (Value[]){v_member}, 1))))) {
                        Value ret_40 = v_at;
                        alg_root_top = rt_base;
                        return ret_40;
                    }
                }
                alg_hold_top = rh_1371;
                (void)((v_at = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_at}, 1)))))));
                alg_hold_top = rh_1371;
                if (alg_truthy(alg_hold(alg_equal(v_at, alg_literal("nil"))))) {
                    (void)((v_at = alg_literal("")));
                }
                alg_hold_top = rh_1371;
            }
        }
    }
    alg_hold_top = rh_1369;
    Value ret_41 = alg_literal("");
    alg_root_top = rt_base;
    return ret_41;
    alg_hold_top = rh_1369;
    Value ret_42 = alg_nil();
    alg_root_top = rt_base;
    return ret_42;
}

static Value m_typechecker_elementof_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_obj = args[0];
    (void)v_obj;
    alg_root(&v_obj, 1);
    int32_t rh_1372 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_obj}, 1)), alg_literal("VariableExpr"))))) {
        Value ret_43 = alg_literal("");
        alg_root_top = rt_base;
        return ret_43;
    }
    alg_hold_top = rh_1372;
    Value ret_44 = alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), alg_invoke(q_0, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_obj, "Name")), "Lexeme"))))}, 1)));
    alg_root_top = rt_base;
    return ret_44;
    alg_hold_top = rh_1372;
    Value ret_45 = alg_nil();
    alg_root_top = rt_base;
    return ret_45;
}

static Value m_typechecker_checkelement_3_string_string_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_element = alg_widen(args[0], "String");
    (void)v_element;
    alg_root(&v_element, 1);
    Value v_actual = alg_widen(args[1], "String");
    (void)v_actual;
    alg_root(&v_actual, 1);
    Value v_where = alg_widen(args[2], "Token");
    (void)v_where;
    alg_root(&v_where, 1);
    int32_t rh_1373 = alg_hold_top;
    if (alg_truthy(alg_hold((or_8 = alg_hold(alg_equal(v_element, alg_literal(""))), alg_truthy(or_8) ? or_8 : alg_hold(alg_equal(v_element, alg_literal("Any"))))))) {
        Value ret_46 = alg_nil();
        alg_root_top = rt_base;
        return ret_46;
    }
    alg_hold_top = rh_1373;
    if (alg_truthy(alg_hold((or_9 = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_9) ? or_9 : alg_hold(alg_equal(v_actual, alg_literal("Any"))))))) {
        Value ret_47 = alg_nil();
        alg_root_top = rt_base;
        return ret_47;
    }
    alg_hold_top = rh_1373;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){v_element, v_actual}, 2)))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Mismatch", (Value[]){v_where, v_element, v_actual}, 3)));
    }
    alg_hold_top = rh_1373;
    Value ret_48 = alg_nil();
    alg_root_top = rt_base;
    return ret_48;
}

static Value m_typechecker_insertedat_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_member = alg_widen(args[0], "String");
    (void)v_member;
    alg_root(&v_member, 1);
    int32_t rh_1374 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1374;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_member}, 1))));
    alg_hold_top = rh_1374;
    if (alg_truthy(alg_hold(alg_equal(v_folded, alg_literal("add"))))) {
        Value ret_49 = alg_int(0);
        alg_root_top = rt_base;
        return ret_49;
    }
    alg_hold_top = rh_1374;
    if (alg_truthy(alg_hold(alg_equal(v_folded, alg_literal("push"))))) {
        Value ret_50 = alg_int(0);
        alg_root_top = rt_base;
        return ret_50;
    }
    alg_hold_top = rh_1374;
    if (alg_truthy(alg_hold(alg_equal(v_folded, alg_literal("put"))))) {
        Value ret_51 = alg_int(1);
        alg_root_top = rt_base;
        return ret_51;
    }
    alg_hold_top = rh_1374;
    Value ret_52 = alg_hold(alg_negate(alg_int(1)));
    alg_root_top = rt_base;
    return ret_52;
    alg_hold_top = rh_1374;
    Value ret_53 = alg_nil();
    alg_root_top = rt_base;
    return ret_53;
}

static Value m_typechecker_checkliteral_3_string_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_element = alg_widen(args[0], "String");
    (void)v_element;
    alg_root(&v_element, 1);
    Value v_initializer = args[1];
    (void)v_initializer;
    alg_root(&v_initializer, 1);
    Value v_where = alg_widen(args[2], "Token");
    (void)v_where;
    alg_root(&v_where, 1);
    int32_t rh_1375 = alg_hold_top;
    if (alg_truthy(alg_hold((or_10 = alg_hold(alg_equal(v_element, alg_literal(""))), alg_truthy(or_10) ? or_10 : alg_hold(alg_equal(v_element, alg_literal("Any"))))))) {
        Value ret_54 = alg_nil();
        alg_root_top = rt_base;
        return ret_54;
    }
    alg_hold_top = rh_1375;
    if (alg_truthy(alg_hold(alg_equal(v_initializer, alg_nil())))) {
        Value ret_55 = alg_nil();
        alg_root_top = rt_base;
        return ret_55;
    }
    alg_hold_top = rh_1375;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_initializer}, 1)), alg_literal("CollectionExpr"))))) {
        Value ret_56 = alg_nil();
        alg_root_top = rt_base;
        return ret_56;
    }
    alg_hold_top = rh_1375;
    {
        int32_t rt_1376 = alg_root_top;
        Value loop_57 = alg_iterable(alg_hold(alg_property(v_initializer, "Values")));
        (void)loop_57;
        alg_root(&loop_57, 1);
        for (int32_t at_57 = 0; at_57 < alg_iterable_count(loop_57); at_57++) {
            alg_safe_point();
            int32_t rt_1377 = alg_root_top;
            Value v_value = alg_iterable_at(loop_57, at_57);
            (void)v_value;
            alg_root(&v_value, 1);
            (void)(alg_hold((q_0 = alg_hold(v_element), q_1 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_value}, 1)), alg_invoke(v_this, "CheckElement", (Value[]){q_0, q_1, v_where}, 3))));
            alg_root_top = rt_1377;
        }
        alg_root_top = rt_1376;
    }
    alg_hold_top = rh_1375;
    Value ret_58 = alg_nil();
    alg_root_top = rt_base;
    return ret_58;
}

static Value m_typechecker_checkvisibility_2_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_obj = args[0];
    (void)v_obj;
    alg_root(&v_obj, 1);
    Value v_member = alg_widen(args[1], "Token");
    (void)v_member;
    alg_root(&v_member, 1);
    int32_t rh_1378 = alg_hold_top;
    Value v_thetype = alg_nil();
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    alg_hold_top = rh_1378;
    (void)((v_thetype = alg_hold(alg_invoke(v_this, "TypeOfReceiver", (Value[]){v_obj}, 1))));
    alg_hold_top = rh_1378;
    Value v_owner = alg_hold((q_0 = alg_hold(v_thetype), alg_invoke(v_this, "HiddenBy", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(v_member, "Lexeme"))))}, 2)));
    (void)v_owner;
    alg_root(&v_owner, 1);
    alg_hold_top = rh_1378;
    if (alg_truthy(alg_hold((or_11 = alg_hold(alg_equal(v_owner, alg_literal(""))), alg_truthy(or_11) ? or_11 : alg_hold((q_1 = alg_hold(v_owner), alg_equal(q_1, alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"))))))))) {
        Value ret_59 = alg_nil();
        alg_root_top = rt_base;
        return ret_59;
    }
    alg_hold_top = rh_1378;
    alg_raise(alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_property(v_member, "Lexeme")))), alg_literal("' is private to "))), alg_add(q_2, v_owner))), alg_char_value(46))));
    alg_hold_top = rh_1378;
    Value ret_60 = alg_nil();
    alg_root_top = rt_base;
    return ret_60;
}

static Value m_typechecker_assignable_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_expected = alg_widen(args[0], "String");
    (void)v_expected;
    alg_root(&v_expected, 1);
    Value v_actual = alg_widen(args[1], "String");
    (void)v_actual;
    alg_root(&v_actual, 1);
    int32_t rh_1379 = alg_hold_top;
    Value v_parent = alg_nil();
    (void)v_parent;
    alg_root(&v_parent, 1);
    alg_hold_top = rh_1379;
    (void)((v_expected = alg_hold(f_underlyingtype(NULL, (Value[]){v_expected}, 1))));
    alg_hold_top = rh_1379;
    (void)((v_actual = alg_hold(f_underlyingtype(NULL, (Value[]){v_actual}, 1))));
    alg_hold_top = rh_1379;
    if (alg_truthy(alg_hold((or_12 = alg_hold(alg_equal(v_expected, alg_literal(""))), alg_truthy(or_12) ? or_12 : alg_hold(alg_equal(v_actual, alg_literal(""))))))) {
        Value ret_61 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_61;
    }
    alg_hold_top = rh_1379;
    if (alg_truthy(alg_hold((or_13 = alg_hold(alg_equal(v_expected, alg_literal("Any"))), alg_truthy(or_13) ? or_13 : alg_hold(alg_equal(v_actual, alg_literal("Any"))))))) {
        Value ret_62 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_62;
    }
    alg_hold_top = rh_1379;
    if (alg_truthy(alg_hold(alg_equal(v_actual, alg_literal("Nil"))))) {
        Value ret_63 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_63;
    }
    alg_hold_top = rh_1379;
    if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){v_expected}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_actual}, 1))))))) {
        Value ret_64 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_64;
    }
    alg_hold_top = rh_1379;
    if (alg_truthy(alg_hold((or_14 = alg_hold(alg_equal(v_expected, alg_literal("Double"))), !alg_truthy(or_14) ? or_14 : alg_hold(alg_equal(v_actual, alg_literal("Integer"))))))) {
        Value ret_65 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_65;
    }
    alg_hold_top = rh_1379;
    if (alg_truthy(alg_hold((or_15 = alg_hold(alg_equal(v_expected, alg_literal("String"))), !alg_truthy(or_15) ? or_15 : alg_hold(alg_equal(v_actual, alg_literal("Char"))))))) {
        Value ret_66 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_66;
    }
    alg_hold_top = rh_1379;
    (void)((v_parent = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_actual}, 1)))))));
    alg_hold_top = rh_1379;
    {
        int32_t rh_1380 = alg_hold_top;
        while ((alg_hold_top = rh_1380, alg_truthy(alg_hold((or_16 = alg_hold(alg_not_equal(v_parent, alg_literal(""))), !alg_truthy(or_16) ? or_16 : alg_hold(alg_not_equal(v_parent, alg_literal("nil")))))))) {
            alg_safe_point();
            {
                int32_t rh_1381 = alg_hold_top;
                if (alg_truthy(alg_hold((q_2 = alg_hold(f_foldcase(NULL, (Value[]){v_expected}, 1)), alg_equal(q_2, alg_hold(f_foldcase(NULL, (Value[]){v_parent}, 1))))))) {
                    Value ret_67 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_67;
                }
                alg_hold_top = rh_1381;
                (void)((v_parent = alg_hold(alg_str(alg_hold((q_3 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_3, "Get", (Value[]){v_parent}, 1)))))));
                alg_hold_top = rh_1381;
            }
        }
    }
    alg_hold_top = rh_1379;
    Value ret_68 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_68;
    alg_hold_top = rh_1379;
    Value ret_69 = alg_nil();
    alg_root_top = rt_base;
    return ret_69;
}

static Value m_typechecker_mismatch_3_token_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_where = alg_widen(args[0], "Token");
    (void)v_where;
    alg_root(&v_where, 1);
    Value v_expected = alg_widen(args[1], "String");
    (void)v_expected;
    alg_root(&v_expected, 1);
    Value v_actual = alg_widen(args[2], "String");
    (void)v_actual;
    alg_root(&v_actual, 1);
    int32_t rh_1382 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1382;
    Value v_message = alg_nil();
    (void)v_message;
    alg_root(&v_message, 1);
    alg_hold_top = rh_1382;
    (void)((v_found = v_actual));
    alg_hold_top = rh_1382;
    if (alg_truthy(alg_hold(alg_equal(v_actual, alg_literal(""))))) {
        (void)((v_found = alg_literal("an untyped expression")));
    }
    alg_hold_top = rh_1382;
    (void)((v_message = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expected "), v_expected)), alg_literal(", found "))), alg_add(q_0, v_found))), alg_char_value(46)))));
    alg_hold_top = rh_1382;
    (void)(alg_hold(alg_invoke(alg_singleton(k_console), "Error", (Value[]){v_where, v_message}, 2)));
    alg_hold_top = rh_1382;
    Value ret_70 = v_message;
    alg_root_top = rt_base;
    return ret_70;
    alg_hold_top = rh_1382;
    Value ret_71 = alg_nil();
    alg_root_top = rt_base;
    return ret_71;
}

static Value m_typechecker_resolve_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_1383 = alg_hold_top;
    {
        int32_t rt_1384 = alg_root_top;
        Value loop_72 = alg_iterable(v_statements);
        (void)loop_72;
        alg_root(&loop_72, 1);
        for (int32_t at_72 = 0; at_72 < alg_iterable_count(loop_72); at_72++) {
            alg_safe_point();
            int32_t rt_1385 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_72, at_72);
            (void)v_statement;
            alg_root(&v_statement, 1);
            (void)(alg_hold(alg_invoke(v_this, "MapType", (Value[]){v_statement}, 1)));
            alg_root_top = rt_1385;
        }
        alg_root_top = rt_1384;
    }
    alg_hold_top = rh_1383;
    (void)(alg_set_property(v_this, "VisibleSubprograms", alg_hold(alg_invoke(v_this, "SubprogramsVisibleIn", (Value[]){v_statements}, 1))));
    alg_hold_top = rh_1383;
    {
        int32_t rt_1386 = alg_root_top;
        Value loop_73 = alg_iterable(v_statements);
        (void)loop_73;
        alg_root(&loop_73, 1);
        for (int32_t at_73 = 0; at_73 < alg_iterable_count(loop_73); at_73++) {
            alg_safe_point();
            int32_t rt_1387 = alg_root_top;
            Value v_thestatement = alg_iterable_at(loop_73, at_73);
            (void)v_thestatement;
            alg_root(&v_thestatement, 1);
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_thestatement}, 1)));
            alg_root_top = rt_1387;
        }
        alg_root_top = rt_1386;
    }
    alg_hold_top = rh_1383;
    Value ret_74 = alg_nil();
    alg_root_top = rt_base;
    return ret_74;
}

static Value m_typechecker_ownsubprogram_2_list_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    Value v_folded = alg_widen(args[1], "String");
    (void)v_folded;
    alg_root(&v_folded, 1);
    int32_t rh_1388 = alg_hold_top;
    {
        int32_t rt_1389 = alg_root_top;
        Value loop_75 = alg_iterable(v_statements);
        (void)loop_75;
        alg_root(&loop_75, 1);
        for (int32_t at_75 = 0; at_75 < alg_iterable_count(loop_75); at_75++) {
            alg_safe_point();
            int32_t rt_1390 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_75, at_75);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            if (alg_truthy(alg_hold((or_17 = alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1)), alg_literal("FunctionStmt"))), !alg_truthy(or_17) ? or_17 : alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Literal")), alg_nil())))))) {
                if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)), alg_equal(q_0, v_folded))))) {
                    Value ret_76 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_76;
                }
            }
            alg_root_top = rt_1390;
        }
        alg_root_top = rt_1389;
    }
    alg_hold_top = rh_1388;
    Value ret_77 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_77;
    alg_hold_top = rh_1388;
    Value ret_78 = alg_nil();
    alg_root_top = rt_base;
    return ret_78;
}

static Value m_typechecker_subprogramsvisiblein_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_1391 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1391;
    (void)((v_found = alg_hold(alg_set())));
    alg_hold_top = rh_1391;
    {
        int32_t rt_1392 = alg_root_top;
        Value loop_79 = alg_iterable(v_statements);
        (void)loop_79;
        alg_root(&loop_79, 1);
        for (int32_t at_79 = 0; at_79 < alg_iterable_count(loop_79); at_79++) {
            alg_safe_point();
            int32_t rt_1393 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_79, at_79);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rt_1394 = alg_root_top;
                int32_t rh_1395 = alg_hold_top;
                Value v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1));
                (void)v_kind;
                alg_root(&v_kind, 1);
                alg_hold_top = rh_1395;
                if (alg_truthy(alg_hold((or_18 = alg_hold(alg_equal(v_kind, alg_literal("FunctionStmt"))), !alg_truthy(or_18) ? or_18 : alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Literal")), alg_nil())))))) {
                    (void)(alg_hold((q_0 = alg_hold(v_found), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))}, 1))));
                }
                alg_hold_top = rh_1395;
                if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ModuleStmt"))))) {
                    {
                        int32_t rt_1396 = alg_root_top;
                        int32_t rh_1397 = alg_hold_top;
                        Value v_unit = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1));
                        (void)v_unit;
                        alg_root(&v_unit, 1);
                        alg_hold_top = rh_1397;
                        if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "PublicSubprograms"), "Contains", (Value[]){v_unit}, 1)))) {
                            {
                                int32_t rt_1398 = alg_root_top;
                                Value loop_80 = alg_iterable(alg_hold(alg_invoke((alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "PublicSubprograms"), "Get", (Value[]){v_unit}, 1), ALG_KIND_SET, "Set"))), "ToList", NULL, 0)));
                                (void)loop_80;
                                alg_root(&loop_80, 1);
                                for (int32_t at_80 = 0; at_80 < alg_iterable_count(loop_80); at_80++) {
                                    alg_safe_point();
                                    int32_t rt_1399 = alg_root_top;
                                    Value v_name = alg_iterable_at(loop_80, at_80);
                                    (void)v_name;
                                    alg_root(&v_name, 1);
                                    (void)(alg_hold((q_1 = alg_hold(v_found), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(v_name))}, 1))));
                                    alg_root_top = rt_1399;
                                }
                                alg_root_top = rt_1398;
                            }
                        }
                        alg_hold_top = rh_1397;
                        alg_root_top = rt_1396;
                    }
                }
                alg_hold_top = rh_1395;
                alg_root_top = rt_1394;
            }
            alg_root_top = rt_1393;
        }
        alg_root_top = rt_1392;
    }
    alg_hold_top = rh_1391;
    Value ret_81 = v_found;
    alg_root_top = rt_base;
    return ret_81;
    alg_hold_top = rh_1391;
    Value ret_82 = alg_nil();
    alg_root_top = rt_base;
    return ret_82;
}

static Value m_typechecker_claiminferred_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1400 = alg_hold_top;
    Value v_hidden = alg_nil();
    (void)v_hidden;
    alg_root(&v_hidden, 1);
    alg_hold_top = rh_1400;
    Value v_shown = alg_nil();
    (void)v_shown;
    alg_root(&v_shown, 1);
    alg_hold_top = rh_1400;
    (void)((v_hidden = alg_hold(alg_set())));
    alg_hold_top = rh_1400;
    {
        int32_t rt_1401 = alg_root_top;
        Value loop_83 = alg_iterable(alg_hold(alg_property(v_thestmt, "PrivateNames")));
        (void)loop_83;
        alg_root(&loop_83, 1);
        for (int32_t at_83 = 0; at_83 < alg_iterable_count(loop_83); at_83++) {
            alg_safe_point();
            int32_t rt_1402 = alg_root_top;
            Value v_thename = alg_iterable_at(loop_83, at_83);
            (void)v_thename;
            alg_root(&v_thename, 1);
            (void)(alg_hold((q_0 = alg_hold(v_hidden), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_thename}, 1))}, 1))));
            alg_root_top = rt_1402;
        }
        alg_root_top = rt_1401;
    }
    alg_hold_top = rh_1400;
    (void)((v_shown = alg_hold(alg_map())));
    alg_hold_top = rh_1400;
    {
        int32_t rt_1403 = alg_root_top;
        Value loop_84 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
        (void)loop_84;
        alg_root(&loop_84, 1);
        for (int32_t at_84 = 0; at_84 < alg_iterable_count(loop_84); at_84++) {
            alg_safe_point();
            int32_t rt_1404 = alg_root_top;
            Value v_inner = alg_iterable_at(loop_84, at_84);
            (void)v_inner;
            alg_root(&v_inner, 1);
            if (alg_truthy(alg_hold((or_19 = alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_inner}, 1)), alg_literal("VarStmt"))), !alg_truthy(or_19) ? or_19 : alg_hold(alg_equal(alg_hold(alg_property(v_inner, "TypeName")), alg_literal(""))))))) {
                {
                    int32_t rt_1405 = alg_root_top;
                    int32_t rh_1406 = alg_hold_top;
                    Value v_named = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_inner, "Name")), "Lexeme"))));
                    (void)v_named;
                    alg_root(&v_named, 1);
                    alg_hold_top = rh_1406;
                    Value v_found = alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_1, "GetType", (Value[]){v_named}, 1)));
                    (void)v_found;
                    alg_root(&v_found, 1);
                    alg_hold_top = rh_1406;
                    if (alg_truthy(alg_hold((or_20 = alg_hold(alg_not_equal(v_found, alg_literal(""))), !alg_truthy(or_20) ? or_20 : alg_hold(alg_not(alg_hold((q_2 = alg_hold(v_hidden), alg_invoke(q_2, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_named}, 1))}, 1))))))))) {
                        (void)(alg_hold(alg_invoke(v_shown, "Put", (Value[]){v_named, v_found}, 2)));
                    }
                    alg_hold_top = rh_1406;
                    alg_root_top = rt_1405;
                }
            }
            alg_root_top = rt_1404;
        }
        alg_root_top = rt_1403;
    }
    alg_hold_top = rh_1400;
    (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "ExportedInferred")), q_4 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1)), alg_invoke(q_3, "Put", (Value[]){q_4, v_shown}, 2))));
    alg_hold_top = rh_1400;
    Value ret_85 = alg_nil();
    alg_root_top = rt_base;
    return ret_85;
}

static Value m_typechecker_adoptinferred_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_unit = alg_widen(args[0], "String");
    (void)v_unit;
    alg_root(&v_unit, 1);
    int32_t rh_1407 = alg_hold_top;
    Value v_theirs = alg_nil();
    (void)v_theirs;
    alg_root(&v_theirs, 1);
    alg_hold_top = rh_1407;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "ExportedInferred"), "Contains", (Value[]){v_unit}, 1)))))) {
        Value ret_86 = alg_nil();
        alg_root_top = rt_base;
        return ret_86;
    }
    alg_hold_top = rh_1407;
    (void)((v_theirs = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "ExportedInferred"), "Get", (Value[]){v_unit}, 1), ALG_KIND_MAP, "Map"))));
    alg_hold_top = rh_1407;
    {
        int32_t rt_1408 = alg_root_top;
        Value loop_87 = alg_iterable(alg_hold(alg_invoke(v_theirs, "Keys", NULL, 0)));
        (void)loop_87;
        alg_root(&loop_87, 1);
        for (int32_t at_87 = 0; at_87 < alg_iterable_count(loop_87); at_87++) {
            alg_safe_point();
            int32_t rt_1409 = alg_root_top;
            Value v_named = alg_iterable_at(loop_87, at_87);
            (void)v_named;
            alg_root(&v_named, 1);
            (void)(alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), q_1 = alg_hold(alg_str(v_named)), alg_invoke(q_0, "SetType", (Value[]){q_1, alg_hold(alg_str(alg_hold(alg_invoke(v_theirs, "Get", (Value[]){v_named}, 1))))}, 2))));
            alg_root_top = rt_1409;
        }
        alg_root_top = rt_1408;
    }
    alg_hold_top = rh_1407;
    Value ret_88 = alg_nil();
    alg_root_top = rt_base;
    return ret_88;
}

static Value m_typechecker_unreachablesubprogram_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1410 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1410;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))));
    alg_hold_top = rh_1410;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Subprograms"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_89 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_89;
    }
    alg_hold_top = rh_1410;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "VisibleSubprograms"), "Contains", (Value[]){v_folded}, 1)))) {
        Value ret_90 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_90;
    }
    alg_hold_top = rh_1410;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_0, "Contains", (Value[]){v_folded}, 1))))) {
        Value ret_91 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_91;
    }
    alg_hold_top = rh_1410;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "InScope", (Value[]){v_name}, 1)))) {
        Value ret_92 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_92;
    }
    alg_hold_top = rh_1410;
    Value ret_93 = alg_bool(true);
    alg_root_top = rt_base;
    return ret_93;
    alg_hold_top = rh_1410;
    Value ret_94 = alg_nil();
    alg_root_top = rt_base;
    return ret_94;
}

static Value m_typechecker_maptype_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30, q_31, q_32, q_33, q_34, q_35, q_36, q_37, q_38, q_39, q_40, q_41, q_42, q_43, q_44, q_45, q_46, q_47, q_48, q_49, q_50, q_51, q_52, q_53, q_54, q_55, q_56, q_57, q_58, q_59, q_60, q_61, q_62, q_63;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1411 = alg_hold_top;
    Value v_kind = alg_nil();
    (void)v_kind;
    alg_root(&v_kind, 1);
    alg_hold_top = rh_1411;
    (void)((v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1))));
    alg_hold_top = rh_1411;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ClassStmt"))))) {
        {
            int32_t rh_1412 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "PrivateMembers")), q_1 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_property(v_thestmt, "PrivateMembers"))}, 2))));
            alg_hold_top = rh_1412;
            (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "PropertyMembers")), q_3 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_invoke(v_this, "PropertiesOf", (Value[]){v_thestmt}, 1))}, 2))));
            alg_hold_top = rh_1412;
            (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "Members")), q_5 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_4, "Put", (Value[]){q_5, alg_hold(alg_invoke(v_this, "MembersOf", (Value[]){v_thestmt}, 1))}, 2))));
            alg_hold_top = rh_1412;
            (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Lookup")), q_7 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_6, "SetType", (Value[]){q_7, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
            alg_hold_top = rh_1412;
            (void)(alg_hold((q_8 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_8, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_hold_top = rh_1412;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Superclass")), alg_nil())))) {
                (void)(alg_hold((q_9 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), q_10 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_9, "Put", (Value[]){q_10, alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Superclass")), "Name")), "Lexeme"))}, 2))));
            }
            alg_hold_top = rh_1412;
            {
                int32_t rt_1413 = alg_root_top;
                Value loop_95 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
                (void)loop_95;
                alg_root(&loop_95, 1);
                for (int32_t at_95 = 0; at_95 < alg_iterable_count(loop_95); at_95++) {
                    alg_safe_point();
                    int32_t rt_1414 = alg_root_top;
                    Value v_field = alg_iterable_at(loop_95, at_95);
                    (void)v_field;
                    alg_root(&v_field, 1);
                    {
                        int32_t rh_1415 = alg_hold_top;
                        (void)(alg_hold((q_12 = alg_hold(alg_property(v_this, "Lookup")), q_13 = alg_hold((q_11 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_11, alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme"))))), alg_invoke(q_12, "SetType", (Value[]){q_13, alg_hold(alg_property(v_field, "TypeName"))}, 2))));
                        alg_hold_top = rh_1415;
                        (void)(alg_hold((q_14 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_15 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme")))), alg_invoke(q_14, "SetType", (Value[]){q_15, alg_hold(alg_property(v_field, "Generic"))}, 2))));
                        alg_hold_top = rh_1415;
                    }
                    alg_root_top = rt_1414;
                }
                alg_root_top = rt_1413;
            }
            alg_hold_top = rh_1412;
            {
                int32_t rt_1416 = alg_root_top;
                Value loop_96 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
                (void)loop_96;
                alg_root(&loop_96, 1);
                for (int32_t at_96 = 0; at_96 < alg_iterable_count(loop_96); at_96++) {
                    alg_safe_point();
                    int32_t rt_1417 = alg_root_top;
                    Value v_method = alg_iterable_at(loop_96, at_96);
                    (void)v_method;
                    alg_root(&v_method, 1);
                    (void)(alg_hold((q_17 = alg_hold(alg_property(v_this, "Lookup")), q_18 = alg_hold((q_16 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_16, alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))))), alg_invoke(q_17, "SetType", (Value[]){q_18, alg_hold(alg_property(v_method, "ReturnType"))}, 2))));
                    alg_root_top = rt_1417;
                }
                alg_root_top = rt_1416;
            }
            alg_hold_top = rh_1412;
        }
    }
    alg_hold_top = rh_1411;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ObjectStmt"))))) {
        {
            int32_t rh_1418 = alg_hold_top;
            (void)(alg_hold((q_19 = alg_hold(alg_property(v_this, "PrivateMembers")), q_20 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_19, "Put", (Value[]){q_20, alg_hold(alg_property(v_thestmt, "PrivateMembers"))}, 2))));
            alg_hold_top = rh_1418;
            (void)(alg_hold((q_21 = alg_hold(alg_property(v_this, "Members")), q_22 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_21, "Put", (Value[]){q_22, alg_hold(alg_invoke(v_this, "MembersOf", (Value[]){v_thestmt}, 1))}, 2))));
            alg_hold_top = rh_1418;
            (void)(alg_hold((q_23 = alg_hold(alg_property(v_this, "Lookup")), q_24 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_23, "SetType", (Value[]){q_24, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
            alg_hold_top = rh_1418;
            (void)(alg_hold((q_25 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_25, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_hold_top = rh_1418;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Superclass")), alg_nil())))) {
                (void)(alg_hold((q_26 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), q_27 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_26, "Put", (Value[]){q_27, alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Superclass")), "Name")), "Lexeme"))}, 2))));
            }
            alg_hold_top = rh_1418;
            {
                int32_t rt_1419 = alg_root_top;
                Value loop_97 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
                (void)loop_97;
                alg_root(&loop_97, 1);
                for (int32_t at_97 = 0; at_97 < alg_iterable_count(loop_97); at_97++) {
                    alg_safe_point();
                    int32_t rt_1420 = alg_root_top;
                    Value v_thefield = alg_iterable_at(loop_97, at_97);
                    (void)v_thefield;
                    alg_root(&v_thefield, 1);
                    {
                        int32_t rh_1421 = alg_hold_top;
                        (void)(alg_hold((q_29 = alg_hold(alg_property(v_this, "Lookup")), q_30 = alg_hold((q_28 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_28, alg_hold(alg_property(alg_hold(alg_property(v_thefield, "Name")), "Lexeme"))))), alg_invoke(q_29, "SetType", (Value[]){q_30, alg_hold(alg_property(v_thefield, "TypeName"))}, 2))));
                        alg_hold_top = rh_1421;
                        (void)(alg_hold((q_31 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_32 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thefield, "Name")), "Lexeme")))), alg_invoke(q_31, "SetType", (Value[]){q_32, alg_hold(alg_property(v_thefield, "Generic"))}, 2))));
                        alg_hold_top = rh_1421;
                    }
                    alg_root_top = rt_1420;
                }
                alg_root_top = rt_1419;
            }
            alg_hold_top = rh_1418;
            {
                int32_t rt_1422 = alg_root_top;
                Value loop_98 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
                (void)loop_98;
                alg_root(&loop_98, 1);
                for (int32_t at_98 = 0; at_98 < alg_iterable_count(loop_98); at_98++) {
                    alg_safe_point();
                    int32_t rt_1423 = alg_root_top;
                    Value v_themethod = alg_iterable_at(loop_98, at_98);
                    (void)v_themethod;
                    alg_root(&v_themethod, 1);
                    (void)(alg_hold((q_34 = alg_hold(alg_property(v_this, "Lookup")), q_35 = alg_hold((q_33 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_33, alg_hold(alg_property(alg_hold(alg_property(v_themethod, "Name")), "Lexeme"))))), alg_invoke(q_34, "SetType", (Value[]){q_35, alg_hold(alg_property(v_themethod, "ReturnType"))}, 2))));
                    alg_root_top = rt_1423;
                }
                alg_root_top = rt_1422;
            }
            alg_hold_top = rh_1418;
        }
    }
    alg_hold_top = rh_1411;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("FunctionStmt"))))) {
        {
            int32_t rt_1424 = alg_root_top;
            int32_t rh_1425 = alg_hold_top;
            Value v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1));
            (void)v_folded;
            alg_root(&v_folded, 1);
            alg_hold_top = rh_1425;
            Value v_signature = alg_hold((q_36 = alg_hold(alg_add(v_folded, alg_char_value(47))), alg_add(q_36, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length")))))));
            (void)v_signature;
            alg_root(&v_signature, 1);
            alg_hold_top = rh_1425;
            {
                int32_t rt_1426 = alg_root_top;
                Value loop_99 = alg_iterable(alg_hold(alg_property(v_thestmt, "ParamTypes")));
                (void)loop_99;
                alg_root(&loop_99, 1);
                for (int32_t at_99 = 0; at_99 < alg_iterable_count(loop_99); at_99++) {
                    alg_safe_point();
                    int32_t rt_1427 = alg_root_top;
                    Value v_paramtype = alg_iterable_at(loop_99, at_99);
                    (void)v_paramtype;
                    alg_root(&v_paramtype, 1);
                    (void)((v_signature = alg_hold((q_37 = alg_hold(alg_add(v_signature, alg_char_value(47))), alg_add(q_37, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_paramtype))}, 1)))))));
                    alg_root_top = rt_1427;
                }
                alg_root_top = rt_1426;
            }
            alg_hold_top = rh_1425;
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Signatures"), "Contains", (Value[]){v_signature}, 1)))))) {
                {
                    int32_t rt_1428 = alg_root_top;
                    int32_t rh_1429 = alg_hold_top;
                    (void)(alg_hold(alg_invoke(alg_property(v_this, "Signatures"), "Add", (Value[]){v_signature}, 1)));
                    alg_hold_top = rh_1429;
                    Value v_seen = alg_int(0);
                    (void)v_seen;
                    alg_root(&v_seen, 1);
                    alg_hold_top = rh_1429;
                    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Overloads"), "Contains", (Value[]){v_folded}, 1)))) {
                        (void)((v_seen = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Overloads"), "Get", (Value[]){v_folded}, 1), ALG_KIND_INTEGER, "Integer"))));
                    }
                    alg_hold_top = rh_1429;
                    (void)(alg_hold((q_38 = alg_hold(alg_property(v_this, "Overloads")), q_39 = alg_hold(v_folded), alg_invoke(q_38, "Put", (Value[]){q_39, alg_hold(alg_add(v_seen, alg_int(1)))}, 2))));
                    alg_hold_top = rh_1429;
                    (void)(alg_hold(alg_invoke(v_this, "RecordArity", (Value[]){v_thestmt, v_folded}, 2)));
                    alg_hold_top = rh_1429;
                    alg_root_top = rt_1428;
                }
            }
            alg_hold_top = rh_1425;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Literal")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(alg_property(v_this, "Subprograms"), "Add", (Value[]){v_folded}, 1)));
            }
            alg_hold_top = rh_1425;
            (void)(alg_hold((q_40 = alg_hold(alg_property(v_this, "Lookup")), q_41 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_40, "SetType", (Value[]){q_41, alg_hold(alg_property(v_thestmt, "ReturnType"))}, 2))));
            alg_hold_top = rh_1425;
            (void)(alg_hold((q_42 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_43 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_42, "SetType", (Value[]){q_43, alg_hold(alg_property(v_thestmt, "ReturnGeneric"))}, 2))));
            alg_hold_top = rh_1425;
            alg_root_top = rt_1424;
        }
    }
    alg_hold_top = rh_1411;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SubrangeStmt"))))) {
        (void)(alg_hold((q_44 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_44, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
    }
    alg_hold_top = rh_1411;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("EnumStmt"))))) {
        {
            int32_t rh_1430 = alg_hold_top;
            (void)(alg_hold((q_45 = alg_hold(alg_property(v_this, "Lookup")), q_46 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_45, "SetType", (Value[]){q_46, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
            alg_hold_top = rh_1430;
            (void)(alg_hold((q_47 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_47, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_hold_top = rh_1430;
            {
                int32_t rt_1431 = alg_root_top;
                Value loop_100 = alg_iterable(alg_hold(alg_property(v_thestmt, "Members")));
                (void)loop_100;
                alg_root(&loop_100, 1);
                for (int32_t at_100 = 0; at_100 < alg_iterable_count(loop_100); at_100++) {
                    alg_safe_point();
                    int32_t rt_1432 = alg_root_top;
                    Value v_member = alg_iterable_at(loop_100, at_100);
                    (void)v_member;
                    alg_root(&v_member, 1);
                    {
                        int32_t rh_1433 = alg_hold_top;
                        (void)(alg_hold((q_48 = alg_hold(alg_property(v_this, "Lookup")), q_49 = alg_hold(alg_property(v_member, "Lexeme")), alg_invoke(q_48, "SetType", (Value[]){q_49, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
                        alg_hold_top = rh_1433;
                        (void)(alg_hold((q_51 = alg_hold(alg_property(v_this, "Lookup")), q_52 = alg_hold((q_50 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_50, alg_hold(alg_property(v_member, "Lexeme"))))), alg_invoke(q_51, "SetType", (Value[]){q_52, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
                        alg_hold_top = rh_1433;
                    }
                    alg_root_top = rt_1432;
                }
                alg_root_top = rt_1431;
            }
            alg_hold_top = rh_1430;
        }
    }
    alg_hold_top = rh_1411;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarStmt"))))) {
        {
            int32_t rh_1434 = alg_hold_top;
            (void)(alg_hold((q_53 = alg_hold(alg_property(v_this, "Lookup")), q_54 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_53, "SetType", (Value[]){q_54, alg_hold(alg_property(v_thestmt, "TypeName"))}, 2))));
            alg_hold_top = rh_1434;
            (void)(alg_hold((q_55 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_56 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_55, "SetType", (Value[]){q_56, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
            alg_hold_top = rh_1434;
        }
    }
    alg_hold_top = rh_1411;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarGroupStmt"))))) {
        {
            int32_t rt_1435 = alg_root_top;
            Value loop_101 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
            (void)loop_101;
            alg_root(&loop_101, 1);
            for (int32_t at_101 = 0; at_101 < alg_iterable_count(loop_101); at_101++) {
                alg_safe_point();
                int32_t rt_1436 = alg_root_top;
                Value v_thename = alg_iterable_at(loop_101, at_101);
                (void)v_thename;
                alg_root(&v_thename, 1);
                {
                    int32_t rh_1437 = alg_hold_top;
                    (void)(alg_hold((q_57 = alg_hold(alg_property(v_this, "Lookup")), q_58 = alg_hold(alg_property(v_thename, "Lexeme")), alg_invoke(q_57, "SetType", (Value[]){q_58, alg_hold(alg_property(v_thestmt, "TypeName"))}, 2))));
                    alg_hold_top = rh_1437;
                    (void)(alg_hold((q_59 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_60 = alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme")))), alg_invoke(q_59, "SetType", (Value[]){q_60, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
                    alg_hold_top = rh_1437;
                }
                alg_root_top = rt_1436;
            }
            alg_root_top = rt_1435;
        }
    }
    alg_hold_top = rh_1411;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ModuleStmt"))))) {
        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))) {
            {
                int32_t rt_1438 = alg_root_top;
                int32_t rh_1439 = alg_hold_top;
                Value v_hidden = alg_hold(alg_set());
                (void)v_hidden;
                alg_root(&v_hidden, 1);
                alg_hold_top = rh_1439;
                {
                    int32_t rt_1440 = alg_root_top;
                    Value loop_102 = alg_iterable(alg_hold(alg_property(v_thestmt, "PrivateNames")));
                    (void)loop_102;
                    alg_root(&loop_102, 1);
                    for (int32_t at_102 = 0; at_102 < alg_iterable_count(loop_102); at_102++) {
                        alg_safe_point();
                        int32_t rt_1441 = alg_root_top;
                        Value v_thename = alg_iterable_at(loop_102, at_102);
                        (void)v_thename;
                        alg_root(&v_thename, 1);
                        (void)(alg_hold((q_61 = alg_hold(v_hidden), alg_invoke(q_61, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_thename}, 1))}, 1))));
                        alg_root_top = rt_1441;
                    }
                    alg_root_top = rt_1440;
                }
                alg_hold_top = rh_1439;
                Value v_shown = alg_hold(alg_set());
                (void)v_shown;
                alg_root(&v_shown, 1);
                alg_hold_top = rh_1439;
                {
                    int32_t rt_1442 = alg_root_top;
                    Value loop_103 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                    (void)loop_103;
                    alg_root(&loop_103, 1);
                    for (int32_t at_103 = 0; at_103 < alg_iterable_count(loop_103); at_103++) {
                        alg_safe_point();
                        int32_t rt_1443 = alg_root_top;
                        Value v_inner = alg_iterable_at(loop_103, at_103);
                        (void)v_inner;
                        alg_root(&v_inner, 1);
                        if (alg_truthy(alg_hold((or_21 = alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_inner}, 1)), alg_literal("FunctionStmt"))), !alg_truthy(or_21) ? or_21 : alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_inner, "Name")), "Literal")), alg_nil())))))) {
                            {
                                int32_t rt_1444 = alg_root_top;
                                int32_t rh_1445 = alg_hold_top;
                                Value v_named = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_inner, "Name")), "Lexeme"))))}, 1));
                                (void)v_named;
                                alg_root(&v_named, 1);
                                alg_hold_top = rh_1445;
                                if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_hidden, "Contains", (Value[]){v_named}, 1)))))) {
                                    (void)(alg_hold(alg_invoke(v_shown, "Add", (Value[]){v_named}, 1)));
                                }
                                alg_hold_top = rh_1445;
                                alg_root_top = rt_1444;
                            }
                        }
                        alg_root_top = rt_1443;
                    }
                    alg_root_top = rt_1442;
                }
                alg_hold_top = rh_1439;
                (void)(alg_hold((q_62 = alg_hold(alg_property(v_this, "PublicSubprograms")), q_63 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1)), alg_invoke(q_62, "Put", (Value[]){q_63, v_shown}, 2))));
                alg_hold_top = rh_1439;
                {
                    int32_t rt_1446 = alg_root_top;
                    Value loop_104 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                    (void)loop_104;
                    alg_root(&loop_104, 1);
                    for (int32_t at_104 = 0; at_104 < alg_iterable_count(loop_104); at_104++) {
                        alg_safe_point();
                        int32_t rt_1447 = alg_root_top;
                        Value v_thestatement = alg_iterable_at(loop_104, at_104);
                        (void)v_thestatement;
                        alg_root(&v_thestatement, 1);
                        (void)(alg_hold(alg_invoke(v_this, "MapType", (Value[]){v_thestatement}, 1)));
                        alg_root_top = rt_1447;
                    }
                    alg_root_top = rt_1446;
                }
                alg_hold_top = rh_1439;
                alg_root_top = rt_1438;
            }
        }
    }
    alg_hold_top = rh_1411;
    Value ret_105 = alg_nil();
    alg_root_top = rt_base;
    return ret_105;
}

static Value m_typechecker_check_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1448 = alg_hold_top;
    Value v_kind = alg_nil();
    (void)v_kind;
    alg_root(&v_kind, 1);
    alg_hold_top = rh_1448;
    (void)((v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1))));
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarStmt"))))) {
        {
            int32_t rh_1449 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Lookup")), q_1 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_0, "SetType", (Value[]){q_1, alg_hold(alg_property(v_thestmt, "TypeName"))}, 2))));
            alg_hold_top = rh_1449;
            (void)(alg_hold((q_2 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_3 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_2, "SetType", (Value[]){q_3, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
            alg_hold_top = rh_1449;
            if (alg_truthy(alg_hold((or_22 = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())), !alg_truthy(or_22) ? or_22 : alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal(""))))))) {
                (void)(alg_hold((q_4 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), q_5 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_4, "SetType", (Value[]){q_5, alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1))}, 2))));
            }
            alg_hold_top = rh_1449;
            (void)(alg_hold((q_6 = alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "Generic")))), q_7 = alg_hold(alg_property(v_thestmt, "Initializer")), alg_invoke(v_this, "CheckLiteral", (Value[]){q_6, q_7, alg_hold(alg_property(v_thestmt, "Name"))}, 3))));
            alg_hold_top = rh_1449;
            if (alg_truthy(alg_hold((or_23 = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())), !alg_truthy(or_23) ? or_23 : alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal(""))))))) {
                {
                    int32_t rt_1450 = alg_root_top;
                    int32_t rh_1451 = alg_hold_top;
                    Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1));
                    (void)v_actual;
                    alg_root(&v_actual, 1);
                    alg_hold_top = rh_1451;
                    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal("Any"))))) {
                        if (alg_truthy(alg_hold((or_25 = alg_hold((or_24 = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_24) ? or_24 : alg_hold(alg_equal(v_actual, alg_literal("Any"))))), alg_truthy(or_25) ? or_25 : alg_hold(alg_not(alg_hold((q_8 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Assignable", (Value[]){q_8, v_actual}, 2))))))))) {
                            alg_raise(alg_hold((q_9 = alg_hold(alg_property(v_thestmt, "Name")), q_10 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Mismatch", (Value[]){q_9, q_10, v_actual}, 3))));
                        }
                    }
                    alg_hold_top = rh_1451;
                    (void)(alg_hold(alg_set_property(v_thestmt, "Actual", v_actual)));
                    alg_hold_top = rh_1451;
                    alg_root_top = rt_1450;
                }
            }
            alg_hold_top = rh_1449;
            Value ret_106 = alg_nil();
            alg_root_top = rt_base;
            return ret_106;
            alg_hold_top = rh_1449;
        }
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarGroupStmt"))))) {
        {
            int32_t rh_1452 = alg_hold_top;
            {
                int32_t rt_1453 = alg_root_top;
                Value loop_107 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                (void)loop_107;
                alg_root(&loop_107, 1);
                for (int32_t at_107 = 0; at_107 < alg_iterable_count(loop_107); at_107++) {
                    alg_safe_point();
                    int32_t rt_1454 = alg_root_top;
                    Value v_thename = alg_iterable_at(loop_107, at_107);
                    (void)v_thename;
                    alg_root(&v_thename, 1);
                    {
                        int32_t rh_1455 = alg_hold_top;
                        (void)(alg_hold((q_11 = alg_hold(alg_property(v_this, "Lookup")), q_12 = alg_hold(alg_property(v_thename, "Lexeme")), alg_invoke(q_11, "SetType", (Value[]){q_12, alg_hold(alg_property(v_thestmt, "TypeName"))}, 2))));
                        alg_hold_top = rh_1455;
                        (void)(alg_hold((q_13 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_14 = alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme")))), alg_invoke(q_13, "SetType", (Value[]){q_14, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
                        alg_hold_top = rh_1455;
                    }
                    alg_root_top = rt_1454;
                }
                alg_root_top = rt_1453;
            }
            alg_hold_top = rh_1452;
            if (alg_truthy(alg_hold((or_26 = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())), !alg_truthy(or_26) ? or_26 : alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal(""))))))) {
                {
                    int32_t rt_1456 = alg_root_top;
                    int32_t rh_1457 = alg_hold_top;
                    Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1));
                    (void)v_actual;
                    alg_root(&v_actual, 1);
                    alg_hold_top = rh_1457;
                    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal("Any"))))) {
                        if (alg_truthy(alg_hold((or_28 = alg_hold((or_27 = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_27) ? or_27 : alg_hold(alg_equal(v_actual, alg_literal("Any"))))), alg_truthy(or_28) ? or_28 : alg_hold(alg_not(alg_hold((q_15 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Assignable", (Value[]){q_15, v_actual}, 2))))))))) {
                            alg_raise(alg_hold((q_16 = alg_hold(alg_subscript_get(alg_hold(alg_property(v_thestmt, "Names")), alg_int(0))), q_17 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Mismatch", (Value[]){q_16, q_17, v_actual}, 3))));
                        }
                    }
                    alg_hold_top = rh_1457;
                    (void)(alg_hold(alg_set_property(v_thestmt, "Actual", v_actual)));
                    alg_hold_top = rh_1457;
                    alg_root_top = rt_1456;
                }
            }
            alg_hold_top = rh_1452;
            Value ret_108 = alg_nil();
            alg_root_top = rt_base;
            return ret_108;
            alg_hold_top = rh_1452;
        }
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ExpressionStmt"))))) {
        {
            int32_t rh_1458 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Expression"))}, 1)));
            alg_hold_top = rh_1458;
            Value ret_109 = alg_nil();
            alg_root_top = rt_base;
            return ret_109;
            alg_hold_top = rh_1458;
        }
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("BlockStmt"))))) {
        {
            int32_t rh_1459 = alg_hold_top;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1459;
            {
                int32_t rt_1460 = alg_root_top;
                Value loop_110 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                (void)loop_110;
                alg_root(&loop_110, 1);
                for (int32_t at_110 = 0; at_110 < alg_iterable_count(loop_110); at_110++) {
                    alg_safe_point();
                    int32_t rt_1461 = alg_root_top;
                    Value v_statement = alg_iterable_at(loop_110, at_110);
                    (void)v_statement;
                    alg_root(&v_statement, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_statement}, 1)));
                    alg_root_top = rt_1461;
                }
                alg_root_top = rt_1460;
            }
            alg_hold_top = rh_1459;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1459;
            Value ret_111 = alg_nil();
            alg_root_top = rt_base;
            return ret_111;
            alg_hold_top = rh_1459;
        }
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("IfStmt"))))) {
        {
            int32_t rh_1462 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Condition"))}, 1)));
            alg_hold_top = rh_1462;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "ThenBranch"))}, 1)));
            alg_hold_top = rh_1462;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "ElseBranch")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "ElseBranch"))}, 1)));
            }
            alg_hold_top = rh_1462;
            Value ret_112 = alg_nil();
            alg_root_top = rt_base;
            return ret_112;
            alg_hold_top = rh_1462;
        }
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ForInStmt"))))) {
        {
            int32_t rt_1463 = alg_root_top;
            int32_t rh_1464 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Iterable"))}, 1)));
            alg_hold_top = rh_1464;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1464;
            Value v_element = alg_literal("");
            (void)v_element;
            alg_root(&v_element, 1);
            alg_hold_top = rh_1464;
            if (alg_truthy(alg_is(alg_hold(alg_property(v_thestmt, "Iterable")), "VariableExpr"))) {
                (void)((v_element = alg_hold((q_18 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), alg_invoke(q_18, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Iterable")), "Name")), "Lexeme"))))}, 1)))));
            }
            alg_hold_top = rh_1464;
            (void)(alg_hold((q_19 = alg_hold(alg_property(v_this, "Lookup")), q_20 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_19, "SetType", (Value[]){q_20, v_element}, 2))));
            alg_hold_top = rh_1464;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
            alg_hold_top = rh_1464;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1464;
            Value ret_113 = alg_nil();
            alg_root_top = rt_base;
            return ret_113;
            alg_hold_top = rh_1464;
            alg_root_top = rt_1463;
        }
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("WhileStmt"))))) {
        {
            int32_t rh_1465 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Condition"))}, 1)));
            alg_hold_top = rh_1465;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
            alg_hold_top = rh_1465;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Increment")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Increment"))}, 1)));
            }
            alg_hold_top = rh_1465;
            Value ret_114 = alg_nil();
            alg_root_top = rt_base;
            return ret_114;
            alg_hold_top = rh_1465;
        }
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("LabelStmt"))))) {
        {
            int32_t rh_1466 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "Inner"))}, 1)));
            alg_hold_top = rh_1466;
            Value ret_115 = alg_nil();
            alg_root_top = rt_base;
            return ret_115;
            alg_hold_top = rh_1466;
        }
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ReturnStmt"))))) {
        {
            int32_t rh_1467 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Value")), alg_nil())))) {
                {
                    int32_t rt_1468 = alg_root_top;
                    int32_t rh_1469 = alg_hold_top;
                    Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Value"))}, 1));
                    (void)v_actual;
                    alg_root(&v_actual, 1);
                    alg_hold_top = rh_1469;
                    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){alg_property(v_this, "CurrentReturn"), v_actual}, 2)))))) {
                        alg_raise(alg_hold((q_21 = alg_hold(alg_property(v_thestmt, "Keyword")), q_22 = alg_hold(alg_property(v_this, "CurrentReturn")), alg_invoke(v_this, "Mismatch", (Value[]){q_21, q_22, v_actual}, 3))));
                    }
                    alg_hold_top = rh_1469;
                    alg_root_top = rt_1468;
                }
            }
            alg_hold_top = rh_1467;
            Value ret_116 = alg_nil();
            alg_root_top = rt_base;
            return ret_116;
            alg_hold_top = rh_1467;
        }
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("TryStmt"))))) {
        {
            int32_t rt_1470 = alg_root_top;
            int32_t rh_1471 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "TryBlock"))}, 1)));
            alg_hold_top = rh_1471;
            Value v_keys = alg_hold(alg_invoke(alg_hold(alg_property(v_thestmt, "Handlers")), "Keys", NULL, 0));
            (void)v_keys;
            alg_root(&v_keys, 1);
            alg_hold_top = rh_1471;
            {
                int32_t rt_1472 = alg_root_top;
                Value loop_117 = alg_iterable(v_keys);
                (void)loop_117;
                alg_root(&loop_117, 1);
                for (int32_t at_117 = 0; at_117 < alg_iterable_count(loop_117); at_117++) {
                    alg_safe_point();
                    int32_t rt_1473 = alg_root_top;
                    Value v_key = alg_iterable_at(loop_117, at_117);
                    (void)v_key;
                    alg_root(&v_key, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(alg_hold((q_23 = alg_hold(alg_property(v_thestmt, "Handlers")), alg_invoke(q_23, "Get", (Value[]){v_key}, 1))), "Body"))}, 1)));
                    alg_root_top = rt_1473;
                }
                alg_root_top = rt_1472;
            }
            alg_hold_top = rh_1471;
            Value ret_118 = alg_nil();
            alg_root_top = rt_base;
            return ret_118;
            alg_hold_top = rh_1471;
            alg_root_top = rt_1470;
        }
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("BreakStmt"))))) {
        Value ret_119 = alg_nil();
        alg_root_top = rt_base;
        return ret_119;
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ModuleStmt"))))) {
        {
            int32_t rt_1474 = alg_root_top;
            int32_t rh_1475 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))) {
                {
                    int32_t rh_1476 = alg_hold_top;
                    (void)(alg_hold(alg_invoke(v_this, "AdoptInferred", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1))}, 1)));
                    alg_hold_top = rh_1476;
                    Value ret_120 = alg_nil();
                    alg_root_top = rt_base;
                    return ret_120;
                    alg_hold_top = rh_1476;
                }
            }
            alg_hold_top = rh_1475;
            Value v_enclosingfloor = alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginUnitScope", NULL, 0));
            (void)v_enclosingfloor;
            alg_root(&v_enclosingfloor, 1);
            alg_hold_top = rh_1475;
            {
                int32_t rt_1477 = alg_root_top;
                Value loop_121 = alg_iterable(alg_property(v_this, "BuiltinTypes"));
                (void)loop_121;
                alg_root(&loop_121, 1);
                for (int32_t at_121 = 0; at_121 < alg_iterable_count(loop_121); at_121++) {
                    alg_safe_point();
                    int32_t rt_1478 = alg_root_top;
                    Value v_name = alg_iterable_at(loop_121, at_121);
                    (void)v_name;
                    alg_root(&v_name, 1);
                    (void)(alg_hold((q_24 = alg_hold(alg_property(v_this, "Lookup")), q_25 = alg_hold(v_name), alg_invoke(q_24, "SetType", (Value[]){q_25, alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "BuiltinTypes"), "Get", (Value[]){v_name}, 1))))}, 2))));
                    alg_root_top = rt_1478;
                }
                alg_root_top = rt_1477;
            }
            alg_hold_top = rh_1475;
            {
                int32_t rt_1479 = alg_root_top;
                Value loop_122 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                (void)loop_122;
                alg_root(&loop_122, 1);
                for (int32_t at_122 = 0; at_122 < alg_iterable_count(loop_122); at_122++) {
                    alg_safe_point();
                    int32_t rt_1480 = alg_root_top;
                    Value v_thestatement = alg_iterable_at(loop_122, at_122);
                    (void)v_thestatement;
                    alg_root(&v_thestatement, 1);
                    (void)(alg_hold(alg_invoke(v_this, "MapType", (Value[]){v_thestatement}, 1)));
                    alg_root_top = rt_1480;
                }
                alg_root_top = rt_1479;
            }
            alg_hold_top = rh_1475;
            Value v_enclosingvisible = alg_property(v_this, "VisibleSubprograms");
            (void)v_enclosingvisible;
            alg_root(&v_enclosingvisible, 1);
            alg_hold_top = rh_1475;
            (void)(alg_set_property(v_this, "VisibleSubprograms", alg_hold(alg_invoke(v_this, "SubprogramsVisibleIn", (Value[]){alg_hold(alg_property(v_thestmt, "Statements"))}, 1))));
            alg_hold_top = rh_1475;
            {
                int32_t rt_1481 = alg_root_top;
                Value loop_123 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                (void)loop_123;
                alg_root(&loop_123, 1);
                for (int32_t at_123 = 0; at_123 < alg_iterable_count(loop_123); at_123++) {
                    alg_safe_point();
                    int32_t rt_1482 = alg_root_top;
                    Value v_eachstatement = alg_iterable_at(loop_123, at_123);
                    (void)v_eachstatement;
                    alg_root(&v_eachstatement, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_eachstatement}, 1)));
                    alg_root_top = rt_1482;
                }
                alg_root_top = rt_1481;
            }
            alg_hold_top = rh_1475;
            (void)(alg_set_property(v_this, "VisibleSubprograms", v_enclosingvisible));
            alg_hold_top = rh_1475;
            (void)(alg_hold(alg_invoke(v_this, "ClaimInferred", (Value[]){v_thestmt}, 1)));
            alg_hold_top = rh_1475;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndUnitScope", (Value[]){v_enclosingfloor}, 1)));
            alg_hold_top = rh_1475;
            (void)(alg_hold(alg_invoke(v_this, "AdoptInferred", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1))}, 1)));
            alg_hold_top = rh_1475;
            Value ret_124 = alg_nil();
            alg_root_top = rt_base;
            return ret_124;
            alg_hold_top = rh_1475;
            alg_root_top = rt_1474;
        }
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("RaiseStmt"))))) {
        {
            int32_t rh_1483 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Value"))}, 1)));
            alg_hold_top = rh_1483;
            Value ret_125 = alg_nil();
            alg_root_top = rt_base;
            return ret_125;
            alg_hold_top = rh_1483;
        }
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("FunctionStmt"))))) {
        {
            int32_t rh_1484 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "CheckFunction", (Value[]){v_thestmt}, 1)));
            alg_hold_top = rh_1484;
            Value ret_126 = alg_nil();
            alg_root_top = rt_base;
            return ret_126;
            alg_hold_top = rh_1484;
        }
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold((or_29 = alg_hold(alg_equal(v_kind, alg_literal("ObjectStmt"))), alg_truthy(or_29) ? or_29 : alg_hold(alg_equal(v_kind, alg_literal("ClassStmt"))))))) {
        {
            int32_t rt_1485 = alg_root_top;
            int32_t rh_1486 = alg_hold_top;
            Value v_enclosing = alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"));
            (void)v_enclosing;
            alg_root(&v_enclosing, 1);
            alg_hold_top = rh_1486;
            (void)(alg_hold((q_26 = alg_hold(alg_property(v_this, "Lookup")), alg_set_property(q_26, "CurrentClassName", alg_widen(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), "String")))));
            alg_hold_top = rh_1486;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1486;
            {
                int32_t rt_1487 = alg_root_top;
                Value loop_127 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
                (void)loop_127;
                alg_root(&loop_127, 1);
                for (int32_t at_127 = 0; at_127 < alg_iterable_count(loop_127); at_127++) {
                    alg_safe_point();
                    int32_t rt_1488 = alg_root_top;
                    Value v_field = alg_iterable_at(loop_127, at_127);
                    (void)v_field;
                    alg_root(&v_field, 1);
                    {
                        int32_t rh_1489 = alg_hold_top;
                        (void)(alg_hold((q_27 = alg_hold(alg_property(v_this, "Lookup")), q_28 = alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme")), alg_invoke(q_27, "SetType", (Value[]){q_28, alg_hold(alg_property(v_field, "TypeName"))}, 2))));
                        alg_hold_top = rh_1489;
                        (void)(alg_hold((q_29 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_30 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme")))), alg_invoke(q_29, "SetType", (Value[]){q_30, alg_hold(alg_property(v_field, "Generic"))}, 2))));
                        alg_hold_top = rh_1489;
                    }
                    alg_root_top = rt_1488;
                }
                alg_root_top = rt_1487;
            }
            alg_hold_top = rh_1486;
            {
                int32_t rt_1490 = alg_root_top;
                Value loop_128 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
                (void)loop_128;
                alg_root(&loop_128, 1);
                for (int32_t at_128 = 0; at_128 < alg_iterable_count(loop_128); at_128++) {
                    alg_safe_point();
                    int32_t rt_1491 = alg_root_top;
                    Value v_method = alg_iterable_at(loop_128, at_128);
                    (void)v_method;
                    alg_root(&v_method, 1);
                    (void)(alg_hold(alg_invoke(v_this, "CheckFunction", (Value[]){v_method}, 1)));
                    alg_root_top = rt_1491;
                }
                alg_root_top = rt_1490;
            }
            alg_hold_top = rh_1486;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1486;
            (void)(alg_hold(alg_set_property(alg_property(v_this, "Lookup"), "CurrentClassName", v_enclosing)));
            alg_hold_top = rh_1486;
            Value ret_129 = alg_nil();
            alg_root_top = rt_base;
            return ret_129;
            alg_hold_top = rh_1486;
            alg_root_top = rt_1485;
        }
    }
    alg_hold_top = rh_1448;
    Value ret_130 = alg_nil();
    alg_root_top = rt_base;
    return ret_130;
}

static Value m_typechecker_checkfunction_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thefunction = args[0];
    (void)v_thefunction;
    alg_root(&v_thefunction, 1);
    int32_t rh_1492 = alg_hold_top;
    Value v_enclosing = alg_nil();
    (void)v_enclosing;
    alg_root(&v_enclosing, 1);
    alg_hold_top = rh_1492;
    (void)((v_enclosing = alg_property(v_this, "CurrentReturn")));
    alg_hold_top = rh_1492;
    (void)(alg_set_property(v_this, "CurrentReturn", alg_hold(alg_cast_kind(alg_property(v_thefunction, "ReturnType"), ALG_KIND_STRING, "String"))));
    alg_hold_top = rh_1492;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
    alg_hold_top = rh_1492;
    {
        int32_t rt_1493 = alg_root_top;
        int32_t rh_1494 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1494;
        {
            int32_t rh_1495 = alg_hold_top;
            for (; (alg_hold_top = rh_1495, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(alg_hold(alg_property(v_thefunction, "Params")), "Length"))))))); (alg_hold_top = rh_1495, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_1496 = alg_hold_top;
                    (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Lookup")), q_4 = alg_hold(alg_property(alg_hold((q_1 = alg_hold(alg_property(v_thefunction, "Params")), alg_subscript_get(q_1, v_i))), "Lexeme")), alg_invoke(q_3, "SetType", (Value[]){q_4, alg_hold(alg_str(alg_hold((q_2 = alg_hold(alg_property(v_thefunction, "ParamTypes")), alg_subscript_get(q_2, v_i)))))}, 2))));
                    alg_hold_top = rh_1496;
                    if (alg_truthy(alg_hold((q_5 = alg_hold(v_i), alg_less(q_5, alg_hold(alg_property(alg_hold(alg_property(v_thefunction, "ParamGenerics")), "Length"))))))) {
                        (void)(alg_hold((q_8 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_9 = alg_hold(alg_str(alg_hold(alg_property(alg_hold((q_6 = alg_hold(alg_property(v_thefunction, "Params")), alg_subscript_get(q_6, v_i))), "Lexeme")))), alg_invoke(q_8, "SetType", (Value[]){q_9, alg_hold(alg_str(alg_hold((q_7 = alg_hold(alg_property(v_thefunction, "ParamGenerics")), alg_subscript_get(q_7, v_i)))))}, 2))));
                    }
                    alg_hold_top = rh_1496;
                }
            }
        }
        alg_hold_top = rh_1494;
        alg_root_top = rt_1493;
    }
    alg_hold_top = rh_1492;
    {
        int32_t rt_1497 = alg_root_top;
        Value loop_131 = alg_iterable(alg_hold(alg_property(v_thefunction, "Body")));
        (void)loop_131;
        alg_root(&loop_131, 1);
        for (int32_t at_131 = 0; at_131 < alg_iterable_count(loop_131); at_131++) {
            alg_safe_point();
            int32_t rt_1498 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_131, at_131);
            (void)v_statement;
            alg_root(&v_statement, 1);
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_statement}, 1)), alg_literal("FunctionStmt"))))) {
                (void)(alg_hold((q_10 = alg_hold(alg_property(v_this, "Lookup")), q_11 = alg_hold(alg_property(alg_hold(alg_property(v_statement, "Name")), "Lexeme")), alg_invoke(q_10, "SetType", (Value[]){q_11, alg_hold(alg_property(v_statement, "ReturnType"))}, 2))));
            }
            alg_root_top = rt_1498;
        }
        alg_root_top = rt_1497;
    }
    alg_hold_top = rh_1492;
    {
        int32_t rt_1499 = alg_root_top;
        Value loop_132 = alg_iterable(alg_hold(alg_property(v_thefunction, "Body")));
        (void)loop_132;
        alg_root(&loop_132, 1);
        for (int32_t at_132 = 0; at_132 < alg_iterable_count(loop_132); at_132++) {
            alg_safe_point();
            int32_t rt_1500 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_132, at_132);
            (void)v_statement;
            alg_root(&v_statement, 1);
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_statement}, 1)));
            alg_root_top = rt_1500;
        }
        alg_root_top = rt_1499;
    }
    alg_hold_top = rh_1492;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
    alg_hold_top = rh_1492;
    (void)(alg_set_property(v_this, "CurrentReturn", v_enclosing));
    alg_hold_top = rh_1492;
    Value ret_133 = alg_nil();
    alg_root_top = rt_base;
    return ret_133;
}

static Value m_typechecker_recordarity_2_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    Value v_folded = alg_widen(args[1], "String");
    (void)v_folded;
    alg_root(&v_folded, 1);
    int32_t rh_1501 = alg_hold_top;
    Value v_count = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"));
    (void)v_count;
    alg_root(&v_count, 1);
    alg_hold_top = rh_1501;
    Value v_gathers = alg_bool(false);
    (void)v_gathers;
    alg_root(&v_gathers, 1);
    alg_hold_top = rh_1501;
    if (alg_truthy(alg_hold(alg_greater(v_count, alg_int(0))))) {
        (void)((v_gathers = alg_hold((or_30 = alg_hold(alg_equal(alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold((q_0 = alg_hold(alg_property(v_thestmt, "ParamTypes")), alg_subscript_get(q_0, alg_hold(alg_subtract(v_count, alg_int(1))))))}, 1)), alg_literal("List"))), !alg_truthy(or_30) ? or_30 : alg_hold(alg_not_equal(alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(v_thestmt, "ParamGenerics")), alg_subscript_get(q_1, alg_hold(alg_subtract(v_count, alg_int(1)))))))), alg_literal("")))))));
    }
    alg_hold_top = rh_1501;
    if (alg_truthy(v_gathers)) {
        {
            int32_t rh_1502 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Contains", (Value[]){v_folded}, 1)))))) {
                (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Variadics")), q_3 = alg_hold(v_folded), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_list())}, 2))));
            }
            alg_hold_top = rh_1502;
            (void)(alg_hold((q_4 = alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Get", (Value[]){v_folded}, 1)), alg_invoke(q_4, "Add", (Value[]){alg_hold(alg_subtract(v_count, alg_int(1)))}, 1))));
            alg_hold_top = rh_1502;
            Value ret_134 = alg_nil();
            alg_root_top = rt_base;
            return ret_134;
            alg_hold_top = rh_1502;
        }
    }
    alg_hold_top = rh_1501;
    Value v_key = alg_hold((q_5 = alg_hold(alg_add(v_folded, alg_char_value(47))), alg_add(q_5, alg_hold(alg_str(v_count)))));
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1501;
    Value v_taken = alg_int(0);
    (void)v_taken;
    alg_root(&v_taken, 1);
    alg_hold_top = rh_1501;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Arities"), "Contains", (Value[]){v_key}, 1)))) {
        (void)((v_taken = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Arities"), "Get", (Value[]){v_key}, 1), ALG_KIND_INTEGER, "Integer"))));
    }
    alg_hold_top = rh_1501;
    (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Arities")), q_7 = alg_hold(v_key), alg_invoke(q_6, "Put", (Value[]){q_7, alg_hold(alg_add(v_taken, alg_int(1)))}, 2))));
    alg_hold_top = rh_1501;
    Value ret_135 = alg_nil();
    alg_root_top = rt_base;
    return ret_135;
}

static Value m_typechecker_candidatesfor_2_string_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_folded = alg_widen(args[0], "String");
    (void)v_folded;
    alg_root(&v_folded, 1);
    Value v_count = alg_widen(args[1], "Integer");
    (void)v_count;
    alg_root(&v_count, 1);
    int32_t rh_1503 = alg_hold_top;
    Value v_total = alg_nil();
    (void)v_total;
    alg_root(&v_total, 1);
    alg_hold_top = rh_1503;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1503;
    (void)((v_total = alg_int(0)));
    alg_hold_top = rh_1503;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(v_folded, alg_char_value(47))), alg_add(q_0, alg_hold(alg_str(v_count)))))));
    alg_hold_top = rh_1503;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Arities"), "Contains", (Value[]){v_key}, 1)))) {
        (void)((v_total = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Arities"), "Get", (Value[]){v_key}, 1), ALG_KIND_INTEGER, "Integer"))));
    }
    alg_hold_top = rh_1503;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Contains", (Value[]){v_folded}, 1)))) {
        {
            int32_t rt_1504 = alg_root_top;
            Value loop_136 = alg_iterable(alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Get", (Value[]){v_folded}, 1)));
            (void)loop_136;
            alg_root(&loop_136, 1);
            for (int32_t at_136 = 0; at_136 < alg_iterable_count(loop_136); at_136++) {
                alg_safe_point();
                int32_t rt_1505 = alg_root_top;
                Value v_fixed = alg_iterable_at(loop_136, at_136);
                (void)v_fixed;
                alg_root(&v_fixed, 1);
                if (alg_truthy(alg_hold((q_1 = alg_hold(v_count), alg_greater_equal(q_1, (alg_cast_kind(v_fixed, ALG_KIND_INTEGER, "Integer"))))))) {
                    (void)((v_total = alg_hold(alg_add(v_total, alg_int(1)))));
                }
                alg_root_top = rt_1505;
            }
            alg_root_top = rt_1504;
        }
    }
    alg_hold_top = rh_1503;
    Value ret_137 = v_total;
    alg_root_top = rt_base;
    return ret_137;
    alg_hold_top = rh_1503;
    Value ret_138 = alg_nil();
    alg_root_top = rt_base;
    return ret_138;
}

static Value m_typechecker_warnifdynamic_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1506 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1506;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1506;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1506;
    Value v_count = alg_nil();
    (void)v_count;
    alg_root(&v_count, 1);
    alg_hold_top = rh_1506;
    (void)((v_count = alg_hold(alg_cast_kind(alg_property(alg_hold(alg_property(v_theexpr, "Arguments")), "Length"), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1506;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("GetExpr"))))) {
        {
            int32_t rh_1507 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Extension")))), alg_literal(""))))) {
                Value ret_139 = alg_nil();
                alg_root_top = rt_base;
                return ret_139;
            }
            alg_hold_top = rh_1507;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Unit")), alg_literal(""))))) {
                Value ret_140 = alg_nil();
                alg_root_top = rt_base;
                return ret_140;
            }
            alg_hold_top = rh_1507;
            (void)((v_count = alg_hold(alg_add(v_count, alg_int(1)))));
            alg_hold_top = rh_1507;
        }
    } else {
        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("VariableExpr"))))) {
            Value ret_141 = alg_nil();
            alg_root_top = rt_base;
            return ret_141;
        }
    }
    alg_hold_top = rh_1506;
    {
        int32_t rt_1508 = alg_root_top;
        Value loop_142 = alg_iterable(alg_hold(alg_property(v_theexpr, "ArgumentNames")));
        (void)loop_142;
        alg_root(&loop_142, 1);
        for (int32_t at_142 = 0; at_142 < alg_iterable_count(loop_142); at_142++) {
            alg_safe_point();
            int32_t rt_1509 = alg_root_top;
            Value v_argumentname = alg_iterable_at(loop_142, at_142);
            (void)v_argumentname;
            alg_root(&v_argumentname, 1);
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(v_argumentname)), alg_literal(""))))) {
                Value ret_143 = alg_nil();
                alg_root_top = rt_base;
                return ret_143;
            }
            alg_root_top = rt_1509;
        }
        alg_root_top = rt_1508;
    }
    alg_hold_top = rh_1506;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_1506;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Overloads"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_144 = alg_nil();
        alg_root_top = rt_base;
        return ret_144;
    }
    alg_hold_top = rh_1506;
    (void)((v_seen = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Overloads"), "Get", (Value[]){v_folded}, 1), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1506;
    if (alg_truthy(alg_hold(alg_less(v_seen, alg_int(2))))) {
        Value ret_145 = alg_nil();
        alg_root_top = rt_base;
        return ret_145;
    }
    alg_hold_top = rh_1506;
    (void)((v_seen = alg_hold(alg_invoke(v_this, "CandidatesFor", (Value[]){v_folded, v_count}, 2))));
    alg_hold_top = rh_1506;
    if (alg_truthy(alg_hold(alg_less(v_seen, alg_int(2))))) {
        Value ret_146 = alg_nil();
        alg_root_top = rt_base;
        return ret_146;
    }
    alg_hold_top = rh_1506;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber")))), alg_char_value(58))), alg_add(q_0, v_folded)))));
    alg_hold_top = rh_1506;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_147 = alg_nil();
        alg_root_top = rt_base;
        return ret_147;
    }
    alg_hold_top = rh_1506;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1506;
    (void)(alg_hold((q_5 = alg_hold(alg_singleton(k_console)), alg_invoke(q_5, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_1, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))))), alg_literal("' selects among "))), alg_add(q_4, alg_hold(alg_str(v_seen))))), alg_literal(" overloads at run time.")))}, 1))));
    alg_hold_top = rh_1506;
    Value ret_148 = alg_nil();
    alg_root_top = rt_base;
    return ret_148;
}

static Value m_typechecker_warnifnoarity_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1510 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1510;
    Value v_count = alg_nil();
    (void)v_count;
    alg_root(&v_count, 1);
    alg_hold_top = rh_1510;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1510;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("VariableExpr"))))) {
        Value ret_149 = alg_nil();
        alg_root_top = rt_base;
        return ret_149;
    }
    alg_hold_top = rh_1510;
    {
        int32_t rt_1511 = alg_root_top;
        Value loop_150 = alg_iterable(alg_hold(alg_property(v_theexpr, "ArgumentNames")));
        (void)loop_150;
        alg_root(&loop_150, 1);
        for (int32_t at_150 = 0; at_150 < alg_iterable_count(loop_150); at_150++) {
            alg_safe_point();
            int32_t rt_1512 = alg_root_top;
            Value v_argumentname = alg_iterable_at(loop_150, at_150);
            (void)v_argumentname;
            alg_root(&v_argumentname, 1);
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(v_argumentname)), alg_literal(""))))) {
                Value ret_151 = alg_nil();
                alg_root_top = rt_base;
                return ret_151;
            }
            alg_root_top = rt_1512;
        }
        alg_root_top = rt_1511;
    }
    alg_hold_top = rh_1510;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_1510;
    if (alg_truthy(alg_hold(alg_invoke((alg_declared(d_builtinVnames, "BUILTIN_NAMES"), v_builtinVnames), "Contains", (Value[]){v_folded}, 1)))) {
        Value ret_152 = alg_nil();
        alg_root_top = rt_base;
        return ret_152;
    }
    alg_hold_top = rh_1510;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Overloads"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_153 = alg_nil();
        alg_root_top = rt_base;
        return ret_153;
    }
    alg_hold_top = rh_1510;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")), alg_literal(""))))) {
        if (alg_truthy(alg_hold(alg_not_equal(alg_hold((q_0 = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")))), alg_invoke(v_this, "DeclaresMember", (Value[]){q_0, v_folded}, 2))), alg_literal(""))))) {
            Value ret_154 = alg_nil();
            alg_root_top = rt_base;
            return ret_154;
        }
    }
    alg_hold_top = rh_1510;
    if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_1, "Contains", (Value[]){v_folded}, 1))))) {
        Value ret_155 = alg_nil();
        alg_root_top = rt_base;
        return ret_155;
    }
    alg_hold_top = rh_1510;
    (void)((v_count = alg_hold(alg_cast_kind(alg_property(alg_hold(alg_property(v_theexpr, "Arguments")), "Length"), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1510;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_invoke(v_this, "CandidatesFor", (Value[]){v_folded, v_count}, 2)), alg_int(0))))) {
        Value ret_156 = alg_nil();
        alg_root_top = rt_base;
        return ret_156;
    }
    alg_hold_top = rh_1510;
    (void)((v_key = alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("arity:"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber")))))), alg_char_value(58))), alg_add(q_2, v_folded)))));
    alg_hold_top = rh_1510;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_157 = alg_nil();
        alg_root_top = rt_base;
        return ret_157;
    }
    alg_hold_top = rh_1510;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1510;
    (void)(alg_hold((q_7 = alg_hold(alg_singleton(k_console)), alg_invoke(q_7, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_3, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_4, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_5, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))))), alg_literal("' is called with "))), alg_add(q_6, alg_hold(alg_str(v_count))))), alg_literal(" argument(s), which no declaration of it takes.")))}, 1))));
    alg_hold_top = rh_1510;
    Value ret_158 = alg_nil();
    alg_root_top = rt_base;
    return ret_158;
}

static Value m_typechecker_warnifmemberpassedover_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1513 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1513;
    Value v_owner = alg_nil();
    (void)v_owner;
    alg_root(&v_owner, 1);
    alg_hold_top = rh_1513;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1513;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")), alg_literal(""))))) {
        Value ret_159 = alg_nil();
        alg_root_top = rt_base;
        return ret_159;
    }
    alg_hold_top = rh_1513;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("VariableExpr"))))) {
        Value ret_160 = alg_nil();
        alg_root_top = rt_base;
        return ret_160;
    }
    alg_hold_top = rh_1513;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_1513;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_0, "InLocalScope", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))))) {
        Value ret_161 = alg_nil();
        alg_root_top = rt_base;
        return ret_161;
    }
    alg_hold_top = rh_1513;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "VisibleSubprograms"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_162 = alg_nil();
        alg_root_top = rt_base;
        return ret_162;
    }
    alg_hold_top = rh_1513;
    (void)((v_owner = alg_hold((q_1 = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")))), alg_invoke(v_this, "DeclaresMember", (Value[]){q_1, v_folded}, 2)))));
    alg_hold_top = rh_1513;
    if (alg_truthy(alg_hold(alg_equal(v_owner, alg_literal(""))))) {
        Value ret_163 = alg_nil();
        alg_root_top = rt_base;
        return ret_163;
    }
    alg_hold_top = rh_1513;
    (void)((v_key = alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("member:"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber")))))), alg_char_value(58))), alg_add(q_2, v_folded)))));
    alg_hold_top = rh_1513;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_164 = alg_nil();
        alg_root_top = rt_base;
        return ret_164;
    }
    alg_hold_top = rh_1513;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1513;
    (void)(alg_hold((q_7 = alg_hold(alg_singleton(k_console)), alg_invoke(q_7, "Warn", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_3, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_4, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_5, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))))), alg_literal("' is a member of "))), alg_add(q_6, v_owner))), alg_literal(", so the visible subprogram of that name is "))), alg_literal("called instead.")))}, 1))));
    alg_hold_top = rh_1513;
    Value ret_165 = alg_nil();
    alg_root_top = rt_base;
    return ret_165;
}

static Value m_typechecker_warnifbitwisemeant_2_token_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_op = alg_widen(args[0], "Token");
    (void)v_op;
    alg_root(&v_op, 1);
    Value v_thetype = alg_widen(args[1], "String");
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    int32_t rh_1514 = alg_hold_top;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1514;
    if (alg_truthy(alg_hold(alg_not_equal(v_thetype, alg_literal("Integer"))))) {
        Value ret_166 = alg_nil();
        alg_root_top = rt_base;
        return ret_166;
    }
    alg_hold_top = rh_1514;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(v_op, "LineNumber")))), alg_literal(":bits:"))), alg_add(q_0, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_op, "Lexeme"))))}, 1)))))));
    alg_hold_top = rh_1514;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_167 = alg_nil();
        alg_root_top = rt_base;
        return ret_167;
    }
    alg_hold_top = rh_1514;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1514;
    (void)(alg_hold((q_4 = alg_hold(alg_singleton(k_console)), alg_invoke(q_4, "Warn", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_1, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_op, "File"))))}, 1))), alg_char_value(58))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_property(v_op, "LineNumber"))))))), alg_literal(": an operand of '"))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(v_op, "Lexeme"))))))), alg_literal("' is an Integer, where '&', '|' and '~' "))), alg_literal("are the bitwise operators.")))}, 1))));
    alg_hold_top = rh_1514;
    Value ret_168 = alg_nil();
    alg_root_top = rt_base;
    return ret_168;
}

static Value m_typechecker_warnifshadowed_2_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    Value v_owner = alg_widen(args[1], "String");
    (void)v_owner;
    alg_root(&v_owner, 1);
    int32_t rh_1515 = alg_hold_top;
    Value v_declaring = alg_nil();
    (void)v_declaring;
    alg_root(&v_declaring, 1);
    alg_hold_top = rh_1515;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1515;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Extension")))), alg_literal(""))))) {
        Value ret_169 = alg_nil();
        alg_root_top = rt_base;
        return ret_169;
    }
    alg_hold_top = rh_1515;
    (void)((v_declaring = alg_hold((q_0 = alg_hold(v_owner), alg_invoke(v_this, "DeclaresMember", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 2)))));
    alg_hold_top = rh_1515;
    if (alg_truthy(alg_hold(alg_equal(v_declaring, alg_literal(""))))) {
        Value ret_170 = alg_nil();
        alg_root_top = rt_base;
        return ret_170;
    }
    alg_hold_top = rh_1515;
    (void)((v_key = alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "LineNumber")))), alg_literal(":member:"))), alg_add(q_1, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)))))));
    alg_hold_top = rh_1515;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_171 = alg_nil();
        alg_root_top = rt_base;
        return ret_171;
    }
    alg_hold_top = rh_1515;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1515;
    (void)(alg_hold((q_6 = alg_hold(alg_singleton(k_console)), alg_invoke(q_6, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_2, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_4, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))))), alg_literal("' is a member of "))), alg_add(q_5, v_declaring))), alg_literal(", so the extension of that name is not reached.")))}, 1))));
    alg_hold_top = rh_1515;
    Value ret_172 = alg_nil();
    alg_root_top = rt_base;
    return ret_172;
}

static Value m_typechecker_reduce_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30, q_31, q_32, q_33, q_34, q_35, q_36, q_37;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1516 = alg_hold_top;
    Value v_kind = alg_nil();
    (void)v_kind;
    alg_root(&v_kind, 1);
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_theexpr, alg_nil())))) {
        Value ret_173 = alg_literal("");
        alg_root_top = rt_base;
        return ret_173;
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Cast")), alg_literal(""))))) {
        Value ret_174 = alg_hold(alg_property(v_theexpr, "Cast"));
        alg_root_top = rt_base;
        return ret_174;
    }
    alg_hold_top = rh_1516;
    (void)((v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_theexpr}, 1))));
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("LiteralExpr"))))) {
        Value ret_175 = alg_hold(alg_invoke(v_this, "TypeOfValue", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
        alg_root_top = rt_base;
        return ret_175;
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("GroupingExpr"))))) {
        Value ret_176 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1));
        alg_root_top = rt_base;
        return ret_176;
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VariableExpr"))))) {
        {
            int32_t rt_1517 = alg_root_top;
            int32_t rh_1518 = alg_hold_top;
            Value v_written = alg_hold((q_0 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_0, "GetType", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1)));
            (void)v_written;
            alg_root(&v_written, 1);
            alg_hold_top = rh_1518;
            if (alg_truthy(alg_hold((or_31 = alg_hold(alg_not_equal(v_written, alg_literal(""))), !alg_truthy(or_31) ? or_31 : alg_hold(alg_invoke(v_this, "UnreachableSubprogram", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)))))) {
                (void)((v_written = alg_literal("")));
            }
            alg_hold_top = rh_1518;
            if (alg_truthy(alg_hold(alg_not_equal(v_written, alg_literal(""))))) {
                Value ret_177 = v_written;
                alg_root_top = rt_base;
                return ret_177;
            }
            alg_hold_top = rh_1518;
            if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_1, "InScope", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1))))) {
                Value ret_178 = alg_hold((q_2 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_2, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)));
                alg_root_top = rt_base;
                return ret_178;
            }
            alg_hold_top = rh_1518;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")), alg_literal(""))))) {
                {
                    int32_t rt_1519 = alg_root_top;
                    int32_t rh_1520 = alg_hold_top;
                    Value v_owner = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"))));
                    (void)v_owner;
                    alg_root(&v_owner, 1);
                    alg_hold_top = rh_1520;
                    {
                        int32_t rh_1521 = alg_hold_top;
                        while ((alg_hold_top = rh_1521, alg_truthy(alg_hold(alg_not_equal(v_owner, alg_literal("")))))) {
                            alg_safe_point();
                            {
                                int32_t rt_1522 = alg_root_top;
                                int32_t rh_1523 = alg_hold_top;
                                Value v_asfield = alg_hold((q_4 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_4, "GetType", (Value[]){alg_hold((q_3 = alg_hold(alg_add(v_owner, alg_literal("::"))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))))}, 1)));
                                (void)v_asfield;
                                alg_root(&v_asfield, 1);
                                alg_hold_top = rh_1523;
                                if (alg_truthy(alg_hold(alg_not_equal(v_asfield, alg_literal(""))))) {
                                    Value ret_179 = v_asfield;
                                    alg_root_top = rt_base;
                                    return ret_179;
                                }
                                alg_hold_top = rh_1523;
                                if (alg_truthy(alg_hold(alg_not(alg_hold((q_5 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_5, "Contains", (Value[]){v_owner}, 1))))))) {
                                    (void)((v_owner = alg_literal("")));
                                } else {
                                    (void)((v_owner = alg_hold(alg_str(alg_hold((q_6 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_6, "Get", (Value[]){v_owner}, 1)))))));
                                }
                                alg_hold_top = rh_1523;
                                alg_root_top = rt_1522;
                            }
                        }
                    }
                    alg_hold_top = rh_1520;
                    alg_root_top = rt_1519;
                }
            }
            alg_hold_top = rh_1518;
            Value ret_180 = alg_hold((q_7 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_7, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)));
            alg_root_top = rt_base;
            return ret_180;
            alg_hold_top = rh_1518;
            alg_root_top = rt_1517;
        }
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("UnaryExpr"))))) {
        {
            int32_t rh_1524 = alg_hold_top;
            if (alg_truthy(alg_hold((q_8 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_8, e_tokentype_tokenVnot))))) {
                {
                    int32_t rh_1525 = alg_hold_top;
                    (void)(alg_hold((q_9 = alg_hold(alg_property(v_theexpr, "Op")), alg_invoke(v_this, "WarnIfBitwiseMeant", (Value[]){q_9, alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))}, 2))));
                    alg_hold_top = rh_1525;
                    Value ret_181 = alg_literal("Boolean");
                    alg_root_top = rt_base;
                    return ret_181;
                    alg_hold_top = rh_1525;
                }
            }
            alg_hold_top = rh_1524;
            Value ret_182 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1));
            alg_root_top = rt_base;
            return ret_182;
            alg_hold_top = rh_1524;
        }
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("IsExpr"))))) {
        {
            int32_t rh_1526 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
            alg_hold_top = rh_1526;
            if (alg_truthy(alg_hold(alg_not(alg_hold((q_10 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_10, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "TypeName")), "Lexeme"))}, 1))}, 1))}, 1))))))) {
                {
                    int32_t rt_1527 = alg_root_top;
                    int32_t rh_1528 = alg_hold_top;
                    Value v_message = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Unknown type '"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "TypeName")), "Lexeme")))))), alg_literal("'.")));
                    (void)v_message;
                    alg_root(&v_message, 1);
                    alg_hold_top = rh_1528;
                    (void)(alg_hold((q_11 = alg_hold(alg_singleton(k_console)), q_12 = alg_hold(alg_property(v_theexpr, "TypeName")), alg_invoke(q_11, "Error", (Value[]){q_12, v_message}, 2))));
                    alg_hold_top = rh_1528;
                    alg_raise(v_message);
                    alg_hold_top = rh_1528;
                    alg_root_top = rt_1527;
                }
            }
            alg_hold_top = rh_1526;
            Value ret_183 = alg_literal("Boolean");
            alg_root_top = rt_base;
            return ret_183;
            alg_hold_top = rh_1526;
        }
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("BinaryExpr"))))) {
        Value ret_184 = alg_hold(alg_invoke(v_this, "ReduceBinary", (Value[]){v_theexpr}, 1));
        alg_root_top = rt_base;
        return ret_184;
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("LogicalExpr"))))) {
        {
            int32_t rt_1529 = alg_root_top;
            int32_t rh_1530 = alg_hold_top;
            Value v_side = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1));
            (void)v_side;
            alg_root(&v_side, 1);
            alg_hold_top = rh_1530;
            (void)(alg_hold((q_13 = alg_hold(alg_property(v_theexpr, "Op")), alg_invoke(v_this, "WarnIfBitwiseMeant", (Value[]){q_13, v_side}, 2))));
            alg_hold_top = rh_1530;
            (void)(alg_hold((q_14 = alg_hold(alg_property(v_theexpr, "Op")), alg_invoke(v_this, "WarnIfBitwiseMeant", (Value[]){q_14, alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))}, 2))));
            alg_hold_top = rh_1530;
            Value ret_185 = v_side;
            alg_root_top = rt_base;
            return ret_185;
            alg_hold_top = rh_1530;
            alg_root_top = rt_1529;
        }
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("AssignExpr"))))) {
        {
            int32_t rt_1531 = alg_root_top;
            int32_t rh_1532 = alg_hold_top;
            Value v_declared = alg_hold((q_15 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_15, "GetType", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1)));
            (void)v_declared;
            alg_root(&v_declared, 1);
            alg_hold_top = rh_1532;
            Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
            (void)v_actual;
            alg_root(&v_actual, 1);
            alg_hold_top = rh_1532;
            if (alg_truthy(alg_hold((or_32 = alg_hold(alg_not_equal(v_declared, alg_literal(""))), !alg_truthy(or_32) ? or_32 : alg_hold(alg_not_equal(v_declared, alg_literal("Any"))))))) {
                if (alg_truthy(alg_hold((or_34 = alg_hold((or_33 = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_33) ? or_33 : alg_hold(alg_equal(v_actual, alg_literal("Any"))))), alg_truthy(or_34) ? or_34 : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){v_declared, v_actual}, 2)))))))) {
                    alg_raise(alg_hold((q_16 = alg_hold(alg_property(v_theexpr, "Name")), q_17 = alg_hold(v_declared), alg_invoke(v_this, "Mismatch", (Value[]){q_16, q_17, v_actual}, 3))));
                }
            }
            alg_hold_top = rh_1532;
            (void)(alg_hold(alg_set_property(v_theexpr, "Declared", v_declared)));
            alg_hold_top = rh_1532;
            (void)(alg_hold(alg_set_property(v_theexpr, "Actual", v_actual)));
            alg_hold_top = rh_1532;
            Value ret_186 = v_declared;
            alg_root_top = rt_base;
            return ret_186;
            alg_hold_top = rh_1532;
            alg_root_top = rt_1531;
        }
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("CallExpr"))))) {
        {
            int32_t rt_1533 = alg_root_top;
            int32_t rh_1534 = alg_hold_top;
            Value v_argtypes = alg_hold(alg_list());
            (void)v_argtypes;
            alg_root(&v_argtypes, 1);
            alg_hold_top = rh_1534;
            {
                int32_t rt_1535 = alg_root_top;
                Value loop_187 = alg_iterable(alg_hold(alg_property(v_theexpr, "Arguments")));
                (void)loop_187;
                alg_root(&loop_187, 1);
                for (int32_t at_187 = 0; at_187 < alg_iterable_count(loop_187); at_187++) {
                    alg_safe_point();
                    int32_t rt_1536 = alg_root_top;
                    Value v_argument = alg_iterable_at(loop_187, at_187);
                    (void)v_argument;
                    alg_root(&v_argument, 1);
                    (void)(alg_hold((q_18 = alg_hold(v_argtypes), alg_invoke(q_18, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_argument}, 1))}, 1))));
                    alg_root_top = rt_1536;
                }
                alg_root_top = rt_1535;
            }
            alg_hold_top = rh_1534;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfDynamic", (Value[]){v_theexpr}, 1)));
            alg_hold_top = rh_1534;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfNoArity", (Value[]){v_theexpr}, 1)));
            alg_hold_top = rh_1534;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfMemberPassedOver", (Value[]){v_theexpr}, 1)));
            alg_hold_top = rh_1534;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("GetExpr"))))) {
                {
                    int32_t rt_1537 = alg_root_top;
                    int32_t rh_1538 = alg_hold_top;
                    Value v_at = alg_hold(alg_invoke(v_this, "InsertedAt", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1));
                    (void)v_at;
                    alg_root(&v_at, 1);
                    alg_hold_top = rh_1538;
                    if (alg_truthy(alg_hold((or_35 = alg_hold(alg_greater_equal(v_at, alg_int(0))), !alg_truthy(or_35) ? or_35 : alg_hold((q_19 = alg_hold(v_at), alg_less(q_19, alg_hold(alg_property(v_argtypes, "Length"))))))))) {
                        (void)(alg_hold((q_20 = alg_hold(alg_invoke(v_this, "ElementOf", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Obj"))}, 1)), q_21 = alg_hold(alg_str(alg_hold(alg_subscript_get(v_argtypes, v_at)))), alg_invoke(v_this, "CheckElement", (Value[]){q_20, q_21, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name"))}, 3))));
                    }
                    alg_hold_top = rh_1538;
                    alg_root_top = rt_1537;
                }
            }
            alg_hold_top = rh_1534;
            Value ret_188 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1));
            alg_root_top = rt_base;
            return ret_188;
            alg_hold_top = rh_1534;
            alg_root_top = rt_1533;
        }
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("GetExpr"))))) {
        {
            int32_t rt_1539 = alg_root_top;
            int32_t rh_1540 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal("System"))))) {
                {
                    int32_t rh_1541 = alg_hold_top;
                    if (alg_truthy(alg_hold((q_22 = alg_hold(alg_property(v_this, "BuiltinTypes")), alg_invoke(q_22, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1))))) {
                        Value ret_189 = alg_hold(alg_str(alg_hold((q_23 = alg_hold(alg_property(v_this, "BuiltinTypes")), alg_invoke(q_23, "Get", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)))));
                        alg_root_top = rt_base;
                        return ret_189;
                    }
                    alg_hold_top = rh_1541;
                    Value ret_190 = alg_literal("");
                    alg_root_top = rt_base;
                    return ret_190;
                    alg_hold_top = rh_1541;
                }
            }
            alg_hold_top = rh_1540;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal(""))))) {
                Value ret_191 = alg_hold((q_24 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_24, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)));
                alg_root_top = rt_base;
                return ret_191;
            }
            alg_hold_top = rh_1540;
            (void)(alg_hold((q_25 = alg_hold(alg_property(v_theexpr, "Obj")), alg_invoke(v_this, "CheckVisibility", (Value[]){q_25, alg_hold(alg_property(v_theexpr, "Name"))}, 2))));
            alg_hold_top = rh_1540;
            Value v_owner = alg_hold(alg_invoke(v_this, "TypeOfReceiver", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
            (void)v_owner;
            alg_root(&v_owner, 1);
            alg_hold_top = rh_1540;
            if (alg_truthy(alg_hold((or_36 = alg_hold(alg_equal(v_owner, alg_literal(""))), alg_truthy(or_36) ? or_36 : alg_hold(alg_equal(v_owner, alg_literal("Any"))))))) {
                Value ret_192 = alg_literal("");
                alg_root_top = rt_base;
                return ret_192;
            }
            alg_hold_top = rh_1540;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfShadowed", (Value[]){v_theexpr, v_owner}, 2)));
            alg_hold_top = rh_1540;
            Value ret_193 = alg_hold((q_27 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_27, "GetType", (Value[]){alg_hold((q_26 = alg_hold(alg_add(v_owner, alg_literal("::"))), alg_add(q_26, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))}, 1)));
            alg_root_top = rt_base;
            return ret_193;
            alg_hold_top = rh_1540;
            alg_root_top = rt_1539;
        }
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SetExpr"))))) {
        {
            int32_t rt_1542 = alg_root_top;
            int32_t rh_1543 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal(""))))) {
                Value ret_194 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
                alg_root_top = rt_base;
                return ret_194;
            }
            alg_hold_top = rh_1543;
            (void)(alg_hold((q_28 = alg_hold(alg_property(v_theexpr, "Obj")), alg_invoke(v_this, "CheckVisibility", (Value[]){q_28, alg_hold(alg_property(v_theexpr, "Name"))}, 2))));
            alg_hold_top = rh_1543;
            Value v_owner = alg_hold(alg_invoke(v_this, "TypeOfReceiver", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
            (void)v_owner;
            alg_root(&v_owner, 1);
            alg_hold_top = rh_1543;
            Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
            (void)v_actual;
            alg_root(&v_actual, 1);
            alg_hold_top = rh_1543;
            if (alg_truthy(alg_hold((or_37 = alg_hold(alg_equal(v_owner, alg_literal(""))), !alg_truthy(or_37) ? or_37 : alg_is(alg_hold(alg_property(v_theexpr, "Obj")), "ThisExpr"))))) {
                (void)((v_owner = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"))))));
            }
            alg_hold_top = rh_1543;
            if (alg_truthy(alg_hold((or_38 = alg_hold(alg_not_equal(v_owner, alg_literal(""))), !alg_truthy(or_38) ? or_38 : alg_hold(alg_not_equal(v_owner, alg_literal("Any"))))))) {
                {
                    int32_t rt_1544 = alg_root_top;
                    int32_t rh_1545 = alg_hold_top;
                    Value v_declaring = alg_hold((q_29 = alg_hold(v_owner), alg_invoke(v_this, "DeclaresProperty", (Value[]){q_29, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 2)));
                    (void)v_declaring;
                    alg_root(&v_declaring, 1);
                    alg_hold_top = rh_1545;
                    if (alg_truthy(alg_hold(alg_not_equal(v_declaring, alg_literal(""))))) {
                        alg_raise(alg_hold(alg_add(alg_hold((q_30 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))), alg_literal("' is a property of "))), alg_add(q_30, v_declaring))), alg_literal(" and cannot be assigned."))));
                    }
                    alg_hold_top = rh_1545;
                    Value v_declared = alg_hold((q_32 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_32, "GetType", (Value[]){alg_hold((q_31 = alg_hold(alg_add(v_owner, alg_literal("::"))), alg_add(q_31, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))}, 1)));
                    (void)v_declared;
                    alg_root(&v_declared, 1);
                    alg_hold_top = rh_1545;
                    if (alg_truthy(alg_hold((or_40 = alg_hold((or_39 = alg_hold(alg_not_equal(v_declared, alg_literal(""))), !alg_truthy(or_39) ? or_39 : alg_hold(alg_not_equal(v_declared, alg_literal("Any"))))), !alg_truthy(or_40) ? or_40 : alg_hold(alg_not_equal(v_actual, alg_literal(""))))))) {
                        if (alg_truthy(alg_hold((or_41 = alg_hold(alg_equal(v_actual, alg_literal("Any"))), alg_truthy(or_41) ? or_41 : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){v_declared, v_actual}, 2)))))))) {
                            alg_raise(alg_hold((q_33 = alg_hold(alg_property(v_theexpr, "Name")), q_34 = alg_hold(v_declared), alg_invoke(v_this, "Mismatch", (Value[]){q_33, q_34, v_actual}, 3))));
                        }
                    }
                    alg_hold_top = rh_1545;
                    (void)(alg_hold(alg_set_property(v_theexpr, "Declared", v_declared)));
                    alg_hold_top = rh_1545;
                    (void)(alg_hold(alg_set_property(v_theexpr, "Actual", v_actual)));
                    alg_hold_top = rh_1545;
                    alg_root_top = rt_1544;
                }
            }
            alg_hold_top = rh_1543;
            Value ret_195 = v_actual;
            alg_root_top = rt_base;
            return ret_195;
            alg_hold_top = rh_1543;
            alg_root_top = rt_1542;
        }
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ThisExpr"))))) {
        Value ret_196 = alg_literal("");
        alg_root_top = rt_base;
        return ret_196;
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("CollectionExpr"))))) {
        {
            int32_t rh_1546 = alg_hold_top;
            {
                int32_t rt_1547 = alg_root_top;
                Value loop_197 = alg_iterable(alg_hold(alg_property(v_theexpr, "Values")));
                (void)loop_197;
                alg_root(&loop_197, 1);
                for (int32_t at_197 = 0; at_197 < alg_iterable_count(loop_197); at_197++) {
                    alg_safe_point();
                    int32_t rt_1548 = alg_root_top;
                    Value v_thevalue = alg_iterable_at(loop_197, at_197);
                    (void)v_thevalue;
                    alg_root(&v_thevalue, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_thevalue}, 1)));
                    alg_root_top = rt_1548;
                }
                alg_root_top = rt_1547;
            }
            alg_hold_top = rh_1546;
            if (alg_truthy(alg_hold(alg_property(v_theexpr, "IsMap")))) {
                Value ret_198 = alg_literal("Map");
                alg_root_top = rt_base;
                return ret_198;
            }
            alg_hold_top = rh_1546;
            Value ret_199 = alg_literal("List");
            alg_root_top = rt_base;
            return ret_199;
            alg_hold_top = rh_1546;
        }
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SubscriptExpr"))))) {
        {
            int32_t rt_1549 = alg_root_top;
            int32_t rh_1550 = alg_hold_top;
            Value v_owner = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
            (void)v_owner;
            alg_root(&v_owner, 1);
            alg_hold_top = rh_1550;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1)));
            alg_hold_top = rh_1550;
            if (alg_truthy(alg_hold(alg_invoke(v_this, "IsTextType", (Value[]){v_owner}, 1)))) {
                Value ret_200 = alg_literal("Char");
                alg_root_top = rt_base;
                return ret_200;
            }
            alg_hold_top = rh_1550;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)), alg_literal("VariableExpr"))))) {
                Value ret_201 = alg_hold((q_35 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), alg_invoke(q_35, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Obj")), "Name")), "Lexeme"))))}, 1)));
                alg_root_top = rt_base;
                return ret_201;
            }
            alg_hold_top = rh_1550;
            Value ret_202 = alg_literal("");
            alg_root_top = rt_base;
            return ret_202;
            alg_hold_top = rh_1550;
            alg_root_top = rt_1549;
        }
    }
    alg_hold_top = rh_1516;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SetSubscriptExpr"))))) {
        {
            int32_t rt_1551 = alg_root_top;
            int32_t rh_1552 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
            alg_hold_top = rh_1552;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1)));
            alg_hold_top = rh_1552;
            Value v_stored = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
            (void)v_stored;
            alg_root(&v_stored, 1);
            alg_hold_top = rh_1552;
            (void)(alg_hold((q_36 = alg_hold(alg_invoke(v_this, "ElementOf", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)), q_37 = alg_hold(v_stored), alg_invoke(v_this, "CheckElement", (Value[]){q_36, q_37, alg_hold(alg_property(v_theexpr, "Bracket"))}, 3))));
            alg_hold_top = rh_1552;
            Value ret_203 = v_stored;
            alg_root_top = rt_base;
            return ret_203;
            alg_hold_top = rh_1552;
            alg_root_top = rt_1551;
        }
    }
    alg_hold_top = rh_1516;
    Value ret_204 = alg_literal("");
    alg_root_top = rt_base;
    return ret_204;
    alg_hold_top = rh_1516;
    Value ret_205 = alg_nil();
    alg_root_top = rt_base;
    return ret_205;
}

static Value m_typechecker_reducebinary_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1553 = alg_hold_top;
    Value v_left = alg_nil();
    (void)v_left;
    alg_root(&v_left, 1);
    alg_hold_top = rh_1553;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_1553;
    Value v_op = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken"));
    (void)v_op;
    alg_root(&v_op, 1);
    alg_hold_top = rh_1553;
    if (alg_truthy(alg_hold((or_46 = alg_hold((or_45 = alg_hold((or_44 = alg_hold((or_43 = alg_hold((or_42 = alg_hold(alg_equal(v_op, e_tokentype_tokenVgreater)), alg_truthy(or_42) ? or_42 : alg_hold(alg_equal(v_op, e_tokentype_tokenVgreaterVequal)))), alg_truthy(or_43) ? or_43 : alg_hold(alg_equal(v_op, e_tokentype_tokenVless)))), alg_truthy(or_44) ? or_44 : alg_hold(alg_equal(v_op, e_tokentype_tokenVlessVequal)))), alg_truthy(or_45) ? or_45 : alg_hold(alg_equal(v_op, e_tokentype_tokenVequal)))), alg_truthy(or_46) ? or_46 : alg_hold(alg_equal(v_op, e_tokentype_tokenVnotVequal)))))) {
        {
            int32_t rh_1554 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1)));
            alg_hold_top = rh_1554;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1)));
            alg_hold_top = rh_1554;
            Value ret_206 = alg_literal("Boolean");
            alg_root_top = rt_base;
            return ret_206;
            alg_hold_top = rh_1554;
        }
    }
    alg_hold_top = rh_1553;
    (void)((v_left = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1))));
    alg_hold_top = rh_1553;
    (void)((v_right = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))));
    alg_hold_top = rh_1553;
    if (alg_truthy(alg_hold((or_49 = alg_hold((or_48 = alg_hold((or_47 = alg_hold(alg_equal(v_left, alg_literal(""))), alg_truthy(or_47) ? or_47 : alg_hold(alg_equal(v_right, alg_literal(""))))), alg_truthy(or_48) ? or_48 : alg_hold(alg_equal(v_left, alg_literal("Any"))))), alg_truthy(or_49) ? or_49 : alg_hold(alg_equal(v_right, alg_literal("Any"))))))) {
        Value ret_207 = alg_literal("");
        alg_root_top = rt_base;
        return ret_207;
    }
    alg_hold_top = rh_1553;
    if (alg_truthy(alg_hold(alg_equal(v_op, e_tokentype_tokenVin)))) {
        Value ret_208 = alg_literal("Boolean");
        alg_root_top = rt_base;
        return ret_208;
    }
    alg_hold_top = rh_1553;
    if (alg_truthy(alg_hold((or_51 = alg_hold(alg_equal(v_op, e_tokentype_tokenVplus)), !alg_truthy(or_51) ? or_51 : (alg_hold((or_50 = alg_hold(alg_invoke(v_this, "IsTextType", (Value[]){v_left}, 1)), alg_truthy(or_50) ? or_50 : alg_hold(alg_invoke(v_this, "IsTextType", (Value[]){v_right}, 1))))))))) {
        Value ret_209 = alg_literal("String");
        alg_root_top = rt_base;
        return ret_209;
    }
    alg_hold_top = rh_1553;
    if (alg_truthy(alg_hold(alg_equal(v_op, e_tokentype_tokenVslash)))) {
        Value ret_210 = alg_literal("Double");
        alg_root_top = rt_base;
        return ret_210;
    }
    alg_hold_top = rh_1553;
    if (alg_truthy(alg_hold((or_52 = alg_hold(alg_equal(v_op, e_tokentype_tokenVdiv)), alg_truthy(or_52) ? or_52 : alg_hold(alg_equal(v_op, e_tokentype_tokenVmod)))))) {
        Value ret_211 = alg_literal("Integer");
        alg_root_top = rt_base;
        return ret_211;
    }
    alg_hold_top = rh_1553;
    if (alg_truthy(alg_hold((or_53 = alg_hold(alg_equal(v_left, alg_literal("Double"))), alg_truthy(or_53) ? or_53 : alg_hold(alg_equal(v_right, alg_literal("Double"))))))) {
        Value ret_212 = alg_literal("Double");
        alg_root_top = rt_base;
        return ret_212;
    }
    alg_hold_top = rh_1553;
    if (alg_truthy(alg_hold(alg_equal(v_left, v_right)))) {
        Value ret_213 = v_left;
        alg_root_top = rt_base;
        return ret_213;
    }
    alg_hold_top = rh_1553;
    Value ret_214 = alg_literal("");
    alg_root_top = rt_base;
    return ret_214;
    alg_hold_top = rh_1553;
    Value ret_215 = alg_nil();
    alg_root_top = rt_base;
    return ret_215;
}

static Value m_typechecker_istexttype_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thetype = alg_widen(args[0], "String");
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    int32_t rh_1555 = alg_hold_top;
    Value ret_216 = alg_hold((or_54 = alg_hold(alg_equal(v_thetype, alg_literal("String"))), alg_truthy(or_54) ? or_54 : alg_hold(alg_equal(v_thetype, alg_literal("Char")))));
    alg_root_top = rt_base;
    return ret_216;
    alg_hold_top = rh_1555;
    Value ret_217 = alg_nil();
    alg_root_top = rt_base;
    return ret_217;
}

static Value m_typechecker_typeofvalue_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_1556 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_value, alg_nil())))) {
        Value ret_218 = alg_literal("Nil");
        alg_root_top = rt_base;
        return ret_218;
    }
    alg_hold_top = rh_1556;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_BOOLEAN))) {
        Value ret_219 = alg_literal("Boolean");
        alg_root_top = rt_base;
        return ret_219;
    }
    alg_hold_top = rh_1556;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_INTEGER))) {
        Value ret_220 = alg_literal("Integer");
        alg_root_top = rt_base;
        return ret_220;
    }
    alg_hold_top = rh_1556;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_DOUBLE))) {
        Value ret_221 = alg_literal("Double");
        alg_root_top = rt_base;
        return ret_221;
    }
    alg_hold_top = rh_1556;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_CHAR))) {
        Value ret_222 = alg_literal("Char");
        alg_root_top = rt_base;
        return ret_222;
    }
    alg_hold_top = rh_1556;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_STRING))) {
        Value ret_223 = alg_literal("String");
        alg_root_top = rt_base;
        return ret_223;
    }
    alg_hold_top = rh_1556;
    Value ret_224 = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_value}, 1));
    alg_root_top = rt_base;
    return ret_224;
    alg_hold_top = rh_1556;
    Value ret_225 = alg_nil();
    alg_root_top = rt_base;
    return ret_225;
}

static Value m_typechecker_classnameof_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_obj = args[0];
    (void)v_obj;
    alg_root(&v_obj, 1);
    int32_t rh_1557 = alg_hold_top;
    {
        AlgFrame frame_226;
        alg_push_frame(&frame_226);
        if (ALG_SETJMP(frame_226.jump) == 0) {
            {
                int32_t rh_1558 = alg_hold_top;
                volatile Value ret_227 = alg_hold(alg_property(v_obj, "ClassName"));
                alg_pop_frame();
                alg_root_top = rt_base;
                return ret_227;
                alg_hold_top = rh_1558;
            }
            alg_pop_frame();
        }
        else {
            static const char *names_226[] = {"String"};
            int32_t which_226 = alg_handler(frame_226.raised, names_226, 1);
            if (which_226 == 0) {
                {
                    int32_t rt_1559 = alg_root_top;
                    volatile Value v_e = frame_226.raised;
                    (void)v_e;
                    alg_root(&v_e, 1);
                    volatile Value ret_228 = alg_literal("");
                    alg_root_top = rt_base;
                    return ret_228;
                    alg_root_top = rt_1559;
                }
            }
            else {
                alg_raise(frame_226.raised);
            }
        }
    }
    alg_hold_top = rh_1557;
    volatile Value ret_229 = alg_nil();
    alg_root_top = rt_base;
    return ret_229;
}

Value f_rejects(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    volatile Value v_source = alg_param_of(args[0], "String", "Rejects");
    (void)v_source;
    alg_root(&v_source, 1);
    int32_t rh_1560 = alg_hold_top;
    volatile Value v_thescanner = alg_hold(alg_new(k_scanner, (Value[]){v_source}, 1));
    (void)v_thescanner;
    alg_root(&v_thescanner, 1);
    alg_hold_top = rh_1560;
    volatile Value v_theparser = alg_hold(alg_new(k_parser, (Value[]){alg_hold(alg_invoke(v_thescanner, "ScanTokens", NULL, 0))}, 1));
    (void)v_theparser;
    alg_root(&v_theparser, 1);
    alg_hold_top = rh_1560;
    {
        AlgFrame frame_230;
        alg_push_frame(&frame_230);
        if (ALG_SETJMP(frame_230.jump) == 0) {
            {
                int32_t rh_1561 = alg_hold_top;
                (void)(alg_hold((q_0 = alg_hold(alg_new(k_typechecker, NULL, 0)), alg_invoke(q_0, "Resolve", (Value[]){alg_hold(alg_invoke(v_theparser, "Parse", NULL, 0))}, 1))));
                alg_hold_top = rh_1561;
            }
            alg_pop_frame();
        }
        else {
            static const char *names_230[] = {"String"};
            int32_t which_230 = alg_handler(frame_230.raised, names_230, 1);
            if (which_230 == 0) {
                {
                    int32_t rt_1562 = alg_root_top;
                    volatile Value v_e = frame_230.raised;
                    (void)v_e;
                    alg_root(&v_e, 1);
                    volatile Value ret_231 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_231;
                    alg_root_top = rt_1562;
                }
            }
            else {
                alg_raise(frame_230.raised);
            }
        }
    }
    alg_hold_top = rh_1560;
    volatile Value ret_232 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_232;
    alg_hold_top = rh_1560;
    volatile Value ret_233 = alg_nil();
    alg_root_top = rt_base;
    return ret_233;
}

Value f_candidates(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0, q_1, q_2;
    alg_arity(count, 3);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_source = alg_param_of(args[0], "String", "Candidates");
    (void)v_source;
    alg_root(&v_source, 1);
    Value v_name = alg_param_of(args[1], "String", "Candidates");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_count = alg_param_of(args[2], "Integer", "Candidates");
    (void)v_count;
    alg_root(&v_count, 1);
    int32_t rh_1563 = alg_hold_top;
    Value v_thescanner = alg_hold(alg_new(k_scanner, (Value[]){v_source}, 1));
    (void)v_thescanner;
    alg_root(&v_thescanner, 1);
    alg_hold_top = rh_1563;
    Value v_theparser = alg_hold(alg_new(k_parser, (Value[]){alg_hold(alg_invoke(v_thescanner, "ScanTokens", NULL, 0))}, 1));
    (void)v_theparser;
    alg_root(&v_theparser, 1);
    alg_hold_top = rh_1563;
    Value v_thechecker = alg_hold(alg_new(k_typechecker, NULL, 0));
    (void)v_thechecker;
    alg_root(&v_thechecker, 1);
    alg_hold_top = rh_1563;
    (void)(alg_hold((q_0 = alg_hold(v_thechecker), alg_invoke(q_0, "Resolve", (Value[]){alg_hold(alg_invoke(v_theparser, "Parse", NULL, 0))}, 1))));
    alg_hold_top = rh_1563;
    Value ret_234 = alg_hold((q_1 = alg_hold(v_thechecker), q_2 = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1)), alg_invoke(q_1, "CandidatesFor", (Value[]){q_2, v_count}, 2)));
    alg_root_top = rt_base;
    return ret_234;
    alg_hold_top = rh_1563;
    Value ret_235 = alg_nil();
    alg_root_top = rt_base;
    return ret_235;
}

Value f_memberwarnings(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_source = alg_param_of(args[0], "String", "MemberWarnings");
    (void)v_source;
    alg_root(&v_source, 1);
    int32_t rh_1564 = alg_hold_top;
    Value v_total = alg_nil();
    (void)v_total;
    alg_root(&v_total, 1);
    alg_hold_top = rh_1564;
    Value v_thescanner = alg_hold(alg_new(k_scanner, (Value[]){v_source}, 1));
    (void)v_thescanner;
    alg_root(&v_thescanner, 1);
    alg_hold_top = rh_1564;
    Value v_theparser = alg_hold(alg_new(k_parser, (Value[]){alg_hold(alg_invoke(v_thescanner, "ScanTokens", NULL, 0))}, 1));
    (void)v_theparser;
    alg_root(&v_theparser, 1);
    alg_hold_top = rh_1564;
    Value v_thechecker = alg_hold(alg_new(k_typechecker, NULL, 0));
    (void)v_thechecker;
    alg_root(&v_thechecker, 1);
    alg_hold_top = rh_1564;
    (void)(alg_hold((q_0 = alg_hold(v_thechecker), alg_invoke(q_0, "Resolve", (Value[]){alg_hold(alg_invoke(v_theparser, "Parse", NULL, 0))}, 1))));
    alg_hold_top = rh_1564;
    (void)((v_total = alg_int(0)));
    alg_hold_top = rh_1564;
    {
        int32_t rt_1565 = alg_root_top;
        Value loop_236 = alg_iterable(alg_hold(alg_property(v_thechecker, "Warned")));
        (void)loop_236;
        alg_root(&loop_236, 1);
        for (int32_t at_236 = 0; at_236 < alg_iterable_count(loop_236); at_236++) {
            alg_safe_point();
            int32_t rt_1566 = alg_root_top;
            Value v_key = alg_iterable_at(loop_236, at_236);
            (void)v_key;
            alg_root(&v_key, 1);
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_pos(alg_hold(alg_str(v_key)), alg_literal("member:"))), alg_int(0))))) {
                (void)((v_total = alg_hold(alg_add(v_total, alg_int(1)))));
            }
            alg_root_top = rt_1566;
        }
        alg_root_top = rt_1565;
    }
    alg_hold_top = rh_1564;
    Value ret_237 = v_total;
    alg_root_top = rt_base;
    return ret_237;
    alg_hold_top = rh_1564;
    Value ret_238 = alg_nil();
    alg_root_top = rt_base;
    return ret_238;
}

static Value *roots_TypeChecker[] = {
    &k_typelookup,
    &fn_foldedbuiltins,
    &v_builtinVnames,
    &k_typechecker,
    &fn_rejects,
    &fn_candidates,
    &fn_memberwarnings,
    &v_hider,
};

void init_TypeChecker(void) {
    alg_roots(roots_TypeChecker, 8);
    k_typelookup = alg_class("TypeLookup", alg_nil());
    k_typechecker = alg_class("TypeChecker", alg_nil());
    alg_class_field(k_typelookup, "Scopes", "List");
    alg_class_field(k_typelookup, "LocalFloor", "Integer");
    alg_class_field(k_typelookup, "Types", "Map");
    alg_class_field(k_typelookup, "Parents", "Map");
    alg_class_field(k_typelookup, "Inferred", "TypeLookup");
    alg_class_field(k_typelookup, "DeclaredTypes", "Set");
    alg_class_field(k_typelookup, "Generics", "TypeLookup");
    alg_class_field(k_typelookup, "CurrentClassName", "String");
    alg_class_initializer(k_typelookup, i_typelookup);
    alg_class_method(k_typelookup, "SetType", m_typelookup_settype_2_string_string, 2, t_typelookup_settype_2_string_string);
    alg_class_method(k_typelookup, "GetType", m_typelookup_gettype_1_string, 1, t_typelookup_gettype_1_string);
    alg_class_method(k_typelookup, "InScope", m_typelookup_inscope_1_string, 1, t_typelookup_inscope_1_string);
    alg_class_method(k_typelookup, "InLocalScope", m_typelookup_inlocalscope_1_string, 1, t_typelookup_inlocalscope_1_string);
    alg_class_method(k_typelookup, "BeginScope", m_typelookup_beginscope_0, 0, NULL);
    alg_class_method(k_typelookup, "BeginUnitScope", m_typelookup_beginunitscope_0, 0, NULL);
    alg_class_method(k_typelookup, "EndUnitScope", m_typelookup_endunitscope_1_integer, 1, t_typelookup_endunitscope_1_integer);
    alg_class_method(k_typelookup, "EndScope", m_typelookup_endscope_0, 0, NULL);
    fn_foldedbuiltins = alg_closure("FoldedBuiltins", f_foldedbuiltins, NULL, 0, 0, NULL);
    alg_class_field(k_typechecker, "Lookup", "TypeLookup");
    alg_class_field(k_typechecker, "CurrentReturn", "String");
    alg_class_field(k_typechecker, "PrivateMembers", "Map");
    alg_class_field(k_typechecker, "PropertyMembers", "Map");
    alg_class_field(k_typechecker, "Members", "Map");
    alg_class_field(k_typechecker, "BuiltinTypes", "Map");
    alg_class_field(k_typechecker, "Overloads", "Map");
    alg_class_field(k_typechecker, "Subprograms", "Set");
    alg_class_field(k_typechecker, "PublicSubprograms", "Map");
    alg_class_field(k_typechecker, "ExportedInferred", "Map");
    alg_class_field(k_typechecker, "VisibleSubprograms", "Set");
    alg_class_field(k_typechecker, "Arities", "Map");
    alg_class_field(k_typechecker, "Variadics", "Map");
    alg_class_field(k_typechecker, "Signatures", "Set");
    alg_class_field(k_typechecker, "Warned", "Set");
    alg_class_initializer(k_typechecker, i_typechecker);
    alg_class_method(k_typechecker, "Init", m_typechecker_init_0, 0, NULL);
    alg_class_method(k_typechecker, "HiddenBy", m_typechecker_hiddenby_2_string_string, 2, t_typechecker_hiddenby_2_string_string);
    alg_class_method(k_typechecker, "TypeOfReceiver", m_typechecker_typeofreceiver_1, 1, t_typechecker_typeofreceiver_1);
    alg_class_method(k_typechecker, "PropertiesOf", m_typechecker_propertiesof_1, 1, t_typechecker_propertiesof_1);
    alg_class_method(k_typechecker, "MembersOf", m_typechecker_membersof_1, 1, t_typechecker_membersof_1);
    alg_class_method(k_typechecker, "DeclaresMember", m_typechecker_declaresmember_2_string_string, 2, t_typechecker_declaresmember_2_string_string);
    alg_class_method(k_typechecker, "DeclaresProperty", m_typechecker_declaresproperty_2_string_string, 2, t_typechecker_declaresproperty_2_string_string);
    alg_class_method(k_typechecker, "ElementOf", m_typechecker_elementof_1, 1, t_typechecker_elementof_1);
    alg_class_method(k_typechecker, "CheckElement", m_typechecker_checkelement_3_string_string_token, 3, t_typechecker_checkelement_3_string_string_token);
    alg_class_method(k_typechecker, "InsertedAt", m_typechecker_insertedat_1_string, 1, t_typechecker_insertedat_1_string);
    alg_class_method(k_typechecker, "CheckLiteral", m_typechecker_checkliteral_3_string_token, 3, t_typechecker_checkliteral_3_string_token);
    alg_class_method(k_typechecker, "CheckVisibility", m_typechecker_checkvisibility_2_token, 2, t_typechecker_checkvisibility_2_token);
    alg_class_method(k_typechecker, "Assignable", m_typechecker_assignable_2_string_string, 2, t_typechecker_assignable_2_string_string);
    alg_class_method(k_typechecker, "Mismatch", m_typechecker_mismatch_3_token_string_string, 3, t_typechecker_mismatch_3_token_string_string);
    alg_class_method(k_typechecker, "Resolve", m_typechecker_resolve_1_list, 1, t_typechecker_resolve_1_list);
    alg_class_method(k_typechecker, "OwnSubprogram", m_typechecker_ownsubprogram_2_list_string, 2, t_typechecker_ownsubprogram_2_list_string);
    alg_class_method(k_typechecker, "SubprogramsVisibleIn", m_typechecker_subprogramsvisiblein_1_list, 1, t_typechecker_subprogramsvisiblein_1_list);
    alg_class_method(k_typechecker, "ClaimInferred", m_typechecker_claiminferred_1, 1, t_typechecker_claiminferred_1);
    alg_class_method(k_typechecker, "AdoptInferred", m_typechecker_adoptinferred_1_string, 1, t_typechecker_adoptinferred_1_string);
    alg_class_method(k_typechecker, "UnreachableSubprogram", m_typechecker_unreachablesubprogram_1_string, 1, t_typechecker_unreachablesubprogram_1_string);
    alg_class_method(k_typechecker, "MapType", m_typechecker_maptype_1, 1, t_typechecker_maptype_1);
    alg_class_method(k_typechecker, "Check", m_typechecker_check_1, 1, t_typechecker_check_1);
    alg_class_method(k_typechecker, "CheckFunction", m_typechecker_checkfunction_1, 1, t_typechecker_checkfunction_1);
    alg_class_method(k_typechecker, "RecordArity", m_typechecker_recordarity_2_string, 2, t_typechecker_recordarity_2_string);
    alg_class_method(k_typechecker, "CandidatesFor", m_typechecker_candidatesfor_2_string_integer, 2, t_typechecker_candidatesfor_2_string_integer);
    alg_class_method(k_typechecker, "WarnIfDynamic", m_typechecker_warnifdynamic_1, 1, t_typechecker_warnifdynamic_1);
    alg_class_method(k_typechecker, "WarnIfNoArity", m_typechecker_warnifnoarity_1, 1, t_typechecker_warnifnoarity_1);
    alg_class_method(k_typechecker, "WarnIfMemberPassedOver", m_typechecker_warnifmemberpassedover_1, 1, t_typechecker_warnifmemberpassedover_1);
    alg_class_method(k_typechecker, "WarnIfBitwiseMeant", m_typechecker_warnifbitwisemeant_2_token_string, 2, t_typechecker_warnifbitwisemeant_2_token_string);
    alg_class_method(k_typechecker, "WarnIfShadowed", m_typechecker_warnifshadowed_2_string, 2, t_typechecker_warnifshadowed_2_string);
    alg_class_method(k_typechecker, "Reduce", m_typechecker_reduce_1, 1, t_typechecker_reduce_1);
    alg_class_method(k_typechecker, "ReduceBinary", m_typechecker_reducebinary_1, 1, t_typechecker_reducebinary_1);
    alg_class_method(k_typechecker, "IsTextType", m_typechecker_istexttype_1_string, 1, t_typechecker_istexttype_1_string);
    alg_class_method(k_typechecker, "TypeOfValue", m_typechecker_typeofvalue_1, 1, t_typechecker_typeofvalue_1);
    alg_class_method(k_typechecker, "ClassNameOf", m_typechecker_classnameof_1, 1, t_typechecker_classnameof_1);
    fn_rejects = alg_closure("Rejects", f_rejects, NULL, 0, 1, t_f_rejects);
    fn_candidates = alg_closure("Candidates", f_candidates, NULL, 0, 3, t_f_candidates);
    fn_memberwarnings = alg_closure("MemberWarnings", f_memberwarnings, NULL, 0, 1, t_f_memberwarnings);
    int32_t rh_1317 = alg_hold_top;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    v_builtinVnames = alg_hold(f_foldedbuiltins(NULL, NULL, 0));
    d_builtinVnames = true;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    v_hider = alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("class Counter;"), alg_char_value(10))), alg_literal("private:"))), alg_char_value(10))), alg_literal("    var Count : Integer := 0;"))), alg_char_value(10))), alg_literal("begin"))), alg_char_value(10))), alg_literal("    procedure Bump();"))), alg_char_value(10))), alg_literal("    begin"))), alg_char_value(10))), alg_literal("        Count := Count + 1;"))), alg_char_value(10))), alg_literal("    end"))), alg_char_value(10))), alg_literal("private:"))), alg_char_value(10))), alg_literal("    procedure Advance();"))), alg_char_value(10))), alg_literal("    begin"))), alg_char_value(10))), alg_literal("    end"))), alg_char_value(10))), alg_literal("end"))), alg_char_value(10)));
    d_hider = true;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
    alg_hold_top = rh_1317;
}
