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
Value k_typelookup;
static const char *t_typelookup_settype_2_string_string[] = { "Symbol : String", "TheType : String" };
static const char *t_typelookup_gettype_1_string[] = { "Symbol : String" };
static const char *t_typelookup_inscope_1_string[] = { "Symbol : String" };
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
static const char *t_typechecker_unreachablesubprogram_1_string[] = { "Name : String" };
static const char *t_typechecker_maptype_1[] = { "TheStmt : Any" };
static const char *t_typechecker_check_1[] = { "TheStmt : Any" };
static const char *t_typechecker_checkfunction_1[] = { "TheFunction : Any" };
static const char *t_typechecker_recordarity_2_string[] = { "TheStmt : Any", "Folded : String" };
static const char *t_typechecker_candidatesfor_2_string_integer[] = { "Folded : String", "Count : Integer" };
static const char *t_typechecker_warnifdynamic_1[] = { "TheExpr : Any" };
static const char *t_typechecker_warnifnoarity_1[] = { "TheExpr : Any" };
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
Value v_hider;
bool d_hider;

static Value i_typelookup(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Scopes", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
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
    int32_t rh_1306 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_property(alg_property(v_this, "Scopes"), "IsEmpty")))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Types"), "Put", (Value[]){v_symbol, v_thetype}, 2)));
    } else {
        (void)(alg_hold((q_1 = alg_hold((q_0 = alg_hold(alg_property(v_this, "Scopes")), alg_subscript_get(q_0, alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)))))), q_2 = alg_hold(v_symbol), alg_invoke(q_1, "Put", (Value[]){q_2, v_thetype}, 2))));
    }
    alg_hold_top = rh_1306;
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
    int32_t rh_1307 = alg_hold_top;
    {
        int32_t rt_1308 = alg_root_top;
        int32_t rh_1309 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1309;
        {
            int32_t rh_1310 = alg_hold_top;
            for (; (alg_hold_top = rh_1310, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_1310, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_0, "Contains", (Value[]){v_symbol}, 1))))) {
                    Value ret_1 = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_1, "Get", (Value[]){v_symbol}, 1)))));
                    alg_root_top = rt_base;
                    return ret_1;
                }
            }
        }
        alg_hold_top = rh_1309;
        alg_root_top = rt_1308;
    }
    alg_hold_top = rh_1307;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Types"), "Contains", (Value[]){v_symbol}, 1)))) {
        Value ret_2 = alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "Types"), "Get", (Value[]){v_symbol}, 1))));
        alg_root_top = rt_base;
        return ret_2;
    }
    alg_hold_top = rh_1307;
    Value ret_3 = alg_literal("");
    alg_root_top = rt_base;
    return ret_3;
    alg_hold_top = rh_1307;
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
    int32_t rh_1311 = alg_hold_top;
    {
        int32_t rt_1312 = alg_root_top;
        int32_t rh_1313 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1313;
        {
            int32_t rh_1314 = alg_hold_top;
            for (; (alg_hold_top = rh_1314, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_1314, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_0, "Contains", (Value[]){v_symbol}, 1))))) {
                    Value ret_5 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_5;
                }
            }
        }
        alg_hold_top = rh_1313;
        alg_root_top = rt_1312;
    }
    alg_hold_top = rh_1311;
    Value ret_6 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_6;
    alg_hold_top = rh_1311;
    Value ret_7 = alg_nil();
    alg_root_top = rt_base;
    return ret_7;
}

static Value m_typelookup_beginscope_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1315 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Scopes")), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_hold(alg_map()))}, 1))));
    alg_hold_top = rh_1315;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Generics"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Generics"), "BeginScope", NULL, 0)));
    }
    alg_hold_top = rh_1315;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Inferred"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Inferred"), "BeginScope", NULL, 0)));
    }
    alg_hold_top = rh_1315;
    Value ret_8 = alg_nil();
    alg_root_top = rt_base;
    return ret_8;
}

static Value m_typelookup_endscope_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1316 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Scopes")), alg_invoke(q_0, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_1316;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Generics"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Generics"), "EndScope", NULL, 0)));
    }
    alg_hold_top = rh_1316;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Inferred"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Inferred"), "EndScope", NULL, 0)));
    }
    alg_hold_top = rh_1316;
    Value ret_9 = alg_nil();
    alg_root_top = rt_base;
    return ret_9;
}

Value f_foldedbuiltins(Value **cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 0);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    int32_t rh_1317 = alg_hold_top;
    Value v_names = alg_nil();
    (void)v_names;
    alg_root(&v_names, 1);
    alg_hold_top = rh_1317;
    (void)((v_names = alg_hold(alg_set())));
    alg_hold_top = rh_1317;
    {
        int32_t rt_1318 = alg_root_top;
        Value loop_10 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("Array")), alg_literal("AssertEqual")), alg_literal("AssertTrue")), alg_literal("Buffer")), alg_literal("ChDir")), alg_literal("Char")), alg_literal("clock")), alg_literal("Collect")), alg_literal("Copy")), alg_literal("Entries")), alg_literal("ErrorLn")), alg_literal("Fail")), alg_literal("Fields")), alg_literal("FileExists")), alg_literal("Foreign")), alg_literal("GetDir")), alg_literal("Halt")), alg_literal("Invoke")), alg_literal("Member")), alg_literal("New")), alg_literal("SetMember")), alg_literal("Length")), alg_literal("List")), alg_literal("Map")), alg_literal("MkDir")), alg_literal("Ord")), alg_literal("ParamCount")), alg_literal("ParamStr")), alg_literal("Pos")), alg_literal("Pred")), alg_literal("RmDir")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Str")), alg_literal("Succ")), alg_literal("TextFile")), alg_literal("ToLower")), alg_literal("ToUpper")), alg_literal("TypeOf")), alg_literal("Val")), alg_literal("Write")), alg_literal("WriteLn"))));
        (void)loop_10;
        alg_root(&loop_10, 1);
        for (int32_t at_10 = 0; at_10 < alg_iterable_count(loop_10); at_10++) {
            alg_safe_point();
            int32_t rt_1319 = alg_root_top;
            Value v_name = alg_iterable_at(loop_10, at_10);
            (void)v_name;
            alg_root(&v_name, 1);
            (void)(alg_hold((q_0 = alg_hold(v_names), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_name))}, 1))}, 1))));
            alg_root_top = rt_1319;
        }
        alg_root_top = rt_1318;
    }
    alg_hold_top = rh_1317;
    Value ret_11 = v_names;
    alg_root_top = rt_base;
    return ret_11;
    alg_hold_top = rh_1317;
    Value ret_12 = alg_nil();
    alg_root_top = rt_base;
    return ret_12;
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
    int32_t rh_1320 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(v_this), alg_set_property(q_0, "Lookup", alg_hold(alg_new(k_typelookup, NULL, 0))))));
    alg_hold_top = rh_1320;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Lookup")), alg_set_property(q_1, "Generics", alg_hold(alg_new(k_typelookup, NULL, 0))))));
    alg_hold_top = rh_1320;
    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Lookup")), alg_set_property(q_2, "Inferred", alg_hold(alg_new(k_typelookup, NULL, 0))))));
    alg_hold_top = rh_1320;
    {
        int32_t rt_1321 = alg_root_top;
        Value loop_13 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("List")), alg_literal("Map")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Array"))));
        (void)loop_13;
        alg_root(&loop_13, 1);
        for (int32_t at_13 = 0; at_13 < alg_iterable_count(loop_13); at_13++) {
            alg_safe_point();
            int32_t rt_1322 = alg_root_top;
            Value v_kind = alg_iterable_at(loop_13, at_13);
            (void)v_kind;
            alg_root(&v_kind, 1);
            {
                int32_t rh_1323 = alg_hold_top;
                (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_3, "SetType", (Value[]){alg_hold(alg_add(v_kind, alg_literal("::Length"))), alg_literal("Integer")}, 2))));
                alg_hold_top = rh_1323;
                (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_4, "SetType", (Value[]){alg_hold(alg_add(v_kind, alg_literal("::IsEmpty"))), alg_literal("Boolean")}, 2))));
                alg_hold_top = rh_1323;
                (void)(alg_hold((q_5 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_5, "SetType", (Value[]){alg_hold(alg_add(v_kind, alg_literal("::Contains"))), alg_literal("Boolean")}, 2))));
                alg_hold_top = rh_1323;
            }
            alg_root_top = rt_1322;
        }
        alg_root_top = rt_1321;
    }
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("List::IndexOf"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Array::IndexOf"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Map::Keys"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Map::Values"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Set::ToList"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("TextFile::ReadLn"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("TextFile::Eof"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::Text"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::Length"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::IsEmpty"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::GetInt"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Length"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Pos"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Copy"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Str"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Array"), alg_literal("Array")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("List"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Map"), alg_literal("Map")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Set"), alg_literal("Set")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Stack"), alg_literal("Stack")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer"), alg_literal("Buffer")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("TextFile"), alg_literal("TextFile")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("FileExists"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamCount"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamStr"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Write"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("WriteLn"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("MkDir"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("RmDir"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ChDir"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("GetDir"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Entries"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Ord"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Char"), alg_literal("Char")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("clock"), alg_literal("Double")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Copy"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Str"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamStr"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Length"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Pos"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Ord"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamCount"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1320;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("FileExists"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1320;
    {
        int32_t rt_1324 = alg_root_top;
        Value loop_14 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("Length")), alg_literal("Pos")), alg_literal("Copy")), alg_literal("Str")), alg_literal("Array")), alg_literal("List")), alg_literal("Map")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Buffer")), alg_literal("TextFile")), alg_literal("FileExists")), alg_literal("ParamCount")), alg_literal("ParamStr")), alg_literal("Write")), alg_literal("WriteLn")), alg_literal("Ord")), alg_literal("Val")), alg_literal("Char")), alg_literal("clock")), alg_literal("ToUpper")), alg_literal("ToLower")), alg_literal("MkDir")), alg_literal("RmDir")), alg_literal("ChDir")), alg_literal("GetDir")), alg_literal("Entries"))));
        (void)loop_14;
        alg_root(&loop_14, 1);
        for (int32_t at_14 = 0; at_14 < alg_iterable_count(loop_14); at_14++) {
            alg_safe_point();
            int32_t rt_1325 = alg_root_top;
            Value v_name = alg_iterable_at(loop_14, at_14);
            (void)v_name;
            alg_root(&v_name, 1);
            (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "BuiltinTypes")), q_7 = alg_hold(v_name), alg_invoke(q_6, "Put", (Value[]){q_7, alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "GetType", (Value[]){v_name}, 1))}, 2))));
            alg_root_top = rt_1325;
        }
        alg_root_top = rt_1324;
    }
    alg_hold_top = rh_1320;
    {
        int32_t rt_1326 = alg_root_top;
        Value loop_15 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("Any")), alg_literal("Boolean")), alg_literal("Integer")), alg_literal("Double")), alg_literal("String")), alg_literal("Char")), alg_literal("List")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Array")), alg_literal("Map")), alg_literal("TextFile")), alg_literal("Buffer")), alg_literal("Pointer")), alg_literal("Byte")), alg_literal("Word")), alg_literal("Short"))));
        (void)loop_15;
        alg_root(&loop_15, 1);
        for (int32_t at_15 = 0; at_15 < alg_iterable_count(loop_15); at_15++) {
            alg_safe_point();
            int32_t rt_1327 = alg_root_top;
            Value v_name = alg_iterable_at(loop_15, at_15);
            (void)v_name;
            alg_root(&v_name, 1);
            (void)(alg_hold((q_8 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_8, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))));
            alg_root_top = rt_1327;
        }
        alg_root_top = rt_1326;
    }
    alg_hold_top = rh_1320;
    Value ret_16 = alg_nil();
    alg_root_top = rt_base;
    return ret_16;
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
    int32_t rh_1328 = alg_hold_top;
    Value v_at = alg_nil();
    (void)v_at;
    alg_root(&v_at, 1);
    alg_hold_top = rh_1328;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1328;
    (void)((v_at = v_thetype));
    alg_hold_top = rh_1328;
    (void)((v_seen = alg_hold(alg_list())));
    alg_hold_top = rh_1328;
    {
        int32_t rh_1329 = alg_hold_top;
        while ((alg_hold_top = rh_1329, alg_truthy(alg_hold((or_1 = alg_hold((or_0 = alg_hold(alg_not_equal(v_at, alg_literal(""))), !alg_truthy(or_0) ? or_0 : alg_hold(alg_not_equal(v_at, alg_literal("Any"))))), !alg_truthy(or_1) ? or_1 : alg_hold(alg_not(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_at}, 1))))))))) {
            alg_safe_point();
            {
                int32_t rh_1330 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_at}, 1)));
                alg_hold_top = rh_1330;
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "PrivateMembers"), "Contains", (Value[]){v_at}, 1)))) {
                    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_invoke(alg_property(v_this, "PrivateMembers"), "Get", (Value[]){v_at}, 1)), alg_invoke(q_0, "Contains", (Value[]){v_member}, 1))))) {
                        Value ret_17 = v_at;
                        alg_root_top = rt_base;
                        return ret_17;
                    }
                }
                alg_hold_top = rh_1330;
                (void)((v_at = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_at}, 1)))))));
                alg_hold_top = rh_1330;
                if (alg_truthy(alg_hold(alg_equal(v_at, alg_literal("nil"))))) {
                    (void)((v_at = alg_literal("")));
                }
                alg_hold_top = rh_1330;
            }
        }
    }
    alg_hold_top = rh_1328;
    Value ret_18 = alg_literal("");
    alg_root_top = rt_base;
    return ret_18;
    alg_hold_top = rh_1328;
    Value ret_19 = alg_nil();
    alg_root_top = rt_base;
    return ret_19;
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
    int32_t rh_1331 = alg_hold_top;
    Value v_thetype = alg_nil();
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    alg_hold_top = rh_1331;
    (void)((v_thetype = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_obj}, 1))));
    alg_hold_top = rh_1331;
    if (alg_truthy(alg_hold((or_3 = (alg_hold((or_2 = alg_hold(alg_equal(v_thetype, alg_literal(""))), alg_truthy(or_2) ? or_2 : alg_hold(alg_equal(v_thetype, alg_literal("Any")))))), !alg_truthy(or_3) ? or_3 : alg_is(v_obj, "VariableExpr"))))) {
        {
            int32_t rt_1332 = alg_root_top;
            int32_t rh_1333 = alg_hold_top;
            Value v_deduced = alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_0, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_obj, "Name")), "Lexeme"))))}, 1)));
            (void)v_deduced;
            alg_root(&v_deduced, 1);
            alg_hold_top = rh_1333;
            if (alg_truthy(alg_hold(alg_not_equal(v_deduced, alg_literal(""))))) {
                Value ret_20 = v_deduced;
                alg_root_top = rt_base;
                return ret_20;
            }
            alg_hold_top = rh_1333;
            alg_root_top = rt_1332;
        }
    }
    alg_hold_top = rh_1331;
    Value ret_21 = v_thetype;
    alg_root_top = rt_base;
    return ret_21;
    alg_hold_top = rh_1331;
    Value ret_22 = alg_nil();
    alg_root_top = rt_base;
    return ret_22;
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
    int32_t rh_1334 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1334;
    (void)((v_found = alg_hold(alg_list())));
    alg_hold_top = rh_1334;
    {
        int32_t rt_1335 = alg_root_top;
        Value loop_23 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
        (void)loop_23;
        alg_root(&loop_23, 1);
        for (int32_t at_23 = 0; at_23 < alg_iterable_count(loop_23); at_23++) {
            alg_safe_point();
            int32_t rt_1336 = alg_root_top;
            Value v_method = alg_iterable_at(loop_23, at_23);
            (void)v_method;
            alg_root(&v_method, 1);
            if (alg_truthy(alg_hold(alg_property(v_method, "IsProperty")))) {
                (void)(alg_hold((q_0 = alg_hold(v_found), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))))}, 1))));
            }
            alg_root_top = rt_1336;
        }
        alg_root_top = rt_1335;
    }
    alg_hold_top = rh_1334;
    Value ret_24 = v_found;
    alg_root_top = rt_base;
    return ret_24;
    alg_hold_top = rh_1334;
    Value ret_25 = alg_nil();
    alg_root_top = rt_base;
    return ret_25;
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
    int32_t rh_1337 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1337;
    (void)((v_found = alg_hold(alg_list())));
    alg_hold_top = rh_1337;
    {
        int32_t rt_1338 = alg_root_top;
        Value loop_26 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
        (void)loop_26;
        alg_root(&loop_26, 1);
        for (int32_t at_26 = 0; at_26 < alg_iterable_count(loop_26); at_26++) {
            alg_safe_point();
            int32_t rt_1339 = alg_root_top;
            Value v_field = alg_iterable_at(loop_26, at_26);
            (void)v_field;
            alg_root(&v_field, 1);
            {
                int32_t rh_1340 = alg_hold_top;
                (void)(alg_hold((q_0 = alg_hold(v_found), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme"))))}, 1))));
                alg_hold_top = rh_1340;
            }
            alg_root_top = rt_1339;
        }
        alg_root_top = rt_1338;
    }
    alg_hold_top = rh_1337;
    {
        int32_t rt_1341 = alg_root_top;
        Value loop_27 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
        (void)loop_27;
        alg_root(&loop_27, 1);
        for (int32_t at_27 = 0; at_27 < alg_iterable_count(loop_27); at_27++) {
            alg_safe_point();
            int32_t rt_1342 = alg_root_top;
            Value v_method = alg_iterable_at(loop_27, at_27);
            (void)v_method;
            alg_root(&v_method, 1);
            {
                int32_t rh_1343 = alg_hold_top;
                (void)(alg_hold((q_1 = alg_hold(v_found), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))))}, 1))));
                alg_hold_top = rh_1343;
            }
            alg_root_top = rt_1342;
        }
        alg_root_top = rt_1341;
    }
    alg_hold_top = rh_1337;
    Value ret_28 = v_found;
    alg_root_top = rt_base;
    return ret_28;
    alg_hold_top = rh_1337;
    Value ret_29 = alg_nil();
    alg_root_top = rt_base;
    return ret_29;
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
    int32_t rh_1344 = alg_hold_top;
    Value v_at = alg_nil();
    (void)v_at;
    alg_root(&v_at, 1);
    alg_hold_top = rh_1344;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1344;
    (void)((v_at = v_thetype));
    alg_hold_top = rh_1344;
    (void)((v_seen = alg_hold(alg_list())));
    alg_hold_top = rh_1344;
    {
        int32_t rh_1345 = alg_hold_top;
        while ((alg_hold_top = rh_1345, alg_truthy(alg_hold((or_5 = alg_hold((or_4 = alg_hold(alg_not_equal(v_at, alg_literal(""))), !alg_truthy(or_4) ? or_4 : alg_hold(alg_not_equal(v_at, alg_literal("Any"))))), !alg_truthy(or_5) ? or_5 : alg_hold(alg_not(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_at}, 1))))))))) {
            alg_safe_point();
            {
                int32_t rh_1346 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_at}, 1)));
                alg_hold_top = rh_1346;
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Members"), "Contains", (Value[]){v_at}, 1)))) {
                    {
                        int32_t rh_1347 = alg_hold_top;
                        {
                            int32_t rt_1348 = alg_root_top;
                            Value loop_30 = alg_iterable(alg_hold(alg_invoke(alg_property(v_this, "Members"), "Get", (Value[]){v_at}, 1)));
                            (void)loop_30;
                            alg_root(&loop_30, 1);
                            for (int32_t at_30 = 0; at_30 < alg_iterable_count(loop_30); at_30++) {
                                alg_safe_point();
                                int32_t rt_1349 = alg_root_top;
                                Value v_each = alg_iterable_at(loop_30, at_30);
                                (void)v_each;
                                alg_root(&v_each, 1);
                                {
                                    int32_t rh_1350 = alg_hold_top;
                                    if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_each))}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_member}, 1))))))) {
                                        Value ret_31 = v_at;
                                        alg_root_top = rt_base;
                                        return ret_31;
                                    }
                                    alg_hold_top = rh_1350;
                                }
                                alg_root_top = rt_1349;
                            }
                            alg_root_top = rt_1348;
                        }
                        alg_hold_top = rh_1347;
                    }
                }
                alg_hold_top = rh_1346;
                (void)((v_at = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_at}, 1)))))));
                alg_hold_top = rh_1346;
                if (alg_truthy(alg_hold(alg_equal(v_at, alg_literal("nil"))))) {
                    (void)((v_at = alg_literal("")));
                }
                alg_hold_top = rh_1346;
            }
        }
    }
    alg_hold_top = rh_1344;
    Value ret_32 = alg_literal("");
    alg_root_top = rt_base;
    return ret_32;
    alg_hold_top = rh_1344;
    Value ret_33 = alg_nil();
    alg_root_top = rt_base;
    return ret_33;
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
    int32_t rh_1351 = alg_hold_top;
    Value v_at = alg_nil();
    (void)v_at;
    alg_root(&v_at, 1);
    alg_hold_top = rh_1351;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1351;
    (void)((v_at = v_thetype));
    alg_hold_top = rh_1351;
    (void)((v_seen = alg_hold(alg_list())));
    alg_hold_top = rh_1351;
    {
        int32_t rh_1352 = alg_hold_top;
        while ((alg_hold_top = rh_1352, alg_truthy(alg_hold((or_7 = alg_hold((or_6 = alg_hold(alg_not_equal(v_at, alg_literal(""))), !alg_truthy(or_6) ? or_6 : alg_hold(alg_not_equal(v_at, alg_literal("Any"))))), !alg_truthy(or_7) ? or_7 : alg_hold(alg_not(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_at}, 1))))))))) {
            alg_safe_point();
            {
                int32_t rh_1353 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_at}, 1)));
                alg_hold_top = rh_1353;
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "PropertyMembers"), "Contains", (Value[]){v_at}, 1)))) {
                    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_invoke(alg_property(v_this, "PropertyMembers"), "Get", (Value[]){v_at}, 1)), alg_invoke(q_0, "Contains", (Value[]){v_member}, 1))))) {
                        Value ret_34 = v_at;
                        alg_root_top = rt_base;
                        return ret_34;
                    }
                }
                alg_hold_top = rh_1353;
                (void)((v_at = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_at}, 1)))))));
                alg_hold_top = rh_1353;
                if (alg_truthy(alg_hold(alg_equal(v_at, alg_literal("nil"))))) {
                    (void)((v_at = alg_literal("")));
                }
                alg_hold_top = rh_1353;
            }
        }
    }
    alg_hold_top = rh_1351;
    Value ret_35 = alg_literal("");
    alg_root_top = rt_base;
    return ret_35;
    alg_hold_top = rh_1351;
    Value ret_36 = alg_nil();
    alg_root_top = rt_base;
    return ret_36;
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
    int32_t rh_1354 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_obj}, 1)), alg_literal("VariableExpr"))))) {
        Value ret_37 = alg_literal("");
        alg_root_top = rt_base;
        return ret_37;
    }
    alg_hold_top = rh_1354;
    Value ret_38 = alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), alg_invoke(q_0, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_obj, "Name")), "Lexeme"))))}, 1)));
    alg_root_top = rt_base;
    return ret_38;
    alg_hold_top = rh_1354;
    Value ret_39 = alg_nil();
    alg_root_top = rt_base;
    return ret_39;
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
    int32_t rh_1355 = alg_hold_top;
    if (alg_truthy(alg_hold((or_8 = alg_hold(alg_equal(v_element, alg_literal(""))), alg_truthy(or_8) ? or_8 : alg_hold(alg_equal(v_element, alg_literal("Any"))))))) {
        Value ret_40 = alg_nil();
        alg_root_top = rt_base;
        return ret_40;
    }
    alg_hold_top = rh_1355;
    if (alg_truthy(alg_hold((or_9 = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_9) ? or_9 : alg_hold(alg_equal(v_actual, alg_literal("Any"))))))) {
        Value ret_41 = alg_nil();
        alg_root_top = rt_base;
        return ret_41;
    }
    alg_hold_top = rh_1355;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){v_element, v_actual}, 2)))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Mismatch", (Value[]){v_where, v_element, v_actual}, 3)));
    }
    alg_hold_top = rh_1355;
    Value ret_42 = alg_nil();
    alg_root_top = rt_base;
    return ret_42;
}

