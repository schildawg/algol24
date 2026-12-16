/* Generated from Algol-24.  Do not edit. */
#include "TypeChecker.h"
#include "Console.h"
#include "Interpreter.h"
#include "Parser.h"
#include "Scanner.h"
#include "SourceCode.h"
#include "Token.h"
#include "TokenType.h"

static ALG_PER_CARRIER Value or_slots[62];

Value f_foldedbuiltins(Value *cells, Value *args, int32_t count);
Value f_rejects(Value *cells, Value *args, int32_t count);
Value f_candidates(Value *cells, Value *args, int32_t count);
Value k_typelookup;
static const char *t_typelookup_settype_2_string_string[] = { "Symbol : String", "TheType : String" };
static const char *t_typelookup_gettype_1_string[] = { "Symbol : String" };
static const char *t_typelookup_inscope_1_string[] = { "Symbol : String" };
Value fn_foldedbuiltins;
Value v_builtinVnames;
bool d_builtinVnames;
Value k_typechecker;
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
static const char *t_typechecker_mapinferred_1[] = { "TheStmt : Any" };
static const char *t_typechecker_maptype_1[] = { "TheStmt : Any" };
static const char *t_typechecker_check_1[] = { "TheStmt : Any" };
static const char *t_typechecker_checkfunction_1[] = { "TheFunction : Any" };
static const char *t_typechecker_recordarity_2_string[] = { "TheStmt : Any", "Folded : String" };
static const char *t_typechecker_candidatesfor_2_string_integer[] = { "Folded : String", "Count : Integer" };
static const char *t_typechecker_warnifdynamic_1[] = { "TheExpr : Any" };
static const char *t_typechecker_warnifnoarity_1[] = { "TheExpr : Any" };
static const char *t_typechecker_warnifmemberpassedover_1[] = { "TheExpr : Any" };
static const char *t_typechecker_warnifbitwisemeant_2_token_string[] = { "Op : Token", "TheType : String" };
static const char *t_typechecker_warnunchecked_4_token_string_string_string[] = { "Where : Token", "Named : String", "Declared : String", "Said : String" };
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
    int32_t rh_1399 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_property(alg_property(v_this, "Scopes"), "IsEmpty")))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Types"), "Put", (Value[]){v_symbol, v_thetype}, 2)));
    } else {
        (void)(alg_hold((q_1 = alg_hold((q_0 = alg_hold(alg_property(v_this, "Scopes")), alg_subscript_get(q_0, alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)))))), q_2 = alg_hold(v_symbol), alg_invoke(q_1, "Put", (Value[]){q_2, v_thetype}, 2))));
    }
    alg_hold_top = rh_1399;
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
    int32_t rh_1400 = alg_hold_top;
    {
        int32_t rt_1401 = alg_root_top;
        int32_t rh_1402 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1402;
        {
            int32_t rh_1403 = alg_hold_top;
            for (; (alg_hold_top = rh_1403, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_1403, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_0, "Contains", (Value[]){v_symbol}, 1))))) {
                    Value ret_1 = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_1, "Get", (Value[]){v_symbol}, 1)))));
                    alg_root_top = rt_base;
                    return ret_1;
                }
            }
        }
        alg_hold_top = rh_1402;
        alg_root_top = rt_1401;
    }
    alg_hold_top = rh_1400;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Types"), "Contains", (Value[]){v_symbol}, 1)))) {
        Value ret_2 = alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "Types"), "Get", (Value[]){v_symbol}, 1))));
        alg_root_top = rt_base;
        return ret_2;
    }
    alg_hold_top = rh_1400;
    Value ret_3 = alg_literal("");
    alg_root_top = rt_base;
    return ret_3;
    alg_hold_top = rh_1400;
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
    int32_t rh_1404 = alg_hold_top;
    {
        int32_t rt_1405 = alg_root_top;
        int32_t rh_1406 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1406;
        {
            int32_t rh_1407 = alg_hold_top;
            for (; (alg_hold_top = rh_1407, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_1407, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_0, "Contains", (Value[]){v_symbol}, 1))))) {
                    Value ret_5 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_5;
                }
            }
        }
        alg_hold_top = rh_1406;
        alg_root_top = rt_1405;
    }
    alg_hold_top = rh_1404;
    Value ret_6 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_6;
    alg_hold_top = rh_1404;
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
    int32_t rh_1408 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Scopes")), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_hold(alg_map()))}, 1))));
    alg_hold_top = rh_1408;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Generics"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Generics"), "BeginScope", NULL, 0)));
    }
    alg_hold_top = rh_1408;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Inferred"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Inferred"), "BeginScope", NULL, 0)));
    }
    alg_hold_top = rh_1408;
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
    int32_t rh_1409 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Scopes")), alg_invoke(q_0, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_1409;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Generics"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Generics"), "EndScope", NULL, 0)));
    }
    alg_hold_top = rh_1409;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Inferred"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Inferred"), "EndScope", NULL, 0)));
    }
    alg_hold_top = rh_1409;
    Value ret_9 = alg_nil();
    alg_root_top = rt_base;
    return ret_9;
}

Value f_foldedbuiltins(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 0);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    int32_t rh_1410 = alg_hold_top;
    Value v_names = alg_nil();
    (void)v_names;
    alg_root(&v_names, 1);
    alg_hold_top = rh_1410;
    (void)((v_names = alg_hold(alg_set())));
    alg_hold_top = rh_1410;
    {
        int32_t rt_1411 = alg_root_top;
        Value loop_10 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("Array")), alg_literal("AssertEqual")), alg_literal("AssertTrue")), alg_literal("Buffer")), alg_literal("ChDir")), alg_literal("Coroutine")), alg_literal("Yield")), alg_literal("Char")), alg_literal("clock")), alg_literal("Collect")), alg_literal("Copy")), alg_literal("Entries")), alg_literal("ErrorLn")), alg_literal("Handoff")), alg_literal("Fail")), alg_literal("Fields")), alg_literal("FileExists")), alg_literal("Foreign")), alg_literal("GetDir")), alg_literal("Halt")), alg_literal("Invoke")), alg_literal("Member")), alg_literal("New")), alg_literal("SetMember")), alg_literal("Length")), alg_literal("List")), alg_literal("Map")), alg_literal("MkDir")), alg_literal("Ord")), alg_literal("ParamCount")), alg_literal("ParamStr")), alg_literal("Pos")), alg_literal("Pred")), alg_literal("RmDir")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Str")), alg_literal("Succ")), alg_literal("TextFile")), alg_literal("ToLower")), alg_literal("ToUpper")), alg_literal("TypeOf")), alg_literal("Val")), alg_literal("Write")), alg_literal("WriteLn"))));
        (void)loop_10;
        alg_root(&loop_10, 1);
        for (int32_t at_10 = 0; alg_iterable_more(loop_10, at_10); at_10++) {
            alg_safe_point();
            int32_t rt_1412 = alg_root_top;
            Value v_name = alg_iterable_at(loop_10, at_10);
            (void)v_name;
            alg_root(&v_name, 1);
            (void)(alg_hold((q_0 = alg_hold(v_names), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_name))}, 1))}, 1))));
            alg_root_top = rt_1412;
        }
        alg_root_top = rt_1411;
    }
    alg_hold_top = rh_1410;
    Value ret_11 = v_names;
    alg_root_top = rt_base;
    return ret_11;
    alg_hold_top = rh_1410;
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
    alg_set_property(v_this, "CurrentReturnName", alg_widen(alg_literal(""), "String"));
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
    int32_t rh_1413 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(v_this), alg_set_property(q_0, "Lookup", alg_hold(alg_new(k_typelookup, NULL, 0))))));
    alg_hold_top = rh_1413;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Lookup")), alg_set_property(q_1, "Generics", alg_hold(alg_new(k_typelookup, NULL, 0))))));
    alg_hold_top = rh_1413;
    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Lookup")), alg_set_property(q_2, "Inferred", alg_hold(alg_new(k_typelookup, NULL, 0))))));
    alg_hold_top = rh_1413;
    {
        int32_t rt_1414 = alg_root_top;
        Value loop_13 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("List")), alg_literal("Map")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Array"))));
        (void)loop_13;
        alg_root(&loop_13, 1);
        for (int32_t at_13 = 0; alg_iterable_more(loop_13, at_13); at_13++) {
            alg_safe_point();
            int32_t rt_1415 = alg_root_top;
            Value v_kind = alg_iterable_at(loop_13, at_13);
            (void)v_kind;
            alg_root(&v_kind, 1);
            {
                int32_t rh_1416 = alg_hold_top;
                (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_3, "SetType", (Value[]){alg_hold(alg_add(v_kind, alg_literal("::Length"))), alg_literal("Integer")}, 2))));
                alg_hold_top = rh_1416;
                (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_4, "SetType", (Value[]){alg_hold(alg_add(v_kind, alg_literal("::IsEmpty"))), alg_literal("Boolean")}, 2))));
                alg_hold_top = rh_1416;
                (void)(alg_hold((q_5 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_5, "SetType", (Value[]){alg_hold(alg_add(v_kind, alg_literal("::Contains"))), alg_literal("Boolean")}, 2))));
                alg_hold_top = rh_1416;
            }
            alg_root_top = rt_1415;
        }
        alg_root_top = rt_1414;
    }
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("List::IndexOf"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Array::IndexOf"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Map::Keys"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Map::Values"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Set::ToList"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("TextFile::ReadLn"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("TextFile::Eof"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::Text"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::Length"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::IsEmpty"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::GetInt"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Length"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Pos"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Copy"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Str"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Array"), alg_literal("Array")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("List"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Map"), alg_literal("Map")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Set"), alg_literal("Set")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Stack"), alg_literal("Stack")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer"), alg_literal("Buffer")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("TextFile"), alg_literal("TextFile")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("FileExists"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamCount"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamStr"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Write"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("WriteLn"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("MkDir"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("RmDir"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ChDir"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("GetDir"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Entries"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Ord"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Char"), alg_literal("Char")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("clock"), alg_literal("Double")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Copy"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Str"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamStr"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Length"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Pos"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Ord"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamCount"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1413;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("FileExists"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1413;
    {
        int32_t rt_1417 = alg_root_top;
        Value loop_14 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("Length")), alg_literal("Pos")), alg_literal("Copy")), alg_literal("Str")), alg_literal("Array")), alg_literal("List")), alg_literal("Map")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Buffer")), alg_literal("TextFile")), alg_literal("FileExists")), alg_literal("ParamCount")), alg_literal("ParamStr")), alg_literal("Write")), alg_literal("WriteLn")), alg_literal("Ord")), alg_literal("Val")), alg_literal("Char")), alg_literal("clock")), alg_literal("ToUpper")), alg_literal("ToLower")), alg_literal("MkDir")), alg_literal("RmDir")), alg_literal("ChDir")), alg_literal("GetDir")), alg_literal("Entries"))));
        (void)loop_14;
        alg_root(&loop_14, 1);
        for (int32_t at_14 = 0; alg_iterable_more(loop_14, at_14); at_14++) {
            alg_safe_point();
            int32_t rt_1418 = alg_root_top;
            Value v_name = alg_iterable_at(loop_14, at_14);
            (void)v_name;
            alg_root(&v_name, 1);
            (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "BuiltinTypes")), q_7 = alg_hold(v_name), alg_invoke(q_6, "Put", (Value[]){q_7, alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "GetType", (Value[]){v_name}, 1))}, 2))));
            alg_root_top = rt_1418;
        }
        alg_root_top = rt_1417;
    }
    alg_hold_top = rh_1413;
    {
        int32_t rt_1419 = alg_root_top;
        Value loop_15 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("Any")), alg_literal("Boolean")), alg_literal("Integer")), alg_literal("Double")), alg_literal("String")), alg_literal("Char")), alg_literal("List")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Array")), alg_literal("Map")), alg_literal("TextFile")), alg_literal("Buffer")), alg_literal("Pointer")), alg_literal("Coroutine")), alg_literal("Byte")), alg_literal("Word")), alg_literal("Short"))));
        (void)loop_15;
        alg_root(&loop_15, 1);
        for (int32_t at_15 = 0; alg_iterable_more(loop_15, at_15); at_15++) {
            alg_safe_point();
            int32_t rt_1420 = alg_root_top;
            Value v_name = alg_iterable_at(loop_15, at_15);
            (void)v_name;
            alg_root(&v_name, 1);
            (void)(alg_hold((q_8 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_8, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))));
            alg_root_top = rt_1420;
        }
        alg_root_top = rt_1419;
    }
    alg_hold_top = rh_1413;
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
    int32_t rh_1421 = alg_hold_top;
    Value v_at = alg_nil();
    (void)v_at;
    alg_root(&v_at, 1);
    alg_hold_top = rh_1421;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1421;
    (void)((v_at = v_thetype));
    alg_hold_top = rh_1421;
    (void)((v_seen = alg_hold(alg_list())));
    alg_hold_top = rh_1421;
    {
        int32_t rh_1422 = alg_hold_top;
        while ((alg_hold_top = rh_1422, alg_truthy(alg_hold((or_slots[1] = alg_hold((or_slots[0] = alg_hold(alg_not_equal(v_at, alg_literal(""))), !alg_truthy(or_slots[0]) ? or_slots[0] : alg_hold(alg_not_equal(v_at, alg_literal("Any"))))), !alg_truthy(or_slots[1]) ? or_slots[1] : alg_hold(alg_not(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_at}, 1))))))))) {
            alg_safe_point();
            {
                int32_t rh_1423 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_at}, 1)));
                alg_hold_top = rh_1423;
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "PrivateMembers"), "Contains", (Value[]){v_at}, 1)))) {
                    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_invoke(alg_property(v_this, "PrivateMembers"), "Get", (Value[]){v_at}, 1)), alg_invoke(q_0, "Contains", (Value[]){v_member}, 1))))) {
                        Value ret_17 = v_at;
                        alg_root_top = rt_base;
                        return ret_17;
                    }
                }
                alg_hold_top = rh_1423;
                (void)((v_at = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_at}, 1)))))));
                alg_hold_top = rh_1423;
                if (alg_truthy(alg_hold(alg_equal(v_at, alg_literal("nil"))))) {
                    (void)((v_at = alg_literal("")));
                }
                alg_hold_top = rh_1423;
            }
        }
    }
    alg_hold_top = rh_1421;
    Value ret_18 = alg_literal("");
    alg_root_top = rt_base;
    return ret_18;
    alg_hold_top = rh_1421;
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
    int32_t rh_1424 = alg_hold_top;
    Value v_thetype = alg_nil();
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    alg_hold_top = rh_1424;
    (void)((v_thetype = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_obj}, 1))));
    alg_hold_top = rh_1424;
    if (alg_truthy(alg_hold((or_slots[3] = (alg_hold((or_slots[2] = alg_hold(alg_equal(v_thetype, alg_literal(""))), alg_truthy(or_slots[2]) ? or_slots[2] : alg_hold(alg_equal(v_thetype, alg_literal("Any")))))), !alg_truthy(or_slots[3]) ? or_slots[3] : alg_is(v_obj, "VariableExpr"))))) {
        {
            int32_t rt_1425 = alg_root_top;
            int32_t rh_1426 = alg_hold_top;
            Value v_deduced = alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_0, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_obj, "Name")), "Lexeme"))))}, 1)));
            (void)v_deduced;
            alg_root(&v_deduced, 1);
            alg_hold_top = rh_1426;
            if (alg_truthy(alg_hold(alg_not_equal(v_deduced, alg_literal(""))))) {
                Value ret_20 = v_deduced;
                alg_root_top = rt_base;
                return ret_20;
            }
            alg_hold_top = rh_1426;
            alg_root_top = rt_1425;
        }
    }
    alg_hold_top = rh_1424;
    Value ret_21 = v_thetype;
    alg_root_top = rt_base;
    return ret_21;
    alg_hold_top = rh_1424;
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
    int32_t rh_1427 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1427;
    (void)((v_found = alg_hold(alg_list())));
    alg_hold_top = rh_1427;
    {
        int32_t rt_1428 = alg_root_top;
        Value loop_23 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
        (void)loop_23;
        alg_root(&loop_23, 1);
        for (int32_t at_23 = 0; alg_iterable_more(loop_23, at_23); at_23++) {
            alg_safe_point();
            int32_t rt_1429 = alg_root_top;
            Value v_method = alg_iterable_at(loop_23, at_23);
            (void)v_method;
            alg_root(&v_method, 1);
            if (alg_truthy(alg_hold(alg_property(v_method, "IsProperty")))) {
                (void)(alg_hold((q_0 = alg_hold(v_found), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))))}, 1))));
            }
            alg_root_top = rt_1429;
        }
        alg_root_top = rt_1428;
    }
    alg_hold_top = rh_1427;
    Value ret_24 = v_found;
    alg_root_top = rt_base;
    return ret_24;
    alg_hold_top = rh_1427;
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
    int32_t rh_1430 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1430;
    (void)((v_found = alg_hold(alg_list())));
    alg_hold_top = rh_1430;
    {
        int32_t rt_1431 = alg_root_top;
        Value loop_26 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
        (void)loop_26;
        alg_root(&loop_26, 1);
        for (int32_t at_26 = 0; alg_iterable_more(loop_26, at_26); at_26++) {
            alg_safe_point();
            int32_t rt_1432 = alg_root_top;
            Value v_field = alg_iterable_at(loop_26, at_26);
            (void)v_field;
            alg_root(&v_field, 1);
            {
                int32_t rh_1433 = alg_hold_top;
                (void)(alg_hold((q_0 = alg_hold(v_found), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme"))))}, 1))));
                alg_hold_top = rh_1433;
            }
            alg_root_top = rt_1432;
        }
        alg_root_top = rt_1431;
    }
    alg_hold_top = rh_1430;
    {
        int32_t rt_1434 = alg_root_top;
        Value loop_27 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
        (void)loop_27;
        alg_root(&loop_27, 1);
        for (int32_t at_27 = 0; alg_iterable_more(loop_27, at_27); at_27++) {
            alg_safe_point();
            int32_t rt_1435 = alg_root_top;
            Value v_method = alg_iterable_at(loop_27, at_27);
            (void)v_method;
            alg_root(&v_method, 1);
            {
                int32_t rh_1436 = alg_hold_top;
                (void)(alg_hold((q_1 = alg_hold(v_found), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))))}, 1))));
                alg_hold_top = rh_1436;
            }
            alg_root_top = rt_1435;
        }
        alg_root_top = rt_1434;
    }
    alg_hold_top = rh_1430;
    Value ret_28 = v_found;
    alg_root_top = rt_base;
    return ret_28;
    alg_hold_top = rh_1430;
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
    int32_t rh_1437 = alg_hold_top;
    Value v_at = alg_nil();
    (void)v_at;
    alg_root(&v_at, 1);
    alg_hold_top = rh_1437;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1437;
    (void)((v_at = v_thetype));
    alg_hold_top = rh_1437;
    (void)((v_seen = alg_hold(alg_list())));
    alg_hold_top = rh_1437;
    {
        int32_t rh_1438 = alg_hold_top;
        while ((alg_hold_top = rh_1438, alg_truthy(alg_hold((or_slots[5] = alg_hold((or_slots[4] = alg_hold(alg_not_equal(v_at, alg_literal(""))), !alg_truthy(or_slots[4]) ? or_slots[4] : alg_hold(alg_not_equal(v_at, alg_literal("Any"))))), !alg_truthy(or_slots[5]) ? or_slots[5] : alg_hold(alg_not(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_at}, 1))))))))) {
            alg_safe_point();
            {
                int32_t rh_1439 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_at}, 1)));
                alg_hold_top = rh_1439;
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Members"), "Contains", (Value[]){v_at}, 1)))) {
                    {
                        int32_t rh_1440 = alg_hold_top;
                        {
                            int32_t rt_1441 = alg_root_top;
                            Value loop_30 = alg_iterable(alg_hold(alg_invoke(alg_property(v_this, "Members"), "Get", (Value[]){v_at}, 1)));
                            (void)loop_30;
                            alg_root(&loop_30, 1);
                            for (int32_t at_30 = 0; alg_iterable_more(loop_30, at_30); at_30++) {
                                alg_safe_point();
                                int32_t rt_1442 = alg_root_top;
                                Value v_each = alg_iterable_at(loop_30, at_30);
                                (void)v_each;
                                alg_root(&v_each, 1);
                                {
                                    int32_t rh_1443 = alg_hold_top;
                                    if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_each))}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_member}, 1))))))) {
                                        Value ret_31 = v_at;
                                        alg_root_top = rt_base;
                                        return ret_31;
                                    }
                                    alg_hold_top = rh_1443;
                                }
                                alg_root_top = rt_1442;
                            }
                            alg_root_top = rt_1441;
                        }
                        alg_hold_top = rh_1440;
                    }
                }
                alg_hold_top = rh_1439;
                (void)((v_at = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_at}, 1)))))));
                alg_hold_top = rh_1439;
                if (alg_truthy(alg_hold(alg_equal(v_at, alg_literal("nil"))))) {
                    (void)((v_at = alg_literal("")));
                }
                alg_hold_top = rh_1439;
            }
        }
    }
    alg_hold_top = rh_1437;
    Value ret_32 = alg_literal("");
    alg_root_top = rt_base;
    return ret_32;
    alg_hold_top = rh_1437;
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
    int32_t rh_1444 = alg_hold_top;
    Value v_at = alg_nil();
    (void)v_at;
    alg_root(&v_at, 1);
    alg_hold_top = rh_1444;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1444;
    (void)((v_at = v_thetype));
    alg_hold_top = rh_1444;
    (void)((v_seen = alg_hold(alg_list())));
    alg_hold_top = rh_1444;
    {
        int32_t rh_1445 = alg_hold_top;
        while ((alg_hold_top = rh_1445, alg_truthy(alg_hold((or_slots[7] = alg_hold((or_slots[6] = alg_hold(alg_not_equal(v_at, alg_literal(""))), !alg_truthy(or_slots[6]) ? or_slots[6] : alg_hold(alg_not_equal(v_at, alg_literal("Any"))))), !alg_truthy(or_slots[7]) ? or_slots[7] : alg_hold(alg_not(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_at}, 1))))))))) {
            alg_safe_point();
            {
                int32_t rh_1446 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_at}, 1)));
                alg_hold_top = rh_1446;
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "PropertyMembers"), "Contains", (Value[]){v_at}, 1)))) {
                    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_invoke(alg_property(v_this, "PropertyMembers"), "Get", (Value[]){v_at}, 1)), alg_invoke(q_0, "Contains", (Value[]){v_member}, 1))))) {
                        Value ret_34 = v_at;
                        alg_root_top = rt_base;
                        return ret_34;
                    }
                }
                alg_hold_top = rh_1446;
                (void)((v_at = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_at}, 1)))))));
                alg_hold_top = rh_1446;
                if (alg_truthy(alg_hold(alg_equal(v_at, alg_literal("nil"))))) {
                    (void)((v_at = alg_literal("")));
                }
                alg_hold_top = rh_1446;
            }
        }
    }
    alg_hold_top = rh_1444;
    Value ret_35 = alg_literal("");
    alg_root_top = rt_base;
    return ret_35;
    alg_hold_top = rh_1444;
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
    int32_t rh_1447 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_obj}, 1)), alg_literal("VariableExpr"))))) {
        Value ret_37 = alg_literal("");
        alg_root_top = rt_base;
        return ret_37;
    }
    alg_hold_top = rh_1447;
    Value ret_38 = alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), alg_invoke(q_0, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_obj, "Name")), "Lexeme"))))}, 1)));
    alg_root_top = rt_base;
    return ret_38;
    alg_hold_top = rh_1447;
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
    int32_t rh_1448 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[8] = alg_hold(alg_equal(v_element, alg_literal(""))), alg_truthy(or_slots[8]) ? or_slots[8] : alg_hold(alg_equal(v_element, alg_literal("Any"))))))) {
        Value ret_40 = alg_nil();
        alg_root_top = rt_base;
        return ret_40;
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold((or_slots[9] = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_slots[9]) ? or_slots[9] : alg_hold(alg_equal(v_actual, alg_literal("Any"))))))) {
        Value ret_41 = alg_nil();
        alg_root_top = rt_base;
        return ret_41;
    }
    alg_hold_top = rh_1448;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){v_element, v_actual}, 2)))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Mismatch", (Value[]){v_where, v_element, v_actual}, 3)));
    }
    alg_hold_top = rh_1448;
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
    int32_t rh_1449 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1449;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_member}, 1))));
    alg_hold_top = rh_1449;
    if (alg_truthy(alg_hold(alg_equal(v_folded, alg_literal("add"))))) {
        Value ret_43 = alg_int(0);
        alg_root_top = rt_base;
        return ret_43;
    }
    alg_hold_top = rh_1449;
    if (alg_truthy(alg_hold(alg_equal(v_folded, alg_literal("push"))))) {
        Value ret_44 = alg_int(0);
        alg_root_top = rt_base;
        return ret_44;
    }
    alg_hold_top = rh_1449;
    if (alg_truthy(alg_hold(alg_equal(v_folded, alg_literal("put"))))) {
        Value ret_45 = alg_int(1);
        alg_root_top = rt_base;
        return ret_45;
    }
    alg_hold_top = rh_1449;
    Value ret_46 = alg_hold(alg_negate(alg_int(1)));
    alg_root_top = rt_base;
    return ret_46;
    alg_hold_top = rh_1449;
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
    int32_t rh_1450 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[10] = alg_hold(alg_equal(v_element, alg_literal(""))), alg_truthy(or_slots[10]) ? or_slots[10] : alg_hold(alg_equal(v_element, alg_literal("Any"))))))) {
        Value ret_48 = alg_nil();
        alg_root_top = rt_base;
        return ret_48;
    }
    alg_hold_top = rh_1450;
    if (alg_truthy(alg_hold(alg_equal(v_initializer, alg_nil())))) {
        Value ret_49 = alg_nil();
        alg_root_top = rt_base;
        return ret_49;
    }
    alg_hold_top = rh_1450;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_initializer}, 1)), alg_literal("CollectionExpr"))))) {
        Value ret_50 = alg_nil();
        alg_root_top = rt_base;
        return ret_50;
    }
    alg_hold_top = rh_1450;
    {
        int32_t rt_1451 = alg_root_top;
        Value loop_51 = alg_iterable(alg_hold(alg_property(v_initializer, "Values")));
        (void)loop_51;
        alg_root(&loop_51, 1);
        for (int32_t at_51 = 0; alg_iterable_more(loop_51, at_51); at_51++) {
            alg_safe_point();
            int32_t rt_1452 = alg_root_top;
            Value v_value = alg_iterable_at(loop_51, at_51);
            (void)v_value;
            alg_root(&v_value, 1);
            (void)(alg_hold((q_0 = alg_hold(v_element), q_1 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_value}, 1)), alg_invoke(v_this, "CheckElement", (Value[]){q_0, q_1, v_where}, 3))));
            alg_root_top = rt_1452;
        }
        alg_root_top = rt_1451;
    }
    alg_hold_top = rh_1450;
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
    int32_t rh_1453 = alg_hold_top;
    Value v_thetype = alg_nil();
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    alg_hold_top = rh_1453;
    (void)((v_thetype = alg_hold(alg_invoke(v_this, "TypeOfReceiver", (Value[]){v_obj}, 1))));
    alg_hold_top = rh_1453;
    Value v_owner = alg_hold((q_0 = alg_hold(v_thetype), alg_invoke(v_this, "HiddenBy", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(v_member, "Lexeme"))))}, 2)));
    (void)v_owner;
    alg_root(&v_owner, 1);
    alg_hold_top = rh_1453;
    if (alg_truthy(alg_hold((or_slots[11] = alg_hold(alg_equal(v_owner, alg_literal(""))), alg_truthy(or_slots[11]) ? or_slots[11] : alg_hold((q_1 = alg_hold(v_owner), alg_equal(q_1, alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"))))))))) {
        Value ret_53 = alg_nil();
        alg_root_top = rt_base;
        return ret_53;
    }
    alg_hold_top = rh_1453;
    alg_raise(alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_property(v_member, "Lexeme")))), alg_literal("' is private to "))), alg_add(q_2, v_owner))), alg_char_value(46))));
    alg_hold_top = rh_1453;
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
    int32_t rh_1454 = alg_hold_top;
    Value v_parent = alg_nil();
    (void)v_parent;
    alg_root(&v_parent, 1);
    alg_hold_top = rh_1454;
    (void)((v_expected = alg_hold(f_underlyingtype(NULL, (Value[]){v_expected}, 1))));
    alg_hold_top = rh_1454;
    (void)((v_actual = alg_hold(f_underlyingtype(NULL, (Value[]){v_actual}, 1))));
    alg_hold_top = rh_1454;
    if (alg_truthy(alg_hold((or_slots[12] = alg_hold(alg_equal(v_expected, alg_literal(""))), alg_truthy(or_slots[12]) ? or_slots[12] : alg_hold(alg_equal(v_actual, alg_literal(""))))))) {
        Value ret_55 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_55;
    }
    alg_hold_top = rh_1454;
    if (alg_truthy(alg_hold((or_slots[13] = alg_hold(alg_equal(v_expected, alg_literal("Any"))), alg_truthy(or_slots[13]) ? or_slots[13] : alg_hold(alg_equal(v_actual, alg_literal("Any"))))))) {
        Value ret_56 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_56;
    }
    alg_hold_top = rh_1454;
    if (alg_truthy(alg_hold(alg_equal(v_actual, alg_literal("Nil"))))) {
        Value ret_57 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_57;
    }
    alg_hold_top = rh_1454;
    if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){v_expected}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_actual}, 1))))))) {
        Value ret_58 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_58;
    }
    alg_hold_top = rh_1454;
    if (alg_truthy(alg_hold((or_slots[14] = alg_hold(alg_equal(v_expected, alg_literal("Double"))), !alg_truthy(or_slots[14]) ? or_slots[14] : alg_hold(alg_equal(v_actual, alg_literal("Integer"))))))) {
        Value ret_59 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_59;
    }
    alg_hold_top = rh_1454;
    if (alg_truthy(alg_hold((or_slots[15] = alg_hold(alg_equal(v_expected, alg_literal("String"))), !alg_truthy(or_slots[15]) ? or_slots[15] : alg_hold(alg_equal(v_actual, alg_literal("Char"))))))) {
        Value ret_60 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_60;
    }
    alg_hold_top = rh_1454;
    (void)((v_parent = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_actual}, 1)))))));
    alg_hold_top = rh_1454;
    {
        int32_t rh_1455 = alg_hold_top;
        while ((alg_hold_top = rh_1455, alg_truthy(alg_hold((or_slots[16] = alg_hold(alg_not_equal(v_parent, alg_literal(""))), !alg_truthy(or_slots[16]) ? or_slots[16] : alg_hold(alg_not_equal(v_parent, alg_literal("nil")))))))) {
            alg_safe_point();
            {
                int32_t rh_1456 = alg_hold_top;
                if (alg_truthy(alg_hold((q_2 = alg_hold(f_foldcase(NULL, (Value[]){v_expected}, 1)), alg_equal(q_2, alg_hold(f_foldcase(NULL, (Value[]){v_parent}, 1))))))) {
                    Value ret_61 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_61;
                }
                alg_hold_top = rh_1456;
                (void)((v_parent = alg_hold(alg_str(alg_hold((q_3 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_3, "Get", (Value[]){v_parent}, 1)))))));
                alg_hold_top = rh_1456;
            }
        }
    }
    alg_hold_top = rh_1454;
    Value ret_62 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_62;
    alg_hold_top = rh_1454;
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
    int32_t rh_1457 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1457;
    Value v_message = alg_nil();
    (void)v_message;
    alg_root(&v_message, 1);
    alg_hold_top = rh_1457;
    (void)((v_found = v_actual));
    alg_hold_top = rh_1457;
    if (alg_truthy(alg_hold(alg_equal(v_actual, alg_literal(""))))) {
        (void)((v_found = alg_literal("an untyped expression")));
    }
    alg_hold_top = rh_1457;
    (void)((v_message = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expected "), v_expected)), alg_literal(", found "))), alg_add(q_0, v_found))), alg_char_value(46)))));
    alg_hold_top = rh_1457;
    (void)(alg_hold(alg_invoke(alg_singleton(k_console), "Error", (Value[]){v_where, v_message}, 2)));
    alg_hold_top = rh_1457;
    Value ret_64 = v_message;
    alg_root_top = rt_base;
    return ret_64;
    alg_hold_top = rh_1457;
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
    int32_t rh_1458 = alg_hold_top;
    {
        int32_t rt_1459 = alg_root_top;
        Value loop_66 = alg_iterable(v_statements);
        (void)loop_66;
        alg_root(&loop_66, 1);
        for (int32_t at_66 = 0; alg_iterable_more(loop_66, at_66); at_66++) {
            alg_safe_point();
            int32_t rt_1460 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_66, at_66);
            (void)v_statement;
            alg_root(&v_statement, 1);
            (void)(alg_hold(alg_invoke(v_this, "MapType", (Value[]){v_statement}, 1)));
            alg_root_top = rt_1460;
        }
        alg_root_top = rt_1459;
    }
    alg_hold_top = rh_1458;
    (void)(alg_set_property(v_this, "VisibleSubprograms", alg_hold(alg_invoke(v_this, "SubprogramsVisibleIn", (Value[]){v_statements}, 1))));
    alg_hold_top = rh_1458;
    {
        int32_t rt_1461 = alg_root_top;
        Value loop_67 = alg_iterable(v_statements);
        (void)loop_67;
        alg_root(&loop_67, 1);
        for (int32_t at_67 = 0; alg_iterable_more(loop_67, at_67); at_67++) {
            alg_safe_point();
            int32_t rt_1462 = alg_root_top;
            Value v_declaring = alg_iterable_at(loop_67, at_67);
            (void)v_declaring;
            alg_root(&v_declaring, 1);
            (void)(alg_hold(alg_invoke(v_this, "MapInferred", (Value[]){v_declaring}, 1)));
            alg_root_top = rt_1462;
        }
        alg_root_top = rt_1461;
    }
    alg_hold_top = rh_1458;
    {
        int32_t rt_1463 = alg_root_top;
        Value loop_68 = alg_iterable(v_statements);
        (void)loop_68;
        alg_root(&loop_68, 1);
        for (int32_t at_68 = 0; alg_iterable_more(loop_68, at_68); at_68++) {
            alg_safe_point();
            int32_t rt_1464 = alg_root_top;
            Value v_thestatement = alg_iterable_at(loop_68, at_68);
            (void)v_thestatement;
            alg_root(&v_thestatement, 1);
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_thestatement}, 1)));
            alg_root_top = rt_1464;
        }
        alg_root_top = rt_1463;
    }
    alg_hold_top = rh_1458;
    Value ret_69 = alg_nil();
    alg_root_top = rt_base;
    return ret_69;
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
    int32_t rh_1465 = alg_hold_top;
    {
        int32_t rt_1466 = alg_root_top;
        Value loop_70 = alg_iterable(v_statements);
        (void)loop_70;
        alg_root(&loop_70, 1);
        for (int32_t at_70 = 0; alg_iterable_more(loop_70, at_70); at_70++) {
            alg_safe_point();
            int32_t rt_1467 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_70, at_70);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            if (alg_truthy(alg_hold((or_slots[17] = alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1)), alg_literal("FunctionStmt"))), !alg_truthy(or_slots[17]) ? or_slots[17] : alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Literal")), alg_nil())))))) {
                if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)), alg_equal(q_0, v_folded))))) {
                    Value ret_71 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_71;
                }
            }
            alg_root_top = rt_1467;
        }
        alg_root_top = rt_1466;
    }
    alg_hold_top = rh_1465;
    Value ret_72 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_72;
    alg_hold_top = rh_1465;
    Value ret_73 = alg_nil();
    alg_root_top = rt_base;
    return ret_73;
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
    int32_t rh_1468 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1468;
    (void)((v_found = alg_hold(alg_set())));
    alg_hold_top = rh_1468;
    {
        int32_t rt_1469 = alg_root_top;
        Value loop_74 = alg_iterable(v_statements);
        (void)loop_74;
        alg_root(&loop_74, 1);
        for (int32_t at_74 = 0; alg_iterable_more(loop_74, at_74); at_74++) {
            alg_safe_point();
            int32_t rt_1470 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_74, at_74);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rt_1471 = alg_root_top;
                int32_t rh_1472 = alg_hold_top;
                Value v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1));
                (void)v_kind;
                alg_root(&v_kind, 1);
                alg_hold_top = rh_1472;
                if (alg_truthy(alg_hold((or_slots[18] = alg_hold(alg_equal(v_kind, alg_literal("FunctionStmt"))), !alg_truthy(or_slots[18]) ? or_slots[18] : alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Literal")), alg_nil())))))) {
                    (void)(alg_hold((q_0 = alg_hold(v_found), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))}, 1))));
                }
                alg_hold_top = rh_1472;
                if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ModuleStmt"))))) {
                    {
                        int32_t rt_1473 = alg_root_top;
                        int32_t rh_1474 = alg_hold_top;
                        Value v_unit = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1));
                        (void)v_unit;
                        alg_root(&v_unit, 1);
                        alg_hold_top = rh_1474;
                        if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "PublicSubprograms"), "Contains", (Value[]){v_unit}, 1)))) {
                            {
                                int32_t rt_1475 = alg_root_top;
                                Value loop_75 = alg_iterable(alg_hold(alg_invoke((alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "PublicSubprograms"), "Get", (Value[]){v_unit}, 1), ALG_KIND_SET, "Set"))), "ToList", NULL, 0)));
                                (void)loop_75;
                                alg_root(&loop_75, 1);
                                for (int32_t at_75 = 0; alg_iterable_more(loop_75, at_75); at_75++) {
                                    alg_safe_point();
                                    int32_t rt_1476 = alg_root_top;
                                    Value v_name = alg_iterable_at(loop_75, at_75);
                                    (void)v_name;
                                    alg_root(&v_name, 1);
                                    (void)(alg_hold((q_1 = alg_hold(v_found), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(v_name))}, 1))));
                                    alg_root_top = rt_1476;
                                }
                                alg_root_top = rt_1475;
                            }
                        }
                        alg_hold_top = rh_1474;
                        alg_root_top = rt_1473;
                    }
                }
                alg_hold_top = rh_1472;
                alg_root_top = rt_1471;
            }
            alg_root_top = rt_1470;
        }
        alg_root_top = rt_1469;
    }
    alg_hold_top = rh_1468;
    Value ret_76 = v_found;
    alg_root_top = rt_base;
    return ret_76;
    alg_hold_top = rh_1468;
    Value ret_77 = alg_nil();
    alg_root_top = rt_base;
    return ret_77;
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
    int32_t rh_1477 = alg_hold_top;
    Value v_hidden = alg_nil();
    (void)v_hidden;
    alg_root(&v_hidden, 1);
    alg_hold_top = rh_1477;
    Value v_shown = alg_nil();
    (void)v_shown;
    alg_root(&v_shown, 1);
    alg_hold_top = rh_1477;
    (void)((v_hidden = alg_hold(alg_set())));
    alg_hold_top = rh_1477;
    {
        int32_t rt_1478 = alg_root_top;
        Value loop_78 = alg_iterable(alg_hold(alg_property(v_thestmt, "PrivateNames")));
        (void)loop_78;
        alg_root(&loop_78, 1);
        for (int32_t at_78 = 0; alg_iterable_more(loop_78, at_78); at_78++) {
            alg_safe_point();
            int32_t rt_1479 = alg_root_top;
            Value v_thename = alg_iterable_at(loop_78, at_78);
            (void)v_thename;
            alg_root(&v_thename, 1);
            (void)(alg_hold((q_0 = alg_hold(v_hidden), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_thename}, 1))}, 1))));
            alg_root_top = rt_1479;
        }
        alg_root_top = rt_1478;
    }
    alg_hold_top = rh_1477;
    (void)((v_shown = alg_hold(alg_map())));
    alg_hold_top = rh_1477;
    {
        int32_t rt_1480 = alg_root_top;
        Value loop_79 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
        (void)loop_79;
        alg_root(&loop_79, 1);
        for (int32_t at_79 = 0; alg_iterable_more(loop_79, at_79); at_79++) {
            alg_safe_point();
            int32_t rt_1481 = alg_root_top;
            Value v_inner = alg_iterable_at(loop_79, at_79);
            (void)v_inner;
            alg_root(&v_inner, 1);
            if (alg_truthy(alg_hold((or_slots[19] = alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_inner}, 1)), alg_literal("VarStmt"))), !alg_truthy(or_slots[19]) ? or_slots[19] : alg_hold(alg_equal(alg_hold(alg_property(v_inner, "TypeName")), alg_literal(""))))))) {
                {
                    int32_t rt_1482 = alg_root_top;
                    int32_t rh_1483 = alg_hold_top;
                    Value v_named = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_inner, "Name")), "Lexeme"))));
                    (void)v_named;
                    alg_root(&v_named, 1);
                    alg_hold_top = rh_1483;
                    Value v_found = alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_1, "GetType", (Value[]){v_named}, 1)));
                    (void)v_found;
                    alg_root(&v_found, 1);
                    alg_hold_top = rh_1483;
                    if (alg_truthy(alg_hold((or_slots[20] = alg_hold(alg_not_equal(v_found, alg_literal(""))), !alg_truthy(or_slots[20]) ? or_slots[20] : alg_hold(alg_not(alg_hold((q_2 = alg_hold(v_hidden), alg_invoke(q_2, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_named}, 1))}, 1))))))))) {
                        (void)(alg_hold(alg_invoke(v_shown, "Put", (Value[]){v_named, v_found}, 2)));
                    }
                    alg_hold_top = rh_1483;
                    alg_root_top = rt_1482;
                }
            }
            alg_root_top = rt_1481;
        }
        alg_root_top = rt_1480;
    }
    alg_hold_top = rh_1477;
    (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "ExportedInferred")), q_4 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1)), alg_invoke(q_3, "Put", (Value[]){q_4, v_shown}, 2))));
    alg_hold_top = rh_1477;
    Value ret_80 = alg_nil();
    alg_root_top = rt_base;
    return ret_80;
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
    int32_t rh_1484 = alg_hold_top;
    Value v_theirs = alg_nil();
    (void)v_theirs;
    alg_root(&v_theirs, 1);
    alg_hold_top = rh_1484;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "ExportedInferred"), "Contains", (Value[]){v_unit}, 1)))))) {
        Value ret_81 = alg_nil();
        alg_root_top = rt_base;
        return ret_81;
    }
    alg_hold_top = rh_1484;
    (void)((v_theirs = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "ExportedInferred"), "Get", (Value[]){v_unit}, 1), ALG_KIND_MAP, "Map"))));
    alg_hold_top = rh_1484;
    {
        int32_t rt_1485 = alg_root_top;
        Value loop_82 = alg_iterable(alg_hold(alg_invoke(v_theirs, "Keys", NULL, 0)));
        (void)loop_82;
        alg_root(&loop_82, 1);
        for (int32_t at_82 = 0; alg_iterable_more(loop_82, at_82); at_82++) {
            alg_safe_point();
            int32_t rt_1486 = alg_root_top;
            Value v_named = alg_iterable_at(loop_82, at_82);
            (void)v_named;
            alg_root(&v_named, 1);
            (void)(alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), q_1 = alg_hold(alg_str(v_named)), alg_invoke(q_0, "SetType", (Value[]){q_1, alg_hold(alg_str(alg_hold(alg_invoke(v_theirs, "Get", (Value[]){v_named}, 1))))}, 2))));
            alg_root_top = rt_1486;
        }
        alg_root_top = rt_1485;
    }
    alg_hold_top = rh_1484;
    Value ret_83 = alg_nil();
    alg_root_top = rt_base;
    return ret_83;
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
    int32_t rh_1487 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1487;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))));
    alg_hold_top = rh_1487;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Subprograms"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_84 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_84;
    }
    alg_hold_top = rh_1487;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "VisibleSubprograms"), "Contains", (Value[]){v_folded}, 1)))) {
        Value ret_85 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_85;
    }
    alg_hold_top = rh_1487;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_0, "Contains", (Value[]){v_folded}, 1))))) {
        Value ret_86 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_86;
    }
    alg_hold_top = rh_1487;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "InScope", (Value[]){v_name}, 1)))) {
        Value ret_87 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_87;
    }
    alg_hold_top = rh_1487;
    Value ret_88 = alg_bool(true);
    alg_root_top = rt_base;
    return ret_88;
    alg_hold_top = rh_1487;
    Value ret_89 = alg_nil();
    alg_root_top = rt_base;
    return ret_89;
}