static Value m_typechecker_insertedat_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_member = alg_widen(args[0], "String");
    (void)v_member;
    alg_root(&v_member, 1);
    int32_t rh_1356 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1356;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_member}, 1))));
    alg_hold_top = rh_1356;
    if (alg_truthy(alg_hold(alg_equal(v_folded, alg_literal("add"))))) {
        Value ret_43 = alg_int(0);
        alg_root_top = rt_base;
        return ret_43;
    }
    alg_hold_top = rh_1356;
    if (alg_truthy(alg_hold(alg_equal(v_folded, alg_literal("push"))))) {
        Value ret_44 = alg_int(0);
        alg_root_top = rt_base;
        return ret_44;
    }
    alg_hold_top = rh_1356;
    if (alg_truthy(alg_hold(alg_equal(v_folded, alg_literal("put"))))) {
        Value ret_45 = alg_int(1);
        alg_root_top = rt_base;
        return ret_45;
    }
    alg_hold_top = rh_1356;
    Value ret_46 = alg_hold(alg_negate(alg_int(1)));
    alg_root_top = rt_base;
    return ret_46;
    alg_hold_top = rh_1356;
    Value ret_47 = alg_nil();
    alg_root_top = rt_base;
    return ret_47;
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
    int32_t rh_1357 = alg_hold_top;
    if (alg_truthy(alg_hold((or_10 = alg_hold(alg_equal(v_element, alg_literal(""))), alg_truthy(or_10) ? or_10 : alg_hold(alg_equal(v_element, alg_literal("Any"))))))) {
        Value ret_48 = alg_nil();
        alg_root_top = rt_base;
        return ret_48;
    }
    alg_hold_top = rh_1357;
    if (alg_truthy(alg_hold(alg_equal(v_initializer, alg_nil())))) {
        Value ret_49 = alg_nil();
        alg_root_top = rt_base;
        return ret_49;
    }
    alg_hold_top = rh_1357;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_initializer}, 1)), alg_literal("CollectionExpr"))))) {
        Value ret_50 = alg_nil();
        alg_root_top = rt_base;
        return ret_50;
    }
    alg_hold_top = rh_1357;
    {
        int32_t rt_1358 = alg_root_top;
        Value loop_51 = alg_iterable(alg_hold(alg_property(v_initializer, "Values")));
        (void)loop_51;
        alg_root(&loop_51, 1);
        for (int32_t at_51 = 0; at_51 < alg_iterable_count(loop_51); at_51++) {
            alg_safe_point();
            int32_t rt_1359 = alg_root_top;
            Value v_value = alg_iterable_at(loop_51, at_51);
            (void)v_value;
            alg_root(&v_value, 1);
            (void)(alg_hold((q_0 = alg_hold(v_element), q_1 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_value}, 1)), alg_invoke(v_this, "CheckElement", (Value[]){q_0, q_1, v_where}, 3))));
            alg_root_top = rt_1359;
        }
        alg_root_top = rt_1358;
    }
    alg_hold_top = rh_1357;
    Value ret_52 = alg_nil();
    alg_root_top = rt_base;
    return ret_52;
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
    int32_t rh_1360 = alg_hold_top;
    Value v_thetype = alg_nil();
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    alg_hold_top = rh_1360;
    (void)((v_thetype = alg_hold(alg_invoke(v_this, "TypeOfReceiver", (Value[]){v_obj}, 1))));
    alg_hold_top = rh_1360;
    Value v_owner = alg_hold((q_0 = alg_hold(v_thetype), alg_invoke(v_this, "HiddenBy", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(v_member, "Lexeme"))))}, 2)));
    (void)v_owner;
    alg_root(&v_owner, 1);
    alg_hold_top = rh_1360;
    if (alg_truthy(alg_hold((or_11 = alg_hold(alg_equal(v_owner, alg_literal(""))), alg_truthy(or_11) ? or_11 : alg_hold((q_1 = alg_hold(v_owner), alg_equal(q_1, alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"))))))))) {
        Value ret_53 = alg_nil();
        alg_root_top = rt_base;
        return ret_53;
    }
    alg_hold_top = rh_1360;
    alg_raise(alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_property(v_member, "Lexeme")))), alg_literal("' is private to "))), alg_add(q_2, v_owner))), alg_char_value(46))));
    alg_hold_top = rh_1360;
    Value ret_54 = alg_nil();
    alg_root_top = rt_base;
    return ret_54;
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
    int32_t rh_1361 = alg_hold_top;
    Value v_parent = alg_nil();
    (void)v_parent;
    alg_root(&v_parent, 1);
    alg_hold_top = rh_1361;
    (void)((v_expected = alg_hold(f_underlyingtype(NULL, (Value[]){v_expected}, 1))));
    alg_hold_top = rh_1361;
    (void)((v_actual = alg_hold(f_underlyingtype(NULL, (Value[]){v_actual}, 1))));
    alg_hold_top = rh_1361;
    if (alg_truthy(alg_hold((or_12 = alg_hold(alg_equal(v_expected, alg_literal(""))), alg_truthy(or_12) ? or_12 : alg_hold(alg_equal(v_actual, alg_literal(""))))))) {
        Value ret_55 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_55;
    }
    alg_hold_top = rh_1361;
    if (alg_truthy(alg_hold((or_13 = alg_hold(alg_equal(v_expected, alg_literal("Any"))), alg_truthy(or_13) ? or_13 : alg_hold(alg_equal(v_actual, alg_literal("Any"))))))) {
        Value ret_56 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_56;
    }
    alg_hold_top = rh_1361;
    if (alg_truthy(alg_hold(alg_equal(v_actual, alg_literal("Nil"))))) {
        Value ret_57 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_57;
    }
    alg_hold_top = rh_1361;
    if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){v_expected}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_actual}, 1))))))) {
        Value ret_58 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_58;
    }
    alg_hold_top = rh_1361;
    if (alg_truthy(alg_hold((or_14 = alg_hold(alg_equal(v_expected, alg_literal("Double"))), !alg_truthy(or_14) ? or_14 : alg_hold(alg_equal(v_actual, alg_literal("Integer"))))))) {
        Value ret_59 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_59;
    }
    alg_hold_top = rh_1361;
    if (alg_truthy(alg_hold((or_15 = alg_hold(alg_equal(v_expected, alg_literal("String"))), !alg_truthy(or_15) ? or_15 : alg_hold(alg_equal(v_actual, alg_literal("Char"))))))) {
        Value ret_60 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_60;
    }
    alg_hold_top = rh_1361;
    (void)((v_parent = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_actual}, 1)))))));
    alg_hold_top = rh_1361;
    {
        int32_t rh_1362 = alg_hold_top;
        while ((alg_hold_top = rh_1362, alg_truthy(alg_hold((or_16 = alg_hold(alg_not_equal(v_parent, alg_literal(""))), !alg_truthy(or_16) ? or_16 : alg_hold(alg_not_equal(v_parent, alg_literal("nil")))))))) {
            alg_safe_point();
            {
                int32_t rh_1363 = alg_hold_top;
                if (alg_truthy(alg_hold((q_2 = alg_hold(f_foldcase(NULL, (Value[]){v_expected}, 1)), alg_equal(q_2, alg_hold(f_foldcase(NULL, (Value[]){v_parent}, 1))))))) {
                    Value ret_61 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_61;
                }
                alg_hold_top = rh_1363;
                (void)((v_parent = alg_hold(alg_str(alg_hold((q_3 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_3, "Get", (Value[]){v_parent}, 1)))))));
                alg_hold_top = rh_1363;
            }
        }
    }
    alg_hold_top = rh_1361;
    Value ret_62 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_62;
    alg_hold_top = rh_1361;
    Value ret_63 = alg_nil();
    alg_root_top = rt_base;
    return ret_63;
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
    int32_t rh_1364 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1364;
    Value v_message = alg_nil();
    (void)v_message;
    alg_root(&v_message, 1);
    alg_hold_top = rh_1364;
    (void)((v_found = v_actual));
    alg_hold_top = rh_1364;
    if (alg_truthy(alg_hold(alg_equal(v_actual, alg_literal(""))))) {
        (void)((v_found = alg_literal("an untyped expression")));
    }
    alg_hold_top = rh_1364;
    (void)((v_message = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expected "), v_expected)), alg_literal(", found "))), alg_add(q_0, v_found))), alg_char_value(46)))));
    alg_hold_top = rh_1364;
    (void)(alg_hold(alg_invoke(alg_singleton(k_console), "Error", (Value[]){v_where, v_message}, 2)));
    alg_hold_top = rh_1364;
    Value ret_64 = v_message;
    alg_root_top = rt_base;
    return ret_64;
    alg_hold_top = rh_1364;
    Value ret_65 = alg_nil();
    alg_root_top = rt_base;
    return ret_65;
}

static Value m_typechecker_resolve_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_1365 = alg_hold_top;
    {
        int32_t rt_1366 = alg_root_top;
        Value loop_66 = alg_iterable(v_statements);
        (void)loop_66;
        alg_root(&loop_66, 1);
        for (int32_t at_66 = 0; at_66 < alg_iterable_count(loop_66); at_66++) {
            alg_safe_point();
            int32_t rt_1367 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_66, at_66);
            (void)v_statement;
            alg_root(&v_statement, 1);
            (void)(alg_hold(alg_invoke(v_this, "MapType", (Value[]){v_statement}, 1)));
            alg_root_top = rt_1367;
        }
        alg_root_top = rt_1366;
    }
    alg_hold_top = rh_1365;
    (void)(alg_set_property(v_this, "VisibleSubprograms", alg_hold(alg_invoke(v_this, "SubprogramsVisibleIn", (Value[]){v_statements}, 1))));
    alg_hold_top = rh_1365;
    {
        int32_t rt_1368 = alg_root_top;
        Value loop_67 = alg_iterable(v_statements);
        (void)loop_67;
        alg_root(&loop_67, 1);
        for (int32_t at_67 = 0; at_67 < alg_iterable_count(loop_67); at_67++) {
            alg_safe_point();
            int32_t rt_1369 = alg_root_top;
            Value v_thestatement = alg_iterable_at(loop_67, at_67);
            (void)v_thestatement;
            alg_root(&v_thestatement, 1);
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_thestatement}, 1)));
            alg_root_top = rt_1369;
        }
        alg_root_top = rt_1368;
    }
    alg_hold_top = rh_1365;
    Value ret_68 = alg_nil();
    alg_root_top = rt_base;
    return ret_68;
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
    int32_t rh_1370 = alg_hold_top;
    {
        int32_t rt_1371 = alg_root_top;
        Value loop_69 = alg_iterable(v_statements);
        (void)loop_69;
        alg_root(&loop_69, 1);
        for (int32_t at_69 = 0; at_69 < alg_iterable_count(loop_69); at_69++) {
            alg_safe_point();
            int32_t rt_1372 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_69, at_69);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            if (alg_truthy(alg_hold((or_17 = alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1)), alg_literal("FunctionStmt"))), !alg_truthy(or_17) ? or_17 : alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Literal")), alg_nil())))))) {
                if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)), alg_equal(q_0, v_folded))))) {
                    Value ret_70 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_70;
                }
            }
            alg_root_top = rt_1372;
        }
        alg_root_top = rt_1371;
    }
    alg_hold_top = rh_1370;
    Value ret_71 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_71;
    alg_hold_top = rh_1370;
    Value ret_72 = alg_nil();
    alg_root_top = rt_base;
    return ret_72;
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
    int32_t rh_1373 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1373;
    (void)((v_found = alg_hold(alg_set())));
    alg_hold_top = rh_1373;
    {
        int32_t rt_1374 = alg_root_top;
        Value loop_73 = alg_iterable(v_statements);
        (void)loop_73;
        alg_root(&loop_73, 1);
        for (int32_t at_73 = 0; at_73 < alg_iterable_count(loop_73); at_73++) {
            alg_safe_point();
            int32_t rt_1375 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_73, at_73);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rt_1376 = alg_root_top;
                int32_t rh_1377 = alg_hold_top;
                Value v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1));
                (void)v_kind;
                alg_root(&v_kind, 1);
                alg_hold_top = rh_1377;
                if (alg_truthy(alg_hold((or_18 = alg_hold(alg_equal(v_kind, alg_literal("FunctionStmt"))), !alg_truthy(or_18) ? or_18 : alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Literal")), alg_nil())))))) {
                    (void)(alg_hold((q_0 = alg_hold(v_found), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))}, 1))));
                }
                alg_hold_top = rh_1377;
                if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ModuleStmt"))))) {
                    {
                        int32_t rt_1378 = alg_root_top;
                        int32_t rh_1379 = alg_hold_top;
                        Value v_unit = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1));
                        (void)v_unit;
                        alg_root(&v_unit, 1);
                        alg_hold_top = rh_1379;
                        if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "PublicSubprograms"), "Contains", (Value[]){v_unit}, 1)))) {
                            {
                                int32_t rt_1380 = alg_root_top;
                                Value loop_74 = alg_iterable(alg_hold(alg_invoke((alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "PublicSubprograms"), "Get", (Value[]){v_unit}, 1), ALG_KIND_SET, "Set"))), "ToList", NULL, 0)));
                                (void)loop_74;
                                alg_root(&loop_74, 1);
                                for (int32_t at_74 = 0; at_74 < alg_iterable_count(loop_74); at_74++) {
                                    alg_safe_point();
                                    int32_t rt_1381 = alg_root_top;
                                    Value v_name = alg_iterable_at(loop_74, at_74);
                                    (void)v_name;
                                    alg_root(&v_name, 1);
                                    (void)(alg_hold((q_1 = alg_hold(v_found), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(v_name))}, 1))));
                                    alg_root_top = rt_1381;
                                }
                                alg_root_top = rt_1380;
                            }
                        }
                        alg_hold_top = rh_1379;
                        alg_root_top = rt_1378;
                    }
                }
                alg_hold_top = rh_1377;
                alg_root_top = rt_1376;
            }
            alg_root_top = rt_1375;
        }
        alg_root_top = rt_1374;
    }
    alg_hold_top = rh_1373;
    Value ret_75 = v_found;
    alg_root_top = rt_base;
    return ret_75;
    alg_hold_top = rh_1373;
    Value ret_76 = alg_nil();
    alg_root_top = rt_base;
    return ret_76;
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
    int32_t rh_1382 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1382;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))));
    alg_hold_top = rh_1382;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Subprograms"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_77 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_77;
    }
    alg_hold_top = rh_1382;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "VisibleSubprograms"), "Contains", (Value[]){v_folded}, 1)))) {
        Value ret_78 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_78;
    }
    alg_hold_top = rh_1382;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_0, "Contains", (Value[]){v_folded}, 1))))) {
        Value ret_79 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_79;
    }
    alg_hold_top = rh_1382;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "InScope", (Value[]){v_name}, 1)))) {
        Value ret_80 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_80;
    }
    alg_hold_top = rh_1382;
    Value ret_81 = alg_bool(true);
    alg_root_top = rt_base;
    return ret_81;
    alg_hold_top = rh_1382;
    Value ret_82 = alg_nil();
    alg_root_top = rt_base;
    return ret_82;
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
    int32_t rh_1383 = alg_hold_top;
    Value v_kind = alg_nil();
    (void)v_kind;
    alg_root(&v_kind, 1);
    alg_hold_top = rh_1383;
    (void)((v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1))));
    alg_hold_top = rh_1383;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ClassStmt"))))) {
        {
            int32_t rh_1384 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "PrivateMembers")), q_1 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_property(v_thestmt, "PrivateMembers"))}, 2))));
            alg_hold_top = rh_1384;
            (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "PropertyMembers")), q_3 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_invoke(v_this, "PropertiesOf", (Value[]){v_thestmt}, 1))}, 2))));
            alg_hold_top = rh_1384;
            (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "Members")), q_5 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_4, "Put", (Value[]){q_5, alg_hold(alg_invoke(v_this, "MembersOf", (Value[]){v_thestmt}, 1))}, 2))));
            alg_hold_top = rh_1384;
            (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Lookup")), q_7 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_6, "SetType", (Value[]){q_7, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
            alg_hold_top = rh_1384;
            (void)(alg_hold((q_8 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_8, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_hold_top = rh_1384;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Superclass")), alg_nil())))) {
                (void)(alg_hold((q_9 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), q_10 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_9, "Put", (Value[]){q_10, alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Superclass")), "Name")), "Lexeme"))}, 2))));
            }
            alg_hold_top = rh_1384;
            {
                int32_t rt_1385 = alg_root_top;
                Value loop_83 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
                (void)loop_83;
                alg_root(&loop_83, 1);
                for (int32_t at_83 = 0; at_83 < alg_iterable_count(loop_83); at_83++) {
                    alg_safe_point();
                    int32_t rt_1386 = alg_root_top;
                    Value v_field = alg_iterable_at(loop_83, at_83);
                    (void)v_field;
                    alg_root(&v_field, 1);
                    {
                        int32_t rh_1387 = alg_hold_top;
                        (void)(alg_hold((q_12 = alg_hold(alg_property(v_this, "Lookup")), q_13 = alg_hold((q_11 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_11, alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme"))))), alg_invoke(q_12, "SetType", (Value[]){q_13, alg_hold(alg_property(v_field, "TypeName"))}, 2))));
                        alg_hold_top = rh_1387;
                        (void)(alg_hold((q_14 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_15 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme")))), alg_invoke(q_14, "SetType", (Value[]){q_15, alg_hold(alg_property(v_field, "Generic"))}, 2))));
                        alg_hold_top = rh_1387;
                    }
                    alg_root_top = rt_1386;
                }
                alg_root_top = rt_1385;
            }
            alg_hold_top = rh_1384;
            {
                int32_t rt_1388 = alg_root_top;
                Value loop_84 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
                (void)loop_84;
                alg_root(&loop_84, 1);
                for (int32_t at_84 = 0; at_84 < alg_iterable_count(loop_84); at_84++) {
                    alg_safe_point();
                    int32_t rt_1389 = alg_root_top;
                    Value v_method = alg_iterable_at(loop_84, at_84);
                    (void)v_method;
                    alg_root(&v_method, 1);
                    (void)(alg_hold((q_17 = alg_hold(alg_property(v_this, "Lookup")), q_18 = alg_hold((q_16 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_16, alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))))), alg_invoke(q_17, "SetType", (Value[]){q_18, alg_hold(alg_property(v_method, "ReturnType"))}, 2))));
                    alg_root_top = rt_1389;
                }
                alg_root_top = rt_1388;
            }
            alg_hold_top = rh_1384;
        }
    }
    alg_hold_top = rh_1383;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ObjectStmt"))))) {
        {
            int32_t rh_1390 = alg_hold_top;
            (void)(alg_hold((q_19 = alg_hold(alg_property(v_this, "PrivateMembers")), q_20 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_19, "Put", (Value[]){q_20, alg_hold(alg_property(v_thestmt, "PrivateMembers"))}, 2))));
            alg_hold_top = rh_1390;
            (void)(alg_hold((q_21 = alg_hold(alg_property(v_this, "Members")), q_22 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_21, "Put", (Value[]){q_22, alg_hold(alg_invoke(v_this, "MembersOf", (Value[]){v_thestmt}, 1))}, 2))));
            alg_hold_top = rh_1390;
            (void)(alg_hold((q_23 = alg_hold(alg_property(v_this, "Lookup")), q_24 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_23, "SetType", (Value[]){q_24, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
            alg_hold_top = rh_1390;
            (void)(alg_hold((q_25 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_25, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_hold_top = rh_1390;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Superclass")), alg_nil())))) {
                (void)(alg_hold((q_26 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), q_27 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_26, "Put", (Value[]){q_27, alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Superclass")), "Name")), "Lexeme"))}, 2))));
            }
            alg_hold_top = rh_1390;
            {
                int32_t rt_1391 = alg_root_top;
                Value loop_85 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
                (void)loop_85;
                alg_root(&loop_85, 1);
                for (int32_t at_85 = 0; at_85 < alg_iterable_count(loop_85); at_85++) {
                    alg_safe_point();
                    int32_t rt_1392 = alg_root_top;
                    Value v_thefield = alg_iterable_at(loop_85, at_85);
                    (void)v_thefield;
                    alg_root(&v_thefield, 1);
                    {
                        int32_t rh_1393 = alg_hold_top;
                        (void)(alg_hold((q_29 = alg_hold(alg_property(v_this, "Lookup")), q_30 = alg_hold((q_28 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_28, alg_hold(alg_property(alg_hold(alg_property(v_thefield, "Name")), "Lexeme"))))), alg_invoke(q_29, "SetType", (Value[]){q_30, alg_hold(alg_property(v_thefield, "TypeName"))}, 2))));
                        alg_hold_top = rh_1393;
                        (void)(alg_hold((q_31 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_32 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thefield, "Name")), "Lexeme")))), alg_invoke(q_31, "SetType", (Value[]){q_32, alg_hold(alg_property(v_thefield, "Generic"))}, 2))));
                        alg_hold_top = rh_1393;
                    }
                    alg_root_top = rt_1392;
                }
                alg_root_top = rt_1391;
            }
            alg_hold_top = rh_1390;
            {
                int32_t rt_1394 = alg_root_top;
                Value loop_86 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
                (void)loop_86;
                alg_root(&loop_86, 1);
                for (int32_t at_86 = 0; at_86 < alg_iterable_count(loop_86); at_86++) {
                    alg_safe_point();
                    int32_t rt_1395 = alg_root_top;
                    Value v_themethod = alg_iterable_at(loop_86, at_86);
                    (void)v_themethod;
                    alg_root(&v_themethod, 1);
                    (void)(alg_hold((q_34 = alg_hold(alg_property(v_this, "Lookup")), q_35 = alg_hold((q_33 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_33, alg_hold(alg_property(alg_hold(alg_property(v_themethod, "Name")), "Lexeme"))))), alg_invoke(q_34, "SetType", (Value[]){q_35, alg_hold(alg_property(v_themethod, "ReturnType"))}, 2))));
                    alg_root_top = rt_1395;
                }
                alg_root_top = rt_1394;
            }
            alg_hold_top = rh_1390;
        }
    }
    alg_hold_top = rh_1383;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("FunctionStmt"))))) {
        {
            int32_t rt_1396 = alg_root_top;
            int32_t rh_1397 = alg_hold_top;
            Value v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1));
            (void)v_folded;
            alg_root(&v_folded, 1);
            alg_hold_top = rh_1397;
            Value v_signature = alg_hold((q_36 = alg_hold(alg_add(v_folded, alg_char_value(47))), alg_add(q_36, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length")))))));
            (void)v_signature;
            alg_root(&v_signature, 1);
            alg_hold_top = rh_1397;
            {
                int32_t rt_1398 = alg_root_top;
                Value loop_87 = alg_iterable(alg_hold(alg_property(v_thestmt, "ParamTypes")));
                (void)loop_87;
                alg_root(&loop_87, 1);
                for (int32_t at_87 = 0; at_87 < alg_iterable_count(loop_87); at_87++) {
                    alg_safe_point();
                    int32_t rt_1399 = alg_root_top;
                    Value v_paramtype = alg_iterable_at(loop_87, at_87);
                    (void)v_paramtype;
                    alg_root(&v_paramtype, 1);
                    (void)((v_signature = alg_hold((q_37 = alg_hold(alg_add(v_signature, alg_char_value(47))), alg_add(q_37, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_paramtype))}, 1)))))));
                    alg_root_top = rt_1399;
                }
                alg_root_top = rt_1398;
            }
            alg_hold_top = rh_1397;
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Signatures"), "Contains", (Value[]){v_signature}, 1)))))) {
                {
                    int32_t rt_1400 = alg_root_top;
                    int32_t rh_1401 = alg_hold_top;
                    (void)(alg_hold(alg_invoke(alg_property(v_this, "Signatures"), "Add", (Value[]){v_signature}, 1)));
                    alg_hold_top = rh_1401;
                    Value v_seen = alg_int(0);
                    (void)v_seen;
                    alg_root(&v_seen, 1);
                    alg_hold_top = rh_1401;
                    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Overloads"), "Contains", (Value[]){v_folded}, 1)))) {
                        (void)((v_seen = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Overloads"), "Get", (Value[]){v_folded}, 1), ALG_KIND_INTEGER, "Integer"))));
                    }
                    alg_hold_top = rh_1401;
                    (void)(alg_hold((q_38 = alg_hold(alg_property(v_this, "Overloads")), q_39 = alg_hold(v_folded), alg_invoke(q_38, "Put", (Value[]){q_39, alg_hold(alg_add(v_seen, alg_int(1)))}, 2))));
                    alg_hold_top = rh_1401;
                    (void)(alg_hold(alg_invoke(v_this, "RecordArity", (Value[]){v_thestmt, v_folded}, 2)));
                    alg_hold_top = rh_1401;
                    alg_root_top = rt_1400;
                }
            }
            alg_hold_top = rh_1397;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Literal")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(alg_property(v_this, "Subprograms"), "Add", (Value[]){v_folded}, 1)));
            }
            alg_hold_top = rh_1397;
            (void)(alg_hold((q_40 = alg_hold(alg_property(v_this, "Lookup")), q_41 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_40, "SetType", (Value[]){q_41, alg_hold(alg_property(v_thestmt, "ReturnType"))}, 2))));
            alg_hold_top = rh_1397;
            (void)(alg_hold((q_42 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_43 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_42, "SetType", (Value[]){q_43, alg_hold(alg_property(v_thestmt, "ReturnGeneric"))}, 2))));
            alg_hold_top = rh_1397;
            alg_root_top = rt_1396;
        }
    }
    alg_hold_top = rh_1383;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SubrangeStmt"))))) {
        (void)(alg_hold((q_44 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_44, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
    }
    alg_hold_top = rh_1383;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("EnumStmt"))))) {
        {
            int32_t rh_1402 = alg_hold_top;
            (void)(alg_hold((q_45 = alg_hold(alg_property(v_this, "Lookup")), q_46 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_45, "SetType", (Value[]){q_46, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
            alg_hold_top = rh_1402;
            (void)(alg_hold((q_47 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_47, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_hold_top = rh_1402;
            {
                int32_t rt_1403 = alg_root_top;
                Value loop_88 = alg_iterable(alg_hold(alg_property(v_thestmt, "Members")));
                (void)loop_88;
                alg_root(&loop_88, 1);
                for (int32_t at_88 = 0; at_88 < alg_iterable_count(loop_88); at_88++) {
                    alg_safe_point();
                    int32_t rt_1404 = alg_root_top;
                    Value v_member = alg_iterable_at(loop_88, at_88);
                    (void)v_member;
                    alg_root(&v_member, 1);
                    {
                        int32_t rh_1405 = alg_hold_top;
                        (void)(alg_hold((q_48 = alg_hold(alg_property(v_this, "Lookup")), q_49 = alg_hold(alg_property(v_member, "Lexeme")), alg_invoke(q_48, "SetType", (Value[]){q_49, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
                        alg_hold_top = rh_1405;
                        (void)(alg_hold((q_51 = alg_hold(alg_property(v_this, "Lookup")), q_52 = alg_hold((q_50 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_50, alg_hold(alg_property(v_member, "Lexeme"))))), alg_invoke(q_51, "SetType", (Value[]){q_52, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
                        alg_hold_top = rh_1405;
                    }
                    alg_root_top = rt_1404;
                }
                alg_root_top = rt_1403;
            }
            alg_hold_top = rh_1402;
        }
    }
    alg_hold_top = rh_1383;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarStmt"))))) {
        {
            int32_t rh_1406 = alg_hold_top;
            (void)(alg_hold((q_53 = alg_hold(alg_property(v_this, "Lookup")), q_54 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_53, "SetType", (Value[]){q_54, alg_hold(alg_property(v_thestmt, "TypeName"))}, 2))));
            alg_hold_top = rh_1406;
            (void)(alg_hold((q_55 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_56 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_55, "SetType", (Value[]){q_56, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
            alg_hold_top = rh_1406;
        }
    }
    alg_hold_top = rh_1383;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarGroupStmt"))))) {
        {
            int32_t rt_1407 = alg_root_top;
            Value loop_89 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
            (void)loop_89;
            alg_root(&loop_89, 1);
            for (int32_t at_89 = 0; at_89 < alg_iterable_count(loop_89); at_89++) {
                alg_safe_point();
                int32_t rt_1408 = alg_root_top;
                Value v_thename = alg_iterable_at(loop_89, at_89);
                (void)v_thename;
                alg_root(&v_thename, 1);
                {
                    int32_t rh_1409 = alg_hold_top;
                    (void)(alg_hold((q_57 = alg_hold(alg_property(v_this, "Lookup")), q_58 = alg_hold(alg_property(v_thename, "Lexeme")), alg_invoke(q_57, "SetType", (Value[]){q_58, alg_hold(alg_property(v_thestmt, "TypeName"))}, 2))));
                    alg_hold_top = rh_1409;
                    (void)(alg_hold((q_59 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_60 = alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme")))), alg_invoke(q_59, "SetType", (Value[]){q_60, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
                    alg_hold_top = rh_1409;
                }
                alg_root_top = rt_1408;
            }
            alg_root_top = rt_1407;
        }
    }
    alg_hold_top = rh_1383;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ModuleStmt"))))) {
        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))) {
            {
                int32_t rt_1410 = alg_root_top;
                int32_t rh_1411 = alg_hold_top;
                Value v_hidden = alg_hold(alg_set());
                (void)v_hidden;
                alg_root(&v_hidden, 1);
                alg_hold_top = rh_1411;
                {
                    int32_t rt_1412 = alg_root_top;
                    Value loop_90 = alg_iterable(alg_hold(alg_property(v_thestmt, "PrivateNames")));
                    (void)loop_90;
                    alg_root(&loop_90, 1);
                    for (int32_t at_90 = 0; at_90 < alg_iterable_count(loop_90); at_90++) {
                        alg_safe_point();
                        int32_t rt_1413 = alg_root_top;
                        Value v_thename = alg_iterable_at(loop_90, at_90);
                        (void)v_thename;
                        alg_root(&v_thename, 1);
                        (void)(alg_hold((q_61 = alg_hold(v_hidden), alg_invoke(q_61, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_thename}, 1))}, 1))));
                        alg_root_top = rt_1413;
                    }
                    alg_root_top = rt_1412;
                }
                alg_hold_top = rh_1411;
                Value v_shown = alg_hold(alg_set());
                (void)v_shown;
                alg_root(&v_shown, 1);
                alg_hold_top = rh_1411;
                {
                    int32_t rt_1414 = alg_root_top;
                    Value loop_91 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                    (void)loop_91;
                    alg_root(&loop_91, 1);
                    for (int32_t at_91 = 0; at_91 < alg_iterable_count(loop_91); at_91++) {
                        alg_safe_point();
                        int32_t rt_1415 = alg_root_top;
                        Value v_inner = alg_iterable_at(loop_91, at_91);
                        (void)v_inner;
                        alg_root(&v_inner, 1);
                        if (alg_truthy(alg_hold((or_19 = alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_inner}, 1)), alg_literal("FunctionStmt"))), !alg_truthy(or_19) ? or_19 : alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_inner, "Name")), "Literal")), alg_nil())))))) {
                            {
                                int32_t rt_1416 = alg_root_top;
                                int32_t rh_1417 = alg_hold_top;
                                Value v_named = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_inner, "Name")), "Lexeme"))))}, 1));
                                (void)v_named;
                                alg_root(&v_named, 1);
                                alg_hold_top = rh_1417;
                                if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_hidden, "Contains", (Value[]){v_named}, 1)))))) {
                                    (void)(alg_hold(alg_invoke(v_shown, "Add", (Value[]){v_named}, 1)));
                                }
                                alg_hold_top = rh_1417;
                                alg_root_top = rt_1416;
                            }
                        }
                        alg_root_top = rt_1415;
                    }
                    alg_root_top = rt_1414;
                }
                alg_hold_top = rh_1411;
                (void)(alg_hold((q_62 = alg_hold(alg_property(v_this, "PublicSubprograms")), q_63 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1)), alg_invoke(q_62, "Put", (Value[]){q_63, v_shown}, 2))));
                alg_hold_top = rh_1411;
                {
                    int32_t rt_1418 = alg_root_top;
                    Value loop_92 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                    (void)loop_92;
                    alg_root(&loop_92, 1);
                    for (int32_t at_92 = 0; at_92 < alg_iterable_count(loop_92); at_92++) {
                        alg_safe_point();
                        int32_t rt_1419 = alg_root_top;
                        Value v_thestatement = alg_iterable_at(loop_92, at_92);
                        (void)v_thestatement;
                        alg_root(&v_thestatement, 1);
                        (void)(alg_hold(alg_invoke(v_this, "MapType", (Value[]){v_thestatement}, 1)));
                        alg_root_top = rt_1419;
                    }
                    alg_root_top = rt_1418;
                }
                alg_hold_top = rh_1411;
                alg_root_top = rt_1410;
            }
        }
    }
    alg_hold_top = rh_1383;
    Value ret_93 = alg_nil();
    alg_root_top = rt_base;
    return ret_93;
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
    int32_t rh_1420 = alg_hold_top;
    Value v_kind = alg_nil();
    (void)v_kind;
    alg_root(&v_kind, 1);
    alg_hold_top = rh_1420;
    (void)((v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1))));
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarStmt"))))) {
        {
            int32_t rh_1421 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Lookup")), q_1 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_0, "SetType", (Value[]){q_1, alg_hold(alg_property(v_thestmt, "TypeName"))}, 2))));
            alg_hold_top = rh_1421;
            (void)(alg_hold((q_2 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_3 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_2, "SetType", (Value[]){q_3, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
            alg_hold_top = rh_1421;
            if (alg_truthy(alg_hold((or_20 = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())), !alg_truthy(or_20) ? or_20 : alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal(""))))))) {
                (void)(alg_hold((q_4 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), q_5 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_4, "SetType", (Value[]){q_5, alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1))}, 2))));
            }
            alg_hold_top = rh_1421;
            (void)(alg_hold((q_6 = alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "Generic")))), q_7 = alg_hold(alg_property(v_thestmt, "Initializer")), alg_invoke(v_this, "CheckLiteral", (Value[]){q_6, q_7, alg_hold(alg_property(v_thestmt, "Name"))}, 3))));
            alg_hold_top = rh_1421;
            if (alg_truthy(alg_hold((or_21 = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())), !alg_truthy(or_21) ? or_21 : alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal(""))))))) {
                {
                    int32_t rt_1422 = alg_root_top;
                    int32_t rh_1423 = alg_hold_top;
                    Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1));
                    (void)v_actual;
                    alg_root(&v_actual, 1);
                    alg_hold_top = rh_1423;
                    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal("Any"))))) {
                        if (alg_truthy(alg_hold((or_23 = alg_hold((or_22 = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_22) ? or_22 : alg_hold(alg_equal(v_actual, alg_literal("Any"))))), alg_truthy(or_23) ? or_23 : alg_hold(alg_not(alg_hold((q_8 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Assignable", (Value[]){q_8, v_actual}, 2))))))))) {
                            alg_raise(alg_hold((q_9 = alg_hold(alg_property(v_thestmt, "Name")), q_10 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Mismatch", (Value[]){q_9, q_10, v_actual}, 3))));
                        }
                    }
                    alg_hold_top = rh_1423;
                    (void)(alg_hold(alg_set_property(v_thestmt, "Actual", v_actual)));
                    alg_hold_top = rh_1423;
                    alg_root_top = rt_1422;
                }
            }
            alg_hold_top = rh_1421;
            Value ret_94 = alg_nil();
            alg_root_top = rt_base;
            return ret_94;
            alg_hold_top = rh_1421;
        }
    }
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarGroupStmt"))))) {
        {
            int32_t rh_1424 = alg_hold_top;
            {
                int32_t rt_1425 = alg_root_top;
                Value loop_95 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                (void)loop_95;
                alg_root(&loop_95, 1);
                for (int32_t at_95 = 0; at_95 < alg_iterable_count(loop_95); at_95++) {
                    alg_safe_point();
                    int32_t rt_1426 = alg_root_top;
                    Value v_thename = alg_iterable_at(loop_95, at_95);
                    (void)v_thename;
                    alg_root(&v_thename, 1);
                    {
                        int32_t rh_1427 = alg_hold_top;
                        (void)(alg_hold((q_11 = alg_hold(alg_property(v_this, "Lookup")), q_12 = alg_hold(alg_property(v_thename, "Lexeme")), alg_invoke(q_11, "SetType", (Value[]){q_12, alg_hold(alg_property(v_thestmt, "TypeName"))}, 2))));
                        alg_hold_top = rh_1427;
                        (void)(alg_hold((q_13 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_14 = alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme")))), alg_invoke(q_13, "SetType", (Value[]){q_14, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
                        alg_hold_top = rh_1427;
                    }
                    alg_root_top = rt_1426;
                }
                alg_root_top = rt_1425;
            }
            alg_hold_top = rh_1424;
            if (alg_truthy(alg_hold((or_24 = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())), !alg_truthy(or_24) ? or_24 : alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal(""))))))) {
                {
                    int32_t rt_1428 = alg_root_top;
                    int32_t rh_1429 = alg_hold_top;
                    Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1));
                    (void)v_actual;
                    alg_root(&v_actual, 1);
                    alg_hold_top = rh_1429;
                    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal("Any"))))) {
                        if (alg_truthy(alg_hold((or_26 = alg_hold((or_25 = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_25) ? or_25 : alg_hold(alg_equal(v_actual, alg_literal("Any"))))), alg_truthy(or_26) ? or_26 : alg_hold(alg_not(alg_hold((q_15 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Assignable", (Value[]){q_15, v_actual}, 2))))))))) {
                            alg_raise(alg_hold((q_16 = alg_hold(alg_subscript_get(alg_hold(alg_property(v_thestmt, "Names")), alg_int(0))), q_17 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Mismatch", (Value[]){q_16, q_17, v_actual}, 3))));
                        }
                    }
                    alg_hold_top = rh_1429;
                    (void)(alg_hold(alg_set_property(v_thestmt, "Actual", v_actual)));
                    alg_hold_top = rh_1429;
                    alg_root_top = rt_1428;
                }
            }
            alg_hold_top = rh_1424;
            Value ret_96 = alg_nil();
            alg_root_top = rt_base;
            return ret_96;
            alg_hold_top = rh_1424;
        }
    }
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ExpressionStmt"))))) {
        {
            int32_t rh_1430 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Expression"))}, 1)));
            alg_hold_top = rh_1430;
            Value ret_97 = alg_nil();
            alg_root_top = rt_base;
            return ret_97;
            alg_hold_top = rh_1430;
        }
    }
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("BlockStmt"))))) {
        {
            int32_t rh_1431 = alg_hold_top;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1431;
            {
                int32_t rt_1432 = alg_root_top;
                Value loop_98 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                (void)loop_98;
                alg_root(&loop_98, 1);
                for (int32_t at_98 = 0; at_98 < alg_iterable_count(loop_98); at_98++) {
                    alg_safe_point();
                    int32_t rt_1433 = alg_root_top;
                    Value v_statement = alg_iterable_at(loop_98, at_98);
                    (void)v_statement;
                    alg_root(&v_statement, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_statement}, 1)));
                    alg_root_top = rt_1433;
                }
                alg_root_top = rt_1432;
            }
            alg_hold_top = rh_1431;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1431;
            Value ret_99 = alg_nil();
            alg_root_top = rt_base;
            return ret_99;
            alg_hold_top = rh_1431;
        }
    }
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("IfStmt"))))) {
        {
            int32_t rh_1434 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Condition"))}, 1)));
            alg_hold_top = rh_1434;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "ThenBranch"))}, 1)));
            alg_hold_top = rh_1434;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "ElseBranch")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "ElseBranch"))}, 1)));
            }
            alg_hold_top = rh_1434;
            Value ret_100 = alg_nil();
            alg_root_top = rt_base;
            return ret_100;
            alg_hold_top = rh_1434;
        }
    }
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ForInStmt"))))) {
        {
            int32_t rt_1435 = alg_root_top;
            int32_t rh_1436 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Iterable"))}, 1)));
            alg_hold_top = rh_1436;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1436;
            Value v_element = alg_literal("");
            (void)v_element;
            alg_root(&v_element, 1);
            alg_hold_top = rh_1436;
            if (alg_truthy(alg_is(alg_hold(alg_property(v_thestmt, "Iterable")), "VariableExpr"))) {
                (void)((v_element = alg_hold((q_18 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), alg_invoke(q_18, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Iterable")), "Name")), "Lexeme"))))}, 1)))));
            }
            alg_hold_top = rh_1436;
            (void)(alg_hold((q_19 = alg_hold(alg_property(v_this, "Lookup")), q_20 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_19, "SetType", (Value[]){q_20, v_element}, 2))));
            alg_hold_top = rh_1436;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
            alg_hold_top = rh_1436;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1436;
            Value ret_101 = alg_nil();
            alg_root_top = rt_base;
            return ret_101;
            alg_hold_top = rh_1436;
            alg_root_top = rt_1435;
        }
    }
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("WhileStmt"))))) {
        {
            int32_t rh_1437 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Condition"))}, 1)));
            alg_hold_top = rh_1437;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
            alg_hold_top = rh_1437;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Increment")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Increment"))}, 1)));
            }
            alg_hold_top = rh_1437;
            Value ret_102 = alg_nil();
            alg_root_top = rt_base;
            return ret_102;
            alg_hold_top = rh_1437;
        }
    }
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("LabelStmt"))))) {
        {
            int32_t rh_1438 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "Inner"))}, 1)));
            alg_hold_top = rh_1438;
            Value ret_103 = alg_nil();
            alg_root_top = rt_base;
            return ret_103;
            alg_hold_top = rh_1438;
        }
    }
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ReturnStmt"))))) {
        {
            int32_t rh_1439 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Value")), alg_nil())))) {
                {
                    int32_t rt_1440 = alg_root_top;
                    int32_t rh_1441 = alg_hold_top;
                    Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Value"))}, 1));
                    (void)v_actual;
                    alg_root(&v_actual, 1);
                    alg_hold_top = rh_1441;
                    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){alg_property(v_this, "CurrentReturn"), v_actual}, 2)))))) {
                        alg_raise(alg_hold((q_21 = alg_hold(alg_property(v_thestmt, "Keyword")), q_22 = alg_hold(alg_property(v_this, "CurrentReturn")), alg_invoke(v_this, "Mismatch", (Value[]){q_21, q_22, v_actual}, 3))));
                    }
                    alg_hold_top = rh_1441;
                    alg_root_top = rt_1440;
                }
            }
            alg_hold_top = rh_1439;
            Value ret_104 = alg_nil();
            alg_root_top = rt_base;
            return ret_104;
            alg_hold_top = rh_1439;
        }
    }
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("TryStmt"))))) {
        {
            int32_t rt_1442 = alg_root_top;
            int32_t rh_1443 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "TryBlock"))}, 1)));
            alg_hold_top = rh_1443;
            Value v_keys = alg_hold(alg_invoke(alg_hold(alg_property(v_thestmt, "Handlers")), "Keys", NULL, 0));
            (void)v_keys;
            alg_root(&v_keys, 1);
            alg_hold_top = rh_1443;
            {
                int32_t rt_1444 = alg_root_top;
                Value loop_105 = alg_iterable(v_keys);
                (void)loop_105;
                alg_root(&loop_105, 1);
                for (int32_t at_105 = 0; at_105 < alg_iterable_count(loop_105); at_105++) {
                    alg_safe_point();
                    int32_t rt_1445 = alg_root_top;
                    Value v_key = alg_iterable_at(loop_105, at_105);
                    (void)v_key;
                    alg_root(&v_key, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(alg_hold((q_23 = alg_hold(alg_property(v_thestmt, "Handlers")), alg_invoke(q_23, "Get", (Value[]){v_key}, 1))), "Body"))}, 1)));
                    alg_root_top = rt_1445;
                }
                alg_root_top = rt_1444;
            }
            alg_hold_top = rh_1443;
            Value ret_106 = alg_nil();
            alg_root_top = rt_base;
            return ret_106;
            alg_hold_top = rh_1443;
            alg_root_top = rt_1442;
        }
    }
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("BreakStmt"))))) {
        Value ret_107 = alg_nil();
        alg_root_top = rt_base;
        return ret_107;
    }
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ModuleStmt"))))) {
        {
            int32_t rt_1446 = alg_root_top;
            int32_t rh_1447 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))) {
                Value ret_108 = alg_nil();
                alg_root_top = rt_base;
                return ret_108;
            }
            alg_hold_top = rh_1447;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1447;
            {
                int32_t rt_1448 = alg_root_top;
                Value loop_109 = alg_iterable(alg_property(v_this, "BuiltinTypes"));
                (void)loop_109;
                alg_root(&loop_109, 1);
                for (int32_t at_109 = 0; at_109 < alg_iterable_count(loop_109); at_109++) {
                    alg_safe_point();
                    int32_t rt_1449 = alg_root_top;
                    Value v_name = alg_iterable_at(loop_109, at_109);
                    (void)v_name;
                    alg_root(&v_name, 1);
                    (void)(alg_hold((q_24 = alg_hold(alg_property(v_this, "Lookup")), q_25 = alg_hold(v_name), alg_invoke(q_24, "SetType", (Value[]){q_25, alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "BuiltinTypes"), "Get", (Value[]){v_name}, 1))))}, 2))));
                    alg_root_top = rt_1449;
                }
                alg_root_top = rt_1448;
            }
            alg_hold_top = rh_1447;
            {
                int32_t rt_1450 = alg_root_top;
                Value loop_110 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                (void)loop_110;
                alg_root(&loop_110, 1);
                for (int32_t at_110 = 0; at_110 < alg_iterable_count(loop_110); at_110++) {
                    alg_safe_point();
                    int32_t rt_1451 = alg_root_top;
                    Value v_thestatement = alg_iterable_at(loop_110, at_110);
                    (void)v_thestatement;
                    alg_root(&v_thestatement, 1);
                    (void)(alg_hold(alg_invoke(v_this, "MapType", (Value[]){v_thestatement}, 1)));
                    alg_root_top = rt_1451;
                }
                alg_root_top = rt_1450;
            }
            alg_hold_top = rh_1447;
            Value v_enclosingvisible = alg_property(v_this, "VisibleSubprograms");
            (void)v_enclosingvisible;
            alg_root(&v_enclosingvisible, 1);
            alg_hold_top = rh_1447;
            (void)(alg_set_property(v_this, "VisibleSubprograms", alg_hold(alg_invoke(v_this, "SubprogramsVisibleIn", (Value[]){alg_hold(alg_property(v_thestmt, "Statements"))}, 1))));
            alg_hold_top = rh_1447;
            {
                int32_t rt_1452 = alg_root_top;
                Value loop_111 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                (void)loop_111;
                alg_root(&loop_111, 1);
                for (int32_t at_111 = 0; at_111 < alg_iterable_count(loop_111); at_111++) {
                    alg_safe_point();
                    int32_t rt_1453 = alg_root_top;
                    Value v_eachstatement = alg_iterable_at(loop_111, at_111);
                    (void)v_eachstatement;
                    alg_root(&v_eachstatement, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_eachstatement}, 1)));
                    alg_root_top = rt_1453;
                }
                alg_root_top = rt_1452;
            }
            alg_hold_top = rh_1447;
            (void)(alg_set_property(v_this, "VisibleSubprograms", v_enclosingvisible));
            alg_hold_top = rh_1447;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1447;
            Value ret_112 = alg_nil();
            alg_root_top = rt_base;
            return ret_112;
            alg_hold_top = rh_1447;
            alg_root_top = rt_1446;
        }
    }
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("RaiseStmt"))))) {
        {
            int32_t rh_1454 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Value"))}, 1)));
            alg_hold_top = rh_1454;
            Value ret_113 = alg_nil();
            alg_root_top = rt_base;
            return ret_113;
            alg_hold_top = rh_1454;
        }
    }
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("FunctionStmt"))))) {
        {
            int32_t rh_1455 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "CheckFunction", (Value[]){v_thestmt}, 1)));
            alg_hold_top = rh_1455;
            Value ret_114 = alg_nil();
            alg_root_top = rt_base;
            return ret_114;
            alg_hold_top = rh_1455;
        }
    }
    alg_hold_top = rh_1420;
    if (alg_truthy(alg_hold((or_27 = alg_hold(alg_equal(v_kind, alg_literal("ObjectStmt"))), alg_truthy(or_27) ? or_27 : alg_hold(alg_equal(v_kind, alg_literal("ClassStmt"))))))) {
        {
            int32_t rt_1456 = alg_root_top;
            int32_t rh_1457 = alg_hold_top;
            Value v_enclosing = alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"));
            (void)v_enclosing;
            alg_root(&v_enclosing, 1);
            alg_hold_top = rh_1457;
            (void)(alg_hold((q_26 = alg_hold(alg_property(v_this, "Lookup")), alg_set_property(q_26, "CurrentClassName", alg_widen(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), "String")))));
            alg_hold_top = rh_1457;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1457;
            {
                int32_t rt_1458 = alg_root_top;
                Value loop_115 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
                (void)loop_115;
                alg_root(&loop_115, 1);
                for (int32_t at_115 = 0; at_115 < alg_iterable_count(loop_115); at_115++) {
                    alg_safe_point();
                    int32_t rt_1459 = alg_root_top;
                    Value v_field = alg_iterable_at(loop_115, at_115);
                    (void)v_field;
                    alg_root(&v_field, 1);
                    {
                        int32_t rh_1460 = alg_hold_top;
                        (void)(alg_hold((q_27 = alg_hold(alg_property(v_this, "Lookup")), q_28 = alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme")), alg_invoke(q_27, "SetType", (Value[]){q_28, alg_hold(alg_property(v_field, "TypeName"))}, 2))));
                        alg_hold_top = rh_1460;
                        (void)(alg_hold((q_29 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_30 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme")))), alg_invoke(q_29, "SetType", (Value[]){q_30, alg_hold(alg_property(v_field, "Generic"))}, 2))));
                        alg_hold_top = rh_1460;
                    }
                    alg_root_top = rt_1459;
                }
                alg_root_top = rt_1458;
            }
            alg_hold_top = rh_1457;
            {
                int32_t rt_1461 = alg_root_top;
                Value loop_116 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
                (void)loop_116;
                alg_root(&loop_116, 1);
                for (int32_t at_116 = 0; at_116 < alg_iterable_count(loop_116); at_116++) {
                    alg_safe_point();
                    int32_t rt_1462 = alg_root_top;
                    Value v_method = alg_iterable_at(loop_116, at_116);
                    (void)v_method;
                    alg_root(&v_method, 1);
                    (void)(alg_hold(alg_invoke(v_this, "CheckFunction", (Value[]){v_method}, 1)));
                    alg_root_top = rt_1462;
                }
                alg_root_top = rt_1461;
            }
            alg_hold_top = rh_1457;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1457;
            (void)(alg_hold(alg_set_property(alg_property(v_this, "Lookup"), "CurrentClassName", v_enclosing)));
            alg_hold_top = rh_1457;
            Value ret_117 = alg_nil();
            alg_root_top = rt_base;
            return ret_117;
            alg_hold_top = rh_1457;
            alg_root_top = rt_1456;
        }
    }
    alg_hold_top = rh_1420;
    Value ret_118 = alg_nil();
    alg_root_top = rt_base;
    return ret_118;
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
    int32_t rh_1463 = alg_hold_top;
    Value v_enclosing = alg_nil();
    (void)v_enclosing;
    alg_root(&v_enclosing, 1);
    alg_hold_top = rh_1463;
    (void)((v_enclosing = alg_property(v_this, "CurrentReturn")));
    alg_hold_top = rh_1463;
    (void)(alg_set_property(v_this, "CurrentReturn", alg_hold(alg_cast_kind(alg_property(v_thefunction, "ReturnType"), ALG_KIND_STRING, "String"))));
    alg_hold_top = rh_1463;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
    alg_hold_top = rh_1463;
    {
        int32_t rt_1464 = alg_root_top;
        int32_t rh_1465 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1465;
        {
            int32_t rh_1466 = alg_hold_top;
            for (; (alg_hold_top = rh_1466, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(alg_hold(alg_property(v_thefunction, "Params")), "Length"))))))); (alg_hold_top = rh_1466, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_1467 = alg_hold_top;
                    (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Lookup")), q_4 = alg_hold(alg_property(alg_hold((q_1 = alg_hold(alg_property(v_thefunction, "Params")), alg_subscript_get(q_1, v_i))), "Lexeme")), alg_invoke(q_3, "SetType", (Value[]){q_4, alg_hold(alg_str(alg_hold((q_2 = alg_hold(alg_property(v_thefunction, "ParamTypes")), alg_subscript_get(q_2, v_i)))))}, 2))));
                    alg_hold_top = rh_1467;
                    if (alg_truthy(alg_hold((q_5 = alg_hold(v_i), alg_less(q_5, alg_hold(alg_property(alg_hold(alg_property(v_thefunction, "ParamGenerics")), "Length"))))))) {
                        (void)(alg_hold((q_8 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_9 = alg_hold(alg_str(alg_hold(alg_property(alg_hold((q_6 = alg_hold(alg_property(v_thefunction, "Params")), alg_subscript_get(q_6, v_i))), "Lexeme")))), alg_invoke(q_8, "SetType", (Value[]){q_9, alg_hold(alg_str(alg_hold((q_7 = alg_hold(alg_property(v_thefunction, "ParamGenerics")), alg_subscript_get(q_7, v_i)))))}, 2))));
                    }
                    alg_hold_top = rh_1467;
                }
            }
        }
        alg_hold_top = rh_1465;
        alg_root_top = rt_1464;
    }
    alg_hold_top = rh_1463;
    {
        int32_t rt_1468 = alg_root_top;
        Value loop_119 = alg_iterable(alg_hold(alg_property(v_thefunction, "Body")));
        (void)loop_119;
        alg_root(&loop_119, 1);
        for (int32_t at_119 = 0; at_119 < alg_iterable_count(loop_119); at_119++) {
            alg_safe_point();
            int32_t rt_1469 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_119, at_119);
            (void)v_statement;
            alg_root(&v_statement, 1);
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_statement}, 1)), alg_literal("FunctionStmt"))))) {
                (void)(alg_hold((q_10 = alg_hold(alg_property(v_this, "Lookup")), q_11 = alg_hold(alg_property(alg_hold(alg_property(v_statement, "Name")), "Lexeme")), alg_invoke(q_10, "SetType", (Value[]){q_11, alg_hold(alg_property(v_statement, "ReturnType"))}, 2))));
            }
            alg_root_top = rt_1469;
        }
        alg_root_top = rt_1468;
    }
    alg_hold_top = rh_1463;
    {
        int32_t rt_1470 = alg_root_top;
        Value loop_120 = alg_iterable(alg_hold(alg_property(v_thefunction, "Body")));
        (void)loop_120;
        alg_root(&loop_120, 1);
        for (int32_t at_120 = 0; at_120 < alg_iterable_count(loop_120); at_120++) {
            alg_safe_point();
            int32_t rt_1471 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_120, at_120);
            (void)v_statement;
            alg_root(&v_statement, 1);
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_statement}, 1)));
            alg_root_top = rt_1471;
        }
        alg_root_top = rt_1470;
    }
    alg_hold_top = rh_1463;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
    alg_hold_top = rh_1463;
    (void)(alg_set_property(v_this, "CurrentReturn", v_enclosing));
    alg_hold_top = rh_1463;
    Value ret_121 = alg_nil();
    alg_root_top = rt_base;
    return ret_121;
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
    int32_t rh_1472 = alg_hold_top;
    Value v_count = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"));
    (void)v_count;
    alg_root(&v_count, 1);
    alg_hold_top = rh_1472;
    Value v_gathers = alg_bool(false);
    (void)v_gathers;
    alg_root(&v_gathers, 1);
    alg_hold_top = rh_1472;
    if (alg_truthy(alg_hold(alg_greater(v_count, alg_int(0))))) {
        (void)((v_gathers = alg_hold((or_28 = alg_hold(alg_equal(alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold((q_0 = alg_hold(alg_property(v_thestmt, "ParamTypes")), alg_subscript_get(q_0, alg_hold(alg_subtract(v_count, alg_int(1))))))}, 1)), alg_literal("List"))), !alg_truthy(or_28) ? or_28 : alg_hold(alg_not_equal(alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(v_thestmt, "ParamGenerics")), alg_subscript_get(q_1, alg_hold(alg_subtract(v_count, alg_int(1)))))))), alg_literal("")))))));
    }
    alg_hold_top = rh_1472;
    if (alg_truthy(v_gathers)) {
        {
            int32_t rh_1473 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Contains", (Value[]){v_folded}, 1)))))) {
                (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Variadics")), q_3 = alg_hold(v_folded), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_list())}, 2))));
            }
            alg_hold_top = rh_1473;
            (void)(alg_hold((q_4 = alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Get", (Value[]){v_folded}, 1)), alg_invoke(q_4, "Add", (Value[]){alg_hold(alg_subtract(v_count, alg_int(1)))}, 1))));
            alg_hold_top = rh_1473;
            Value ret_122 = alg_nil();
            alg_root_top = rt_base;
            return ret_122;
            alg_hold_top = rh_1473;
        }
    }
    alg_hold_top = rh_1472;
    Value v_key = alg_hold((q_5 = alg_hold(alg_add(v_folded, alg_char_value(47))), alg_add(q_5, alg_hold(alg_str(v_count)))));
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1472;
    Value v_taken = alg_int(0);
    (void)v_taken;
    alg_root(&v_taken, 1);
    alg_hold_top = rh_1472;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Arities"), "Contains", (Value[]){v_key}, 1)))) {
        (void)((v_taken = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Arities"), "Get", (Value[]){v_key}, 1), ALG_KIND_INTEGER, "Integer"))));
    }
    alg_hold_top = rh_1472;
    (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Arities")), q_7 = alg_hold(v_key), alg_invoke(q_6, "Put", (Value[]){q_7, alg_hold(alg_add(v_taken, alg_int(1)))}, 2))));
    alg_hold_top = rh_1472;
    Value ret_123 = alg_nil();
    alg_root_top = rt_base;
    return ret_123;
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
    int32_t rh_1474 = alg_hold_top;
    Value v_total = alg_nil();
    (void)v_total;
    alg_root(&v_total, 1);
    alg_hold_top = rh_1474;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1474;
    (void)((v_total = alg_int(0)));
    alg_hold_top = rh_1474;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(v_folded, alg_char_value(47))), alg_add(q_0, alg_hold(alg_str(v_count)))))));
    alg_hold_top = rh_1474;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Arities"), "Contains", (Value[]){v_key}, 1)))) {
        (void)((v_total = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Arities"), "Get", (Value[]){v_key}, 1), ALG_KIND_INTEGER, "Integer"))));
    }
    alg_hold_top = rh_1474;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Contains", (Value[]){v_folded}, 1)))) {
        {
            int32_t rt_1475 = alg_root_top;
            Value loop_124 = alg_iterable(alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Get", (Value[]){v_folded}, 1)));
            (void)loop_124;
            alg_root(&loop_124, 1);
            for (int32_t at_124 = 0; at_124 < alg_iterable_count(loop_124); at_124++) {
                alg_safe_point();
                int32_t rt_1476 = alg_root_top;
                Value v_fixed = alg_iterable_at(loop_124, at_124);
                (void)v_fixed;
                alg_root(&v_fixed, 1);
                if (alg_truthy(alg_hold((q_1 = alg_hold(v_count), alg_greater_equal(q_1, (alg_cast_kind(v_fixed, ALG_KIND_INTEGER, "Integer"))))))) {
                    (void)((v_total = alg_hold(alg_add(v_total, alg_int(1)))));
                }
                alg_root_top = rt_1476;
            }
            alg_root_top = rt_1475;
        }
    }
    alg_hold_top = rh_1474;
    Value ret_125 = v_total;
    alg_root_top = rt_base;
    return ret_125;
    alg_hold_top = rh_1474;
    Value ret_126 = alg_nil();
    alg_root_top = rt_base;
    return ret_126;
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
    int32_t rh_1477 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1477;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1477;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1477;
    Value v_count = alg_nil();
    (void)v_count;
    alg_root(&v_count, 1);
    alg_hold_top = rh_1477;
    (void)((v_count = alg_hold(alg_cast_kind(alg_property(alg_hold(alg_property(v_theexpr, "Arguments")), "Length"), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1477;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("GetExpr"))))) {
        {
            int32_t rh_1478 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Extension")))), alg_literal(""))))) {
                Value ret_127 = alg_nil();
                alg_root_top = rt_base;
                return ret_127;
            }
            alg_hold_top = rh_1478;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Unit")), alg_literal(""))))) {
                Value ret_128 = alg_nil();
                alg_root_top = rt_base;
                return ret_128;
            }
            alg_hold_top = rh_1478;
            (void)((v_count = alg_hold(alg_add(v_count, alg_int(1)))));
            alg_hold_top = rh_1478;
        }
    } else {
        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("VariableExpr"))))) {
            Value ret_129 = alg_nil();
            alg_root_top = rt_base;
            return ret_129;
        }
    }
    alg_hold_top = rh_1477;
    {
        int32_t rt_1479 = alg_root_top;
        Value loop_130 = alg_iterable(alg_hold(alg_property(v_theexpr, "ArgumentNames")));
        (void)loop_130;
        alg_root(&loop_130, 1);
        for (int32_t at_130 = 0; at_130 < alg_iterable_count(loop_130); at_130++) {
            alg_safe_point();
            int32_t rt_1480 = alg_root_top;
            Value v_argumentname = alg_iterable_at(loop_130, at_130);
            (void)v_argumentname;
            alg_root(&v_argumentname, 1);
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(v_argumentname)), alg_literal(""))))) {
                Value ret_131 = alg_nil();
                alg_root_top = rt_base;
                return ret_131;
            }
            alg_root_top = rt_1480;
        }
        alg_root_top = rt_1479;
    }
    alg_hold_top = rh_1477;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_1477;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Overloads"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_132 = alg_nil();
        alg_root_top = rt_base;
        return ret_132;
    }
    alg_hold_top = rh_1477;
    (void)((v_seen = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Overloads"), "Get", (Value[]){v_folded}, 1), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1477;
    if (alg_truthy(alg_hold(alg_less(v_seen, alg_int(2))))) {
        Value ret_133 = alg_nil();
        alg_root_top = rt_base;
        return ret_133;
    }
    alg_hold_top = rh_1477;
    (void)((v_seen = alg_hold(alg_invoke(v_this, "CandidatesFor", (Value[]){v_folded, v_count}, 2))));
    alg_hold_top = rh_1477;
    if (alg_truthy(alg_hold(alg_less(v_seen, alg_int(2))))) {
        Value ret_134 = alg_nil();
        alg_root_top = rt_base;
        return ret_134;
    }
    alg_hold_top = rh_1477;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber")))), alg_char_value(58))), alg_add(q_0, v_folded)))));
    alg_hold_top = rh_1477;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_135 = alg_nil();
        alg_root_top = rt_base;
        return ret_135;
    }
    alg_hold_top = rh_1477;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1477;
    (void)(alg_hold((q_5 = alg_hold(alg_singleton(k_console)), alg_invoke(q_5, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_1, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))))), alg_literal("' selects among "))), alg_add(q_4, alg_hold(alg_str(v_seen))))), alg_literal(" overloads at run time.")))}, 1))));
    alg_hold_top = rh_1477;
    Value ret_136 = alg_nil();
    alg_root_top = rt_base;
    return ret_136;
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
    int32_t rh_1481 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1481;
    Value v_count = alg_nil();
    (void)v_count;
    alg_root(&v_count, 1);
    alg_hold_top = rh_1481;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1481;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("VariableExpr"))))) {
        Value ret_137 = alg_nil();
        alg_root_top = rt_base;
        return ret_137;
    }
    alg_hold_top = rh_1481;
    {
        int32_t rt_1482 = alg_root_top;
        Value loop_138 = alg_iterable(alg_hold(alg_property(v_theexpr, "ArgumentNames")));
        (void)loop_138;
        alg_root(&loop_138, 1);
        for (int32_t at_138 = 0; at_138 < alg_iterable_count(loop_138); at_138++) {
            alg_safe_point();
            int32_t rt_1483 = alg_root_top;
            Value v_argumentname = alg_iterable_at(loop_138, at_138);
            (void)v_argumentname;
            alg_root(&v_argumentname, 1);
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(v_argumentname)), alg_literal(""))))) {
                Value ret_139 = alg_nil();
                alg_root_top = rt_base;
                return ret_139;
            }
            alg_root_top = rt_1483;
        }
        alg_root_top = rt_1482;
    }
    alg_hold_top = rh_1481;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_1481;
    if (alg_truthy(alg_hold(alg_invoke((alg_declared(d_builtinVnames, "BUILTIN_NAMES"), v_builtinVnames), "Contains", (Value[]){v_folded}, 1)))) {
        Value ret_140 = alg_nil();
        alg_root_top = rt_base;
        return ret_140;
    }
    alg_hold_top = rh_1481;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Overloads"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_141 = alg_nil();
        alg_root_top = rt_base;
        return ret_141;
    }
    alg_hold_top = rh_1481;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")), alg_literal(""))))) {
        if (alg_truthy(alg_hold(alg_not_equal(alg_hold((q_0 = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")))), alg_invoke(v_this, "DeclaresMember", (Value[]){q_0, v_folded}, 2))), alg_literal(""))))) {
            Value ret_142 = alg_nil();
            alg_root_top = rt_base;
            return ret_142;
        }
    }
    alg_hold_top = rh_1481;
    if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_1, "Contains", (Value[]){v_folded}, 1))))) {
        Value ret_143 = alg_nil();
        alg_root_top = rt_base;
        return ret_143;
    }
    alg_hold_top = rh_1481;
    (void)((v_count = alg_hold(alg_cast_kind(alg_property(alg_hold(alg_property(v_theexpr, "Arguments")), "Length"), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1481;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_invoke(v_this, "CandidatesFor", (Value[]){v_folded, v_count}, 2)), alg_int(0))))) {
        Value ret_144 = alg_nil();
        alg_root_top = rt_base;
        return ret_144;
    }
    alg_hold_top = rh_1481;
    (void)((v_key = alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("arity:"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber")))))), alg_char_value(58))), alg_add(q_2, v_folded)))));
    alg_hold_top = rh_1481;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_145 = alg_nil();
        alg_root_top = rt_base;
        return ret_145;
    }
    alg_hold_top = rh_1481;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1481;
    (void)(alg_hold((q_7 = alg_hold(alg_singleton(k_console)), alg_invoke(q_7, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_3, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_4, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_5, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))))), alg_literal("' is called with "))), alg_add(q_6, alg_hold(alg_str(v_count))))), alg_literal(" argument(s), which no declaration of it takes.")))}, 1))));
    alg_hold_top = rh_1481;
    Value ret_146 = alg_nil();
    alg_root_top = rt_base;
    return ret_146;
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
    int32_t rh_1484 = alg_hold_top;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1484;
    if (alg_truthy(alg_hold(alg_not_equal(v_thetype, alg_literal("Integer"))))) {
        Value ret_147 = alg_nil();
        alg_root_top = rt_base;
        return ret_147;
    }
    alg_hold_top = rh_1484;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(v_op, "LineNumber")))), alg_literal(":bits:"))), alg_add(q_0, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_op, "Lexeme"))))}, 1)))))));
    alg_hold_top = rh_1484;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_148 = alg_nil();
        alg_root_top = rt_base;
        return ret_148;
    }
    alg_hold_top = rh_1484;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1484;
    (void)(alg_hold((q_4 = alg_hold(alg_singleton(k_console)), alg_invoke(q_4, "Warn", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_1, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_op, "File"))))}, 1))), alg_char_value(58))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_property(v_op, "LineNumber"))))))), alg_literal(": an operand of '"))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(v_op, "Lexeme"))))))), alg_literal("' is an Integer, where '&', '|' and '~' "))), alg_literal("are the bitwise operators.")))}, 1))));
    alg_hold_top = rh_1484;
    Value ret_149 = alg_nil();
    alg_root_top = rt_base;
    return ret_149;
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
    int32_t rh_1485 = alg_hold_top;
    Value v_declaring = alg_nil();
    (void)v_declaring;
    alg_root(&v_declaring, 1);
    alg_hold_top = rh_1485;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1485;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Extension")))), alg_literal(""))))) {
        Value ret_150 = alg_nil();
        alg_root_top = rt_base;
        return ret_150;
    }
    alg_hold_top = rh_1485;
    (void)((v_declaring = alg_hold((q_0 = alg_hold(v_owner), alg_invoke(v_this, "DeclaresMember", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 2)))));
    alg_hold_top = rh_1485;
    if (alg_truthy(alg_hold(alg_equal(v_declaring, alg_literal(""))))) {
        Value ret_151 = alg_nil();
        alg_root_top = rt_base;
        return ret_151;
    }
    alg_hold_top = rh_1485;
    (void)((v_key = alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "LineNumber")))), alg_literal(":member:"))), alg_add(q_1, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)))))));
    alg_hold_top = rh_1485;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_152 = alg_nil();
        alg_root_top = rt_base;
        return ret_152;
    }
    alg_hold_top = rh_1485;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1485;
    (void)(alg_hold((q_6 = alg_hold(alg_singleton(k_console)), alg_invoke(q_6, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_2, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_4, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))))), alg_literal("' is a member of "))), alg_add(q_5, v_declaring))), alg_literal(", so the extension of that name is not reached.")))}, 1))));
    alg_hold_top = rh_1485;
    Value ret_153 = alg_nil();
    alg_root_top = rt_base;
    return ret_153;
}