static Value m_typechecker_mapinferred_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1488 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1)), alg_literal("VarStmt"))))) {
        Value ret_90 = alg_nil();
        alg_root_top = rt_base;
        return ret_90;
    }
    alg_hold_top = rh_1488;
    if (alg_truthy(alg_hold((or_slots[21] = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())), !alg_truthy(or_slots[21]) ? or_slots[21] : alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal(""))))))) {
        (void)(alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), q_1 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_0, "SetType", (Value[]){q_1, alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1))}, 2))));
    }
    alg_hold_top = rh_1488;
    Value ret_91 = alg_nil();
    alg_root_top = rt_base;
    return ret_91;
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
    int32_t rh_1489 = alg_hold_top;
    Value v_kind = alg_nil();
    (void)v_kind;
    alg_root(&v_kind, 1);
    alg_hold_top = rh_1489;
    (void)((v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1))));
    alg_hold_top = rh_1489;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ClassStmt"))))) {
        {
            int32_t rh_1490 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "PrivateMembers")), q_1 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_property(v_thestmt, "PrivateMembers"))}, 2))));
            alg_hold_top = rh_1490;
            (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "PropertyMembers")), q_3 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_invoke(v_this, "PropertiesOf", (Value[]){v_thestmt}, 1))}, 2))));
            alg_hold_top = rh_1490;
            (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "Members")), q_5 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_4, "Put", (Value[]){q_5, alg_hold(alg_invoke(v_this, "MembersOf", (Value[]){v_thestmt}, 1))}, 2))));
            alg_hold_top = rh_1490;
            (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Lookup")), q_7 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_6, "SetType", (Value[]){q_7, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
            alg_hold_top = rh_1490;
            (void)(alg_hold((q_8 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_8, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_hold_top = rh_1490;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Superclass")), alg_nil())))) {
                (void)(alg_hold((q_9 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), q_10 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_9, "Put", (Value[]){q_10, alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Superclass")), "Name")), "Lexeme"))}, 2))));
            }
            alg_hold_top = rh_1490;
            {
                int32_t rt_1491 = alg_root_top;
                Value loop_92 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
                (void)loop_92;
                alg_root(&loop_92, 1);
                for (int32_t at_92 = 0; alg_iterable_more(loop_92, at_92); at_92++) {
                    alg_safe_point();
                    int32_t rt_1492 = alg_root_top;
                    Value v_field = alg_iterable_at(loop_92, at_92);
                    (void)v_field;
                    alg_root(&v_field, 1);
                    {
                        int32_t rh_1493 = alg_hold_top;
                        (void)(alg_hold((q_12 = alg_hold(alg_property(v_this, "Lookup")), q_13 = alg_hold((q_11 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_11, alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme"))))), alg_invoke(q_12, "SetType", (Value[]){q_13, alg_hold(alg_property(v_field, "TypeName"))}, 2))));
                        alg_hold_top = rh_1493;
                        (void)(alg_hold((q_14 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_15 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme")))), alg_invoke(q_14, "SetType", (Value[]){q_15, alg_hold(alg_property(v_field, "Generic"))}, 2))));
                        alg_hold_top = rh_1493;
                    }
                    alg_root_top = rt_1492;
                }
                alg_root_top = rt_1491;
            }
            alg_hold_top = rh_1490;
            {
                int32_t rt_1494 = alg_root_top;
                Value loop_93 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
                (void)loop_93;
                alg_root(&loop_93, 1);
                for (int32_t at_93 = 0; alg_iterable_more(loop_93, at_93); at_93++) {
                    alg_safe_point();
                    int32_t rt_1495 = alg_root_top;
                    Value v_method = alg_iterable_at(loop_93, at_93);
                    (void)v_method;
                    alg_root(&v_method, 1);
                    (void)(alg_hold((q_17 = alg_hold(alg_property(v_this, "Lookup")), q_18 = alg_hold((q_16 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_16, alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))))), alg_invoke(q_17, "SetType", (Value[]){q_18, alg_hold(alg_property(v_method, "ReturnType"))}, 2))));
                    alg_root_top = rt_1495;
                }
                alg_root_top = rt_1494;
            }
            alg_hold_top = rh_1490;
        }
    }
    alg_hold_top = rh_1489;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ObjectStmt"))))) {
        {
            int32_t rh_1496 = alg_hold_top;
            (void)(alg_hold((q_19 = alg_hold(alg_property(v_this, "PrivateMembers")), q_20 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_19, "Put", (Value[]){q_20, alg_hold(alg_property(v_thestmt, "PrivateMembers"))}, 2))));
            alg_hold_top = rh_1496;
            (void)(alg_hold((q_21 = alg_hold(alg_property(v_this, "Members")), q_22 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_21, "Put", (Value[]){q_22, alg_hold(alg_invoke(v_this, "MembersOf", (Value[]){v_thestmt}, 1))}, 2))));
            alg_hold_top = rh_1496;
            (void)(alg_hold((q_23 = alg_hold(alg_property(v_this, "Lookup")), q_24 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_23, "SetType", (Value[]){q_24, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
            alg_hold_top = rh_1496;
            (void)(alg_hold((q_25 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_25, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_hold_top = rh_1496;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Superclass")), alg_nil())))) {
                (void)(alg_hold((q_26 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), q_27 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_26, "Put", (Value[]){q_27, alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Superclass")), "Name")), "Lexeme"))}, 2))));
            }
            alg_hold_top = rh_1496;
            {
                int32_t rt_1497 = alg_root_top;
                Value loop_94 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
                (void)loop_94;
                alg_root(&loop_94, 1);
                for (int32_t at_94 = 0; alg_iterable_more(loop_94, at_94); at_94++) {
                    alg_safe_point();
                    int32_t rt_1498 = alg_root_top;
                    Value v_thefield = alg_iterable_at(loop_94, at_94);
                    (void)v_thefield;
                    alg_root(&v_thefield, 1);
                    {
                        int32_t rh_1499 = alg_hold_top;
                        (void)(alg_hold((q_29 = alg_hold(alg_property(v_this, "Lookup")), q_30 = alg_hold((q_28 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_28, alg_hold(alg_property(alg_hold(alg_property(v_thefield, "Name")), "Lexeme"))))), alg_invoke(q_29, "SetType", (Value[]){q_30, alg_hold(alg_property(v_thefield, "TypeName"))}, 2))));
                        alg_hold_top = rh_1499;
                        (void)(alg_hold((q_31 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_32 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thefield, "Name")), "Lexeme")))), alg_invoke(q_31, "SetType", (Value[]){q_32, alg_hold(alg_property(v_thefield, "Generic"))}, 2))));
                        alg_hold_top = rh_1499;
                    }
                    alg_root_top = rt_1498;
                }
                alg_root_top = rt_1497;
            }
            alg_hold_top = rh_1496;
            {
                int32_t rt_1500 = alg_root_top;
                Value loop_95 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
                (void)loop_95;
                alg_root(&loop_95, 1);
                for (int32_t at_95 = 0; alg_iterable_more(loop_95, at_95); at_95++) {
                    alg_safe_point();
                    int32_t rt_1501 = alg_root_top;
                    Value v_themethod = alg_iterable_at(loop_95, at_95);
                    (void)v_themethod;
                    alg_root(&v_themethod, 1);
                    (void)(alg_hold((q_34 = alg_hold(alg_property(v_this, "Lookup")), q_35 = alg_hold((q_33 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_33, alg_hold(alg_property(alg_hold(alg_property(v_themethod, "Name")), "Lexeme"))))), alg_invoke(q_34, "SetType", (Value[]){q_35, alg_hold(alg_property(v_themethod, "ReturnType"))}, 2))));
                    alg_root_top = rt_1501;
                }
                alg_root_top = rt_1500;
            }
            alg_hold_top = rh_1496;
        }
    }
    alg_hold_top = rh_1489;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("FunctionStmt"))))) {
        {
            int32_t rt_1502 = alg_root_top;
            int32_t rh_1503 = alg_hold_top;
            Value v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1));
            (void)v_folded;
            alg_root(&v_folded, 1);
            alg_hold_top = rh_1503;
            Value v_signature = alg_hold((q_36 = alg_hold(alg_add(v_folded, alg_char_value(47))), alg_add(q_36, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length")))))));
            (void)v_signature;
            alg_root(&v_signature, 1);
            alg_hold_top = rh_1503;
            {
                int32_t rt_1504 = alg_root_top;
                Value loop_96 = alg_iterable(alg_hold(alg_property(v_thestmt, "ParamTypes")));
                (void)loop_96;
                alg_root(&loop_96, 1);
                for (int32_t at_96 = 0; alg_iterable_more(loop_96, at_96); at_96++) {
                    alg_safe_point();
                    int32_t rt_1505 = alg_root_top;
                    Value v_paramtype = alg_iterable_at(loop_96, at_96);
                    (void)v_paramtype;
                    alg_root(&v_paramtype, 1);
                    (void)((v_signature = alg_hold((q_37 = alg_hold(alg_add(v_signature, alg_char_value(47))), alg_add(q_37, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_paramtype))}, 1)))))));
                    alg_root_top = rt_1505;
                }
                alg_root_top = rt_1504;
            }
            alg_hold_top = rh_1503;
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Signatures"), "Contains", (Value[]){v_signature}, 1)))))) {
                {
                    int32_t rt_1506 = alg_root_top;
                    int32_t rh_1507 = alg_hold_top;
                    (void)(alg_hold(alg_invoke(alg_property(v_this, "Signatures"), "Add", (Value[]){v_signature}, 1)));
                    alg_hold_top = rh_1507;
                    Value v_seen = alg_int(0);
                    (void)v_seen;
                    alg_root(&v_seen, 1);
                    alg_hold_top = rh_1507;
                    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Overloads"), "Contains", (Value[]){v_folded}, 1)))) {
                        (void)((v_seen = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Overloads"), "Get", (Value[]){v_folded}, 1), ALG_KIND_INTEGER, "Integer"))));
                    }
                    alg_hold_top = rh_1507;
                    (void)(alg_hold((q_38 = alg_hold(alg_property(v_this, "Overloads")), q_39 = alg_hold(v_folded), alg_invoke(q_38, "Put", (Value[]){q_39, alg_hold(alg_add(v_seen, alg_int(1)))}, 2))));
                    alg_hold_top = rh_1507;
                    (void)(alg_hold(alg_invoke(v_this, "RecordArity", (Value[]){v_thestmt, v_folded}, 2)));
                    alg_hold_top = rh_1507;
                    alg_root_top = rt_1506;
                }
            }
            alg_hold_top = rh_1503;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Literal")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(alg_property(v_this, "Subprograms"), "Add", (Value[]){v_folded}, 1)));
            }
            alg_hold_top = rh_1503;
            (void)(alg_hold((q_40 = alg_hold(alg_property(v_this, "Lookup")), q_41 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_40, "SetType", (Value[]){q_41, alg_hold(alg_property(v_thestmt, "ReturnType"))}, 2))));
            alg_hold_top = rh_1503;
            (void)(alg_hold((q_42 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_43 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_42, "SetType", (Value[]){q_43, alg_hold(alg_property(v_thestmt, "ReturnGeneric"))}, 2))));
            alg_hold_top = rh_1503;
            alg_root_top = rt_1502;
        }
    }
    alg_hold_top = rh_1489;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SubrangeStmt"))))) {
        (void)(alg_hold((q_44 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_44, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
    }
    alg_hold_top = rh_1489;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("EnumStmt"))))) {
        {
            int32_t rh_1508 = alg_hold_top;
            (void)(alg_hold((q_45 = alg_hold(alg_property(v_this, "Lookup")), q_46 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_45, "SetType", (Value[]){q_46, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
            alg_hold_top = rh_1508;
            (void)(alg_hold((q_47 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_47, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_hold_top = rh_1508;
            {
                int32_t rt_1509 = alg_root_top;
                Value loop_97 = alg_iterable(alg_hold(alg_property(v_thestmt, "Members")));
                (void)loop_97;
                alg_root(&loop_97, 1);
                for (int32_t at_97 = 0; alg_iterable_more(loop_97, at_97); at_97++) {
                    alg_safe_point();
                    int32_t rt_1510 = alg_root_top;
                    Value v_member = alg_iterable_at(loop_97, at_97);
                    (void)v_member;
                    alg_root(&v_member, 1);
                    {
                        int32_t rh_1511 = alg_hold_top;
                        (void)(alg_hold((q_48 = alg_hold(alg_property(v_this, "Lookup")), q_49 = alg_hold(alg_property(v_member, "Lexeme")), alg_invoke(q_48, "SetType", (Value[]){q_49, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
                        alg_hold_top = rh_1511;
                        (void)(alg_hold((q_51 = alg_hold(alg_property(v_this, "Lookup")), q_52 = alg_hold((q_50 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_50, alg_hold(alg_property(v_member, "Lexeme"))))), alg_invoke(q_51, "SetType", (Value[]){q_52, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
                        alg_hold_top = rh_1511;
                    }
                    alg_root_top = rt_1510;
                }
                alg_root_top = rt_1509;
            }
            alg_hold_top = rh_1508;
        }
    }
    alg_hold_top = rh_1489;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarStmt"))))) {
        {
            int32_t rh_1512 = alg_hold_top;
            (void)(alg_hold((q_53 = alg_hold(alg_property(v_this, "Lookup")), q_54 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_53, "SetType", (Value[]){q_54, alg_hold(alg_property(v_thestmt, "TypeName"))}, 2))));
            alg_hold_top = rh_1512;
            (void)(alg_hold((q_55 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_56 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_55, "SetType", (Value[]){q_56, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
            alg_hold_top = rh_1512;
        }
    }
    alg_hold_top = rh_1489;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarGroupStmt"))))) {
        {
            int32_t rt_1513 = alg_root_top;
            Value loop_98 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
            (void)loop_98;
            alg_root(&loop_98, 1);
            for (int32_t at_98 = 0; alg_iterable_more(loop_98, at_98); at_98++) {
                alg_safe_point();
                int32_t rt_1514 = alg_root_top;
                Value v_thename = alg_iterable_at(loop_98, at_98);
                (void)v_thename;
                alg_root(&v_thename, 1);
                {
                    int32_t rh_1515 = alg_hold_top;
                    (void)(alg_hold((q_57 = alg_hold(alg_property(v_this, "Lookup")), q_58 = alg_hold(alg_property(v_thename, "Lexeme")), alg_invoke(q_57, "SetType", (Value[]){q_58, alg_hold(alg_property(v_thestmt, "TypeName"))}, 2))));
                    alg_hold_top = rh_1515;
                    (void)(alg_hold((q_59 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_60 = alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme")))), alg_invoke(q_59, "SetType", (Value[]){q_60, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
                    alg_hold_top = rh_1515;
                }
                alg_root_top = rt_1514;
            }
            alg_root_top = rt_1513;
        }
    }
    alg_hold_top = rh_1489;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ModuleStmt"))))) {
        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))) {
            {
                int32_t rt_1516 = alg_root_top;
                int32_t rh_1517 = alg_hold_top;
                Value v_hidden = alg_hold(alg_set());
                (void)v_hidden;
                alg_root(&v_hidden, 1);
                alg_hold_top = rh_1517;
                {
                    int32_t rt_1518 = alg_root_top;
                    Value loop_99 = alg_iterable(alg_hold(alg_property(v_thestmt, "PrivateNames")));
                    (void)loop_99;
                    alg_root(&loop_99, 1);
                    for (int32_t at_99 = 0; alg_iterable_more(loop_99, at_99); at_99++) {
                        alg_safe_point();
                        int32_t rt_1519 = alg_root_top;
                        Value v_thename = alg_iterable_at(loop_99, at_99);
                        (void)v_thename;
                        alg_root(&v_thename, 1);
                        (void)(alg_hold((q_61 = alg_hold(v_hidden), alg_invoke(q_61, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_thename}, 1))}, 1))));
                        alg_root_top = rt_1519;
                    }
                    alg_root_top = rt_1518;
                }
                alg_hold_top = rh_1517;
                Value v_shown = alg_hold(alg_set());
                (void)v_shown;
                alg_root(&v_shown, 1);
                alg_hold_top = rh_1517;
                {
                    int32_t rt_1520 = alg_root_top;
                    Value loop_100 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                    (void)loop_100;
                    alg_root(&loop_100, 1);
                    for (int32_t at_100 = 0; alg_iterable_more(loop_100, at_100); at_100++) {
                        alg_safe_point();
                        int32_t rt_1521 = alg_root_top;
                        Value v_inner = alg_iterable_at(loop_100, at_100);
                        (void)v_inner;
                        alg_root(&v_inner, 1);
                        if (alg_truthy(alg_hold((or_slots[22] = alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_inner}, 1)), alg_literal("FunctionStmt"))), !alg_truthy(or_slots[22]) ? or_slots[22] : alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_inner, "Name")), "Literal")), alg_nil())))))) {
                            {
                                int32_t rt_1522 = alg_root_top;
                                int32_t rh_1523 = alg_hold_top;
                                Value v_named = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_inner, "Name")), "Lexeme"))))}, 1));
                                (void)v_named;
                                alg_root(&v_named, 1);
                                alg_hold_top = rh_1523;
                                if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_hidden, "Contains", (Value[]){v_named}, 1)))))) {
                                    (void)(alg_hold(alg_invoke(v_shown, "Add", (Value[]){v_named}, 1)));
                                }
                                alg_hold_top = rh_1523;
                                alg_root_top = rt_1522;
                            }
                        }
                        alg_root_top = rt_1521;
                    }
                    alg_root_top = rt_1520;
                }
                alg_hold_top = rh_1517;
                (void)(alg_hold((q_62 = alg_hold(alg_property(v_this, "PublicSubprograms")), q_63 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1)), alg_invoke(q_62, "Put", (Value[]){q_63, v_shown}, 2))));
                alg_hold_top = rh_1517;
                {
                    int32_t rt_1524 = alg_root_top;
                    Value loop_101 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                    (void)loop_101;
                    alg_root(&loop_101, 1);
                    for (int32_t at_101 = 0; alg_iterable_more(loop_101, at_101); at_101++) {
                        alg_safe_point();
                        int32_t rt_1525 = alg_root_top;
                        Value v_thestatement = alg_iterable_at(loop_101, at_101);
                        (void)v_thestatement;
                        alg_root(&v_thestatement, 1);
                        (void)(alg_hold(alg_invoke(v_this, "MapType", (Value[]){v_thestatement}, 1)));
                        alg_root_top = rt_1525;
                    }
                    alg_root_top = rt_1524;
                }
                alg_hold_top = rh_1517;
                alg_root_top = rt_1516;
            }
        }
    }
    alg_hold_top = rh_1489;
    Value ret_102 = alg_nil();
    alg_root_top = rt_base;
    return ret_102;
}