static Value m_typechecker_reduce_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30, q_31, q_32, q_33, q_34, q_35;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1486 = alg_hold_top;
    Value v_kind = alg_nil();
    (void)v_kind;
    alg_root(&v_kind, 1);
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_theexpr, alg_nil())))) {
        Value ret_154 = alg_literal("");
        alg_root_top = rt_base;
        return ret_154;
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Cast")), alg_literal(""))))) {
        Value ret_155 = alg_hold(alg_property(v_theexpr, "Cast"));
        alg_root_top = rt_base;
        return ret_155;
    }
    alg_hold_top = rh_1486;
    (void)((v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_theexpr}, 1))));
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("LiteralExpr"))))) {
        Value ret_156 = alg_hold(alg_invoke(v_this, "TypeOfValue", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
        alg_root_top = rt_base;
        return ret_156;
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("GroupingExpr"))))) {
        Value ret_157 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1));
        alg_root_top = rt_base;
        return ret_157;
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VariableExpr"))))) {
        {
            int32_t rt_1487 = alg_root_top;
            int32_t rh_1488 = alg_hold_top;
            Value v_written = alg_hold((q_0 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_0, "GetType", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1)));
            (void)v_written;
            alg_root(&v_written, 1);
            alg_hold_top = rh_1488;
            if (alg_truthy(alg_hold((or_29 = alg_hold(alg_not_equal(v_written, alg_literal(""))), !alg_truthy(or_29) ? or_29 : alg_hold(alg_invoke(v_this, "UnreachableSubprogram", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)))))) {
                (void)((v_written = alg_literal("")));
            }
            alg_hold_top = rh_1488;
            if (alg_truthy(alg_hold(alg_not_equal(v_written, alg_literal(""))))) {
                Value ret_158 = v_written;
                alg_root_top = rt_base;
                return ret_158;
            }
            alg_hold_top = rh_1488;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")), alg_literal(""))))) {
                {
                    int32_t rt_1489 = alg_root_top;
                    int32_t rh_1490 = alg_hold_top;
                    Value v_owner = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"))));
                    (void)v_owner;
                    alg_root(&v_owner, 1);
                    alg_hold_top = rh_1490;
                    {
                        int32_t rh_1491 = alg_hold_top;
                        while ((alg_hold_top = rh_1491, alg_truthy(alg_hold(alg_not_equal(v_owner, alg_literal("")))))) {
                            alg_safe_point();
                            {
                                int32_t rt_1492 = alg_root_top;
                                int32_t rh_1493 = alg_hold_top;
                                Value v_asfield = alg_hold((q_2 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_2, "GetType", (Value[]){alg_hold((q_1 = alg_hold(alg_add(v_owner, alg_literal("::"))), alg_add(q_1, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))))}, 1)));
                                (void)v_asfield;
                                alg_root(&v_asfield, 1);
                                alg_hold_top = rh_1493;
                                if (alg_truthy(alg_hold(alg_not_equal(v_asfield, alg_literal(""))))) {
                                    Value ret_159 = v_asfield;
                                    alg_root_top = rt_base;
                                    return ret_159;
                                }
                                alg_hold_top = rh_1493;
                                if (alg_truthy(alg_hold(alg_not(alg_hold((q_3 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_3, "Contains", (Value[]){v_owner}, 1))))))) {
                                    (void)((v_owner = alg_literal("")));
                                } else {
                                    (void)((v_owner = alg_hold(alg_str(alg_hold((q_4 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_4, "Get", (Value[]){v_owner}, 1)))))));
                                }
                                alg_hold_top = rh_1493;
                                alg_root_top = rt_1492;
                            }
                        }
                    }
                    alg_hold_top = rh_1490;
                    alg_root_top = rt_1489;
                }
            }
            alg_hold_top = rh_1488;
            Value ret_160 = alg_hold((q_5 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_5, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)));
            alg_root_top = rt_base;
            return ret_160;
            alg_hold_top = rh_1488;
            alg_root_top = rt_1487;
        }
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("UnaryExpr"))))) {
        {
            int32_t rh_1494 = alg_hold_top;
            if (alg_truthy(alg_hold((q_6 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_6, e_tokentype_tokenVnot))))) {
                {
                    int32_t rh_1495 = alg_hold_top;
                    (void)(alg_hold((q_7 = alg_hold(alg_property(v_theexpr, "Op")), alg_invoke(v_this, "WarnIfBitwiseMeant", (Value[]){q_7, alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))}, 2))));
                    alg_hold_top = rh_1495;
                    Value ret_161 = alg_literal("Boolean");
                    alg_root_top = rt_base;
                    return ret_161;
                    alg_hold_top = rh_1495;
                }
            }
            alg_hold_top = rh_1494;
            Value ret_162 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1));
            alg_root_top = rt_base;
            return ret_162;
            alg_hold_top = rh_1494;
        }
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("IsExpr"))))) {
        {
            int32_t rh_1496 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
            alg_hold_top = rh_1496;
            if (alg_truthy(alg_hold(alg_not(alg_hold((q_8 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_8, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "TypeName")), "Lexeme"))}, 1))}, 1))}, 1))))))) {
                {
                    int32_t rt_1497 = alg_root_top;
                    int32_t rh_1498 = alg_hold_top;
                    Value v_message = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Unknown type '"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "TypeName")), "Lexeme")))))), alg_literal("'.")));
                    (void)v_message;
                    alg_root(&v_message, 1);
                    alg_hold_top = rh_1498;
                    (void)(alg_hold((q_9 = alg_hold(alg_singleton(k_console)), q_10 = alg_hold(alg_property(v_theexpr, "TypeName")), alg_invoke(q_9, "Error", (Value[]){q_10, v_message}, 2))));
                    alg_hold_top = rh_1498;
                    alg_raise(v_message);
                    alg_hold_top = rh_1498;
                    alg_root_top = rt_1497;
                }
            }
            alg_hold_top = rh_1496;
            Value ret_163 = alg_literal("Boolean");
            alg_root_top = rt_base;
            return ret_163;
            alg_hold_top = rh_1496;
        }
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("BinaryExpr"))))) {
        Value ret_164 = alg_hold(alg_invoke(v_this, "ReduceBinary", (Value[]){v_theexpr}, 1));
        alg_root_top = rt_base;
        return ret_164;
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("LogicalExpr"))))) {
        {
            int32_t rt_1499 = alg_root_top;
            int32_t rh_1500 = alg_hold_top;
            Value v_side = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1));
            (void)v_side;
            alg_root(&v_side, 1);
            alg_hold_top = rh_1500;
            (void)(alg_hold((q_11 = alg_hold(alg_property(v_theexpr, "Op")), alg_invoke(v_this, "WarnIfBitwiseMeant", (Value[]){q_11, v_side}, 2))));
            alg_hold_top = rh_1500;
            (void)(alg_hold((q_12 = alg_hold(alg_property(v_theexpr, "Op")), alg_invoke(v_this, "WarnIfBitwiseMeant", (Value[]){q_12, alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))}, 2))));
            alg_hold_top = rh_1500;
            Value ret_165 = v_side;
            alg_root_top = rt_base;
            return ret_165;
            alg_hold_top = rh_1500;
            alg_root_top = rt_1499;
        }
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("AssignExpr"))))) {
        {
            int32_t rt_1501 = alg_root_top;
            int32_t rh_1502 = alg_hold_top;
            Value v_declared = alg_hold((q_13 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_13, "GetType", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1)));
            (void)v_declared;
            alg_root(&v_declared, 1);
            alg_hold_top = rh_1502;
            Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
            (void)v_actual;
            alg_root(&v_actual, 1);
            alg_hold_top = rh_1502;
            if (alg_truthy(alg_hold((or_30 = alg_hold(alg_not_equal(v_declared, alg_literal(""))), !alg_truthy(or_30) ? or_30 : alg_hold(alg_not_equal(v_declared, alg_literal("Any"))))))) {
                if (alg_truthy(alg_hold((or_32 = alg_hold((or_31 = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_31) ? or_31 : alg_hold(alg_equal(v_actual, alg_literal("Any"))))), alg_truthy(or_32) ? or_32 : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){v_declared, v_actual}, 2)))))))) {
                    alg_raise(alg_hold((q_14 = alg_hold(alg_property(v_theexpr, "Name")), q_15 = alg_hold(v_declared), alg_invoke(v_this, "Mismatch", (Value[]){q_14, q_15, v_actual}, 3))));
                }
            }
            alg_hold_top = rh_1502;
            (void)(alg_hold(alg_set_property(v_theexpr, "Declared", v_declared)));
            alg_hold_top = rh_1502;
            (void)(alg_hold(alg_set_property(v_theexpr, "Actual", v_actual)));
            alg_hold_top = rh_1502;
            Value ret_166 = v_declared;
            alg_root_top = rt_base;
            return ret_166;
            alg_hold_top = rh_1502;
            alg_root_top = rt_1501;
        }
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("CallExpr"))))) {
        {
            int32_t rt_1503 = alg_root_top;
            int32_t rh_1504 = alg_hold_top;
            Value v_argtypes = alg_hold(alg_list());
            (void)v_argtypes;
            alg_root(&v_argtypes, 1);
            alg_hold_top = rh_1504;
            {
                int32_t rt_1505 = alg_root_top;
                Value loop_167 = alg_iterable(alg_hold(alg_property(v_theexpr, "Arguments")));
                (void)loop_167;
                alg_root(&loop_167, 1);
                for (int32_t at_167 = 0; at_167 < alg_iterable_count(loop_167); at_167++) {
                    alg_safe_point();
                    int32_t rt_1506 = alg_root_top;
                    Value v_argument = alg_iterable_at(loop_167, at_167);
                    (void)v_argument;
                    alg_root(&v_argument, 1);
                    (void)(alg_hold((q_16 = alg_hold(v_argtypes), alg_invoke(q_16, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_argument}, 1))}, 1))));
                    alg_root_top = rt_1506;
                }
                alg_root_top = rt_1505;
            }
            alg_hold_top = rh_1504;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfDynamic", (Value[]){v_theexpr}, 1)));
            alg_hold_top = rh_1504;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfNoArity", (Value[]){v_theexpr}, 1)));
            alg_hold_top = rh_1504;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("GetExpr"))))) {
                {
                    int32_t rt_1507 = alg_root_top;
                    int32_t rh_1508 = alg_hold_top;
                    Value v_at = alg_hold(alg_invoke(v_this, "InsertedAt", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1));
                    (void)v_at;
                    alg_root(&v_at, 1);
                    alg_hold_top = rh_1508;
                    if (alg_truthy(alg_hold((or_33 = alg_hold(alg_greater_equal(v_at, alg_int(0))), !alg_truthy(or_33) ? or_33 : alg_hold((q_17 = alg_hold(v_at), alg_less(q_17, alg_hold(alg_property(v_argtypes, "Length"))))))))) {
                        (void)(alg_hold((q_18 = alg_hold(alg_invoke(v_this, "ElementOf", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Obj"))}, 1)), q_19 = alg_hold(alg_str(alg_hold(alg_subscript_get(v_argtypes, v_at)))), alg_invoke(v_this, "CheckElement", (Value[]){q_18, q_19, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name"))}, 3))));
                    }
                    alg_hold_top = rh_1508;
                    alg_root_top = rt_1507;
                }
            }
            alg_hold_top = rh_1504;
            Value ret_168 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1));
            alg_root_top = rt_base;
            return ret_168;
            alg_hold_top = rh_1504;
            alg_root_top = rt_1503;
        }
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("GetExpr"))))) {
        {
            int32_t rt_1509 = alg_root_top;
            int32_t rh_1510 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal("System"))))) {
                {
                    int32_t rh_1511 = alg_hold_top;
                    if (alg_truthy(alg_hold((q_20 = alg_hold(alg_property(v_this, "BuiltinTypes")), alg_invoke(q_20, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1))))) {
                        Value ret_169 = alg_hold(alg_str(alg_hold((q_21 = alg_hold(alg_property(v_this, "BuiltinTypes")), alg_invoke(q_21, "Get", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)))));
                        alg_root_top = rt_base;
                        return ret_169;
                    }
                    alg_hold_top = rh_1511;
                    Value ret_170 = alg_literal("");
                    alg_root_top = rt_base;
                    return ret_170;
                    alg_hold_top = rh_1511;
                }
            }
            alg_hold_top = rh_1510;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal(""))))) {
                Value ret_171 = alg_hold((q_22 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_22, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)));
                alg_root_top = rt_base;
                return ret_171;
            }
            alg_hold_top = rh_1510;
            (void)(alg_hold((q_23 = alg_hold(alg_property(v_theexpr, "Obj")), alg_invoke(v_this, "CheckVisibility", (Value[]){q_23, alg_hold(alg_property(v_theexpr, "Name"))}, 2))));
            alg_hold_top = rh_1510;
            Value v_owner = alg_hold(alg_invoke(v_this, "TypeOfReceiver", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
            (void)v_owner;
            alg_root(&v_owner, 1);
            alg_hold_top = rh_1510;
            if (alg_truthy(alg_hold((or_34 = alg_hold(alg_equal(v_owner, alg_literal(""))), alg_truthy(or_34) ? or_34 : alg_hold(alg_equal(v_owner, alg_literal("Any"))))))) {
                Value ret_172 = alg_literal("");
                alg_root_top = rt_base;
                return ret_172;
            }
            alg_hold_top = rh_1510;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfShadowed", (Value[]){v_theexpr, v_owner}, 2)));
            alg_hold_top = rh_1510;
            Value ret_173 = alg_hold((q_25 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_25, "GetType", (Value[]){alg_hold((q_24 = alg_hold(alg_add(v_owner, alg_literal("::"))), alg_add(q_24, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))}, 1)));
            alg_root_top = rt_base;
            return ret_173;
            alg_hold_top = rh_1510;
            alg_root_top = rt_1509;
        }
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SetExpr"))))) {
        {
            int32_t rt_1512 = alg_root_top;
            int32_t rh_1513 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal(""))))) {
                Value ret_174 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
                alg_root_top = rt_base;
                return ret_174;
            }
            alg_hold_top = rh_1513;
            (void)(alg_hold((q_26 = alg_hold(alg_property(v_theexpr, "Obj")), alg_invoke(v_this, "CheckVisibility", (Value[]){q_26, alg_hold(alg_property(v_theexpr, "Name"))}, 2))));
            alg_hold_top = rh_1513;
            Value v_owner = alg_hold(alg_invoke(v_this, "TypeOfReceiver", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
            (void)v_owner;
            alg_root(&v_owner, 1);
            alg_hold_top = rh_1513;
            Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
            (void)v_actual;
            alg_root(&v_actual, 1);
            alg_hold_top = rh_1513;
            if (alg_truthy(alg_hold((or_35 = alg_hold(alg_equal(v_owner, alg_literal(""))), !alg_truthy(or_35) ? or_35 : alg_is(alg_hold(alg_property(v_theexpr, "Obj")), "ThisExpr"))))) {
                (void)((v_owner = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"))))));
            }
            alg_hold_top = rh_1513;
            if (alg_truthy(alg_hold((or_36 = alg_hold(alg_not_equal(v_owner, alg_literal(""))), !alg_truthy(or_36) ? or_36 : alg_hold(alg_not_equal(v_owner, alg_literal("Any"))))))) {
                {
                    int32_t rt_1514 = alg_root_top;
                    int32_t rh_1515 = alg_hold_top;
                    Value v_declaring = alg_hold((q_27 = alg_hold(v_owner), alg_invoke(v_this, "DeclaresProperty", (Value[]){q_27, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 2)));
                    (void)v_declaring;
                    alg_root(&v_declaring, 1);
                    alg_hold_top = rh_1515;
                    if (alg_truthy(alg_hold(alg_not_equal(v_declaring, alg_literal(""))))) {
                        alg_raise(alg_hold(alg_add(alg_hold((q_28 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))), alg_literal("' is a property of "))), alg_add(q_28, v_declaring))), alg_literal(" and cannot be assigned."))));
                    }
                    alg_hold_top = rh_1515;
                    Value v_declared = alg_hold((q_30 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_30, "GetType", (Value[]){alg_hold((q_29 = alg_hold(alg_add(v_owner, alg_literal("::"))), alg_add(q_29, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))}, 1)));
                    (void)v_declared;
                    alg_root(&v_declared, 1);
                    alg_hold_top = rh_1515;
                    if (alg_truthy(alg_hold((or_38 = alg_hold((or_37 = alg_hold(alg_not_equal(v_declared, alg_literal(""))), !alg_truthy(or_37) ? or_37 : alg_hold(alg_not_equal(v_declared, alg_literal("Any"))))), !alg_truthy(or_38) ? or_38 : alg_hold(alg_not_equal(v_actual, alg_literal(""))))))) {
                        if (alg_truthy(alg_hold((or_39 = alg_hold(alg_equal(v_actual, alg_literal("Any"))), alg_truthy(or_39) ? or_39 : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){v_declared, v_actual}, 2)))))))) {
                            alg_raise(alg_hold((q_31 = alg_hold(alg_property(v_theexpr, "Name")), q_32 = alg_hold(v_declared), alg_invoke(v_this, "Mismatch", (Value[]){q_31, q_32, v_actual}, 3))));
                        }
                    }
                    alg_hold_top = rh_1515;
                    (void)(alg_hold(alg_set_property(v_theexpr, "Declared", v_declared)));
                    alg_hold_top = rh_1515;
                    (void)(alg_hold(alg_set_property(v_theexpr, "Actual", v_actual)));
                    alg_hold_top = rh_1515;
                    alg_root_top = rt_1514;
                }
            }
            alg_hold_top = rh_1513;
            Value ret_175 = v_actual;
            alg_root_top = rt_base;
            return ret_175;
            alg_hold_top = rh_1513;
            alg_root_top = rt_1512;
        }
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ThisExpr"))))) {
        Value ret_176 = alg_literal("");
        alg_root_top = rt_base;
        return ret_176;
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("CollectionExpr"))))) {
        {
            int32_t rh_1516 = alg_hold_top;
            {
                int32_t rt_1517 = alg_root_top;
                Value loop_177 = alg_iterable(alg_hold(alg_property(v_theexpr, "Values")));
                (void)loop_177;
                alg_root(&loop_177, 1);
                for (int32_t at_177 = 0; at_177 < alg_iterable_count(loop_177); at_177++) {
                    alg_safe_point();
                    int32_t rt_1518 = alg_root_top;
                    Value v_thevalue = alg_iterable_at(loop_177, at_177);
                    (void)v_thevalue;
                    alg_root(&v_thevalue, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_thevalue}, 1)));
                    alg_root_top = rt_1518;
                }
                alg_root_top = rt_1517;
            }
            alg_hold_top = rh_1516;
            if (alg_truthy(alg_hold(alg_property(v_theexpr, "IsMap")))) {
                Value ret_178 = alg_literal("Map");
                alg_root_top = rt_base;
                return ret_178;
            }
            alg_hold_top = rh_1516;
            Value ret_179 = alg_literal("List");
            alg_root_top = rt_base;
            return ret_179;
            alg_hold_top = rh_1516;
        }
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SubscriptExpr"))))) {
        {
            int32_t rt_1519 = alg_root_top;
            int32_t rh_1520 = alg_hold_top;
            Value v_owner = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
            (void)v_owner;
            alg_root(&v_owner, 1);
            alg_hold_top = rh_1520;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1)));
            alg_hold_top = rh_1520;
            if (alg_truthy(alg_hold(alg_invoke(v_this, "IsTextType", (Value[]){v_owner}, 1)))) {
                Value ret_180 = alg_literal("Char");
                alg_root_top = rt_base;
                return ret_180;
            }
            alg_hold_top = rh_1520;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)), alg_literal("VariableExpr"))))) {
                Value ret_181 = alg_hold((q_33 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), alg_invoke(q_33, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Obj")), "Name")), "Lexeme"))))}, 1)));
                alg_root_top = rt_base;
                return ret_181;
            }
            alg_hold_top = rh_1520;
            Value ret_182 = alg_literal("");
            alg_root_top = rt_base;
            return ret_182;
            alg_hold_top = rh_1520;
            alg_root_top = rt_1519;
        }
    }
    alg_hold_top = rh_1486;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SetSubscriptExpr"))))) {
        {
            int32_t rt_1521 = alg_root_top;
            int32_t rh_1522 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
            alg_hold_top = rh_1522;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1)));
            alg_hold_top = rh_1522;
            Value v_stored = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
            (void)v_stored;
            alg_root(&v_stored, 1);
            alg_hold_top = rh_1522;
            (void)(alg_hold((q_34 = alg_hold(alg_invoke(v_this, "ElementOf", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)), q_35 = alg_hold(v_stored), alg_invoke(v_this, "CheckElement", (Value[]){q_34, q_35, alg_hold(alg_property(v_theexpr, "Bracket"))}, 3))));
            alg_hold_top = rh_1522;
            Value ret_183 = v_stored;
            alg_root_top = rt_base;
            return ret_183;
            alg_hold_top = rh_1522;
            alg_root_top = rt_1521;
        }
    }
    alg_hold_top = rh_1486;
    Value ret_184 = alg_literal("");
    alg_root_top = rt_base;
    return ret_184;
    alg_hold_top = rh_1486;
    Value ret_185 = alg_nil();
    alg_root_top = rt_base;
    return ret_185;
}