static Value m_typechecker_check_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30, q_31, q_32;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1526 = alg_hold_top;
    Value v_kind = alg_nil();
    (void)v_kind;
    alg_root(&v_kind, 1);
    alg_hold_top = rh_1526;
    (void)((v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1))));
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarStmt"))))) {
        {
            int32_t rh_1527 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Lookup")), q_1 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_0, "SetType", (Value[]){q_1, alg_hold(alg_property(v_thestmt, "TypeName"))}, 2))));
            alg_hold_top = rh_1527;
            (void)(alg_hold((q_2 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_3 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_2, "SetType", (Value[]){q_3, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
            alg_hold_top = rh_1527;
            if (alg_truthy(alg_hold((or_slots[23] = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())), !alg_truthy(or_slots[23]) ? or_slots[23] : alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal(""))))))) {
                (void)(alg_hold((q_4 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), q_5 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_4, "SetType", (Value[]){q_5, alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1))}, 2))));
            }
            alg_hold_top = rh_1527;
            (void)(alg_hold((q_6 = alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "Generic")))), q_7 = alg_hold(alg_property(v_thestmt, "Initializer")), alg_invoke(v_this, "CheckLiteral", (Value[]){q_6, q_7, alg_hold(alg_property(v_thestmt, "Name"))}, 3))));
            alg_hold_top = rh_1527;
            if (alg_truthy(alg_hold((or_slots[24] = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())), !alg_truthy(or_slots[24]) ? or_slots[24] : alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal(""))))))) {
                {
                    int32_t rt_1528 = alg_root_top;
                    int32_t rh_1529 = alg_hold_top;
                    Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1));
                    (void)v_actual;
                    alg_root(&v_actual, 1);
                    alg_hold_top = rh_1529;
                    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal("Any"))))) {
                        if (alg_truthy(alg_hold((or_slots[26] = alg_hold((or_slots[25] = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_slots[25]) ? or_slots[25] : alg_hold(alg_equal(v_actual, alg_literal("Any"))))), alg_truthy(or_slots[26]) ? or_slots[26] : alg_hold(alg_not(alg_hold((q_8 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Assignable", (Value[]){q_8, v_actual}, 2))))))))) {
                            alg_raise(alg_hold((q_9 = alg_hold(alg_property(v_thestmt, "Name")), q_10 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Mismatch", (Value[]){q_9, q_10, v_actual}, 3))));
                        }
                    }
                    alg_hold_top = rh_1529;
                    (void)(alg_hold(alg_set_property(v_thestmt, "Actual", v_actual)));
                    alg_hold_top = rh_1529;
                    alg_root_top = rt_1528;
                }
            }
            alg_hold_top = rh_1527;
            Value ret_103 = alg_nil();
            alg_root_top = rt_base;
            return ret_103;
            alg_hold_top = rh_1527;
        }
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarGroupStmt"))))) {
        {
            int32_t rh_1530 = alg_hold_top;
            {
                int32_t rt_1531 = alg_root_top;
                Value loop_104 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                (void)loop_104;
                alg_root(&loop_104, 1);
                for (int32_t at_104 = 0; alg_iterable_more(loop_104, at_104); at_104++) {
                    alg_safe_point();
                    int32_t rt_1532 = alg_root_top;
                    Value v_thename = alg_iterable_at(loop_104, at_104);
                    (void)v_thename;
                    alg_root(&v_thename, 1);
                    {
                        int32_t rh_1533 = alg_hold_top;
                        (void)(alg_hold((q_11 = alg_hold(alg_property(v_this, "Lookup")), q_12 = alg_hold(alg_property(v_thename, "Lexeme")), alg_invoke(q_11, "SetType", (Value[]){q_12, alg_hold(alg_property(v_thestmt, "TypeName"))}, 2))));
                        alg_hold_top = rh_1533;
                        (void)(alg_hold((q_13 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_14 = alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme")))), alg_invoke(q_13, "SetType", (Value[]){q_14, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
                        alg_hold_top = rh_1533;
                    }
                    alg_root_top = rt_1532;
                }
                alg_root_top = rt_1531;
            }
            alg_hold_top = rh_1530;
            if (alg_truthy(alg_hold((or_slots[27] = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())), !alg_truthy(or_slots[27]) ? or_slots[27] : alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal(""))))))) {
                {
                    int32_t rt_1534 = alg_root_top;
                    int32_t rh_1535 = alg_hold_top;
                    Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1));
                    (void)v_actual;
                    alg_root(&v_actual, 1);
                    alg_hold_top = rh_1535;
                    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal("Any"))))) {
                        if (alg_truthy(alg_hold((or_slots[29] = alg_hold((or_slots[28] = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_slots[28]) ? or_slots[28] : alg_hold(alg_equal(v_actual, alg_literal("Any"))))), alg_truthy(or_slots[29]) ? or_slots[29] : alg_hold(alg_not(alg_hold((q_15 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Assignable", (Value[]){q_15, v_actual}, 2))))))))) {
                            alg_raise(alg_hold((q_16 = alg_hold(alg_subscript_get(alg_hold(alg_property(v_thestmt, "Names")), alg_int(0))), q_17 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Mismatch", (Value[]){q_16, q_17, v_actual}, 3))));
                        }
                    }
                    alg_hold_top = rh_1535;
                    (void)(alg_hold(alg_set_property(v_thestmt, "Actual", v_actual)));
                    alg_hold_top = rh_1535;
                    alg_root_top = rt_1534;
                }
            }
            alg_hold_top = rh_1530;
            Value ret_105 = alg_nil();
            alg_root_top = rt_base;
            return ret_105;
            alg_hold_top = rh_1530;
        }
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ExpressionStmt"))))) {
        {
            int32_t rh_1536 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Expression"))}, 1)));
            alg_hold_top = rh_1536;
            Value ret_106 = alg_nil();
            alg_root_top = rt_base;
            return ret_106;
            alg_hold_top = rh_1536;
        }
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("BlockStmt"))))) {
        {
            int32_t rh_1537 = alg_hold_top;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1537;
            {
                int32_t rt_1538 = alg_root_top;
                Value loop_107 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                (void)loop_107;
                alg_root(&loop_107, 1);
                for (int32_t at_107 = 0; alg_iterable_more(loop_107, at_107); at_107++) {
                    alg_safe_point();
                    int32_t rt_1539 = alg_root_top;
                    Value v_statement = alg_iterable_at(loop_107, at_107);
                    (void)v_statement;
                    alg_root(&v_statement, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_statement}, 1)));
                    alg_root_top = rt_1539;
                }
                alg_root_top = rt_1538;
            }
            alg_hold_top = rh_1537;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1537;
            Value ret_108 = alg_nil();
            alg_root_top = rt_base;
            return ret_108;
            alg_hold_top = rh_1537;
        }
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("IfStmt"))))) {
        {
            int32_t rh_1540 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Condition"))}, 1)));
            alg_hold_top = rh_1540;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "ThenBranch"))}, 1)));
            alg_hold_top = rh_1540;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "ElseBranch")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "ElseBranch"))}, 1)));
            }
            alg_hold_top = rh_1540;
            Value ret_109 = alg_nil();
            alg_root_top = rt_base;
            return ret_109;
            alg_hold_top = rh_1540;
        }
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ForInStmt"))))) {
        {
            int32_t rt_1541 = alg_root_top;
            int32_t rh_1542 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Iterable"))}, 1)));
            alg_hold_top = rh_1542;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1542;
            Value v_element = alg_literal("");
            (void)v_element;
            alg_root(&v_element, 1);
            alg_hold_top = rh_1542;
            if (alg_truthy(alg_is(alg_hold(alg_property(v_thestmt, "Iterable")), "VariableExpr"))) {
                (void)((v_element = alg_hold((q_18 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), alg_invoke(q_18, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Iterable")), "Name")), "Lexeme"))))}, 1)))));
            }
            alg_hold_top = rh_1542;
            (void)(alg_hold((q_19 = alg_hold(alg_property(v_this, "Lookup")), q_20 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_19, "SetType", (Value[]){q_20, v_element}, 2))));
            alg_hold_top = rh_1542;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
            alg_hold_top = rh_1542;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1542;
            Value ret_110 = alg_nil();
            alg_root_top = rt_base;
            return ret_110;
            alg_hold_top = rh_1542;
            alg_root_top = rt_1541;
        }
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("WhileStmt"))))) {
        {
            int32_t rh_1543 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Condition"))}, 1)));
            alg_hold_top = rh_1543;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
            alg_hold_top = rh_1543;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Increment")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Increment"))}, 1)));
            }
            alg_hold_top = rh_1543;
            Value ret_111 = alg_nil();
            alg_root_top = rt_base;
            return ret_111;
            alg_hold_top = rh_1543;
        }
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("LabelStmt"))))) {
        {
            int32_t rh_1544 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "Inner"))}, 1)));
            alg_hold_top = rh_1544;
            Value ret_112 = alg_nil();
            alg_root_top = rt_base;
            return ret_112;
            alg_hold_top = rh_1544;
        }
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ReturnStmt"))))) {
        {
            int32_t rh_1545 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Value")), alg_nil())))) {
                {
                    int32_t rt_1546 = alg_root_top;
                    int32_t rh_1547 = alg_hold_top;
                    Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Value"))}, 1));
                    (void)v_actual;
                    alg_root(&v_actual, 1);
                    alg_hold_top = rh_1547;
                    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){alg_property(v_this, "CurrentReturn"), v_actual}, 2)))))) {
                        alg_raise(alg_hold((q_21 = alg_hold(alg_property(v_thestmt, "Keyword")), q_22 = alg_hold(alg_property(v_this, "CurrentReturn")), alg_invoke(v_this, "Mismatch", (Value[]){q_21, q_22, v_actual}, 3))));
                    }
                    alg_hold_top = rh_1547;
                    if (alg_truthy(alg_hold((or_slots[32] = alg_hold((or_slots[30] = alg_hold(alg_not_equal(alg_property(v_this, "CurrentReturn"), alg_literal(""))), !alg_truthy(or_slots[30]) ? or_slots[30] : alg_hold(alg_not_equal(alg_property(v_this, "CurrentReturn"), alg_literal("Any"))))), !alg_truthy(or_slots[32]) ? or_slots[32] : (alg_hold((or_slots[31] = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_slots[31]) ? or_slots[31] : alg_hold(alg_equal(v_actual, alg_literal("Any")))))))))) {
                        (void)(alg_hold((q_23 = alg_hold(alg_property(v_thestmt, "Keyword")), q_24 = alg_hold(alg_property(v_this, "CurrentReturnName")), alg_invoke(v_this, "WarnUnchecked", (Value[]){q_23, q_24, alg_property(v_this, "CurrentReturn"), alg_literal("answers")}, 4))));
                    }
                    alg_hold_top = rh_1547;
                    alg_root_top = rt_1546;
                }
            }
            alg_hold_top = rh_1545;
            Value ret_113 = alg_nil();
            alg_root_top = rt_base;
            return ret_113;
            alg_hold_top = rh_1545;
        }
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("TryStmt"))))) {
        {
            int32_t rt_1548 = alg_root_top;
            int32_t rh_1549 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "TryBlock"))}, 1)));
            alg_hold_top = rh_1549;
            Value v_keys = alg_hold(alg_invoke(alg_hold(alg_property(v_thestmt, "Handlers")), "Keys", NULL, 0));
            (void)v_keys;
            alg_root(&v_keys, 1);
            alg_hold_top = rh_1549;
            {
                int32_t rt_1550 = alg_root_top;
                Value loop_114 = alg_iterable(v_keys);
                (void)loop_114;
                alg_root(&loop_114, 1);
                for (int32_t at_114 = 0; alg_iterable_more(loop_114, at_114); at_114++) {
                    alg_safe_point();
                    int32_t rt_1551 = alg_root_top;
                    Value v_key = alg_iterable_at(loop_114, at_114);
                    (void)v_key;
                    alg_root(&v_key, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(alg_hold((q_25 = alg_hold(alg_property(v_thestmt, "Handlers")), alg_invoke(q_25, "Get", (Value[]){v_key}, 1))), "Body"))}, 1)));
                    alg_root_top = rt_1551;
                }
                alg_root_top = rt_1550;
            }
            alg_hold_top = rh_1549;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Ending")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "Ending"))}, 1)));
            }
            alg_hold_top = rh_1549;
            Value ret_115 = alg_nil();
            alg_root_top = rt_base;
            return ret_115;
            alg_hold_top = rh_1549;
            alg_root_top = rt_1548;
        }
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("BreakStmt"))))) {
        Value ret_116 = alg_nil();
        alg_root_top = rt_base;
        return ret_116;
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ModuleStmt"))))) {
        {
            int32_t rt_1552 = alg_root_top;
            int32_t rh_1553 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))) {
                {
                    int32_t rh_1554 = alg_hold_top;
                    (void)(alg_hold(alg_invoke(v_this, "AdoptInferred", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1))}, 1)));
                    alg_hold_top = rh_1554;
                    Value ret_117 = alg_nil();
                    alg_root_top = rt_base;
                    return ret_117;
                    alg_hold_top = rh_1554;
                }
            }
            alg_hold_top = rh_1553;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1553;
            {
                int32_t rt_1555 = alg_root_top;
                Value loop_118 = alg_iterable(alg_property(v_this, "BuiltinTypes"));
                (void)loop_118;
                alg_root(&loop_118, 1);
                for (int32_t at_118 = 0; alg_iterable_more(loop_118, at_118); at_118++) {
                    alg_safe_point();
                    int32_t rt_1556 = alg_root_top;
                    Value v_name = alg_iterable_at(loop_118, at_118);
                    (void)v_name;
                    alg_root(&v_name, 1);
                    (void)(alg_hold((q_26 = alg_hold(alg_property(v_this, "Lookup")), q_27 = alg_hold(v_name), alg_invoke(q_26, "SetType", (Value[]){q_27, alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "BuiltinTypes"), "Get", (Value[]){v_name}, 1))))}, 2))));
                    alg_root_top = rt_1556;
                }
                alg_root_top = rt_1555;
            }
            alg_hold_top = rh_1553;
            {
                int32_t rt_1557 = alg_root_top;
                Value loop_119 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                (void)loop_119;
                alg_root(&loop_119, 1);
                for (int32_t at_119 = 0; alg_iterable_more(loop_119, at_119); at_119++) {
                    alg_safe_point();
                    int32_t rt_1558 = alg_root_top;
                    Value v_thestatement = alg_iterable_at(loop_119, at_119);
                    (void)v_thestatement;
                    alg_root(&v_thestatement, 1);
                    (void)(alg_hold(alg_invoke(v_this, "MapType", (Value[]){v_thestatement}, 1)));
                    alg_root_top = rt_1558;
                }
                alg_root_top = rt_1557;
            }
            alg_hold_top = rh_1553;
            Value v_enclosingvisible = alg_property(v_this, "VisibleSubprograms");
            (void)v_enclosingvisible;
            alg_root(&v_enclosingvisible, 1);
            alg_hold_top = rh_1553;
            (void)(alg_set_property(v_this, "VisibleSubprograms", alg_hold(alg_invoke(v_this, "SubprogramsVisibleIn", (Value[]){alg_hold(alg_property(v_thestmt, "Statements"))}, 1))));
            alg_hold_top = rh_1553;
            {
                int32_t rt_1559 = alg_root_top;
                Value loop_120 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                (void)loop_120;
                alg_root(&loop_120, 1);
                for (int32_t at_120 = 0; alg_iterable_more(loop_120, at_120); at_120++) {
                    alg_safe_point();
                    int32_t rt_1560 = alg_root_top;
                    Value v_declaring = alg_iterable_at(loop_120, at_120);
                    (void)v_declaring;
                    alg_root(&v_declaring, 1);
                    (void)(alg_hold(alg_invoke(v_this, "MapInferred", (Value[]){v_declaring}, 1)));
                    alg_root_top = rt_1560;
                }
                alg_root_top = rt_1559;
            }
            alg_hold_top = rh_1553;
            {
                int32_t rt_1561 = alg_root_top;
                Value loop_121 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                (void)loop_121;
                alg_root(&loop_121, 1);
                for (int32_t at_121 = 0; alg_iterable_more(loop_121, at_121); at_121++) {
                    alg_safe_point();
                    int32_t rt_1562 = alg_root_top;
                    Value v_eachstatement = alg_iterable_at(loop_121, at_121);
                    (void)v_eachstatement;
                    alg_root(&v_eachstatement, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_eachstatement}, 1)));
                    alg_root_top = rt_1562;
                }
                alg_root_top = rt_1561;
            }
            alg_hold_top = rh_1553;
            (void)(alg_set_property(v_this, "VisibleSubprograms", v_enclosingvisible));
            alg_hold_top = rh_1553;
            (void)(alg_hold(alg_invoke(v_this, "ClaimInferred", (Value[]){v_thestmt}, 1)));
            alg_hold_top = rh_1553;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1553;
            (void)(alg_hold(alg_invoke(v_this, "AdoptInferred", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1))}, 1)));
            alg_hold_top = rh_1553;
            Value ret_122 = alg_nil();
            alg_root_top = rt_base;
            return ret_122;
            alg_hold_top = rh_1553;
            alg_root_top = rt_1552;
        }
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("RaiseStmt"))))) {
        {
            int32_t rh_1563 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Value"))}, 1)));
            alg_hold_top = rh_1563;
            Value ret_123 = alg_nil();
            alg_root_top = rt_base;
            return ret_123;
            alg_hold_top = rh_1563;
        }
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("FunctionStmt"))))) {
        {
            int32_t rh_1564 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "CheckFunction", (Value[]){v_thestmt}, 1)));
            alg_hold_top = rh_1564;
            Value ret_124 = alg_nil();
            alg_root_top = rt_base;
            return ret_124;
            alg_hold_top = rh_1564;
        }
    }
    alg_hold_top = rh_1526;
    if (alg_truthy(alg_hold((or_slots[33] = alg_hold(alg_equal(v_kind, alg_literal("ObjectStmt"))), alg_truthy(or_slots[33]) ? or_slots[33] : alg_hold(alg_equal(v_kind, alg_literal("ClassStmt"))))))) {
        {
            int32_t rt_1565 = alg_root_top;
            int32_t rh_1566 = alg_hold_top;
            Value v_enclosing = alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"));
            (void)v_enclosing;
            alg_root(&v_enclosing, 1);
            alg_hold_top = rh_1566;
            (void)(alg_hold((q_28 = alg_hold(alg_property(v_this, "Lookup")), alg_set_property(q_28, "CurrentClassName", alg_hold(alg_cast_kind(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"), ALG_KIND_STRING, "String"))))));
            alg_hold_top = rh_1566;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1566;
            {
                int32_t rt_1567 = alg_root_top;
                Value loop_125 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
                (void)loop_125;
                alg_root(&loop_125, 1);
                for (int32_t at_125 = 0; alg_iterable_more(loop_125, at_125); at_125++) {
                    alg_safe_point();
                    int32_t rt_1568 = alg_root_top;
                    Value v_field = alg_iterable_at(loop_125, at_125);
                    (void)v_field;
                    alg_root(&v_field, 1);
                    {
                        int32_t rh_1569 = alg_hold_top;
                        (void)(alg_hold((q_29 = alg_hold(alg_property(v_this, "Lookup")), q_30 = alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme")), alg_invoke(q_29, "SetType", (Value[]){q_30, alg_hold(alg_property(v_field, "TypeName"))}, 2))));
                        alg_hold_top = rh_1569;
                        (void)(alg_hold((q_31 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_32 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme")))), alg_invoke(q_31, "SetType", (Value[]){q_32, alg_hold(alg_property(v_field, "Generic"))}, 2))));
                        alg_hold_top = rh_1569;
                    }
                    alg_root_top = rt_1568;
                }
                alg_root_top = rt_1567;
            }
            alg_hold_top = rh_1566;
            {
                int32_t rt_1570 = alg_root_top;
                Value loop_126 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
                (void)loop_126;
                alg_root(&loop_126, 1);
                for (int32_t at_126 = 0; alg_iterable_more(loop_126, at_126); at_126++) {
                    alg_safe_point();
                    int32_t rt_1571 = alg_root_top;
                    Value v_method = alg_iterable_at(loop_126, at_126);
                    (void)v_method;
                    alg_root(&v_method, 1);
                    (void)(alg_hold(alg_invoke(v_this, "CheckFunction", (Value[]){v_method}, 1)));
                    alg_root_top = rt_1571;
                }
                alg_root_top = rt_1570;
            }
            alg_hold_top = rh_1566;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1566;
            (void)(alg_hold(alg_set_property(alg_property(v_this, "Lookup"), "CurrentClassName", v_enclosing)));
            alg_hold_top = rh_1566;
            Value ret_127 = alg_nil();
            alg_root_top = rt_base;
            return ret_127;
            alg_hold_top = rh_1566;
            alg_root_top = rt_1565;
        }
    }
    alg_hold_top = rh_1526;
    Value ret_128 = alg_nil();
    alg_root_top = rt_base;
    return ret_128;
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
    int32_t rh_1572 = alg_hold_top;
    Value v_enclosing = alg_nil();
    (void)v_enclosing;
    alg_root(&v_enclosing, 1);
    alg_hold_top = rh_1572;
    Value v_enclosingname = alg_nil();
    (void)v_enclosingname;
    alg_root(&v_enclosingname, 1);
    alg_hold_top = rh_1572;
    (void)((v_enclosing = alg_property(v_this, "CurrentReturn")));
    alg_hold_top = rh_1572;
    (void)((v_enclosingname = alg_property(v_this, "CurrentReturnName")));
    alg_hold_top = rh_1572;
    (void)(alg_set_property(v_this, "CurrentReturn", alg_hold(alg_cast_kind(alg_property(v_thefunction, "ReturnType"), ALG_KIND_STRING, "String"))));
    alg_hold_top = rh_1572;
    (void)(alg_set_property(v_this, "CurrentReturnName", alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thefunction, "Name")), "Lexeme"))))));
    alg_hold_top = rh_1572;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
    alg_hold_top = rh_1572;
    {
        int32_t rt_1573 = alg_root_top;
        int32_t rh_1574 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1574;
        {
            int32_t rh_1575 = alg_hold_top;
            for (; (alg_hold_top = rh_1575, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(alg_hold(alg_property(v_thefunction, "Params")), "Length"))))))); (alg_hold_top = rh_1575, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_1576 = alg_hold_top;
                    (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Lookup")), q_4 = alg_hold(alg_property(alg_hold((q_1 = alg_hold(alg_property(v_thefunction, "Params")), alg_subscript_get(q_1, v_i))), "Lexeme")), alg_invoke(q_3, "SetType", (Value[]){q_4, alg_hold(alg_str(alg_hold((q_2 = alg_hold(alg_property(v_thefunction, "ParamTypes")), alg_subscript_get(q_2, v_i)))))}, 2))));
                    alg_hold_top = rh_1576;
                    if (alg_truthy(alg_hold((q_5 = alg_hold(v_i), alg_less(q_5, alg_hold(alg_property(alg_hold(alg_property(v_thefunction, "ParamGenerics")), "Length"))))))) {
                        (void)(alg_hold((q_8 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_9 = alg_hold(alg_str(alg_hold(alg_property(alg_hold((q_6 = alg_hold(alg_property(v_thefunction, "Params")), alg_subscript_get(q_6, v_i))), "Lexeme")))), alg_invoke(q_8, "SetType", (Value[]){q_9, alg_hold(alg_str(alg_hold((q_7 = alg_hold(alg_property(v_thefunction, "ParamGenerics")), alg_subscript_get(q_7, v_i)))))}, 2))));
                    }
                    alg_hold_top = rh_1576;
                }
            }
        }
        alg_hold_top = rh_1574;
        alg_root_top = rt_1573;
    }
    alg_hold_top = rh_1572;
    {
        int32_t rt_1577 = alg_root_top;
        Value loop_129 = alg_iterable(alg_hold(alg_property(v_thefunction, "Body")));
        (void)loop_129;
        alg_root(&loop_129, 1);
        for (int32_t at_129 = 0; alg_iterable_more(loop_129, at_129); at_129++) {
            alg_safe_point();
            int32_t rt_1578 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_129, at_129);
            (void)v_statement;
            alg_root(&v_statement, 1);
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_statement}, 1)), alg_literal("FunctionStmt"))))) {
                (void)(alg_hold((q_10 = alg_hold(alg_property(v_this, "Lookup")), q_11 = alg_hold(alg_property(alg_hold(alg_property(v_statement, "Name")), "Lexeme")), alg_invoke(q_10, "SetType", (Value[]){q_11, alg_hold(alg_property(v_statement, "ReturnType"))}, 2))));
            }
            alg_root_top = rt_1578;
        }
        alg_root_top = rt_1577;
    }
    alg_hold_top = rh_1572;
    {
        int32_t rt_1579 = alg_root_top;
        Value loop_130 = alg_iterable(alg_hold(alg_property(v_thefunction, "Body")));
        (void)loop_130;
        alg_root(&loop_130, 1);
        for (int32_t at_130 = 0; alg_iterable_more(loop_130, at_130); at_130++) {
            alg_safe_point();
            int32_t rt_1580 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_130, at_130);
            (void)v_statement;
            alg_root(&v_statement, 1);
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_statement}, 1)));
            alg_root_top = rt_1580;
        }
        alg_root_top = rt_1579;
    }
    alg_hold_top = rh_1572;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
    alg_hold_top = rh_1572;
    (void)(alg_set_property(v_this, "CurrentReturn", v_enclosing));
    alg_hold_top = rh_1572;
    (void)(alg_set_property(v_this, "CurrentReturnName", v_enclosingname));
    alg_hold_top = rh_1572;
    Value ret_131 = alg_nil();
    alg_root_top = rt_base;
    return ret_131;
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
    int32_t rh_1581 = alg_hold_top;
    Value v_count = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"));
    (void)v_count;
    alg_root(&v_count, 1);
    alg_hold_top = rh_1581;
    Value v_gathers = alg_bool(false);
    (void)v_gathers;
    alg_root(&v_gathers, 1);
    alg_hold_top = rh_1581;
    if (alg_truthy(alg_hold(alg_greater(v_count, alg_int(0))))) {
        (void)((v_gathers = alg_hold((or_slots[34] = alg_hold(alg_equal(alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold((q_0 = alg_hold(alg_property(v_thestmt, "ParamTypes")), alg_subscript_get(q_0, alg_hold(alg_subtract(v_count, alg_int(1))))))}, 1)), alg_literal("List"))), !alg_truthy(or_slots[34]) ? or_slots[34] : alg_hold(alg_not_equal(alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(v_thestmt, "ParamGenerics")), alg_subscript_get(q_1, alg_hold(alg_subtract(v_count, alg_int(1)))))))), alg_literal("")))))));
    }
    alg_hold_top = rh_1581;
    if (alg_truthy(v_gathers)) {
        {
            int32_t rh_1582 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Contains", (Value[]){v_folded}, 1)))))) {
                (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Variadics")), q_3 = alg_hold(v_folded), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_list())}, 2))));
            }
            alg_hold_top = rh_1582;
            (void)(alg_hold((q_4 = alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Get", (Value[]){v_folded}, 1)), alg_invoke(q_4, "Add", (Value[]){alg_hold(alg_subtract(v_count, alg_int(1)))}, 1))));
            alg_hold_top = rh_1582;
            Value ret_132 = alg_nil();
            alg_root_top = rt_base;
            return ret_132;
            alg_hold_top = rh_1582;
        }
    }
    alg_hold_top = rh_1581;
    Value v_key = alg_hold((q_5 = alg_hold(alg_add(v_folded, alg_char_value(47))), alg_add(q_5, alg_hold(alg_str(v_count)))));
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1581;
    Value v_taken = alg_int(0);
    (void)v_taken;
    alg_root(&v_taken, 1);
    alg_hold_top = rh_1581;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Arities"), "Contains", (Value[]){v_key}, 1)))) {
        (void)((v_taken = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Arities"), "Get", (Value[]){v_key}, 1), ALG_KIND_INTEGER, "Integer"))));
    }
    alg_hold_top = rh_1581;
    (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Arities")), q_7 = alg_hold(v_key), alg_invoke(q_6, "Put", (Value[]){q_7, alg_hold(alg_add(v_taken, alg_int(1)))}, 2))));
    alg_hold_top = rh_1581;
    Value ret_133 = alg_nil();
    alg_root_top = rt_base;
    return ret_133;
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
    int32_t rh_1583 = alg_hold_top;
    Value v_total = alg_nil();
    (void)v_total;
    alg_root(&v_total, 1);
    alg_hold_top = rh_1583;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1583;
    (void)((v_total = alg_int(0)));
    alg_hold_top = rh_1583;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(v_folded, alg_char_value(47))), alg_add(q_0, alg_hold(alg_str(v_count)))))));
    alg_hold_top = rh_1583;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Arities"), "Contains", (Value[]){v_key}, 1)))) {
        (void)((v_total = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Arities"), "Get", (Value[]){v_key}, 1), ALG_KIND_INTEGER, "Integer"))));
    }
    alg_hold_top = rh_1583;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Contains", (Value[]){v_folded}, 1)))) {
        {
            int32_t rt_1584 = alg_root_top;
            Value loop_134 = alg_iterable(alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Get", (Value[]){v_folded}, 1)));
            (void)loop_134;
            alg_root(&loop_134, 1);
            for (int32_t at_134 = 0; alg_iterable_more(loop_134, at_134); at_134++) {
                alg_safe_point();
                int32_t rt_1585 = alg_root_top;
                Value v_fixed = alg_iterable_at(loop_134, at_134);
                (void)v_fixed;
                alg_root(&v_fixed, 1);
                if (alg_truthy(alg_hold((q_1 = alg_hold(v_count), alg_greater_equal(q_1, (alg_cast_kind(v_fixed, ALG_KIND_INTEGER, "Integer"))))))) {
                    (void)((v_total = alg_hold(alg_add(v_total, alg_int(1)))));
                }
                alg_root_top = rt_1585;
            }
            alg_root_top = rt_1584;
        }
    }
    alg_hold_top = rh_1583;
    Value ret_135 = v_total;
    alg_root_top = rt_base;
    return ret_135;
    alg_hold_top = rh_1583;
    Value ret_136 = alg_nil();
    alg_root_top = rt_base;
    return ret_136;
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
    int32_t rh_1586 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1586;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1586;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1586;
    Value v_count = alg_nil();
    (void)v_count;
    alg_root(&v_count, 1);
    alg_hold_top = rh_1586;
    (void)((v_count = alg_hold(alg_cast_kind(alg_property(alg_hold(alg_property(v_theexpr, "Arguments")), "Length"), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1586;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("GetExpr"))))) {
        {
            int32_t rh_1587 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Extension")))), alg_literal(""))))) {
                Value ret_137 = alg_nil();
                alg_root_top = rt_base;
                return ret_137;
            }
            alg_hold_top = rh_1587;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Unit")), alg_literal(""))))) {
                Value ret_138 = alg_nil();
                alg_root_top = rt_base;
                return ret_138;
            }
            alg_hold_top = rh_1587;
            (void)((v_count = alg_hold(alg_add(v_count, alg_int(1)))));
            alg_hold_top = rh_1587;
        }
    } else {
        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("VariableExpr"))))) {
            Value ret_139 = alg_nil();
            alg_root_top = rt_base;
            return ret_139;
        }
    }
    alg_hold_top = rh_1586;
    {
        int32_t rt_1588 = alg_root_top;
        Value loop_140 = alg_iterable(alg_hold(alg_property(v_theexpr, "ArgumentNames")));
        (void)loop_140;
        alg_root(&loop_140, 1);
        for (int32_t at_140 = 0; alg_iterable_more(loop_140, at_140); at_140++) {
            alg_safe_point();
            int32_t rt_1589 = alg_root_top;
            Value v_argumentname = alg_iterable_at(loop_140, at_140);
            (void)v_argumentname;
            alg_root(&v_argumentname, 1);
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(v_argumentname)), alg_literal(""))))) {
                Value ret_141 = alg_nil();
                alg_root_top = rt_base;
                return ret_141;
            }
            alg_root_top = rt_1589;
        }
        alg_root_top = rt_1588;
    }
    alg_hold_top = rh_1586;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_1586;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Overloads"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_142 = alg_nil();
        alg_root_top = rt_base;
        return ret_142;
    }
    alg_hold_top = rh_1586;
    (void)((v_seen = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Overloads"), "Get", (Value[]){v_folded}, 1), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1586;
    if (alg_truthy(alg_hold(alg_less(v_seen, alg_int(2))))) {
        Value ret_143 = alg_nil();
        alg_root_top = rt_base;
        return ret_143;
    }
    alg_hold_top = rh_1586;
    (void)((v_seen = alg_hold(alg_invoke(v_this, "CandidatesFor", (Value[]){v_folded, v_count}, 2))));
    alg_hold_top = rh_1586;
    if (alg_truthy(alg_hold(alg_less(v_seen, alg_int(2))))) {
        Value ret_144 = alg_nil();
        alg_root_top = rt_base;
        return ret_144;
    }
    alg_hold_top = rh_1586;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber")))), alg_char_value(58))), alg_add(q_0, v_folded)))));
    alg_hold_top = rh_1586;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_145 = alg_nil();
        alg_root_top = rt_base;
        return ret_145;
    }
    alg_hold_top = rh_1586;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1586;
    (void)(alg_hold((q_5 = alg_hold(alg_singleton(k_console)), alg_invoke(q_5, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_1, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))))), alg_literal("' selects among "))), alg_add(q_4, alg_hold(alg_str(v_seen))))), alg_literal(" overloads at run time.")))}, 1))));
    alg_hold_top = rh_1586;
    Value ret_146 = alg_nil();
    alg_root_top = rt_base;
    return ret_146;
}

static Value m_typechecker_warnifnoarity_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1590 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1590;
    Value v_count = alg_nil();
    (void)v_count;
    alg_root(&v_count, 1);
    alg_hold_top = rh_1590;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1590;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("VariableExpr"))))) {
        Value ret_147 = alg_nil();
        alg_root_top = rt_base;
        return ret_147;
    }
    alg_hold_top = rh_1590;
    {
        int32_t rt_1591 = alg_root_top;
        Value loop_148 = alg_iterable(alg_hold(alg_property(v_theexpr, "ArgumentNames")));
        (void)loop_148;
        alg_root(&loop_148, 1);
        for (int32_t at_148 = 0; alg_iterable_more(loop_148, at_148); at_148++) {
            alg_safe_point();
            int32_t rt_1592 = alg_root_top;
            Value v_argumentname = alg_iterable_at(loop_148, at_148);
            (void)v_argumentname;
            alg_root(&v_argumentname, 1);
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(v_argumentname)), alg_literal(""))))) {
                Value ret_149 = alg_nil();
                alg_root_top = rt_base;
                return ret_149;
            }
            alg_root_top = rt_1592;
        }
        alg_root_top = rt_1591;
    }
    alg_hold_top = rh_1590;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_1590;
    if (alg_truthy(alg_hold(alg_invoke((alg_declared(d_builtinVnames, "BUILTIN_NAMES"), v_builtinVnames), "Contains", (Value[]){v_folded}, 1)))) {
        Value ret_150 = alg_nil();
        alg_root_top = rt_base;
        return ret_150;
    }
    alg_hold_top = rh_1590;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Overloads"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_151 = alg_nil();
        alg_root_top = rt_base;
        return ret_151;
    }
    alg_hold_top = rh_1590;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")), alg_literal(""))))) {
        if (alg_truthy(alg_hold(alg_not_equal(alg_hold((q_0 = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")))), alg_invoke(v_this, "DeclaresMember", (Value[]){q_0, v_folded}, 2))), alg_literal(""))))) {
            Value ret_152 = alg_nil();
            alg_root_top = rt_base;
            return ret_152;
        }
    }
    alg_hold_top = rh_1590;
    if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_1, "Contains", (Value[]){v_folded}, 1))))) {
        Value ret_153 = alg_nil();
        alg_root_top = rt_base;
        return ret_153;
    }
    alg_hold_top = rh_1590;
    if (alg_truthy(alg_hold((q_2 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_2, "InScope", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))))) {
        Value ret_154 = alg_nil();
        alg_root_top = rt_base;
        return ret_154;
    }
    alg_hold_top = rh_1590;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "VisibleSubprograms"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_155 = alg_nil();
        alg_root_top = rt_base;
        return ret_155;
    }
    alg_hold_top = rh_1590;
    (void)((v_count = alg_hold(alg_cast_kind(alg_property(alg_hold(alg_property(v_theexpr, "Arguments")), "Length"), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1590;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_invoke(v_this, "CandidatesFor", (Value[]){v_folded, v_count}, 2)), alg_int(0))))) {
        Value ret_156 = alg_nil();
        alg_root_top = rt_base;
        return ret_156;
    }
    alg_hold_top = rh_1590;
    (void)((v_key = alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("arity:"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber")))))), alg_char_value(58))), alg_add(q_3, v_folded)))));
    alg_hold_top = rh_1590;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_157 = alg_nil();
        alg_root_top = rt_base;
        return ret_157;
    }
    alg_hold_top = rh_1590;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1590;
    (void)(alg_hold((q_8 = alg_hold(alg_singleton(k_console)), alg_invoke(q_8, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_7 = alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_4, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_5, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_6, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))))), alg_literal("' is called with "))), alg_add(q_7, alg_hold(alg_str(v_count))))), alg_literal(" argument(s), which no declaration of it takes.")))}, 1))));
    alg_hold_top = rh_1590;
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
    int32_t rh_1593 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1593;
    Value v_owner = alg_nil();
    (void)v_owner;
    alg_root(&v_owner, 1);
    alg_hold_top = rh_1593;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1593;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")), alg_literal(""))))) {
        Value ret_159 = alg_nil();
        alg_root_top = rt_base;
        return ret_159;
    }
    alg_hold_top = rh_1593;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("VariableExpr"))))) {
        Value ret_160 = alg_nil();
        alg_root_top = rt_base;
        return ret_160;
    }
    alg_hold_top = rh_1593;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_1593;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_0, "InScope", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))))) {
        Value ret_161 = alg_nil();
        alg_root_top = rt_base;
        return ret_161;
    }
    alg_hold_top = rh_1593;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "VisibleSubprograms"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_162 = alg_nil();
        alg_root_top = rt_base;
        return ret_162;
    }
    alg_hold_top = rh_1593;
    (void)((v_owner = alg_hold((q_1 = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")))), alg_invoke(v_this, "DeclaresMember", (Value[]){q_1, v_folded}, 2)))));
    alg_hold_top = rh_1593;
    if (alg_truthy(alg_hold(alg_equal(v_owner, alg_literal(""))))) {
        Value ret_163 = alg_nil();
        alg_root_top = rt_base;
        return ret_163;
    }
    alg_hold_top = rh_1593;
    (void)((v_key = alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("member:"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber")))))), alg_char_value(58))), alg_add(q_2, v_folded)))));
    alg_hold_top = rh_1593;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_164 = alg_nil();
        alg_root_top = rt_base;
        return ret_164;
    }
    alg_hold_top = rh_1593;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1593;
    (void)(alg_hold((q_7 = alg_hold(alg_singleton(k_console)), alg_invoke(q_7, "Warn", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_3, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_4, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_5, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))))), alg_literal("' is a member of "))), alg_add(q_6, v_owner))), alg_literal(", so the visible subprogram of that name is "))), alg_literal("called instead.")))}, 1))));
    alg_hold_top = rh_1593;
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
    int32_t rh_1594 = alg_hold_top;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1594;
    if (alg_truthy(alg_hold(alg_not_equal(v_thetype, alg_literal("Integer"))))) {
        Value ret_166 = alg_nil();
        alg_root_top = rt_base;
        return ret_166;
    }
    alg_hold_top = rh_1594;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(v_op, "LineNumber")))), alg_literal(":bits:"))), alg_add(q_0, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_op, "Lexeme"))))}, 1)))))));
    alg_hold_top = rh_1594;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_167 = alg_nil();
        alg_root_top = rt_base;
        return ret_167;
    }
    alg_hold_top = rh_1594;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1594;
    (void)(alg_hold((q_4 = alg_hold(alg_singleton(k_console)), alg_invoke(q_4, "Warn", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_1, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_op, "File"))))}, 1))), alg_char_value(58))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_property(v_op, "LineNumber"))))))), alg_literal(": an operand of '"))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(v_op, "Lexeme"))))))), alg_literal("' is an Integer, where '&', '|' and '~' "))), alg_literal("are the bitwise operators.")))}, 1))));
    alg_hold_top = rh_1594;
    Value ret_168 = alg_nil();
    alg_root_top = rt_base;
    return ret_168;
}