static Value m_typechecker_reducebinary_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1523 = alg_hold_top;
    Value v_left = alg_nil();
    (void)v_left;
    alg_root(&v_left, 1);
    alg_hold_top = rh_1523;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_1523;
    Value v_op = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken"));
    (void)v_op;
    alg_root(&v_op, 1);
    alg_hold_top = rh_1523;
    if (alg_truthy(alg_hold((or_44 = alg_hold((or_43 = alg_hold((or_42 = alg_hold((or_41 = alg_hold((or_40 = alg_hold(alg_equal(v_op, e_tokentype_tokenVgreater)), alg_truthy(or_40) ? or_40 : alg_hold(alg_equal(v_op, e_tokentype_tokenVgreaterVequal)))), alg_truthy(or_41) ? or_41 : alg_hold(alg_equal(v_op, e_tokentype_tokenVless)))), alg_truthy(or_42) ? or_42 : alg_hold(alg_equal(v_op, e_tokentype_tokenVlessVequal)))), alg_truthy(or_43) ? or_43 : alg_hold(alg_equal(v_op, e_tokentype_tokenVequal)))), alg_truthy(or_44) ? or_44 : alg_hold(alg_equal(v_op, e_tokentype_tokenVnotVequal)))))) {
        {
            int32_t rh_1524 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1)));
            alg_hold_top = rh_1524;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1)));
            alg_hold_top = rh_1524;
            Value ret_186 = alg_literal("Boolean");
            alg_root_top = rt_base;
            return ret_186;
            alg_hold_top = rh_1524;
        }
    }
    alg_hold_top = rh_1523;
    (void)((v_left = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1))));
    alg_hold_top = rh_1523;
    (void)((v_right = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))));
    alg_hold_top = rh_1523;
    if (alg_truthy(alg_hold((or_47 = alg_hold((or_46 = alg_hold((or_45 = alg_hold(alg_equal(v_left, alg_literal(""))), alg_truthy(or_45) ? or_45 : alg_hold(alg_equal(v_right, alg_literal(""))))), alg_truthy(or_46) ? or_46 : alg_hold(alg_equal(v_left, alg_literal("Any"))))), alg_truthy(or_47) ? or_47 : alg_hold(alg_equal(v_right, alg_literal("Any"))))))) {
        Value ret_187 = alg_literal("");
        alg_root_top = rt_base;
        return ret_187;
    }
    alg_hold_top = rh_1523;
    if (alg_truthy(alg_hold(alg_equal(v_op, e_tokentype_tokenVin)))) {
        Value ret_188 = alg_literal("Boolean");
        alg_root_top = rt_base;
        return ret_188;
    }
    alg_hold_top = rh_1523;
    if (alg_truthy(alg_hold((or_49 = alg_hold(alg_equal(v_op, e_tokentype_tokenVplus)), !alg_truthy(or_49) ? or_49 : (alg_hold((or_48 = alg_hold(alg_invoke(v_this, "IsTextType", (Value[]){v_left}, 1)), alg_truthy(or_48) ? or_48 : alg_hold(alg_invoke(v_this, "IsTextType", (Value[]){v_right}, 1))))))))) {
        Value ret_189 = alg_literal("String");
        alg_root_top = rt_base;
        return ret_189;
    }
    alg_hold_top = rh_1523;
    if (alg_truthy(alg_hold(alg_equal(v_op, e_tokentype_tokenVslash)))) {
        Value ret_190 = alg_literal("Double");
        alg_root_top = rt_base;
        return ret_190;
    }
    alg_hold_top = rh_1523;
    if (alg_truthy(alg_hold((or_50 = alg_hold(alg_equal(v_op, e_tokentype_tokenVdiv)), alg_truthy(or_50) ? or_50 : alg_hold(alg_equal(v_op, e_tokentype_tokenVmod)))))) {
        Value ret_191 = alg_literal("Integer");
        alg_root_top = rt_base;
        return ret_191;
    }
    alg_hold_top = rh_1523;
    if (alg_truthy(alg_hold((or_51 = alg_hold(alg_equal(v_left, alg_literal("Double"))), alg_truthy(or_51) ? or_51 : alg_hold(alg_equal(v_right, alg_literal("Double"))))))) {
        Value ret_192 = alg_literal("Double");
        alg_root_top = rt_base;
        return ret_192;
    }
    alg_hold_top = rh_1523;
    if (alg_truthy(alg_hold(alg_equal(v_left, v_right)))) {
        Value ret_193 = v_left;
        alg_root_top = rt_base;
        return ret_193;
    }
    alg_hold_top = rh_1523;
    Value ret_194 = alg_literal("");
    alg_root_top = rt_base;
    return ret_194;
    alg_hold_top = rh_1523;
    Value ret_195 = alg_nil();
    alg_root_top = rt_base;
    return ret_195;
}