static Value m_typechecker_warnunchecked_4_token_string_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_where = alg_widen(args[0], "Token");
    (void)v_where;
    alg_root(&v_where, 1);
    Value v_named = alg_widen(args[1], "String");
    (void)v_named;
    alg_root(&v_named, 1);
    Value v_declared = alg_widen(args[2], "String");
    (void)v_declared;
    alg_root(&v_declared, 1);
    Value v_said = alg_widen(args[3], "String");
    (void)v_said;
    alg_root(&v_said, 1);
    int32_t rh_1595 = alg_hold_top;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1595;
    if (alg_truthy(alg_hold(alg_equal(v_named, alg_literal(""))))) {
        Value ret_169 = alg_nil();
        alg_root_top = rt_base;
        return ret_169;
    }
    alg_hold_top = rh_1595;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(v_where, "LineNumber")))), alg_literal(":unchecked:"))), alg_add(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_named}, 1)))))));
    alg_hold_top = rh_1595;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_170 = alg_nil();
        alg_root_top = rt_base;
        return ret_170;
    }
    alg_hold_top = rh_1595;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1595;
    (void)(alg_hold((q_6 = alg_hold(alg_singleton(k_console)), alg_invoke(q_6, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_1, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_where, "File"))))}, 1))), alg_char_value(58))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_property(v_where, "LineNumber"))))))), alg_literal(": '"))), alg_add(q_3, v_named))), alg_literal("' "))), alg_add(q_4, v_said))), alg_char_value(32))), alg_add(q_5, v_declared))), alg_literal(", so an untyped expression here is not checked against it.")))}, 1))));
    alg_hold_top = rh_1595;
    Value ret_171 = alg_nil();
    alg_root_top = rt_base;
    return ret_171;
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
    int32_t rh_1596 = alg_hold_top;
    Value v_declaring = alg_nil();
    (void)v_declaring;
    alg_root(&v_declaring, 1);
    alg_hold_top = rh_1596;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1596;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Extension")))), alg_literal(""))))) {
        Value ret_172 = alg_nil();
        alg_root_top = rt_base;
        return ret_172;
    }
    alg_hold_top = rh_1596;
    (void)((v_declaring = alg_hold((q_0 = alg_hold(v_owner), alg_invoke(v_this, "DeclaresMember", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 2)))));
    alg_hold_top = rh_1596;
    if (alg_truthy(alg_hold(alg_equal(v_declaring, alg_literal(""))))) {
        Value ret_173 = alg_nil();
        alg_root_top = rt_base;
        return ret_173;
    }
    alg_hold_top = rh_1596;
    (void)((v_key = alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "LineNumber")))), alg_literal(":member:"))), alg_add(q_1, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)))))));
    alg_hold_top = rh_1596;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_174 = alg_nil();
        alg_root_top = rt_base;
        return ret_174;
    }
    alg_hold_top = rh_1596;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1596;
    (void)(alg_hold((q_6 = alg_hold(alg_singleton(k_console)), alg_invoke(q_6, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_2, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_4, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))))), alg_literal("' is a member of "))), alg_add(q_5, v_declaring))), alg_literal(", so the extension of that name is not reached.")))}, 1))));
    alg_hold_top = rh_1596;
    Value ret_175 = alg_nil();
    alg_root_top = rt_base;
    return ret_175;
}