static Value m_typechecker_istexttype_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thetype = alg_widen(args[0], "String");
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    int32_t rh_1525 = alg_hold_top;
    Value ret_196 = alg_hold((or_52 = alg_hold(alg_equal(v_thetype, alg_literal("String"))), alg_truthy(or_52) ? or_52 : alg_hold(alg_equal(v_thetype, alg_literal("Char")))));
    alg_root_top = rt_base;
    return ret_196;
    alg_hold_top = rh_1525;
    Value ret_197 = alg_nil();
    alg_root_top = rt_base;
    return ret_197;
}

static Value m_typechecker_typeofvalue_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_1526 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_value, alg_nil())))) {
        Value ret_198 = alg_literal("Nil");
        alg_root_top = rt_base;
        return ret_198;
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_BOOLEAN))) {
        Value ret_199 = alg_literal("Boolean");
        alg_root_top = rt_base;
        return ret_199;
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_INTEGER))) {
        Value ret_200 = alg_literal("Integer");
        alg_root_top = rt_base;
        return ret_200;
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_DOUBLE))) {
        Value ret_201 = alg_literal("Double");
        alg_root_top = rt_base;
        return ret_201;
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_CHAR))) {
        Value ret_202 = alg_literal("Char");
        alg_root_top = rt_base;
        return ret_202;
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_STRING))) {
        Value ret_203 = alg_literal("String");
        alg_root_top = rt_base;
        return ret_203;
    }
    alg_hold_top = rh_1526;
    Value ret_204 = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_value}, 1));
    alg_root_top = rt_base;
    return ret_204;
    alg_hold_top = rh_1526;
    Value ret_205 = alg_nil();
    alg_root_top = rt_base;
    return ret_205;
}