static Value m_typechecker_reduce_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30, q_31, q_32, q_33, q_34, q_35, q_36, q_37, q_38, q_39;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1597 = alg_hold_top;
    Value v_kind = alg_nil();
    (void)v_kind;
    alg_root(&v_kind, 1);
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_theexpr, alg_nil())))) {
        Value ret_176 = alg_literal("");
        alg_root_top = rt_base;
        return ret_176;
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Cast")), alg_literal(""))))) {
        Value ret_177 = alg_hold(alg_cast_kind(alg_property(v_theexpr, "Cast"), ALG_KIND_STRING, "String"));
        alg_root_top = rt_base;
        return ret_177;
    }
    alg_hold_top = rh_1597;
    (void)((v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_theexpr}, 1))));
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("LiteralExpr"))))) {
        Value ret_178 = alg_hold(alg_invoke(v_this, "TypeOfValue", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
        alg_root_top = rt_base;
        return ret_178;
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("GroupingExpr"))))) {
        Value ret_179 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1));
        alg_root_top = rt_base;
        return ret_179;
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VariableExpr"))))) {
        {
            int32_t rt_1598 = alg_root_top;
            int32_t rh_1599 = alg_hold_top;
            Value v_written = alg_hold((q_0 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_0, "GetType", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1)));
            (void)v_written;
            alg_root(&v_written, 1);
            alg_hold_top = rh_1599;
            if (alg_truthy(alg_hold((or_slots[35] = alg_hold(alg_not_equal(v_written, alg_literal(""))), !alg_truthy(or_slots[35]) ? or_slots[35] : alg_hold(alg_invoke(v_this, "UnreachableSubprogram", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)))))) {
                (void)((v_written = alg_literal("")));
            }
            alg_hold_top = rh_1599;
            if (alg_truthy(alg_hold(alg_not_equal(v_written, alg_literal(""))))) {
                Value ret_180 = v_written;
                alg_root_top = rt_base;
                return ret_180;
            }
            alg_hold_top = rh_1599;
            if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_1, "InScope", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1))))) {
                Value ret_181 = alg_hold((q_2 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_2, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)));
                alg_root_top = rt_base;
                return ret_181;
            }
            alg_hold_top = rh_1599;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")), alg_literal(""))))) {
                {
                    int32_t rt_1600 = alg_root_top;
                    int32_t rh_1601 = alg_hold_top;
                    Value v_owner = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"))));
                    (void)v_owner;
                    alg_root(&v_owner, 1);
                    alg_hold_top = rh_1601;
                    {
                        int32_t rh_1602 = alg_hold_top;
                        while ((alg_hold_top = rh_1602, alg_truthy(alg_hold(alg_not_equal(v_owner, alg_literal("")))))) {
                            alg_safe_point();
                            {
                                int32_t rt_1603 = alg_root_top;
                                int32_t rh_1604 = alg_hold_top;
                                Value v_asfield = alg_hold((q_4 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_4, "GetType", (Value[]){alg_hold((q_3 = alg_hold(alg_add(v_owner, alg_literal("::"))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))))}, 1)));
                                (void)v_asfield;
                                alg_root(&v_asfield, 1);
                                alg_hold_top = rh_1604;
                                if (alg_truthy(alg_hold(alg_not_equal(v_asfield, alg_literal(""))))) {
                                    Value ret_182 = v_asfield;
                                    alg_root_top = rt_base;
                                    return ret_182;
                                }
                                alg_hold_top = rh_1604;
                                if (alg_truthy(alg_hold(alg_not(alg_hold((q_5 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_5, "Contains", (Value[]){v_owner}, 1))))))) {
                                    (void)((v_owner = alg_literal("")));
                                } else {
                                    (void)((v_owner = alg_hold(alg_str(alg_hold((q_6 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_6, "Get", (Value[]){v_owner}, 1)))))));
                                }
                                alg_hold_top = rh_1604;
                                alg_root_top = rt_1603;
                            }
                        }
                    }
                    alg_hold_top = rh_1601;
                    alg_root_top = rt_1600;
                }
            }
            alg_hold_top = rh_1599;
            Value ret_183 = alg_hold((q_7 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_7, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)));
            alg_root_top = rt_base;
            return ret_183;
            alg_hold_top = rh_1599;
            alg_root_top = rt_1598;
        }
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("UnaryExpr"))))) {
        {
            int32_t rh_1605 = alg_hold_top;
            if (alg_truthy(alg_hold((q_8 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_8, e_tokentype_tokenVnot))))) {
                {
                    int32_t rh_1606 = alg_hold_top;
                    (void)(alg_hold((q_9 = alg_hold(alg_property(v_theexpr, "Op")), alg_invoke(v_this, "WarnIfBitwiseMeant", (Value[]){q_9, alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))}, 2))));
                    alg_hold_top = rh_1606;
                    Value ret_184 = alg_literal("Boolean");
                    alg_root_top = rt_base;
                    return ret_184;
                    alg_hold_top = rh_1606;
                }
            }
            alg_hold_top = rh_1605;
            Value ret_185 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1));
            alg_root_top = rt_base;
            return ret_185;
            alg_hold_top = rh_1605;
        }
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("IsExpr"))))) {
        {
            int32_t rh_1607 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
            alg_hold_top = rh_1607;
            if (alg_truthy(alg_hold(alg_not(alg_hold((q_10 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_10, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "TypeName")), "Lexeme"))}, 1))}, 1))}, 1))))))) {
                {
                    int32_t rt_1608 = alg_root_top;
                    int32_t rh_1609 = alg_hold_top;
                    Value v_message = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Unknown type '"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "TypeName")), "Lexeme")))))), alg_literal("'.")));
                    (void)v_message;
                    alg_root(&v_message, 1);
                    alg_hold_top = rh_1609;
                    (void)(alg_hold((q_11 = alg_hold(alg_singleton(k_console)), q_12 = alg_hold(alg_property(v_theexpr, "TypeName")), alg_invoke(q_11, "Error", (Value[]){q_12, v_message}, 2))));
                    alg_hold_top = rh_1609;
                    alg_raise(v_message);
                    alg_hold_top = rh_1609;
                    alg_root_top = rt_1608;
                }
            }
            alg_hold_top = rh_1607;
            Value ret_186 = alg_literal("Boolean");
            alg_root_top = rt_base;
            return ret_186;
            alg_hold_top = rh_1607;
        }
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("BinaryExpr"))))) {
        Value ret_187 = alg_hold(alg_invoke(v_this, "ReduceBinary", (Value[]){v_theexpr}, 1));
        alg_root_top = rt_base;
        return ret_187;
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("LogicalExpr"))))) {
        {
            int32_t rt_1610 = alg_root_top;
            int32_t rh_1611 = alg_hold_top;
            Value v_side = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1));
            (void)v_side;
            alg_root(&v_side, 1);
            alg_hold_top = rh_1611;
            (void)(alg_hold((q_13 = alg_hold(alg_property(v_theexpr, "Op")), alg_invoke(v_this, "WarnIfBitwiseMeant", (Value[]){q_13, v_side}, 2))));
            alg_hold_top = rh_1611;
            (void)(alg_hold((q_14 = alg_hold(alg_property(v_theexpr, "Op")), alg_invoke(v_this, "WarnIfBitwiseMeant", (Value[]){q_14, alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))}, 2))));
            alg_hold_top = rh_1611;
            Value ret_188 = v_side;
            alg_root_top = rt_base;
            return ret_188;
            alg_hold_top = rh_1611;
            alg_root_top = rt_1610;
        }
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("AssignExpr"))))) {
        {
            int32_t rt_1612 = alg_root_top;
            int32_t rh_1613 = alg_hold_top;
            Value v_declared = alg_hold((q_15 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_15, "GetType", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1)));
            (void)v_declared;
            alg_root(&v_declared, 1);
            alg_hold_top = rh_1613;
            Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
            (void)v_actual;
            alg_root(&v_actual, 1);
            alg_hold_top = rh_1613;
            if (alg_truthy(alg_hold((or_slots[36] = alg_hold(alg_not_equal(v_declared, alg_literal(""))), !alg_truthy(or_slots[36]) ? or_slots[36] : alg_hold(alg_not_equal(v_declared, alg_literal("Any"))))))) {
                if (alg_truthy(alg_hold((or_slots[38] = alg_hold((or_slots[37] = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_slots[37]) ? or_slots[37] : alg_hold(alg_equal(v_actual, alg_literal("Any"))))), alg_truthy(or_slots[38]) ? or_slots[38] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){v_declared, v_actual}, 2)))))))) {
                    alg_raise(alg_hold((q_16 = alg_hold(alg_property(v_theexpr, "Name")), q_17 = alg_hold(v_declared), alg_invoke(v_this, "Mismatch", (Value[]){q_16, q_17, v_actual}, 3))));
                }
            }
            alg_hold_top = rh_1613;
            (void)(alg_hold(alg_set_property(v_theexpr, "Declared", v_declared)));
            alg_hold_top = rh_1613;
            (void)(alg_hold(alg_set_property(v_theexpr, "Actual", v_actual)));
            alg_hold_top = rh_1613;
            Value ret_189 = v_declared;
            alg_root_top = rt_base;
            return ret_189;
            alg_hold_top = rh_1613;
            alg_root_top = rt_1612;
        }
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("CallExpr"))))) {
        {
            int32_t rt_1614 = alg_root_top;
            int32_t rh_1615 = alg_hold_top;
            Value v_argtypes = alg_hold(alg_list());
            (void)v_argtypes;
            alg_root(&v_argtypes, 1);
            alg_hold_top = rh_1615;
            {
                int32_t rt_1616 = alg_root_top;
                Value loop_190 = alg_iterable(alg_hold(alg_property(v_theexpr, "Arguments")));
                (void)loop_190;
                alg_root(&loop_190, 1);
                for (int32_t at_190 = 0; alg_iterable_more(loop_190, at_190); at_190++) {
                    alg_safe_point();
                    int32_t rt_1617 = alg_root_top;
                    Value v_argument = alg_iterable_at(loop_190, at_190);
                    (void)v_argument;
                    alg_root(&v_argument, 1);
                    (void)(alg_hold((q_18 = alg_hold(v_argtypes), alg_invoke(q_18, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_argument}, 1))}, 1))));
                    alg_root_top = rt_1617;
                }
                alg_root_top = rt_1616;
            }
            alg_hold_top = rh_1615;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfDynamic", (Value[]){v_theexpr}, 1)));
            alg_hold_top = rh_1615;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfNoArity", (Value[]){v_theexpr}, 1)));
            alg_hold_top = rh_1615;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfMemberPassedOver", (Value[]){v_theexpr}, 1)));
            alg_hold_top = rh_1615;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("GetExpr"))))) {
                {
                    int32_t rt_1618 = alg_root_top;
                    int32_t rh_1619 = alg_hold_top;
                    Value v_at = alg_hold(alg_invoke(v_this, "InsertedAt", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1));
                    (void)v_at;
                    alg_root(&v_at, 1);
                    alg_hold_top = rh_1619;
                    if (alg_truthy(alg_hold((or_slots[39] = alg_hold(alg_greater_equal(v_at, alg_int(0))), !alg_truthy(or_slots[39]) ? or_slots[39] : alg_hold((q_19 = alg_hold(v_at), alg_less(q_19, alg_hold(alg_property(v_argtypes, "Length"))))))))) {
                        (void)(alg_hold((q_20 = alg_hold(alg_invoke(v_this, "ElementOf", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Obj"))}, 1)), q_21 = alg_hold(alg_str(alg_hold(alg_subscript_get(v_argtypes, v_at)))), alg_invoke(v_this, "CheckElement", (Value[]){q_20, q_21, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name"))}, 3))));
                    }
                    alg_hold_top = rh_1619;
                    alg_root_top = rt_1618;
                }
            }
            alg_hold_top = rh_1615;
            Value ret_191 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1));
            alg_root_top = rt_base;
            return ret_191;
            alg_hold_top = rh_1615;
            alg_root_top = rt_1614;
        }
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("GetExpr"))))) {
        {
            int32_t rt_1620 = alg_root_top;
            int32_t rh_1621 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal("System"))))) {
                {
                    int32_t rh_1622 = alg_hold_top;
                    if (alg_truthy(alg_hold((q_22 = alg_hold(alg_property(v_this, "BuiltinTypes")), alg_invoke(q_22, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1))))) {
                        Value ret_192 = alg_hold(alg_str(alg_hold((q_23 = alg_hold(alg_property(v_this, "BuiltinTypes")), alg_invoke(q_23, "Get", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)))));
                        alg_root_top = rt_base;
                        return ret_192;
                    }
                    alg_hold_top = rh_1622;
                    Value ret_193 = alg_literal("");
                    alg_root_top = rt_base;
                    return ret_193;
                    alg_hold_top = rh_1622;
                }
            }
            alg_hold_top = rh_1621;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal(""))))) {
                Value ret_194 = alg_hold((q_24 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_24, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)));
                alg_root_top = rt_base;
                return ret_194;
            }
            alg_hold_top = rh_1621;
            (void)(alg_hold((q_25 = alg_hold(alg_property(v_theexpr, "Obj")), alg_invoke(v_this, "CheckVisibility", (Value[]){q_25, alg_hold(alg_property(v_theexpr, "Name"))}, 2))));
            alg_hold_top = rh_1621;
            Value v_owner = alg_hold(alg_invoke(v_this, "TypeOfReceiver", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
            (void)v_owner;
            alg_root(&v_owner, 1);
            alg_hold_top = rh_1621;
            if (alg_truthy(alg_hold((or_slots[40] = alg_hold(alg_equal(v_owner, alg_literal(""))), alg_truthy(or_slots[40]) ? or_slots[40] : alg_hold(alg_equal(v_owner, alg_literal("Any"))))))) {
                Value ret_195 = alg_literal("");
                alg_root_top = rt_base;
                return ret_195;
            }
            alg_hold_top = rh_1621;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfShadowed", (Value[]){v_theexpr, v_owner}, 2)));
            alg_hold_top = rh_1621;
            Value ret_196 = alg_hold((q_27 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_27, "GetType", (Value[]){alg_hold((q_26 = alg_hold(alg_add(v_owner, alg_literal("::"))), alg_add(q_26, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))}, 1)));
            alg_root_top = rt_base;
            return ret_196;
            alg_hold_top = rh_1621;
            alg_root_top = rt_1620;
        }
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SetExpr"))))) {
        {
            int32_t rt_1623 = alg_root_top;
            int32_t rh_1624 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal(""))))) {
                Value ret_197 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
                alg_root_top = rt_base;
                return ret_197;
            }
            alg_hold_top = rh_1624;
            (void)(alg_hold((q_28 = alg_hold(alg_property(v_theexpr, "Obj")), alg_invoke(v_this, "CheckVisibility", (Value[]){q_28, alg_hold(alg_property(v_theexpr, "Name"))}, 2))));
            alg_hold_top = rh_1624;
            Value v_owner = alg_hold(alg_invoke(v_this, "TypeOfReceiver", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
            (void)v_owner;
            alg_root(&v_owner, 1);
            alg_hold_top = rh_1624;
            Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
            (void)v_actual;
            alg_root(&v_actual, 1);
            alg_hold_top = rh_1624;
            if (alg_truthy(alg_hold((or_slots[41] = alg_hold(alg_equal(v_owner, alg_literal(""))), !alg_truthy(or_slots[41]) ? or_slots[41] : alg_is(alg_hold(alg_property(v_theexpr, "Obj")), "ThisExpr"))))) {
                (void)((v_owner = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"))))));
            }
            alg_hold_top = rh_1624;
            if (alg_truthy(alg_hold((or_slots[42] = alg_hold(alg_not_equal(v_owner, alg_literal(""))), !alg_truthy(or_slots[42]) ? or_slots[42] : alg_hold(alg_not_equal(v_owner, alg_literal("Any"))))))) {
                {
                    int32_t rt_1625 = alg_root_top;
                    int32_t rh_1626 = alg_hold_top;
                    Value v_declaring = alg_hold((q_29 = alg_hold(v_owner), alg_invoke(v_this, "DeclaresProperty", (Value[]){q_29, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 2)));
                    (void)v_declaring;
                    alg_root(&v_declaring, 1);
                    alg_hold_top = rh_1626;
                    if (alg_truthy(alg_hold(alg_not_equal(v_declaring, alg_literal(""))))) {
                        alg_raise(alg_hold(alg_add(alg_hold((q_30 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))), alg_literal("' is a property of "))), alg_add(q_30, v_declaring))), alg_literal(" and cannot be assigned."))));
                    }
                    alg_hold_top = rh_1626;
                    Value v_declared = alg_hold((q_32 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_32, "GetType", (Value[]){alg_hold((q_31 = alg_hold(alg_add(v_owner, alg_literal("::"))), alg_add(q_31, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))}, 1)));
                    (void)v_declared;
                    alg_root(&v_declared, 1);
                    alg_hold_top = rh_1626;
                    if (alg_truthy(alg_hold((or_slots[44] = alg_hold((or_slots[43] = alg_hold(alg_not_equal(v_declared, alg_literal(""))), !alg_truthy(or_slots[43]) ? or_slots[43] : alg_hold(alg_not_equal(v_declared, alg_literal("Any"))))), !alg_truthy(or_slots[44]) ? or_slots[44] : alg_hold(alg_not_equal(v_actual, alg_literal(""))))))) {
                        if (alg_truthy(alg_hold((or_slots[45] = alg_hold(alg_equal(v_actual, alg_literal("Any"))), alg_truthy(or_slots[45]) ? or_slots[45] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){v_declared, v_actual}, 2)))))))) {
                            alg_raise(alg_hold((q_33 = alg_hold(alg_property(v_theexpr, "Name")), q_34 = alg_hold(v_declared), alg_invoke(v_this, "Mismatch", (Value[]){q_33, q_34, v_actual}, 3))));
                        }
                    }
                    alg_hold_top = rh_1626;
                    if (alg_truthy(alg_hold((or_slots[48] = alg_hold((or_slots[46] = alg_hold(alg_not_equal(v_declared, alg_literal(""))), !alg_truthy(or_slots[46]) ? or_slots[46] : alg_hold(alg_not_equal(v_declared, alg_literal("Any"))))), !alg_truthy(or_slots[48]) ? or_slots[48] : (alg_hold((or_slots[47] = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_slots[47]) ? or_slots[47] : alg_hold(alg_equal(v_actual, alg_literal("Any")))))))))) {
                        (void)(alg_hold((q_35 = alg_hold(alg_property(v_theexpr, "Name")), q_36 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))), alg_invoke(v_this, "WarnUnchecked", (Value[]){q_35, q_36, v_declared, alg_literal("is declared")}, 4))));
                    }
                    alg_hold_top = rh_1626;
                    (void)(alg_hold(alg_set_property(v_theexpr, "Declared", v_declared)));
                    alg_hold_top = rh_1626;
                    (void)(alg_hold(alg_set_property(v_theexpr, "Actual", v_actual)));
                    alg_hold_top = rh_1626;
                    alg_root_top = rt_1625;
                }
            }
            alg_hold_top = rh_1624;
            Value ret_198 = v_actual;
            alg_root_top = rt_base;
            return ret_198;
            alg_hold_top = rh_1624;
            alg_root_top = rt_1623;
        }
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ThisExpr"))))) {
        Value ret_199 = alg_literal("");
        alg_root_top = rt_base;
        return ret_199;
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("CollectionExpr"))))) {
        {
            int32_t rh_1627 = alg_hold_top;
            {
                int32_t rt_1628 = alg_root_top;
                Value loop_200 = alg_iterable(alg_hold(alg_property(v_theexpr, "Values")));
                (void)loop_200;
                alg_root(&loop_200, 1);
                for (int32_t at_200 = 0; alg_iterable_more(loop_200, at_200); at_200++) {
                    alg_safe_point();
                    int32_t rt_1629 = alg_root_top;
                    Value v_thevalue = alg_iterable_at(loop_200, at_200);
                    (void)v_thevalue;
                    alg_root(&v_thevalue, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_thevalue}, 1)));
                    alg_root_top = rt_1629;
                }
                alg_root_top = rt_1628;
            }
            alg_hold_top = rh_1627;
            if (alg_truthy(alg_hold(alg_property(v_theexpr, "IsMap")))) {
                Value ret_201 = alg_literal("Map");
                alg_root_top = rt_base;
                return ret_201;
            }
            alg_hold_top = rh_1627;
            Value ret_202 = alg_literal("List");
            alg_root_top = rt_base;
            return ret_202;
            alg_hold_top = rh_1627;
        }
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SubscriptExpr"))))) {
        {
            int32_t rt_1630 = alg_root_top;
            int32_t rh_1631 = alg_hold_top;
            Value v_owner = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
            (void)v_owner;
            alg_root(&v_owner, 1);
            alg_hold_top = rh_1631;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1)));
            alg_hold_top = rh_1631;
            if (alg_truthy(alg_hold(alg_invoke(v_this, "IsTextType", (Value[]){v_owner}, 1)))) {
                Value ret_203 = alg_literal("Char");
                alg_root_top = rt_base;
                return ret_203;
            }
            alg_hold_top = rh_1631;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)), alg_literal("VariableExpr"))))) {
                Value ret_204 = alg_hold((q_37 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), alg_invoke(q_37, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Obj")), "Name")), "Lexeme"))))}, 1)));
                alg_root_top = rt_base;
                return ret_204;
            }
            alg_hold_top = rh_1631;
            Value ret_205 = alg_literal("");
            alg_root_top = rt_base;
            return ret_205;
            alg_hold_top = rh_1631;
            alg_root_top = rt_1630;
        }
    }
    alg_hold_top = rh_1597;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SetSubscriptExpr"))))) {
        {
            int32_t rt_1632 = alg_root_top;
            int32_t rh_1633 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
            alg_hold_top = rh_1633;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1)));
            alg_hold_top = rh_1633;
            Value v_stored = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
            (void)v_stored;
            alg_root(&v_stored, 1);
            alg_hold_top = rh_1633;
            (void)(alg_hold((q_38 = alg_hold(alg_invoke(v_this, "ElementOf", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)), q_39 = alg_hold(v_stored), alg_invoke(v_this, "CheckElement", (Value[]){q_38, q_39, alg_hold(alg_property(v_theexpr, "Bracket"))}, 3))));
            alg_hold_top = rh_1633;
            Value ret_206 = v_stored;
            alg_root_top = rt_base;
            return ret_206;
            alg_hold_top = rh_1633;
            alg_root_top = rt_1632;
        }
    }
    alg_hold_top = rh_1597;
    Value ret_207 = alg_literal("");
    alg_root_top = rt_base;
    return ret_207;
    alg_hold_top = rh_1597;
    Value ret_208 = alg_nil();
    alg_root_top = rt_base;
    return ret_208;
}