static Value m_typechecker_classnameof_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_obj = args[0];
    (void)v_obj;
    alg_root(&v_obj, 1);
    int32_t rh_1527 = alg_hold_top;
    {
        AlgFrame frame_206;
        alg_push_frame(&frame_206);
        if (ALG_SETJMP(frame_206.jump) == 0) {
            {
                int32_t rh_1528 = alg_hold_top;
                volatile Value ret_207 = alg_hold(alg_property(v_obj, "ClassName"));
                alg_pop_frame();
                alg_root_top = rt_base;
                return ret_207;
                alg_hold_top = rh_1528;
            }
            alg_pop_frame();
        }
        else {
            static const char *names_206[] = {"String"};
            int32_t which_206 = alg_handler(frame_206.raised, names_206, 1);
            if (which_206 == 0) {
                {
                    int32_t rt_1529 = alg_root_top;
                    volatile Value v_e = frame_206.raised;
                    (void)v_e;
                    alg_root(&v_e, 1);
                    volatile Value ret_208 = alg_literal("");
                    alg_root_top = rt_base;
                    return ret_208;
                    alg_root_top = rt_1529;
                }
            }
            else {
                alg_raise(frame_206.raised);
            }
        }
    }
    alg_hold_top = rh_1527;
    volatile Value ret_209 = alg_nil();
    alg_root_top = rt_base;
    return ret_209;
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
    int32_t rh_1530 = alg_hold_top;
    volatile Value v_thescanner = alg_hold(alg_new(k_scanner, (Value[]){v_source}, 1));
    (void)v_thescanner;
    alg_root(&v_thescanner, 1);
    alg_hold_top = rh_1530;
    volatile Value v_theparser = alg_hold(alg_new(k_parser, (Value[]){alg_hold(alg_invoke(v_thescanner, "ScanTokens", NULL, 0))}, 1));
    (void)v_theparser;
    alg_root(&v_theparser, 1);
    alg_hold_top = rh_1530;
    {
        AlgFrame frame_210;
        alg_push_frame(&frame_210);
        if (ALG_SETJMP(frame_210.jump) == 0) {
            {
                int32_t rh_1531 = alg_hold_top;
                (void)(alg_hold((q_0 = alg_hold(alg_new(k_typechecker, NULL, 0)), alg_invoke(q_0, "Resolve", (Value[]){alg_hold(alg_invoke(v_theparser, "Parse", NULL, 0))}, 1))));
                alg_hold_top = rh_1531;
            }
            alg_pop_frame();
        }
        else {
            static const char *names_210[] = {"String"};
            int32_t which_210 = alg_handler(frame_210.raised, names_210, 1);
            if (which_210 == 0) {
                {
                    int32_t rt_1532 = alg_root_top;
                    volatile Value v_e = frame_210.raised;
                    (void)v_e;
                    alg_root(&v_e, 1);
                    volatile Value ret_211 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_211;
                    alg_root_top = rt_1532;
                }
            }
            else {
                alg_raise(frame_210.raised);
            }
        }
    }
    alg_hold_top = rh_1530;
    volatile Value ret_212 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_212;
    alg_hold_top = rh_1530;
    volatile Value ret_213 = alg_nil();
    alg_root_top = rt_base;
    return ret_213;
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
    int32_t rh_1533 = alg_hold_top;
    Value v_thescanner = alg_hold(alg_new(k_scanner, (Value[]){v_source}, 1));
    (void)v_thescanner;
    alg_root(&v_thescanner, 1);
    alg_hold_top = rh_1533;
    Value v_theparser = alg_hold(alg_new(k_parser, (Value[]){alg_hold(alg_invoke(v_thescanner, "ScanTokens", NULL, 0))}, 1));
    (void)v_theparser;
    alg_root(&v_theparser, 1);
    alg_hold_top = rh_1533;
    Value v_thechecker = alg_hold(alg_new(k_typechecker, NULL, 0));
    (void)v_thechecker;
    alg_root(&v_thechecker, 1);
    alg_hold_top = rh_1533;
    (void)(alg_hold((q_0 = alg_hold(v_thechecker), alg_invoke(q_0, "Resolve", (Value[]){alg_hold(alg_invoke(v_theparser, "Parse", NULL, 0))}, 1))));
    alg_hold_top = rh_1533;
    Value ret_214 = alg_hold((q_1 = alg_hold(v_thechecker), q_2 = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1)), alg_invoke(q_1, "CandidatesFor", (Value[]){q_2, v_count}, 2)));
    alg_root_top = rt_base;
    return ret_214;
    alg_hold_top = rh_1533;
    Value ret_215 = alg_nil();
    alg_root_top = rt_base;
    return ret_215;
}