static Value m_typechecker_reducebinary_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1634 = alg_hold_top;
    Value v_left = alg_nil();
    (void)v_left;
    alg_root(&v_left, 1);
    alg_hold_top = rh_1634;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_1634;
    Value v_op = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken"));
    (void)v_op;
    alg_root(&v_op, 1);
    alg_hold_top = rh_1634;
    if (alg_truthy(alg_hold((or_slots[53] = alg_hold((or_slots[52] = alg_hold((or_slots[51] = alg_hold((or_slots[50] = alg_hold((or_slots[49] = alg_hold(alg_equal(v_op, e_tokentype_tokenVgreater)), alg_truthy(or_slots[49]) ? or_slots[49] : alg_hold(alg_equal(v_op, e_tokentype_tokenVgreaterVequal)))), alg_truthy(or_slots[50]) ? or_slots[50] : alg_hold(alg_equal(v_op, e_tokentype_tokenVless)))), alg_truthy(or_slots[51]) ? or_slots[51] : alg_hold(alg_equal(v_op, e_tokentype_tokenVlessVequal)))), alg_truthy(or_slots[52]) ? or_slots[52] : alg_hold(alg_equal(v_op, e_tokentype_tokenVequal)))), alg_truthy(or_slots[53]) ? or_slots[53] : alg_hold(alg_equal(v_op, e_tokentype_tokenVnotVequal)))))) {
        {
            int32_t rh_1635 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1)));
            alg_hold_top = rh_1635;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1)));
            alg_hold_top = rh_1635;
            Value ret_209 = alg_literal("Boolean");
            alg_root_top = rt_base;
            return ret_209;
            alg_hold_top = rh_1635;
        }
    }
    alg_hold_top = rh_1634;
    (void)((v_left = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1))));
    alg_hold_top = rh_1634;
    (void)((v_right = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))));
    alg_hold_top = rh_1634;
    if (alg_truthy(alg_hold((or_slots[56] = alg_hold((or_slots[55] = alg_hold((or_slots[54] = alg_hold(alg_equal(v_left, alg_literal(""))), alg_truthy(or_slots[54]) ? or_slots[54] : alg_hold(alg_equal(v_right, alg_literal(""))))), alg_truthy(or_slots[55]) ? or_slots[55] : alg_hold(alg_equal(v_left, alg_literal("Any"))))), alg_truthy(or_slots[56]) ? or_slots[56] : alg_hold(alg_equal(v_right, alg_literal("Any"))))))) {
        Value ret_210 = alg_literal("");
        alg_root_top = rt_base;
        return ret_210;
    }
    alg_hold_top = rh_1634;
    if (alg_truthy(alg_hold(alg_equal(v_op, e_tokentype_tokenVin)))) {
        Value ret_211 = alg_literal("Boolean");
        alg_root_top = rt_base;
        return ret_211;
    }
    alg_hold_top = rh_1634;
    if (alg_truthy(alg_hold((or_slots[58] = alg_hold(alg_equal(v_op, e_tokentype_tokenVplus)), !alg_truthy(or_slots[58]) ? or_slots[58] : (alg_hold((or_slots[57] = alg_hold(alg_invoke(v_this, "IsTextType", (Value[]){v_left}, 1)), alg_truthy(or_slots[57]) ? or_slots[57] : alg_hold(alg_invoke(v_this, "IsTextType", (Value[]){v_right}, 1))))))))) {
        Value ret_212 = alg_literal("String");
        alg_root_top = rt_base;
        return ret_212;
    }
    alg_hold_top = rh_1634;
    if (alg_truthy(alg_hold(alg_equal(v_op, e_tokentype_tokenVslash)))) {
        Value ret_213 = alg_literal("Double");
        alg_root_top = rt_base;
        return ret_213;
    }
    alg_hold_top = rh_1634;
    if (alg_truthy(alg_hold((or_slots[59] = alg_hold(alg_equal(v_op, e_tokentype_tokenVdiv)), alg_truthy(or_slots[59]) ? or_slots[59] : alg_hold(alg_equal(v_op, e_tokentype_tokenVmod)))))) {
        Value ret_214 = alg_literal("Integer");
        alg_root_top = rt_base;
        return ret_214;
    }
    alg_hold_top = rh_1634;
    if (alg_truthy(alg_hold((or_slots[60] = alg_hold(alg_equal(v_left, alg_literal("Double"))), alg_truthy(or_slots[60]) ? or_slots[60] : alg_hold(alg_equal(v_right, alg_literal("Double"))))))) {
        Value ret_215 = alg_literal("Double");
        alg_root_top = rt_base;
        return ret_215;
    }
    alg_hold_top = rh_1634;
    if (alg_truthy(alg_hold(alg_equal(v_left, v_right)))) {
        Value ret_216 = v_left;
        alg_root_top = rt_base;
        return ret_216;
    }
    alg_hold_top = rh_1634;
    Value ret_217 = alg_literal("");
    alg_root_top = rt_base;
    return ret_217;
    alg_hold_top = rh_1634;
    Value ret_218 = alg_nil();
    alg_root_top = rt_base;
    return ret_218;
}

static Value m_typechecker_istexttype_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thetype = alg_widen(args[0], "String");
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    int32_t rh_1636 = alg_hold_top;
    Value ret_219 = alg_hold((or_slots[61] = alg_hold(alg_equal(v_thetype, alg_literal("String"))), alg_truthy(or_slots[61]) ? or_slots[61] : alg_hold(alg_equal(v_thetype, alg_literal("Char")))));
    alg_root_top = rt_base;
    return ret_219;
    alg_hold_top = rh_1636;
    Value ret_220 = alg_nil();
    alg_root_top = rt_base;
    return ret_220;
}

static Value m_typechecker_typeofvalue_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_1637 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_value, alg_nil())))) {
        Value ret_221 = alg_literal("Nil");
        alg_root_top = rt_base;
        return ret_221;
    }
    alg_hold_top = rh_1637;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_BOOLEAN))) {
        Value ret_222 = alg_literal("Boolean");
        alg_root_top = rt_base;
        return ret_222;
    }
    alg_hold_top = rh_1637;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_INTEGER))) {
        Value ret_223 = alg_literal("Integer");
        alg_root_top = rt_base;
        return ret_223;
    }
    alg_hold_top = rh_1637;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_DOUBLE))) {
        Value ret_224 = alg_literal("Double");
        alg_root_top = rt_base;
        return ret_224;
    }
    alg_hold_top = rh_1637;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_CHAR))) {
        Value ret_225 = alg_literal("Char");
        alg_root_top = rt_base;
        return ret_225;
    }
    alg_hold_top = rh_1637;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_STRING))) {
        Value ret_226 = alg_literal("String");
        alg_root_top = rt_base;
        return ret_226;
    }
    alg_hold_top = rh_1637;
    Value ret_227 = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_value}, 1));
    alg_root_top = rt_base;
    return ret_227;
    alg_hold_top = rh_1637;
    Value ret_228 = alg_nil();
    alg_root_top = rt_base;
    return ret_228;
}

static Value m_typechecker_classnameof_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_obj = args[0];
    (void)v_obj;
    alg_root(&v_obj, 1);
    int32_t rh_1638 = alg_hold_top;
    {
        AlgFrame frame_229;
        alg_push_frame(&frame_229);
        if (ALG_SETJMP(frame_229.jump) == 0) {
            {
                int32_t rh_1639 = alg_hold_top;
                volatile Value ret_230 = alg_hold(alg_cast_kind(alg_property(v_obj, "ClassName"), ALG_KIND_STRING, "String"));
                alg_pop_frame();
                alg_root_top = rt_base;
                return ret_230;
                alg_hold_top = rh_1639;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_229.raised)) {
                alg_raise(frame_229.raised);
            }
            else {
                static const char *names_229[] = {"String"};
                int32_t which_229 = alg_handler(frame_229.raised, names_229, 1);
                if (which_229 == 0) {
                    {
                        int32_t rt_1640 = alg_root_top;
                        volatile Value v_e = frame_229.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        volatile Value ret_231 = alg_literal("");
                        alg_root_top = rt_base;
                        return ret_231;
                        alg_root_top = rt_1640;
                    }
                }
                else {
                    alg_raise(frame_229.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1638;
    volatile Value ret_232 = alg_nil();
    alg_root_top = rt_base;
    return ret_232;
}

Value f_rejects(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    volatile Value v_source = alg_param_of(args[0], "String", "Rejects");
    (void)v_source;
    alg_root(&v_source, 1);
    int32_t rh_1641 = alg_hold_top;
    volatile Value v_thescanner = alg_hold(alg_new(k_scanner, (Value[]){v_source}, 1));
    (void)v_thescanner;
    alg_root(&v_thescanner, 1);
    alg_hold_top = rh_1641;
    volatile Value v_theparser = alg_hold(alg_new(k_parser, (Value[]){alg_hold(alg_invoke(v_thescanner, "ScanTokens", NULL, 0))}, 1));
    (void)v_theparser;
    alg_root(&v_theparser, 1);
    alg_hold_top = rh_1641;
    {
        AlgFrame frame_233;
        alg_push_frame(&frame_233);
        if (ALG_SETJMP(frame_233.jump) == 0) {
            {
                int32_t rh_1642 = alg_hold_top;
                (void)(alg_hold((q_0 = alg_hold(alg_new(k_typechecker, NULL, 0)), alg_invoke(q_0, "Resolve", (Value[]){alg_hold(alg_invoke(v_theparser, "Parse", NULL, 0))}, 1))));
                alg_hold_top = rh_1642;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_233.raised)) {
                alg_raise(frame_233.raised);
            }
            else {
                static const char *names_233[] = {"String"};
                int32_t which_233 = alg_handler(frame_233.raised, names_233, 1);
                if (which_233 == 0) {
                    {
                        int32_t rt_1643 = alg_root_top;
                        volatile Value v_e = frame_233.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        volatile Value ret_234 = alg_bool(true);
                        alg_root_top = rt_base;
                        return ret_234;
                        alg_root_top = rt_1643;
                    }
                }
                else {
                    alg_raise(frame_233.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1641;
    volatile Value ret_235 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_235;
    alg_hold_top = rh_1641;
    volatile Value ret_236 = alg_nil();
    alg_root_top = rt_base;
    return ret_236;
}

Value f_candidates(Value *cells, Value *args, int32_t count) {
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
    int32_t rh_1644 = alg_hold_top;
    Value v_thescanner = alg_hold(alg_new(k_scanner, (Value[]){v_source}, 1));
    (void)v_thescanner;
    alg_root(&v_thescanner, 1);
    alg_hold_top = rh_1644;
    Value v_theparser = alg_hold(alg_new(k_parser, (Value[]){alg_hold(alg_invoke(v_thescanner, "ScanTokens", NULL, 0))}, 1));
    (void)v_theparser;
    alg_root(&v_theparser, 1);
    alg_hold_top = rh_1644;
    Value v_thechecker = alg_hold(alg_new(k_typechecker, NULL, 0));
    (void)v_thechecker;
    alg_root(&v_thechecker, 1);
    alg_hold_top = rh_1644;
    (void)(alg_hold((q_0 = alg_hold(v_thechecker), alg_invoke(q_0, "Resolve", (Value[]){alg_hold(alg_invoke(v_theparser, "Parse", NULL, 0))}, 1))));
    alg_hold_top = rh_1644;
    Value ret_237 = alg_hold((q_1 = alg_hold(v_thechecker), q_2 = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1)), alg_invoke(q_1, "CandidatesFor", (Value[]){q_2, v_count}, 2)));
    alg_root_top = rt_base;
    return ret_237;
    alg_hold_top = rh_1644;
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
    alg_class_field(k_typechecker, "CurrentReturnName", "String");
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
    alg_class_method(k_typechecker, "MapInferred", m_typechecker_mapinferred_1, 1, t_typechecker_mapinferred_1);
    alg_class_method(k_typechecker, "MapType", m_typechecker_maptype_1, 1, t_typechecker_maptype_1);
    alg_class_method(k_typechecker, "Check", m_typechecker_check_1, 1, t_typechecker_check_1);
    alg_class_method(k_typechecker, "CheckFunction", m_typechecker_checkfunction_1, 1, t_typechecker_checkfunction_1);
    alg_class_method(k_typechecker, "RecordArity", m_typechecker_recordarity_2_string, 2, t_typechecker_recordarity_2_string);
    alg_class_method(k_typechecker, "CandidatesFor", m_typechecker_candidatesfor_2_string_integer, 2, t_typechecker_candidatesfor_2_string_integer);
    alg_class_method(k_typechecker, "WarnIfDynamic", m_typechecker_warnifdynamic_1, 1, t_typechecker_warnifdynamic_1);
    alg_class_method(k_typechecker, "WarnIfNoArity", m_typechecker_warnifnoarity_1, 1, t_typechecker_warnifnoarity_1);
    alg_class_method(k_typechecker, "WarnIfMemberPassedOver", m_typechecker_warnifmemberpassedover_1, 1, t_typechecker_warnifmemberpassedover_1);
    alg_class_method(k_typechecker, "WarnIfBitwiseMeant", m_typechecker_warnifbitwisemeant_2_token_string, 2, t_typechecker_warnifbitwisemeant_2_token_string);
    alg_class_method(k_typechecker, "WarnUnchecked", m_typechecker_warnunchecked_4_token_string_string_string, 4, t_typechecker_warnunchecked_4_token_string_string_string);
    alg_class_method(k_typechecker, "WarnIfShadowed", m_typechecker_warnifshadowed_2_string, 2, t_typechecker_warnifshadowed_2_string);
    alg_class_method(k_typechecker, "Reduce", m_typechecker_reduce_1, 1, t_typechecker_reduce_1);
    alg_class_method(k_typechecker, "ReduceBinary", m_typechecker_reducebinary_1, 1, t_typechecker_reducebinary_1);
    alg_class_method(k_typechecker, "IsTextType", m_typechecker_istexttype_1_string, 1, t_typechecker_istexttype_1_string);
    alg_class_method(k_typechecker, "TypeOfValue", m_typechecker_typeofvalue_1, 1, t_typechecker_typeofvalue_1);
    alg_class_method(k_typechecker, "ClassNameOf", m_typechecker_classnameof_1, 1, t_typechecker_classnameof_1);
    fn_rejects = alg_closure("Rejects", f_rejects, NULL, 0, 1, t_f_rejects);
    fn_candidates = alg_closure("Candidates", f_candidates, NULL, 0, 3, t_f_candidates);
    int32_t rh_1398 = alg_hold_top;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    v_builtinVnames = alg_hold(f_foldedbuiltins(NULL, NULL, 0));
    d_builtinVnames = true;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    v_hider = alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("class Counter;"), alg_char_value(10))), alg_literal("private:"))), alg_char_value(10))), alg_literal("    var Count : Integer := 0;"))), alg_char_value(10))), alg_literal("begin"))), alg_char_value(10))), alg_literal("    procedure Bump();"))), alg_char_value(10))), alg_literal("    begin"))), alg_char_value(10))), alg_literal("        Count := Count + 1;"))), alg_char_value(10))), alg_literal("    end"))), alg_char_value(10))), alg_literal("private:"))), alg_char_value(10))), alg_literal("    procedure Advance();"))), alg_char_value(10))), alg_literal("    begin"))), alg_char_value(10))), alg_literal("    end"))), alg_char_value(10))), alg_literal("end"))), alg_char_value(10)));
    d_hider = true;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
    alg_hold_top = rh_1398;
}