static Value *roots_TypeChecker[] = {
    &k_typelookup,
    &fn_foldedbuiltins,
    &v_builtinVnames,
    &k_typechecker,
    &fn_rejects,
    &fn_candidates,
    &v_hider,
};

void init_TypeChecker(void) {
    alg_roots(roots_TypeChecker, 7);
    k_typelookup = alg_class("TypeLookup", alg_nil());
    k_typechecker = alg_class("TypeChecker", alg_nil());
    alg_class_field(k_typelookup, "Scopes", "List");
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
    alg_class_method(k_typelookup, "BeginScope", m_typelookup_beginscope_0, 0, NULL);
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
    alg_class_method(k_typechecker, "UnreachableSubprogram", m_typechecker_unreachablesubprogram_1_string, 1, t_typechecker_unreachablesubprogram_1_string);
    alg_class_method(k_typechecker, "MapType", m_typechecker_maptype_1, 1, t_typechecker_maptype_1);
    alg_class_method(k_typechecker, "Check", m_typechecker_check_1, 1, t_typechecker_check_1);
    alg_class_method(k_typechecker, "CheckFunction", m_typechecker_checkfunction_1, 1, t_typechecker_checkfunction_1);
    alg_class_method(k_typechecker, "RecordArity", m_typechecker_recordarity_2_string, 2, t_typechecker_recordarity_2_string);
    alg_class_method(k_typechecker, "CandidatesFor", m_typechecker_candidatesfor_2_string_integer, 2, t_typechecker_candidatesfor_2_string_integer);
    alg_class_method(k_typechecker, "WarnIfDynamic", m_typechecker_warnifdynamic_1, 1, t_typechecker_warnifdynamic_1);
    alg_class_method(k_typechecker, "WarnIfNoArity", m_typechecker_warnifnoarity_1, 1, t_typechecker_warnifnoarity_1);
    alg_class_method(k_typechecker, "WarnIfBitwiseMeant", m_typechecker_warnifbitwisemeant_2_token_string, 2, t_typechecker_warnifbitwisemeant_2_token_string);
    alg_class_method(k_typechecker, "WarnIfShadowed", m_typechecker_warnifshadowed_2_string, 2, t_typechecker_warnifshadowed_2_string);
    alg_class_method(k_typechecker, "Reduce", m_typechecker_reduce_1, 1, t_typechecker_reduce_1);
    alg_class_method(k_typechecker, "ReduceBinary", m_typechecker_reducebinary_1, 1, t_typechecker_reducebinary_1);
    alg_class_method(k_typechecker, "IsTextType", m_typechecker_istexttype_1_string, 1, t_typechecker_istexttype_1_string);
    alg_class_method(k_typechecker, "TypeOfValue", m_typechecker_typeofvalue_1, 1, t_typechecker_typeofvalue_1);
    alg_class_method(k_typechecker, "ClassNameOf", m_typechecker_classnameof_1, 1, t_typechecker_classnameof_1);
    fn_rejects = alg_closure("Rejects", f_rejects, NULL, 0, 1, t_f_rejects);
    fn_candidates = alg_closure("Candidates", f_candidates, NULL, 0, 3, t_f_candidates);
    int32_t rh_1305 = alg_hold_top;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    v_builtinVnames = alg_hold(f_foldedbuiltins(NULL, NULL, 0));
    d_builtinVnames = true;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    v_hider = alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("class Counter;"), alg_char_value(10))), alg_literal("private:"))), alg_char_value(10))), alg_literal("    var Count : Integer := 0;"))), alg_char_value(10))), alg_literal("begin"))), alg_char_value(10))), alg_literal("    procedure Bump();"))), alg_char_value(10))), alg_literal("    begin"))), alg_char_value(10))), alg_literal("        Count := Count + 1;"))), alg_char_value(10))), alg_literal("    end"))), alg_char_value(10))), alg_literal("private:"))), alg_char_value(10))), alg_literal("    procedure Advance();"))), alg_char_value(10))), alg_literal("    begin"))), alg_char_value(10))), alg_literal("    end"))), alg_char_value(10))), alg_literal("end"))), alg_char_value(10)));
    d_hider = true;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
    alg_hold_top = rh_1305;
}
