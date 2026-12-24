/* Generated from Algol-24.  Do not edit. */
#include "TypeChecker.h"
#include "Console.h"
#include "Interpreter.h"
#include "Parser.h"
#include "Scanner.h"
#include "SourceCode.h"
#include "Token.h"
#include "TokenType.h"

static ALG_PER_CARRIER Value or_slots[70];

Value f_foldedbuiltins(Value *cells, Value *args, int32_t count);
Value f_rejects(Value *cells, Value *args, int32_t count);
Value f_candidates(Value *cells, Value *args, int32_t count);
Value k_typelookup;
static const char *t_typelookup_settype_2_string_string[] = { "Symbol : String", "TheType : String" };
static const char *t_typelookup_bind_2_string_string[] = { "Symbol : String", "TheType : String" };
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
static const char *t_typechecker_chaintext_1[] = { "TheExpr : Any" };
static const char *t_typechecker_firstguarded_1[] = { "TheExpr : Any" };
static const char *t_typechecker_warnifturned_3_token[] = { "Op : Token", "Operand : Any", "Other : Any" };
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
    int32_t rh_1416 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_property(alg_property(v_this, "Scopes"), "IsEmpty")))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Types"), "Put", (Value[]){v_symbol, v_thetype}, 2)));
    } else {
        (void)(alg_hold((q_1 = alg_hold((q_0 = alg_hold(alg_property(v_this, "Scopes")), alg_subscript_get(q_0, alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)))))), q_2 = alg_hold(v_symbol), alg_invoke(q_1, "Put", (Value[]){q_2, v_thetype}, 2))));
    }
    alg_hold_top = rh_1416;
    Value ret_0 = alg_nil();
    alg_root_top = rt_base;
    return ret_0;
}

static Value m_typelookup_bind_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_symbol = alg_widen(args[0], "String");
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    Value v_thetype = alg_widen(args[1], "String");
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    int32_t rh_1417 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "SetType", (Value[]){v_symbol, v_thetype}, 2)));
    alg_hold_top = rh_1417;
    if (alg_truthy(alg_hold((or_slots[0] = alg_hold(alg_not_equal(alg_property(v_this, "Inferred"), alg_nil())), !alg_truthy(or_slots[0]) ? or_slots[0] : alg_hold(alg_not(alg_hold(alg_property(alg_property(v_this, "Scopes"), "IsEmpty")))))))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Inferred"), "SetType", (Value[]){v_symbol, alg_literal("")}, 2)));
    }
    alg_hold_top = rh_1417;
    Value ret_1 = alg_nil();
    alg_root_top = rt_base;
    return ret_1;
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
    int32_t rh_1418 = alg_hold_top;
    {
        int32_t rt_1419 = alg_root_top;
        int32_t rh_1420 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1420;
        {
            int32_t rh_1421 = alg_hold_top;
            for (; (alg_hold_top = rh_1421, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_1421, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_0, "Contains", (Value[]){v_symbol}, 1))))) {
                    Value ret_2 = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_1, "Get", (Value[]){v_symbol}, 1)))));
                    alg_root_top = rt_base;
                    return ret_2;
                }
            }
        }
        alg_hold_top = rh_1420;
        alg_root_top = rt_1419;
    }
    alg_hold_top = rh_1418;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Types"), "Contains", (Value[]){v_symbol}, 1)))) {
        Value ret_3 = alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "Types"), "Get", (Value[]){v_symbol}, 1))));
        alg_root_top = rt_base;
        return ret_3;
    }
    alg_hold_top = rh_1418;
    Value ret_4 = alg_literal("");
    alg_root_top = rt_base;
    return ret_4;
    alg_hold_top = rh_1418;
    Value ret_5 = alg_nil();
    alg_root_top = rt_base;
    return ret_5;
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
    int32_t rh_1422 = alg_hold_top;
    {
        int32_t rt_1423 = alg_root_top;
        int32_t rh_1424 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1424;
        {
            int32_t rh_1425 = alg_hold_top;
            for (; (alg_hold_top = rh_1425, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_1425, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_0, "Contains", (Value[]){v_symbol}, 1))))) {
                    Value ret_6 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_6;
                }
            }
        }
        alg_hold_top = rh_1424;
        alg_root_top = rt_1423;
    }
    alg_hold_top = rh_1422;
    Value ret_7 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_7;
    alg_hold_top = rh_1422;
    Value ret_8 = alg_nil();
    alg_root_top = rt_base;
    return ret_8;
}

static Value m_typelookup_beginscope_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1426 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Scopes")), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_hold(alg_map()))}, 1))));
    alg_hold_top = rh_1426;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Generics"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Generics"), "BeginScope", NULL, 0)));
    }
    alg_hold_top = rh_1426;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Inferred"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Inferred"), "BeginScope", NULL, 0)));
    }
    alg_hold_top = rh_1426;
    Value ret_9 = alg_nil();
    alg_root_top = rt_base;
    return ret_9;
}

static Value m_typelookup_endscope_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1427 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Scopes")), alg_invoke(q_0, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_1427;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Generics"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Generics"), "EndScope", NULL, 0)));
    }
    alg_hold_top = rh_1427;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Inferred"), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "Inferred"), "EndScope", NULL, 0)));
    }
    alg_hold_top = rh_1427;
    Value ret_10 = alg_nil();
    alg_root_top = rt_base;
    return ret_10;
}

Value f_foldedbuiltins(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 0);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    int32_t rh_1428 = alg_hold_top;
    Value v_names = alg_nil();
    (void)v_names;
    alg_root(&v_names, 1);
    alg_hold_top = rh_1428;
    (void)((v_names = alg_hold(alg_set())));
    alg_hold_top = rh_1428;
    {
        int32_t rt_1429 = alg_root_top;
        Value loop_11 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("Array")), alg_literal("AssertEqual")), alg_literal("AssertTrue")), alg_literal("Buffer")), alg_literal("ChDir")), alg_literal("Coroutine")), alg_literal("Yield")), alg_literal("Char")), alg_literal("clock")), alg_literal("Collect")), alg_literal("Copy")), alg_literal("Entries")), alg_literal("ErrorLn")), alg_literal("Handoff")), alg_literal("Fail")), alg_literal("Fields")), alg_literal("FileExists")), alg_literal("Foreign")), alg_literal("GetDir")), alg_literal("Halt")), alg_literal("Invoke")), alg_literal("Member")), alg_literal("New")), alg_literal("SetMember")), alg_literal("Length")), alg_literal("List")), alg_literal("Map")), alg_literal("MkDir")), alg_literal("Ord")), alg_literal("ParamCount")), alg_literal("ParamStr")), alg_literal("Pos")), alg_literal("Pred")), alg_literal("RmDir")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Str")), alg_literal("Succ")), alg_literal("TextFile")), alg_literal("ToLower")), alg_literal("ToUpper")), alg_literal("TypeOf")), alg_literal("Val")), alg_literal("Write")), alg_literal("WriteLn"))));
        (void)loop_11;
        alg_root(&loop_11, 1);
        for (int32_t at_11 = 0; alg_iterable_more(loop_11, at_11); at_11++) {
            alg_safe_point();
            int32_t rt_1430 = alg_root_top;
            Value v_name = alg_iterable_at(loop_11, at_11);
            (void)v_name;
            alg_root(&v_name, 1);
            (void)(alg_hold((q_0 = alg_hold(v_names), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_name))}, 1))}, 1))));
            alg_root_top = rt_1430;
        }
        alg_root_top = rt_1429;
    }
    alg_hold_top = rh_1428;
    Value ret_12 = v_names;
    alg_root_top = rt_base;
    return ret_12;
    alg_hold_top = rh_1428;
    Value ret_13 = alg_nil();
    alg_root_top = rt_base;
    return ret_13;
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
    alg_set_property(v_this, "TypeDeclarations", alg_widen(alg_hold(alg_map()), "Map"));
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
    int32_t rh_1431 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(v_this), alg_set_property(q_0, "Lookup", alg_hold(alg_new(k_typelookup, NULL, 0))))));
    alg_hold_top = rh_1431;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Lookup")), alg_set_property(q_1, "Generics", alg_hold(alg_new(k_typelookup, NULL, 0))))));
    alg_hold_top = rh_1431;
    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Lookup")), alg_set_property(q_2, "Inferred", alg_hold(alg_new(k_typelookup, NULL, 0))))));
    alg_hold_top = rh_1431;
    {
        int32_t rt_1432 = alg_root_top;
        Value loop_14 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("List")), alg_literal("Map")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Array"))));
        (void)loop_14;
        alg_root(&loop_14, 1);
        for (int32_t at_14 = 0; alg_iterable_more(loop_14, at_14); at_14++) {
            alg_safe_point();
            int32_t rt_1433 = alg_root_top;
            Value v_kind = alg_iterable_at(loop_14, at_14);
            (void)v_kind;
            alg_root(&v_kind, 1);
            {
                int32_t rh_1434 = alg_hold_top;
                (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_3, "SetType", (Value[]){alg_hold(alg_add(v_kind, alg_literal("::Length"))), alg_literal("Integer")}, 2))));
                alg_hold_top = rh_1434;
                (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_4, "SetType", (Value[]){alg_hold(alg_add(v_kind, alg_literal("::IsEmpty"))), alg_literal("Boolean")}, 2))));
                alg_hold_top = rh_1434;
                (void)(alg_hold((q_5 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_5, "SetType", (Value[]){alg_hold(alg_add(v_kind, alg_literal("::Contains"))), alg_literal("Boolean")}, 2))));
                alg_hold_top = rh_1434;
            }
            alg_root_top = rt_1433;
        }
        alg_root_top = rt_1432;
    }
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("List::IndexOf"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Array::IndexOf"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Map::Keys"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Map::Values"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Set::ToList"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("TextFile::ReadLn"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("TextFile::Eof"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::Text"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::Length"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::IsEmpty"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer::GetInt"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Length"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Pos"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Copy"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Str"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Array"), alg_literal("Array")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("List"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Map"), alg_literal("Map")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Set"), alg_literal("Set")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Stack"), alg_literal("Stack")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Buffer"), alg_literal("Buffer")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("TextFile"), alg_literal("TextFile")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("FileExists"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamCount"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamStr"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Write"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("WriteLn"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("MkDir"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("RmDir"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ChDir"), alg_literal("Nil")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("GetDir"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Entries"), alg_literal("List")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Ord"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Char"), alg_literal("Char")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("clock"), alg_literal("Double")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Copy"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Str"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamStr"), alg_literal("String")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Length"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Pos"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("Ord"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("ParamCount"), alg_literal("Integer")}, 2)));
    alg_hold_top = rh_1431;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "SetType", (Value[]){alg_literal("FileExists"), alg_literal("Boolean")}, 2)));
    alg_hold_top = rh_1431;
    {
        int32_t rt_1435 = alg_root_top;
        Value loop_15 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("Length")), alg_literal("Pos")), alg_literal("Copy")), alg_literal("Str")), alg_literal("Array")), alg_literal("List")), alg_literal("Map")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Buffer")), alg_literal("TextFile")), alg_literal("FileExists")), alg_literal("ParamCount")), alg_literal("ParamStr")), alg_literal("Write")), alg_literal("WriteLn")), alg_literal("Ord")), alg_literal("Val")), alg_literal("Char")), alg_literal("clock")), alg_literal("ToUpper")), alg_literal("ToLower")), alg_literal("MkDir")), alg_literal("RmDir")), alg_literal("ChDir")), alg_literal("GetDir")), alg_literal("Entries"))));
        (void)loop_15;
        alg_root(&loop_15, 1);
        for (int32_t at_15 = 0; alg_iterable_more(loop_15, at_15); at_15++) {
            alg_safe_point();
            int32_t rt_1436 = alg_root_top;
            Value v_name = alg_iterable_at(loop_15, at_15);
            (void)v_name;
            alg_root(&v_name, 1);
            (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "BuiltinTypes")), q_7 = alg_hold(v_name), alg_invoke(q_6, "Put", (Value[]){q_7, alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "GetType", (Value[]){v_name}, 1))}, 2))));
            alg_root_top = rt_1436;
        }
        alg_root_top = rt_1435;
    }
    alg_hold_top = rh_1431;
    {
        int32_t rt_1437 = alg_root_top;
        Value loop_16 = alg_iterable(alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_literal("Any")), alg_literal("Boolean")), alg_literal("Integer")), alg_literal("Double")), alg_literal("String")), alg_literal("Char")), alg_literal("List")), alg_literal("Set")), alg_literal("Stack")), alg_literal("Array")), alg_literal("Map")), alg_literal("TextFile")), alg_literal("Buffer")), alg_literal("Pointer")), alg_literal("Coroutine")), alg_literal("Byte")), alg_literal("Word")), alg_literal("Short"))));
        (void)loop_16;
        alg_root(&loop_16, 1);
        for (int32_t at_16 = 0; alg_iterable_more(loop_16, at_16); at_16++) {
            alg_safe_point();
            int32_t rt_1438 = alg_root_top;
            Value v_name = alg_iterable_at(loop_16, at_16);
            (void)v_name;
            alg_root(&v_name, 1);
            (void)(alg_hold((q_8 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_8, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))));
            alg_root_top = rt_1438;
        }
        alg_root_top = rt_1437;
    }
    alg_hold_top = rh_1431;
    Value ret_17 = alg_nil();
    alg_root_top = rt_base;
    return ret_17;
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
    int32_t rh_1439 = alg_hold_top;
    Value v_at = alg_nil();
    (void)v_at;
    alg_root(&v_at, 1);
    alg_hold_top = rh_1439;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1439;
    (void)((v_at = v_thetype));
    alg_hold_top = rh_1439;
    (void)((v_seen = alg_hold(alg_list())));
    alg_hold_top = rh_1439;
    {
        int32_t rh_1440 = alg_hold_top;
        while ((alg_hold_top = rh_1440, alg_truthy(alg_hold((or_slots[2] = alg_hold((or_slots[1] = alg_hold(alg_not_equal(v_at, alg_literal(""))), !alg_truthy(or_slots[1]) ? or_slots[1] : alg_hold(alg_not_equal(v_at, alg_literal("Any"))))), !alg_truthy(or_slots[2]) ? or_slots[2] : alg_hold(alg_not(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_at}, 1))))))))) {
            alg_safe_point();
            {
                int32_t rh_1441 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_at}, 1)));
                alg_hold_top = rh_1441;
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "PrivateMembers"), "Contains", (Value[]){v_at}, 1)))) {
                    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_invoke(alg_property(v_this, "PrivateMembers"), "Get", (Value[]){v_at}, 1)), alg_invoke(q_0, "Contains", (Value[]){v_member}, 1))))) {
                        Value ret_18 = v_at;
                        alg_root_top = rt_base;
                        return ret_18;
                    }
                }
                alg_hold_top = rh_1441;
                (void)((v_at = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_at}, 1)))))));
                alg_hold_top = rh_1441;
                if (alg_truthy(alg_hold(alg_equal(v_at, alg_literal("nil"))))) {
                    (void)((v_at = alg_literal("")));
                }
                alg_hold_top = rh_1441;
            }
        }
    }
    alg_hold_top = rh_1439;
    Value ret_19 = alg_literal("");
    alg_root_top = rt_base;
    return ret_19;
    alg_hold_top = rh_1439;
    Value ret_20 = alg_nil();
    alg_root_top = rt_base;
    return ret_20;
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
    int32_t rh_1442 = alg_hold_top;
    Value v_thetype = alg_nil();
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    alg_hold_top = rh_1442;
    (void)((v_thetype = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_obj}, 1))));
    alg_hold_top = rh_1442;
    if (alg_truthy(alg_hold((or_slots[4] = (alg_hold((or_slots[3] = alg_hold(alg_equal(v_thetype, alg_literal(""))), alg_truthy(or_slots[3]) ? or_slots[3] : alg_hold(alg_equal(v_thetype, alg_literal("Any")))))), !alg_truthy(or_slots[4]) ? or_slots[4] : alg_is(v_obj, "VariableExpr"))))) {
        {
            int32_t rt_1443 = alg_root_top;
            int32_t rh_1444 = alg_hold_top;
            Value v_deduced = alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_0, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_obj, "Name")), "Lexeme"))))}, 1)));
            (void)v_deduced;
            alg_root(&v_deduced, 1);
            alg_hold_top = rh_1444;
            if (alg_truthy(alg_hold(alg_not_equal(v_deduced, alg_literal(""))))) {
                Value ret_21 = v_deduced;
                alg_root_top = rt_base;
                return ret_21;
            }
            alg_hold_top = rh_1444;
            alg_root_top = rt_1443;
        }
    }
    alg_hold_top = rh_1442;
    Value ret_22 = v_thetype;
    alg_root_top = rt_base;
    return ret_22;
    alg_hold_top = rh_1442;
    Value ret_23 = alg_nil();
    alg_root_top = rt_base;
    return ret_23;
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
    int32_t rh_1445 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1445;
    (void)((v_found = alg_hold(alg_list())));
    alg_hold_top = rh_1445;
    {
        int32_t rt_1446 = alg_root_top;
        Value loop_24 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
        (void)loop_24;
        alg_root(&loop_24, 1);
        for (int32_t at_24 = 0; alg_iterable_more(loop_24, at_24); at_24++) {
            alg_safe_point();
            int32_t rt_1447 = alg_root_top;
            Value v_method = alg_iterable_at(loop_24, at_24);
            (void)v_method;
            alg_root(&v_method, 1);
            if (alg_truthy(alg_hold(alg_property(v_method, "IsProperty")))) {
                (void)(alg_hold((q_0 = alg_hold(v_found), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))))}, 1))));
            }
            alg_root_top = rt_1447;
        }
        alg_root_top = rt_1446;
    }
    alg_hold_top = rh_1445;
    Value ret_25 = v_found;
    alg_root_top = rt_base;
    return ret_25;
    alg_hold_top = rh_1445;
    Value ret_26 = alg_nil();
    alg_root_top = rt_base;
    return ret_26;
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
    int32_t rh_1448 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1448;
    (void)((v_found = alg_hold(alg_list())));
    alg_hold_top = rh_1448;
    {
        int32_t rt_1449 = alg_root_top;
        Value loop_27 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
        (void)loop_27;
        alg_root(&loop_27, 1);
        for (int32_t at_27 = 0; alg_iterable_more(loop_27, at_27); at_27++) {
            alg_safe_point();
            int32_t rt_1450 = alg_root_top;
            Value v_field = alg_iterable_at(loop_27, at_27);
            (void)v_field;
            alg_root(&v_field, 1);
            {
                int32_t rh_1451 = alg_hold_top;
                (void)(alg_hold((q_0 = alg_hold(v_found), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme"))))}, 1))));
                alg_hold_top = rh_1451;
            }
            alg_root_top = rt_1450;
        }
        alg_root_top = rt_1449;
    }
    alg_hold_top = rh_1448;
    {
        int32_t rt_1452 = alg_root_top;
        Value loop_28 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
        (void)loop_28;
        alg_root(&loop_28, 1);
        for (int32_t at_28 = 0; alg_iterable_more(loop_28, at_28); at_28++) {
            alg_safe_point();
            int32_t rt_1453 = alg_root_top;
            Value v_method = alg_iterable_at(loop_28, at_28);
            (void)v_method;
            alg_root(&v_method, 1);
            {
                int32_t rh_1454 = alg_hold_top;
                (void)(alg_hold((q_1 = alg_hold(v_found), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))))}, 1))));
                alg_hold_top = rh_1454;
            }
            alg_root_top = rt_1453;
        }
        alg_root_top = rt_1452;
    }
    alg_hold_top = rh_1448;
    Value ret_29 = v_found;
    alg_root_top = rt_base;
    return ret_29;
    alg_hold_top = rh_1448;
    Value ret_30 = alg_nil();
    alg_root_top = rt_base;
    return ret_30;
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
    int32_t rh_1455 = alg_hold_top;
    Value v_at = alg_nil();
    (void)v_at;
    alg_root(&v_at, 1);
    alg_hold_top = rh_1455;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1455;
    (void)((v_at = v_thetype));
    alg_hold_top = rh_1455;
    (void)((v_seen = alg_hold(alg_list())));
    alg_hold_top = rh_1455;
    {
        int32_t rh_1456 = alg_hold_top;
        while ((alg_hold_top = rh_1456, alg_truthy(alg_hold((or_slots[6] = alg_hold((or_slots[5] = alg_hold(alg_not_equal(v_at, alg_literal(""))), !alg_truthy(or_slots[5]) ? or_slots[5] : alg_hold(alg_not_equal(v_at, alg_literal("Any"))))), !alg_truthy(or_slots[6]) ? or_slots[6] : alg_hold(alg_not(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_at}, 1))))))))) {
            alg_safe_point();
            {
                int32_t rh_1457 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_at}, 1)));
                alg_hold_top = rh_1457;
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Members"), "Contains", (Value[]){v_at}, 1)))) {
                    {
                        int32_t rh_1458 = alg_hold_top;
                        {
                            int32_t rt_1459 = alg_root_top;
                            Value loop_31 = alg_iterable(alg_hold(alg_invoke(alg_property(v_this, "Members"), "Get", (Value[]){v_at}, 1)));
                            (void)loop_31;
                            alg_root(&loop_31, 1);
                            for (int32_t at_31 = 0; alg_iterable_more(loop_31, at_31); at_31++) {
                                alg_safe_point();
                                int32_t rt_1460 = alg_root_top;
                                Value v_each = alg_iterable_at(loop_31, at_31);
                                (void)v_each;
                                alg_root(&v_each, 1);
                                {
                                    int32_t rh_1461 = alg_hold_top;
                                    if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_each))}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_member}, 1))))))) {
                                        Value ret_32 = v_at;
                                        alg_root_top = rt_base;
                                        return ret_32;
                                    }
                                    alg_hold_top = rh_1461;
                                }
                                alg_root_top = rt_1460;
                            }
                            alg_root_top = rt_1459;
                        }
                        alg_hold_top = rh_1458;
                    }
                }
                alg_hold_top = rh_1457;
                (void)((v_at = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_at}, 1)))))));
                alg_hold_top = rh_1457;
                if (alg_truthy(alg_hold(alg_equal(v_at, alg_literal("nil"))))) {
                    (void)((v_at = alg_literal("")));
                }
                alg_hold_top = rh_1457;
            }
        }
    }
    alg_hold_top = rh_1455;
    Value ret_33 = alg_literal("");
    alg_root_top = rt_base;
    return ret_33;
    alg_hold_top = rh_1455;
    Value ret_34 = alg_nil();
    alg_root_top = rt_base;
    return ret_34;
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
    int32_t rh_1462 = alg_hold_top;
    Value v_at = alg_nil();
    (void)v_at;
    alg_root(&v_at, 1);
    alg_hold_top = rh_1462;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1462;
    (void)((v_at = v_thetype));
    alg_hold_top = rh_1462;
    (void)((v_seen = alg_hold(alg_list())));
    alg_hold_top = rh_1462;
    {
        int32_t rh_1463 = alg_hold_top;
        while ((alg_hold_top = rh_1463, alg_truthy(alg_hold((or_slots[8] = alg_hold((or_slots[7] = alg_hold(alg_not_equal(v_at, alg_literal(""))), !alg_truthy(or_slots[7]) ? or_slots[7] : alg_hold(alg_not_equal(v_at, alg_literal("Any"))))), !alg_truthy(or_slots[8]) ? or_slots[8] : alg_hold(alg_not(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_at}, 1))))))))) {
            alg_safe_point();
            {
                int32_t rh_1464 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_at}, 1)));
                alg_hold_top = rh_1464;
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "PropertyMembers"), "Contains", (Value[]){v_at}, 1)))) {
                    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_invoke(alg_property(v_this, "PropertyMembers"), "Get", (Value[]){v_at}, 1)), alg_invoke(q_0, "Contains", (Value[]){v_member}, 1))))) {
                        Value ret_35 = v_at;
                        alg_root_top = rt_base;
                        return ret_35;
                    }
                }
                alg_hold_top = rh_1464;
                (void)((v_at = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_at}, 1)))))));
                alg_hold_top = rh_1464;
                if (alg_truthy(alg_hold(alg_equal(v_at, alg_literal("nil"))))) {
                    (void)((v_at = alg_literal("")));
                }
                alg_hold_top = rh_1464;
            }
        }
    }
    alg_hold_top = rh_1462;
    Value ret_36 = alg_literal("");
    alg_root_top = rt_base;
    return ret_36;
    alg_hold_top = rh_1462;
    Value ret_37 = alg_nil();
    alg_root_top = rt_base;
    return ret_37;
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
    int32_t rh_1465 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_obj}, 1)), alg_literal("VariableExpr"))))) {
        Value ret_38 = alg_literal("");
        alg_root_top = rt_base;
        return ret_38;
    }
    alg_hold_top = rh_1465;
    Value ret_39 = alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), alg_invoke(q_0, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_obj, "Name")), "Lexeme"))))}, 1)));
    alg_root_top = rt_base;
    return ret_39;
    alg_hold_top = rh_1465;
    Value ret_40 = alg_nil();
    alg_root_top = rt_base;
    return ret_40;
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
    int32_t rh_1466 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[9] = alg_hold(alg_equal(v_element, alg_literal(""))), alg_truthy(or_slots[9]) ? or_slots[9] : alg_hold(alg_equal(v_element, alg_literal("Any"))))))) {
        Value ret_41 = alg_nil();
        alg_root_top = rt_base;
        return ret_41;
    }
    alg_hold_top = rh_1466;
    if (alg_truthy(alg_hold((or_slots[10] = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_slots[10]) ? or_slots[10] : alg_hold(alg_equal(v_actual, alg_literal("Any"))))))) {
        Value ret_42 = alg_nil();
        alg_root_top = rt_base;
        return ret_42;
    }
    alg_hold_top = rh_1466;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){v_element, v_actual}, 2)))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Mismatch", (Value[]){v_where, v_element, v_actual}, 3)));
    }
    alg_hold_top = rh_1466;
    Value ret_43 = alg_nil();
    alg_root_top = rt_base;
    return ret_43;
}

static Value m_typechecker_insertedat_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_member = alg_widen(args[0], "String");
    (void)v_member;
    alg_root(&v_member, 1);
    int32_t rh_1467 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1467;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_member}, 1))));
    alg_hold_top = rh_1467;
    if (alg_truthy(alg_hold(alg_equal(v_folded, alg_literal("add"))))) {
        Value ret_44 = alg_int(0);
        alg_root_top = rt_base;
        return ret_44;
    }
    alg_hold_top = rh_1467;
    if (alg_truthy(alg_hold(alg_equal(v_folded, alg_literal("push"))))) {
        Value ret_45 = alg_int(0);
        alg_root_top = rt_base;
        return ret_45;
    }
    alg_hold_top = rh_1467;
    if (alg_truthy(alg_hold(alg_equal(v_folded, alg_literal("put"))))) {
        Value ret_46 = alg_int(1);
        alg_root_top = rt_base;
        return ret_46;
    }
    alg_hold_top = rh_1467;
    Value ret_47 = alg_hold(alg_negate(alg_int(1)));
    alg_root_top = rt_base;
    return ret_47;
    alg_hold_top = rh_1467;
    Value ret_48 = alg_nil();
    alg_root_top = rt_base;
    return ret_48;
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
    int32_t rh_1468 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[11] = alg_hold(alg_equal(v_element, alg_literal(""))), alg_truthy(or_slots[11]) ? or_slots[11] : alg_hold(alg_equal(v_element, alg_literal("Any"))))))) {
        Value ret_49 = alg_nil();
        alg_root_top = rt_base;
        return ret_49;
    }
    alg_hold_top = rh_1468;
    if (alg_truthy(alg_hold(alg_equal(v_initializer, alg_nil())))) {
        Value ret_50 = alg_nil();
        alg_root_top = rt_base;
        return ret_50;
    }
    alg_hold_top = rh_1468;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_initializer}, 1)), alg_literal("CollectionExpr"))))) {
        Value ret_51 = alg_nil();
        alg_root_top = rt_base;
        return ret_51;
    }
    alg_hold_top = rh_1468;
    {
        int32_t rt_1469 = alg_root_top;
        Value loop_52 = alg_iterable(alg_hold(alg_property(v_initializer, "Values")));
        (void)loop_52;
        alg_root(&loop_52, 1);
        for (int32_t at_52 = 0; alg_iterable_more(loop_52, at_52); at_52++) {
            alg_safe_point();
            int32_t rt_1470 = alg_root_top;
            Value v_value = alg_iterable_at(loop_52, at_52);
            (void)v_value;
            alg_root(&v_value, 1);
            (void)(alg_hold((q_0 = alg_hold(v_element), q_1 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_value}, 1)), alg_invoke(v_this, "CheckElement", (Value[]){q_0, q_1, v_where}, 3))));
            alg_root_top = rt_1470;
        }
        alg_root_top = rt_1469;
    }
    alg_hold_top = rh_1468;
    Value ret_53 = alg_nil();
    alg_root_top = rt_base;
    return ret_53;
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
    int32_t rh_1471 = alg_hold_top;
    Value v_thetype = alg_nil();
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    alg_hold_top = rh_1471;
    (void)((v_thetype = alg_hold(alg_invoke(v_this, "TypeOfReceiver", (Value[]){v_obj}, 1))));
    alg_hold_top = rh_1471;
    Value v_owner = alg_hold((q_0 = alg_hold(v_thetype), alg_invoke(v_this, "HiddenBy", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(v_member, "Lexeme"))))}, 2)));
    (void)v_owner;
    alg_root(&v_owner, 1);
    alg_hold_top = rh_1471;
    if (alg_truthy(alg_hold((or_slots[12] = alg_hold(alg_equal(v_owner, alg_literal(""))), alg_truthy(or_slots[12]) ? or_slots[12] : alg_hold((q_1 = alg_hold(v_owner), alg_equal(q_1, alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"))))))))) {
        Value ret_54 = alg_nil();
        alg_root_top = rt_base;
        return ret_54;
    }
    alg_hold_top = rh_1471;
    alg_raise(alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_property(v_member, "Lexeme")))), alg_literal("' is private to "))), alg_add(q_2, v_owner))), alg_char_value(46))));
    alg_hold_top = rh_1471;
    Value ret_55 = alg_nil();
    alg_root_top = rt_base;
    return ret_55;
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
    int32_t rh_1472 = alg_hold_top;
    Value v_parent = alg_nil();
    (void)v_parent;
    alg_root(&v_parent, 1);
    alg_hold_top = rh_1472;
    (void)((v_expected = alg_hold(f_underlyingtype(NULL, (Value[]){v_expected}, 1))));
    alg_hold_top = rh_1472;
    (void)((v_actual = alg_hold(f_underlyingtype(NULL, (Value[]){v_actual}, 1))));
    alg_hold_top = rh_1472;
    if (alg_truthy(alg_hold((or_slots[13] = alg_hold(alg_equal(v_expected, alg_literal(""))), alg_truthy(or_slots[13]) ? or_slots[13] : alg_hold(alg_equal(v_actual, alg_literal(""))))))) {
        Value ret_56 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_56;
    }
    alg_hold_top = rh_1472;
    if (alg_truthy(alg_hold((or_slots[14] = alg_hold(alg_equal(v_expected, alg_literal("Any"))), alg_truthy(or_slots[14]) ? or_slots[14] : alg_hold(alg_equal(v_actual, alg_literal("Any"))))))) {
        Value ret_57 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_57;
    }
    alg_hold_top = rh_1472;
    if (alg_truthy(alg_hold(alg_equal(v_actual, alg_literal("Nil"))))) {
        Value ret_58 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_58;
    }
    alg_hold_top = rh_1472;
    if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){v_expected}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_actual}, 1))))))) {
        Value ret_59 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_59;
    }
    alg_hold_top = rh_1472;
    if (alg_truthy(alg_hold((or_slots[15] = alg_hold(alg_equal(v_expected, alg_literal("Double"))), !alg_truthy(or_slots[15]) ? or_slots[15] : alg_hold(alg_equal(v_actual, alg_literal("Integer"))))))) {
        Value ret_60 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_60;
    }
    alg_hold_top = rh_1472;
    if (alg_truthy(alg_hold((or_slots[16] = alg_hold(alg_equal(v_expected, alg_literal("String"))), !alg_truthy(or_slots[16]) ? or_slots[16] : alg_hold(alg_equal(v_actual, alg_literal("Char"))))))) {
        Value ret_61 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_61;
    }
    alg_hold_top = rh_1472;
    (void)((v_parent = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_1, "Get", (Value[]){v_actual}, 1)))))));
    alg_hold_top = rh_1472;
    {
        int32_t rh_1473 = alg_hold_top;
        while ((alg_hold_top = rh_1473, alg_truthy(alg_hold((or_slots[17] = alg_hold(alg_not_equal(v_parent, alg_literal(""))), !alg_truthy(or_slots[17]) ? or_slots[17] : alg_hold(alg_not_equal(v_parent, alg_literal("nil")))))))) {
            alg_safe_point();
            {
                int32_t rh_1474 = alg_hold_top;
                if (alg_truthy(alg_hold((q_2 = alg_hold(f_foldcase(NULL, (Value[]){v_expected}, 1)), alg_equal(q_2, alg_hold(f_foldcase(NULL, (Value[]){v_parent}, 1))))))) {
                    Value ret_62 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_62;
                }
                alg_hold_top = rh_1474;
                (void)((v_parent = alg_hold(alg_str(alg_hold((q_3 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_3, "Get", (Value[]){v_parent}, 1)))))));
                alg_hold_top = rh_1474;
            }
        }
    }
    alg_hold_top = rh_1472;
    Value ret_63 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_63;
    alg_hold_top = rh_1472;
    Value ret_64 = alg_nil();
    alg_root_top = rt_base;
    return ret_64;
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
    int32_t rh_1475 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1475;
    Value v_message = alg_nil();
    (void)v_message;
    alg_root(&v_message, 1);
    alg_hold_top = rh_1475;
    (void)((v_found = v_actual));
    alg_hold_top = rh_1475;
    if (alg_truthy(alg_hold(alg_equal(v_actual, alg_literal(""))))) {
        (void)((v_found = alg_literal("an untyped expression")));
    }
    alg_hold_top = rh_1475;
    (void)((v_message = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expected "), v_expected)), alg_literal(", found "))), alg_add(q_0, v_found))), alg_char_value(46)))));
    alg_hold_top = rh_1475;
    (void)(alg_hold(alg_invoke(alg_singleton(k_console), "Error", (Value[]){v_where, v_message}, 2)));
    alg_hold_top = rh_1475;
    Value ret_65 = v_message;
    alg_root_top = rt_base;
    return ret_65;
    alg_hold_top = rh_1475;
    Value ret_66 = alg_nil();
    alg_root_top = rt_base;
    return ret_66;
}

static Value m_typechecker_resolve_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_1476 = alg_hold_top;
    {
        int32_t rt_1477 = alg_root_top;
        Value loop_67 = alg_iterable(v_statements);
        (void)loop_67;
        alg_root(&loop_67, 1);
        for (int32_t at_67 = 0; alg_iterable_more(loop_67, at_67); at_67++) {
            alg_safe_point();
            int32_t rt_1478 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_67, at_67);
            (void)v_statement;
            alg_root(&v_statement, 1);
            (void)(alg_hold(alg_invoke(v_this, "MapType", (Value[]){v_statement}, 1)));
            alg_root_top = rt_1478;
        }
        alg_root_top = rt_1477;
    }
    alg_hold_top = rh_1476;
    (void)(alg_set_property(v_this, "VisibleSubprograms", alg_hold(alg_invoke(v_this, "SubprogramsVisibleIn", (Value[]){v_statements}, 1))));
    alg_hold_top = rh_1476;
    {
        int32_t rt_1479 = alg_root_top;
        Value loop_68 = alg_iterable(v_statements);
        (void)loop_68;
        alg_root(&loop_68, 1);
        for (int32_t at_68 = 0; alg_iterable_more(loop_68, at_68); at_68++) {
            alg_safe_point();
            int32_t rt_1480 = alg_root_top;
            Value v_declaring = alg_iterable_at(loop_68, at_68);
            (void)v_declaring;
            alg_root(&v_declaring, 1);
            (void)(alg_hold(alg_invoke(v_this, "MapInferred", (Value[]){v_declaring}, 1)));
            alg_root_top = rt_1480;
        }
        alg_root_top = rt_1479;
    }
    alg_hold_top = rh_1476;
    {
        int32_t rt_1481 = alg_root_top;
        Value loop_69 = alg_iterable(v_statements);
        (void)loop_69;
        alg_root(&loop_69, 1);
        for (int32_t at_69 = 0; alg_iterable_more(loop_69, at_69); at_69++) {
            alg_safe_point();
            int32_t rt_1482 = alg_root_top;
            Value v_thestatement = alg_iterable_at(loop_69, at_69);
            (void)v_thestatement;
            alg_root(&v_thestatement, 1);
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_thestatement}, 1)));
            alg_root_top = rt_1482;
        }
        alg_root_top = rt_1481;
    }
    alg_hold_top = rh_1476;
    Value ret_70 = alg_nil();
    alg_root_top = rt_base;
    return ret_70;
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
    int32_t rh_1483 = alg_hold_top;
    {
        int32_t rt_1484 = alg_root_top;
        Value loop_71 = alg_iterable(v_statements);
        (void)loop_71;
        alg_root(&loop_71, 1);
        for (int32_t at_71 = 0; alg_iterable_more(loop_71, at_71); at_71++) {
            alg_safe_point();
            int32_t rt_1485 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_71, at_71);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            if (alg_truthy(alg_hold((or_slots[18] = alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1)), alg_literal("FunctionStmt"))), !alg_truthy(or_slots[18]) ? or_slots[18] : alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Literal")), alg_nil())))))) {
                if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)), alg_equal(q_0, v_folded))))) {
                    Value ret_72 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_72;
                }
            }
            alg_root_top = rt_1485;
        }
        alg_root_top = rt_1484;
    }
    alg_hold_top = rh_1483;
    Value ret_73 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_73;
    alg_hold_top = rh_1483;
    Value ret_74 = alg_nil();
    alg_root_top = rt_base;
    return ret_74;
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
    int32_t rh_1486 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1486;
    (void)((v_found = alg_hold(alg_set())));
    alg_hold_top = rh_1486;
    {
        int32_t rt_1487 = alg_root_top;
        Value loop_75 = alg_iterable(v_statements);
        (void)loop_75;
        alg_root(&loop_75, 1);
        for (int32_t at_75 = 0; alg_iterable_more(loop_75, at_75); at_75++) {
            alg_safe_point();
            int32_t rt_1488 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_75, at_75);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rt_1489 = alg_root_top;
                int32_t rh_1490 = alg_hold_top;
                Value v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1));
                (void)v_kind;
                alg_root(&v_kind, 1);
                alg_hold_top = rh_1490;
                if (alg_truthy(alg_hold((or_slots[19] = alg_hold(alg_equal(v_kind, alg_literal("FunctionStmt"))), !alg_truthy(or_slots[19]) ? or_slots[19] : alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Literal")), alg_nil())))))) {
                    (void)(alg_hold((q_0 = alg_hold(v_found), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))}, 1))));
                }
                alg_hold_top = rh_1490;
                if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ModuleStmt"))))) {
                    {
                        int32_t rt_1491 = alg_root_top;
                        int32_t rh_1492 = alg_hold_top;
                        Value v_unit = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1));
                        (void)v_unit;
                        alg_root(&v_unit, 1);
                        alg_hold_top = rh_1492;
                        if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "PublicSubprograms"), "Contains", (Value[]){v_unit}, 1)))) {
                            {
                                int32_t rt_1493 = alg_root_top;
                                Value loop_76 = alg_iterable(alg_hold(alg_invoke((alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "PublicSubprograms"), "Get", (Value[]){v_unit}, 1), ALG_KIND_SET, "Set"))), "ToList", NULL, 0)));
                                (void)loop_76;
                                alg_root(&loop_76, 1);
                                for (int32_t at_76 = 0; alg_iterable_more(loop_76, at_76); at_76++) {
                                    alg_safe_point();
                                    int32_t rt_1494 = alg_root_top;
                                    Value v_name = alg_iterable_at(loop_76, at_76);
                                    (void)v_name;
                                    alg_root(&v_name, 1);
                                    (void)(alg_hold((q_1 = alg_hold(v_found), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(v_name))}, 1))));
                                    alg_root_top = rt_1494;
                                }
                                alg_root_top = rt_1493;
                            }
                        }
                        alg_hold_top = rh_1492;
                        alg_root_top = rt_1491;
                    }
                }
                alg_hold_top = rh_1490;
                alg_root_top = rt_1489;
            }
            alg_root_top = rt_1488;
        }
        alg_root_top = rt_1487;
    }
    alg_hold_top = rh_1486;
    Value ret_77 = v_found;
    alg_root_top = rt_base;
    return ret_77;
    alg_hold_top = rh_1486;
    Value ret_78 = alg_nil();
    alg_root_top = rt_base;
    return ret_78;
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
    int32_t rh_1495 = alg_hold_top;
    Value v_hidden = alg_nil();
    (void)v_hidden;
    alg_root(&v_hidden, 1);
    alg_hold_top = rh_1495;
    Value v_shown = alg_nil();
    (void)v_shown;
    alg_root(&v_shown, 1);
    alg_hold_top = rh_1495;
    (void)((v_hidden = alg_hold(alg_set())));
    alg_hold_top = rh_1495;
    {
        int32_t rt_1496 = alg_root_top;
        Value loop_79 = alg_iterable(alg_hold(alg_property(v_thestmt, "PrivateNames")));
        (void)loop_79;
        alg_root(&loop_79, 1);
        for (int32_t at_79 = 0; alg_iterable_more(loop_79, at_79); at_79++) {
            alg_safe_point();
            int32_t rt_1497 = alg_root_top;
            Value v_thename = alg_iterable_at(loop_79, at_79);
            (void)v_thename;
            alg_root(&v_thename, 1);
            (void)(alg_hold((q_0 = alg_hold(v_hidden), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_thename}, 1))}, 1))));
            alg_root_top = rt_1497;
        }
        alg_root_top = rt_1496;
    }
    alg_hold_top = rh_1495;
    (void)((v_shown = alg_hold(alg_map())));
    alg_hold_top = rh_1495;
    {
        int32_t rt_1498 = alg_root_top;
        Value loop_80 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
        (void)loop_80;
        alg_root(&loop_80, 1);
        for (int32_t at_80 = 0; alg_iterable_more(loop_80, at_80); at_80++) {
            alg_safe_point();
            int32_t rt_1499 = alg_root_top;
            Value v_inner = alg_iterable_at(loop_80, at_80);
            (void)v_inner;
            alg_root(&v_inner, 1);
            if (alg_truthy(alg_hold((or_slots[20] = alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_inner}, 1)), alg_literal("VarStmt"))), !alg_truthy(or_slots[20]) ? or_slots[20] : alg_hold(alg_equal(alg_hold(alg_property(v_inner, "TypeName")), alg_literal(""))))))) {
                {
                    int32_t rt_1500 = alg_root_top;
                    int32_t rh_1501 = alg_hold_top;
                    Value v_named = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_inner, "Name")), "Lexeme"))));
                    (void)v_named;
                    alg_root(&v_named, 1);
                    alg_hold_top = rh_1501;
                    Value v_found = alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_1, "GetType", (Value[]){v_named}, 1)));
                    (void)v_found;
                    alg_root(&v_found, 1);
                    alg_hold_top = rh_1501;
                    if (alg_truthy(alg_hold((or_slots[21] = alg_hold(alg_not_equal(v_found, alg_literal(""))), !alg_truthy(or_slots[21]) ? or_slots[21] : alg_hold(alg_not(alg_hold((q_2 = alg_hold(v_hidden), alg_invoke(q_2, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_named}, 1))}, 1))))))))) {
                        (void)(alg_hold(alg_invoke(v_shown, "Put", (Value[]){v_named, v_found}, 2)));
                    }
                    alg_hold_top = rh_1501;
                    alg_root_top = rt_1500;
                }
            }
            alg_root_top = rt_1499;
        }
        alg_root_top = rt_1498;
    }
    alg_hold_top = rh_1495;
    (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "ExportedInferred")), q_4 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1)), alg_invoke(q_3, "Put", (Value[]){q_4, v_shown}, 2))));
    alg_hold_top = rh_1495;
    Value ret_81 = alg_nil();
    alg_root_top = rt_base;
    return ret_81;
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
    int32_t rh_1502 = alg_hold_top;
    Value v_theirs = alg_nil();
    (void)v_theirs;
    alg_root(&v_theirs, 1);
    alg_hold_top = rh_1502;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "ExportedInferred"), "Contains", (Value[]){v_unit}, 1)))))) {
        Value ret_82 = alg_nil();
        alg_root_top = rt_base;
        return ret_82;
    }
    alg_hold_top = rh_1502;
    (void)((v_theirs = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "ExportedInferred"), "Get", (Value[]){v_unit}, 1), ALG_KIND_MAP, "Map"))));
    alg_hold_top = rh_1502;
    {
        int32_t rt_1503 = alg_root_top;
        Value loop_83 = alg_iterable(alg_hold(alg_invoke(v_theirs, "Keys", NULL, 0)));
        (void)loop_83;
        alg_root(&loop_83, 1);
        for (int32_t at_83 = 0; alg_iterable_more(loop_83, at_83); at_83++) {
            alg_safe_point();
            int32_t rt_1504 = alg_root_top;
            Value v_named = alg_iterable_at(loop_83, at_83);
            (void)v_named;
            alg_root(&v_named, 1);
            (void)(alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), q_1 = alg_hold(alg_str(v_named)), alg_invoke(q_0, "SetType", (Value[]){q_1, alg_hold(alg_str(alg_hold(alg_invoke(v_theirs, "Get", (Value[]){v_named}, 1))))}, 2))));
            alg_root_top = rt_1504;
        }
        alg_root_top = rt_1503;
    }
    alg_hold_top = rh_1502;
    Value ret_84 = alg_nil();
    alg_root_top = rt_base;
    return ret_84;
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
    int32_t rh_1505 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1505;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))));
    alg_hold_top = rh_1505;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Subprograms"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_85 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_85;
    }
    alg_hold_top = rh_1505;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "VisibleSubprograms"), "Contains", (Value[]){v_folded}, 1)))) {
        Value ret_86 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_86;
    }
    alg_hold_top = rh_1505;
    if (alg_truthy(alg_hold((or_slots[22] = alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_0, "Contains", (Value[]){v_folded}, 1))), !alg_truthy(or_slots[22]) ? or_slots[22] : alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "TypeDeclarations"), "Contains", (Value[]){v_folded}, 1)))))))) {
        Value ret_87 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_87;
    }
    alg_hold_top = rh_1505;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "InScope", (Value[]){v_name}, 1)))) {
        Value ret_88 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_88;
    }
    alg_hold_top = rh_1505;
    Value ret_89 = alg_bool(true);
    alg_root_top = rt_base;
    return ret_89;
    alg_hold_top = rh_1505;
    Value ret_90 = alg_nil();
    alg_root_top = rt_base;
    return ret_90;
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
    int32_t rh_1506 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1)), alg_literal("VarStmt"))))) {
        Value ret_91 = alg_nil();
        alg_root_top = rt_base;
        return ret_91;
    }
    alg_hold_top = rh_1506;
    if (alg_truthy(alg_hold((or_slots[23] = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())), !alg_truthy(or_slots[23]) ? or_slots[23] : alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal(""))))))) {
        (void)(alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), q_1 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_0, "SetType", (Value[]){q_1, alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1))}, 2))));
    }
    alg_hold_top = rh_1506;
    Value ret_92 = alg_nil();
    alg_root_top = rt_base;
    return ret_92;
}

static Value m_typechecker_maptype_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30, q_31, q_32, q_33, q_34, q_35, q_36, q_37, q_38, q_39, q_40, q_41, q_42, q_43, q_44, q_45, q_46, q_47, q_48, q_49, q_50, q_51, q_52, q_53, q_54, q_55, q_56, q_57, q_58, q_59, q_60, q_61, q_62, q_63, q_64, q_65, q_66, q_67, q_68, q_69;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1507 = alg_hold_top;
    Value v_kind = alg_nil();
    (void)v_kind;
    alg_root(&v_kind, 1);
    alg_hold_top = rh_1507;
    (void)((v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1))));
    alg_hold_top = rh_1507;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ClassStmt"))))) {
        {
            int32_t rh_1508 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "PrivateMembers")), q_1 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_property(v_thestmt, "PrivateMembers"))}, 2))));
            alg_hold_top = rh_1508;
            (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "PropertyMembers")), q_3 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_invoke(v_this, "PropertiesOf", (Value[]){v_thestmt}, 1))}, 2))));
            alg_hold_top = rh_1508;
            (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "Members")), q_5 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_4, "Put", (Value[]){q_5, alg_hold(alg_invoke(v_this, "MembersOf", (Value[]){v_thestmt}, 1))}, 2))));
            alg_hold_top = rh_1508;
            (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Lookup")), q_7 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_6, "SetType", (Value[]){q_7, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
            alg_hold_top = rh_1508;
            (void)(alg_hold((q_8 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_8, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_hold_top = rh_1508;
            (void)(alg_hold((q_9 = alg_hold(alg_property(v_this, "TypeDeclarations")), q_10 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1)), alg_invoke(q_9, "Put", (Value[]){q_10, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 2))));
            alg_hold_top = rh_1508;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Superclass")), alg_nil())))) {
                (void)(alg_hold((q_11 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), q_12 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_11, "Put", (Value[]){q_12, alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Superclass")), "Name")), "Lexeme"))}, 2))));
            }
            alg_hold_top = rh_1508;
            {
                int32_t rt_1509 = alg_root_top;
                Value loop_93 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
                (void)loop_93;
                alg_root(&loop_93, 1);
                for (int32_t at_93 = 0; alg_iterable_more(loop_93, at_93); at_93++) {
                    alg_safe_point();
                    int32_t rt_1510 = alg_root_top;
                    Value v_field = alg_iterable_at(loop_93, at_93);
                    (void)v_field;
                    alg_root(&v_field, 1);
                    {
                        int32_t rh_1511 = alg_hold_top;
                        (void)(alg_hold((q_14 = alg_hold(alg_property(v_this, "Lookup")), q_15 = alg_hold((q_13 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_13, alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme"))))), alg_invoke(q_14, "SetType", (Value[]){q_15, alg_hold(alg_property(v_field, "TypeName"))}, 2))));
                        alg_hold_top = rh_1511;
                        (void)(alg_hold((q_16 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_17 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme")))), alg_invoke(q_16, "SetType", (Value[]){q_17, alg_hold(alg_property(v_field, "Generic"))}, 2))));
                        alg_hold_top = rh_1511;
                    }
                    alg_root_top = rt_1510;
                }
                alg_root_top = rt_1509;
            }
            alg_hold_top = rh_1508;
            {
                int32_t rt_1512 = alg_root_top;
                Value loop_94 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
                (void)loop_94;
                alg_root(&loop_94, 1);
                for (int32_t at_94 = 0; alg_iterable_more(loop_94, at_94); at_94++) {
                    alg_safe_point();
                    int32_t rt_1513 = alg_root_top;
                    Value v_method = alg_iterable_at(loop_94, at_94);
                    (void)v_method;
                    alg_root(&v_method, 1);
                    (void)(alg_hold((q_19 = alg_hold(alg_property(v_this, "Lookup")), q_20 = alg_hold((q_18 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_18, alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))))), alg_invoke(q_19, "SetType", (Value[]){q_20, alg_hold(alg_property(v_method, "ReturnType"))}, 2))));
                    alg_root_top = rt_1513;
                }
                alg_root_top = rt_1512;
            }
            alg_hold_top = rh_1508;
        }
    }
    alg_hold_top = rh_1507;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ObjectStmt"))))) {
        {
            int32_t rh_1514 = alg_hold_top;
            (void)(alg_hold((q_21 = alg_hold(alg_property(v_this, "PrivateMembers")), q_22 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_21, "Put", (Value[]){q_22, alg_hold(alg_property(v_thestmt, "PrivateMembers"))}, 2))));
            alg_hold_top = rh_1514;
            (void)(alg_hold((q_23 = alg_hold(alg_property(v_this, "Members")), q_24 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_23, "Put", (Value[]){q_24, alg_hold(alg_invoke(v_this, "MembersOf", (Value[]){v_thestmt}, 1))}, 2))));
            alg_hold_top = rh_1514;
            (void)(alg_hold((q_25 = alg_hold(alg_property(v_this, "Lookup")), q_26 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_25, "SetType", (Value[]){q_26, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
            alg_hold_top = rh_1514;
            (void)(alg_hold((q_27 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_27, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_hold_top = rh_1514;
            (void)(alg_hold((q_28 = alg_hold(alg_property(v_this, "TypeDeclarations")), q_29 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1)), alg_invoke(q_28, "Put", (Value[]){q_29, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 2))));
            alg_hold_top = rh_1514;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Superclass")), alg_nil())))) {
                (void)(alg_hold((q_30 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), q_31 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_30, "Put", (Value[]){q_31, alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Superclass")), "Name")), "Lexeme"))}, 2))));
            }
            alg_hold_top = rh_1514;
            {
                int32_t rt_1515 = alg_root_top;
                Value loop_95 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
                (void)loop_95;
                alg_root(&loop_95, 1);
                for (int32_t at_95 = 0; alg_iterable_more(loop_95, at_95); at_95++) {
                    alg_safe_point();
                    int32_t rt_1516 = alg_root_top;
                    Value v_thefield = alg_iterable_at(loop_95, at_95);
                    (void)v_thefield;
                    alg_root(&v_thefield, 1);
                    {
                        int32_t rh_1517 = alg_hold_top;
                        (void)(alg_hold((q_33 = alg_hold(alg_property(v_this, "Lookup")), q_34 = alg_hold((q_32 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_32, alg_hold(alg_property(alg_hold(alg_property(v_thefield, "Name")), "Lexeme"))))), alg_invoke(q_33, "SetType", (Value[]){q_34, alg_hold(alg_property(v_thefield, "TypeName"))}, 2))));
                        alg_hold_top = rh_1517;
                        (void)(alg_hold((q_35 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_36 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thefield, "Name")), "Lexeme")))), alg_invoke(q_35, "SetType", (Value[]){q_36, alg_hold(alg_property(v_thefield, "Generic"))}, 2))));
                        alg_hold_top = rh_1517;
                    }
                    alg_root_top = rt_1516;
                }
                alg_root_top = rt_1515;
            }
            alg_hold_top = rh_1514;
            {
                int32_t rt_1518 = alg_root_top;
                Value loop_96 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
                (void)loop_96;
                alg_root(&loop_96, 1);
                for (int32_t at_96 = 0; alg_iterable_more(loop_96, at_96); at_96++) {
                    alg_safe_point();
                    int32_t rt_1519 = alg_root_top;
                    Value v_themethod = alg_iterable_at(loop_96, at_96);
                    (void)v_themethod;
                    alg_root(&v_themethod, 1);
                    (void)(alg_hold((q_38 = alg_hold(alg_property(v_this, "Lookup")), q_39 = alg_hold((q_37 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_37, alg_hold(alg_property(alg_hold(alg_property(v_themethod, "Name")), "Lexeme"))))), alg_invoke(q_38, "SetType", (Value[]){q_39, alg_hold(alg_property(v_themethod, "ReturnType"))}, 2))));
                    alg_root_top = rt_1519;
                }
                alg_root_top = rt_1518;
            }
            alg_hold_top = rh_1514;
        }
    }
    alg_hold_top = rh_1507;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("FunctionStmt"))))) {
        {
            int32_t rt_1520 = alg_root_top;
            int32_t rh_1521 = alg_hold_top;
            Value v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1));
            (void)v_folded;
            alg_root(&v_folded, 1);
            alg_hold_top = rh_1521;
            Value v_signature = alg_hold((q_40 = alg_hold(alg_add(v_folded, alg_char_value(47))), alg_add(q_40, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length")))))));
            (void)v_signature;
            alg_root(&v_signature, 1);
            alg_hold_top = rh_1521;
            {
                int32_t rt_1522 = alg_root_top;
                Value loop_97 = alg_iterable(alg_hold(alg_property(v_thestmt, "ParamTypes")));
                (void)loop_97;
                alg_root(&loop_97, 1);
                for (int32_t at_97 = 0; alg_iterable_more(loop_97, at_97); at_97++) {
                    alg_safe_point();
                    int32_t rt_1523 = alg_root_top;
                    Value v_paramtype = alg_iterable_at(loop_97, at_97);
                    (void)v_paramtype;
                    alg_root(&v_paramtype, 1);
                    (void)((v_signature = alg_hold((q_41 = alg_hold(alg_add(v_signature, alg_char_value(47))), alg_add(q_41, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_paramtype))}, 1)))))));
                    alg_root_top = rt_1523;
                }
                alg_root_top = rt_1522;
            }
            alg_hold_top = rh_1521;
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Signatures"), "Contains", (Value[]){v_signature}, 1)))))) {
                {
                    int32_t rt_1524 = alg_root_top;
                    int32_t rh_1525 = alg_hold_top;
                    (void)(alg_hold(alg_invoke(alg_property(v_this, "Signatures"), "Add", (Value[]){v_signature}, 1)));
                    alg_hold_top = rh_1525;
                    Value v_seen = alg_int(0);
                    (void)v_seen;
                    alg_root(&v_seen, 1);
                    alg_hold_top = rh_1525;
                    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Overloads"), "Contains", (Value[]){v_folded}, 1)))) {
                        (void)((v_seen = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Overloads"), "Get", (Value[]){v_folded}, 1), ALG_KIND_INTEGER, "Integer"))));
                    }
                    alg_hold_top = rh_1525;
                    (void)(alg_hold((q_42 = alg_hold(alg_property(v_this, "Overloads")), q_43 = alg_hold(v_folded), alg_invoke(q_42, "Put", (Value[]){q_43, alg_hold(alg_add(v_seen, alg_int(1)))}, 2))));
                    alg_hold_top = rh_1525;
                    (void)(alg_hold(alg_invoke(v_this, "RecordArity", (Value[]){v_thestmt, v_folded}, 2)));
                    alg_hold_top = rh_1525;
                    alg_root_top = rt_1524;
                }
            }
            alg_hold_top = rh_1521;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Literal")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(alg_property(v_this, "Subprograms"), "Add", (Value[]){v_folded}, 1)));
            }
            alg_hold_top = rh_1521;
            (void)(alg_hold((q_44 = alg_hold(alg_property(v_this, "Lookup")), q_45 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_44, "SetType", (Value[]){q_45, alg_hold(alg_property(v_thestmt, "ReturnType"))}, 2))));
            alg_hold_top = rh_1521;
            (void)(alg_hold((q_46 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_47 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_46, "SetType", (Value[]){q_47, alg_hold(alg_property(v_thestmt, "ReturnGeneric"))}, 2))));
            alg_hold_top = rh_1521;
            alg_root_top = rt_1520;
        }
    }
    alg_hold_top = rh_1507;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SubrangeStmt"))))) {
        (void)(alg_hold((q_48 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_48, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
    }
    alg_hold_top = rh_1507;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("EnumStmt"))))) {
        {
            int32_t rh_1526 = alg_hold_top;
            (void)(alg_hold((q_49 = alg_hold(alg_property(v_this, "Lookup")), q_50 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_49, "SetType", (Value[]){q_50, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
            alg_hold_top = rh_1526;
            (void)(alg_hold((q_51 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_51, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_hold_top = rh_1526;
            (void)(alg_hold((q_52 = alg_hold(alg_property(v_this, "TypeDeclarations")), q_53 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1)), alg_invoke(q_52, "Put", (Value[]){q_53, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 2))));
            alg_hold_top = rh_1526;
            {
                int32_t rt_1527 = alg_root_top;
                Value loop_98 = alg_iterable(alg_hold(alg_property(v_thestmt, "Members")));
                (void)loop_98;
                alg_root(&loop_98, 1);
                for (int32_t at_98 = 0; alg_iterable_more(loop_98, at_98); at_98++) {
                    alg_safe_point();
                    int32_t rt_1528 = alg_root_top;
                    Value v_member = alg_iterable_at(loop_98, at_98);
                    (void)v_member;
                    alg_root(&v_member, 1);
                    {
                        int32_t rh_1529 = alg_hold_top;
                        (void)(alg_hold((q_54 = alg_hold(alg_property(v_this, "Lookup")), q_55 = alg_hold(alg_property(v_member, "Lexeme")), alg_invoke(q_54, "SetType", (Value[]){q_55, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
                        alg_hold_top = rh_1529;
                        (void)(alg_hold((q_57 = alg_hold(alg_property(v_this, "Lookup")), q_58 = alg_hold((q_56 = alg_hold(alg_add(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_literal("::"))), alg_add(q_56, alg_hold(alg_property(v_member, "Lexeme"))))), alg_invoke(q_57, "SetType", (Value[]){q_58, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 2))));
                        alg_hold_top = rh_1529;
                    }
                    alg_root_top = rt_1528;
                }
                alg_root_top = rt_1527;
            }
            alg_hold_top = rh_1526;
        }
    }
    alg_hold_top = rh_1507;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarStmt"))))) {
        {
            int32_t rh_1530 = alg_hold_top;
            (void)(alg_hold((q_59 = alg_hold(alg_property(v_this, "Lookup")), q_60 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_59, "SetType", (Value[]){q_60, alg_hold(alg_property(v_thestmt, "TypeName"))}, 2))));
            alg_hold_top = rh_1530;
            (void)(alg_hold((q_61 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_62 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_61, "SetType", (Value[]){q_62, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
            alg_hold_top = rh_1530;
        }
    }
    alg_hold_top = rh_1507;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarGroupStmt"))))) {
        {
            int32_t rt_1531 = alg_root_top;
            Value loop_99 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
            (void)loop_99;
            alg_root(&loop_99, 1);
            for (int32_t at_99 = 0; alg_iterable_more(loop_99, at_99); at_99++) {
                alg_safe_point();
                int32_t rt_1532 = alg_root_top;
                Value v_thename = alg_iterable_at(loop_99, at_99);
                (void)v_thename;
                alg_root(&v_thename, 1);
                {
                    int32_t rh_1533 = alg_hold_top;
                    (void)(alg_hold((q_63 = alg_hold(alg_property(v_this, "Lookup")), q_64 = alg_hold(alg_property(v_thename, "Lexeme")), alg_invoke(q_63, "SetType", (Value[]){q_64, alg_hold(alg_property(v_thestmt, "TypeName"))}, 2))));
                    alg_hold_top = rh_1533;
                    (void)(alg_hold((q_65 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_66 = alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme")))), alg_invoke(q_65, "SetType", (Value[]){q_66, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
                    alg_hold_top = rh_1533;
                }
                alg_root_top = rt_1532;
            }
            alg_root_top = rt_1531;
        }
    }
    alg_hold_top = rh_1507;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ModuleStmt"))))) {
        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))) {
            {
                int32_t rt_1534 = alg_root_top;
                int32_t rh_1535 = alg_hold_top;
                Value v_hidden = alg_hold(alg_set());
                (void)v_hidden;
                alg_root(&v_hidden, 1);
                alg_hold_top = rh_1535;
                {
                    int32_t rt_1536 = alg_root_top;
                    Value loop_100 = alg_iterable(alg_hold(alg_property(v_thestmt, "PrivateNames")));
                    (void)loop_100;
                    alg_root(&loop_100, 1);
                    for (int32_t at_100 = 0; alg_iterable_more(loop_100, at_100); at_100++) {
                        alg_safe_point();
                        int32_t rt_1537 = alg_root_top;
                        Value v_thename = alg_iterable_at(loop_100, at_100);
                        (void)v_thename;
                        alg_root(&v_thename, 1);
                        (void)(alg_hold((q_67 = alg_hold(v_hidden), alg_invoke(q_67, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_thename}, 1))}, 1))));
                        alg_root_top = rt_1537;
                    }
                    alg_root_top = rt_1536;
                }
                alg_hold_top = rh_1535;
                Value v_shown = alg_hold(alg_set());
                (void)v_shown;
                alg_root(&v_shown, 1);
                alg_hold_top = rh_1535;
                {
                    int32_t rt_1538 = alg_root_top;
                    Value loop_101 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                    (void)loop_101;
                    alg_root(&loop_101, 1);
                    for (int32_t at_101 = 0; alg_iterable_more(loop_101, at_101); at_101++) {
                        alg_safe_point();
                        int32_t rt_1539 = alg_root_top;
                        Value v_inner = alg_iterable_at(loop_101, at_101);
                        (void)v_inner;
                        alg_root(&v_inner, 1);
                        if (alg_truthy(alg_hold((or_slots[24] = alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_inner}, 1)), alg_literal("FunctionStmt"))), !alg_truthy(or_slots[24]) ? or_slots[24] : alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_inner, "Name")), "Literal")), alg_nil())))))) {
                            {
                                int32_t rt_1540 = alg_root_top;
                                int32_t rh_1541 = alg_hold_top;
                                Value v_named = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_inner, "Name")), "Lexeme"))))}, 1));
                                (void)v_named;
                                alg_root(&v_named, 1);
                                alg_hold_top = rh_1541;
                                if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_hidden, "Contains", (Value[]){v_named}, 1)))))) {
                                    (void)(alg_hold(alg_invoke(v_shown, "Add", (Value[]){v_named}, 1)));
                                }
                                alg_hold_top = rh_1541;
                                alg_root_top = rt_1540;
                            }
                        }
                        alg_root_top = rt_1539;
                    }
                    alg_root_top = rt_1538;
                }
                alg_hold_top = rh_1535;
                (void)(alg_hold((q_68 = alg_hold(alg_property(v_this, "PublicSubprograms")), q_69 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1)), alg_invoke(q_68, "Put", (Value[]){q_69, v_shown}, 2))));
                alg_hold_top = rh_1535;
                {
                    int32_t rt_1542 = alg_root_top;
                    Value loop_102 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                    (void)loop_102;
                    alg_root(&loop_102, 1);
                    for (int32_t at_102 = 0; alg_iterable_more(loop_102, at_102); at_102++) {
                        alg_safe_point();
                        int32_t rt_1543 = alg_root_top;
                        Value v_thestatement = alg_iterable_at(loop_102, at_102);
                        (void)v_thestatement;
                        alg_root(&v_thestatement, 1);
                        (void)(alg_hold(alg_invoke(v_this, "MapType", (Value[]){v_thestatement}, 1)));
                        alg_root_top = rt_1543;
                    }
                    alg_root_top = rt_1542;
                }
                alg_hold_top = rh_1535;
                alg_root_top = rt_1534;
            }
        }
    }
    alg_hold_top = rh_1507;
    Value ret_103 = alg_nil();
    alg_root_top = rt_base;
    return ret_103;
}

static Value m_typechecker_check_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30, q_31, q_32, q_33;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1544 = alg_hold_top;
    Value v_kind = alg_nil();
    (void)v_kind;
    alg_root(&v_kind, 1);
    alg_hold_top = rh_1544;
    (void)((v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_thestmt}, 1))));
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarStmt"))))) {
        {
            int32_t rh_1545 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Lookup")), q_1 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_0, "Bind", (Value[]){q_1, alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "TypeName"))))}, 2))));
            alg_hold_top = rh_1545;
            (void)(alg_hold((q_2 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_3 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_2, "SetType", (Value[]){q_3, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
            alg_hold_top = rh_1545;
            if (alg_truthy(alg_hold((or_slots[25] = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())), !alg_truthy(or_slots[25]) ? or_slots[25] : alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal(""))))))) {
                (void)(alg_hold((q_4 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), q_5 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_4, "SetType", (Value[]){q_5, alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1))}, 2))));
            }
            alg_hold_top = rh_1545;
            (void)(alg_hold((q_6 = alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "Generic")))), q_7 = alg_hold(alg_property(v_thestmt, "Initializer")), alg_invoke(v_this, "CheckLiteral", (Value[]){q_6, q_7, alg_hold(alg_property(v_thestmt, "Name"))}, 3))));
            alg_hold_top = rh_1545;
            if (alg_truthy(alg_hold((or_slots[26] = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())), !alg_truthy(or_slots[26]) ? or_slots[26] : alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal(""))))))) {
                {
                    int32_t rt_1546 = alg_root_top;
                    int32_t rh_1547 = alg_hold_top;
                    Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1));
                    (void)v_actual;
                    alg_root(&v_actual, 1);
                    alg_hold_top = rh_1547;
                    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal("Any"))))) {
                        if (alg_truthy(alg_hold((or_slots[28] = alg_hold((or_slots[27] = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_slots[27]) ? or_slots[27] : alg_hold(alg_equal(v_actual, alg_literal("Any"))))), alg_truthy(or_slots[28]) ? or_slots[28] : alg_hold(alg_not(alg_hold((q_8 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Assignable", (Value[]){q_8, v_actual}, 2))))))))) {
                            alg_raise(alg_hold((q_9 = alg_hold(alg_property(v_thestmt, "Name")), q_10 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Mismatch", (Value[]){q_9, q_10, v_actual}, 3))));
                        }
                    }
                    alg_hold_top = rh_1547;
                    (void)(alg_hold(alg_set_property(v_thestmt, "Actual", v_actual)));
                    alg_hold_top = rh_1547;
                    alg_root_top = rt_1546;
                }
            }
            alg_hold_top = rh_1545;
            Value ret_104 = alg_nil();
            alg_root_top = rt_base;
            return ret_104;
            alg_hold_top = rh_1545;
        }
    }
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VarGroupStmt"))))) {
        {
            int32_t rh_1548 = alg_hold_top;
            {
                int32_t rt_1549 = alg_root_top;
                Value loop_105 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                (void)loop_105;
                alg_root(&loop_105, 1);
                for (int32_t at_105 = 0; alg_iterable_more(loop_105, at_105); at_105++) {
                    alg_safe_point();
                    int32_t rt_1550 = alg_root_top;
                    Value v_thename = alg_iterable_at(loop_105, at_105);
                    (void)v_thename;
                    alg_root(&v_thename, 1);
                    {
                        int32_t rh_1551 = alg_hold_top;
                        (void)(alg_hold((q_11 = alg_hold(alg_property(v_this, "Lookup")), q_12 = alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme")))), alg_invoke(q_11, "Bind", (Value[]){q_12, alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "TypeName"))))}, 2))));
                        alg_hold_top = rh_1551;
                        (void)(alg_hold((q_13 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_14 = alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme")))), alg_invoke(q_13, "SetType", (Value[]){q_14, alg_hold(alg_property(v_thestmt, "Generic"))}, 2))));
                        alg_hold_top = rh_1551;
                    }
                    alg_root_top = rt_1550;
                }
                alg_root_top = rt_1549;
            }
            alg_hold_top = rh_1548;
            if (alg_truthy(alg_hold((or_slots[29] = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())), !alg_truthy(or_slots[29]) ? or_slots[29] : alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal(""))))))) {
                {
                    int32_t rt_1552 = alg_root_top;
                    int32_t rh_1553 = alg_hold_top;
                    Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1));
                    (void)v_actual;
                    alg_root(&v_actual, 1);
                    alg_hold_top = rh_1553;
                    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "TypeName")), alg_literal("Any"))))) {
                        if (alg_truthy(alg_hold((or_slots[31] = alg_hold((or_slots[30] = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_slots[30]) ? or_slots[30] : alg_hold(alg_equal(v_actual, alg_literal("Any"))))), alg_truthy(or_slots[31]) ? or_slots[31] : alg_hold(alg_not(alg_hold((q_15 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Assignable", (Value[]){q_15, v_actual}, 2))))))))) {
                            alg_raise(alg_hold((q_16 = alg_hold(alg_subscript_get(alg_hold(alg_property(v_thestmt, "Names")), alg_int(0))), q_17 = alg_hold(alg_property(v_thestmt, "TypeName")), alg_invoke(v_this, "Mismatch", (Value[]){q_16, q_17, v_actual}, 3))));
                        }
                    }
                    alg_hold_top = rh_1553;
                    (void)(alg_hold(alg_set_property(v_thestmt, "Actual", v_actual)));
                    alg_hold_top = rh_1553;
                    alg_root_top = rt_1552;
                }
            }
            alg_hold_top = rh_1548;
            Value ret_106 = alg_nil();
            alg_root_top = rt_base;
            return ret_106;
            alg_hold_top = rh_1548;
        }
    }
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ExpressionStmt"))))) {
        {
            int32_t rh_1554 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Expression"))}, 1)));
            alg_hold_top = rh_1554;
            Value ret_107 = alg_nil();
            alg_root_top = rt_base;
            return ret_107;
            alg_hold_top = rh_1554;
        }
    }
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("BlockStmt"))))) {
        {
            int32_t rh_1555 = alg_hold_top;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1555;
            {
                int32_t rt_1556 = alg_root_top;
                Value loop_108 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                (void)loop_108;
                alg_root(&loop_108, 1);
                for (int32_t at_108 = 0; alg_iterable_more(loop_108, at_108); at_108++) {
                    alg_safe_point();
                    int32_t rt_1557 = alg_root_top;
                    Value v_statement = alg_iterable_at(loop_108, at_108);
                    (void)v_statement;
                    alg_root(&v_statement, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_statement}, 1)));
                    alg_root_top = rt_1557;
                }
                alg_root_top = rt_1556;
            }
            alg_hold_top = rh_1555;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1555;
            Value ret_109 = alg_nil();
            alg_root_top = rt_base;
            return ret_109;
            alg_hold_top = rh_1555;
        }
    }
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("IfStmt"))))) {
        {
            int32_t rh_1558 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Condition"))}, 1)));
            alg_hold_top = rh_1558;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "ThenBranch"))}, 1)));
            alg_hold_top = rh_1558;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "ElseBranch")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "ElseBranch"))}, 1)));
            }
            alg_hold_top = rh_1558;
            Value ret_110 = alg_nil();
            alg_root_top = rt_base;
            return ret_110;
            alg_hold_top = rh_1558;
        }
    }
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ForInStmt"))))) {
        {
            int32_t rt_1559 = alg_root_top;
            int32_t rh_1560 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Iterable"))}, 1)));
            alg_hold_top = rh_1560;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1560;
            Value v_element = alg_literal("");
            (void)v_element;
            alg_root(&v_element, 1);
            alg_hold_top = rh_1560;
            if (alg_truthy(alg_is(alg_hold(alg_property(v_thestmt, "Iterable")), "VariableExpr"))) {
                (void)((v_element = alg_hold((q_18 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), alg_invoke(q_18, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Iterable")), "Name")), "Lexeme"))))}, 1)))));
            }
            alg_hold_top = rh_1560;
            (void)(alg_hold((q_19 = alg_hold(alg_property(v_this, "Lookup")), q_20 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(q_19, "Bind", (Value[]){q_20, v_element}, 2))));
            alg_hold_top = rh_1560;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
            alg_hold_top = rh_1560;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1560;
            Value ret_111 = alg_nil();
            alg_root_top = rt_base;
            return ret_111;
            alg_hold_top = rh_1560;
            alg_root_top = rt_1559;
        }
    }
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("WhileStmt"))))) {
        {
            int32_t rh_1561 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Condition"))}, 1)));
            alg_hold_top = rh_1561;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
            alg_hold_top = rh_1561;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Increment")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Increment"))}, 1)));
            }
            alg_hold_top = rh_1561;
            Value ret_112 = alg_nil();
            alg_root_top = rt_base;
            return ret_112;
            alg_hold_top = rh_1561;
        }
    }
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("LabelStmt"))))) {
        {
            int32_t rh_1562 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "Inner"))}, 1)));
            alg_hold_top = rh_1562;
            Value ret_113 = alg_nil();
            alg_root_top = rt_base;
            return ret_113;
            alg_hold_top = rh_1562;
        }
    }
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ReturnStmt"))))) {
        {
            int32_t rh_1563 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Value")), alg_nil())))) {
                {
                    int32_t rt_1564 = alg_root_top;
                    int32_t rh_1565 = alg_hold_top;
                    Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Value"))}, 1));
                    (void)v_actual;
                    alg_root(&v_actual, 1);
                    alg_hold_top = rh_1565;
                    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){alg_property(v_this, "CurrentReturn"), v_actual}, 2)))))) {
                        alg_raise(alg_hold((q_21 = alg_hold(alg_property(v_thestmt, "Keyword")), q_22 = alg_hold(alg_property(v_this, "CurrentReturn")), alg_invoke(v_this, "Mismatch", (Value[]){q_21, q_22, v_actual}, 3))));
                    }
                    alg_hold_top = rh_1565;
                    if (alg_truthy(alg_hold((or_slots[34] = alg_hold((or_slots[32] = alg_hold(alg_not_equal(alg_property(v_this, "CurrentReturn"), alg_literal(""))), !alg_truthy(or_slots[32]) ? or_slots[32] : alg_hold(alg_not_equal(alg_property(v_this, "CurrentReturn"), alg_literal("Any"))))), !alg_truthy(or_slots[34]) ? or_slots[34] : (alg_hold((or_slots[33] = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_slots[33]) ? or_slots[33] : alg_hold(alg_equal(v_actual, alg_literal("Any")))))))))) {
                        (void)(alg_hold((q_23 = alg_hold(alg_property(v_thestmt, "Keyword")), q_24 = alg_hold(alg_property(v_this, "CurrentReturnName")), alg_invoke(v_this, "WarnUnchecked", (Value[]){q_23, q_24, alg_property(v_this, "CurrentReturn"), alg_literal("answers")}, 4))));
                    }
                    alg_hold_top = rh_1565;
                    alg_root_top = rt_1564;
                }
            }
            alg_hold_top = rh_1563;
            Value ret_114 = alg_nil();
            alg_root_top = rt_base;
            return ret_114;
            alg_hold_top = rh_1563;
        }
    }
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("TryStmt"))))) {
        {
            int32_t rt_1566 = alg_root_top;
            int32_t rh_1567 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "TryBlock"))}, 1)));
            alg_hold_top = rh_1567;
            Value v_keys = alg_hold(alg_invoke(alg_hold(alg_property(v_thestmt, "Handlers")), "Keys", NULL, 0));
            (void)v_keys;
            alg_root(&v_keys, 1);
            alg_hold_top = rh_1567;
            {
                int32_t rt_1568 = alg_root_top;
                Value loop_115 = alg_iterable(v_keys);
                (void)loop_115;
                alg_root(&loop_115, 1);
                for (int32_t at_115 = 0; alg_iterable_more(loop_115, at_115); at_115++) {
                    alg_safe_point();
                    int32_t rt_1569 = alg_root_top;
                    Value v_key = alg_iterable_at(loop_115, at_115);
                    (void)v_key;
                    alg_root(&v_key, 1);
                    {
                        int32_t rt_1570 = alg_root_top;
                        int32_t rh_1571 = alg_hold_top;
                        Value v_arm = alg_hold((q_25 = alg_hold(alg_property(v_thestmt, "Handlers")), alg_invoke(q_25, "Get", (Value[]){v_key}, 1)));
                        (void)v_arm;
                        alg_root(&v_arm, 1);
                        alg_hold_top = rh_1571;
                        (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
                        alg_hold_top = rh_1571;
                        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_arm, "NameToken")), alg_nil())))) {
                            (void)(alg_hold((q_26 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_26, "Bind", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_arm, "NameToken")), "Lexeme")))), alg_literal("")}, 2))));
                        }
                        alg_hold_top = rh_1571;
                        (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_arm, "Body"))}, 1)));
                        alg_hold_top = rh_1571;
                        (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
                        alg_hold_top = rh_1571;
                        alg_root_top = rt_1570;
                    }
                    alg_root_top = rt_1569;
                }
                alg_root_top = rt_1568;
            }
            alg_hold_top = rh_1567;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Ending")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){alg_hold(alg_property(v_thestmt, "Ending"))}, 1)));
            }
            alg_hold_top = rh_1567;
            Value ret_116 = alg_nil();
            alg_root_top = rt_base;
            return ret_116;
            alg_hold_top = rh_1567;
            alg_root_top = rt_1566;
        }
    }
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("BreakStmt"))))) {
        Value ret_117 = alg_nil();
        alg_root_top = rt_base;
        return ret_117;
    }
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ModuleStmt"))))) {
        {
            int32_t rt_1572 = alg_root_top;
            int32_t rh_1573 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))) {
                {
                    int32_t rh_1574 = alg_hold_top;
                    (void)(alg_hold(alg_invoke(v_this, "AdoptInferred", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1))}, 1)));
                    alg_hold_top = rh_1574;
                    Value ret_118 = alg_nil();
                    alg_root_top = rt_base;
                    return ret_118;
                    alg_hold_top = rh_1574;
                }
            }
            alg_hold_top = rh_1573;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1573;
            {
                int32_t rt_1575 = alg_root_top;
                Value loop_119 = alg_iterable(alg_property(v_this, "BuiltinTypes"));
                (void)loop_119;
                alg_root(&loop_119, 1);
                for (int32_t at_119 = 0; alg_iterable_more(loop_119, at_119); at_119++) {
                    alg_safe_point();
                    int32_t rt_1576 = alg_root_top;
                    Value v_name = alg_iterable_at(loop_119, at_119);
                    (void)v_name;
                    alg_root(&v_name, 1);
                    (void)(alg_hold((q_27 = alg_hold(alg_property(v_this, "Lookup")), q_28 = alg_hold(v_name), alg_invoke(q_27, "SetType", (Value[]){q_28, alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "BuiltinTypes"), "Get", (Value[]){v_name}, 1))))}, 2))));
                    alg_root_top = rt_1576;
                }
                alg_root_top = rt_1575;
            }
            alg_hold_top = rh_1573;
            {
                int32_t rt_1577 = alg_root_top;
                Value loop_120 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                (void)loop_120;
                alg_root(&loop_120, 1);
                for (int32_t at_120 = 0; alg_iterable_more(loop_120, at_120); at_120++) {
                    alg_safe_point();
                    int32_t rt_1578 = alg_root_top;
                    Value v_thestatement = alg_iterable_at(loop_120, at_120);
                    (void)v_thestatement;
                    alg_root(&v_thestatement, 1);
                    (void)(alg_hold(alg_invoke(v_this, "MapType", (Value[]){v_thestatement}, 1)));
                    alg_root_top = rt_1578;
                }
                alg_root_top = rt_1577;
            }
            alg_hold_top = rh_1573;
            Value v_enclosingvisible = alg_property(v_this, "VisibleSubprograms");
            (void)v_enclosingvisible;
            alg_root(&v_enclosingvisible, 1);
            alg_hold_top = rh_1573;
            (void)(alg_set_property(v_this, "VisibleSubprograms", alg_hold(alg_invoke(v_this, "SubprogramsVisibleIn", (Value[]){alg_hold(alg_property(v_thestmt, "Statements"))}, 1))));
            alg_hold_top = rh_1573;
            {
                int32_t rt_1579 = alg_root_top;
                Value loop_121 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                (void)loop_121;
                alg_root(&loop_121, 1);
                for (int32_t at_121 = 0; alg_iterable_more(loop_121, at_121); at_121++) {
                    alg_safe_point();
                    int32_t rt_1580 = alg_root_top;
                    Value v_declaring = alg_iterable_at(loop_121, at_121);
                    (void)v_declaring;
                    alg_root(&v_declaring, 1);
                    (void)(alg_hold(alg_invoke(v_this, "MapInferred", (Value[]){v_declaring}, 1)));
                    alg_root_top = rt_1580;
                }
                alg_root_top = rt_1579;
            }
            alg_hold_top = rh_1573;
            {
                int32_t rt_1581 = alg_root_top;
                Value loop_122 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
                (void)loop_122;
                alg_root(&loop_122, 1);
                for (int32_t at_122 = 0; alg_iterable_more(loop_122, at_122); at_122++) {
                    alg_safe_point();
                    int32_t rt_1582 = alg_root_top;
                    Value v_eachstatement = alg_iterable_at(loop_122, at_122);
                    (void)v_eachstatement;
                    alg_root(&v_eachstatement, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_eachstatement}, 1)));
                    alg_root_top = rt_1582;
                }
                alg_root_top = rt_1581;
            }
            alg_hold_top = rh_1573;
            (void)(alg_set_property(v_this, "VisibleSubprograms", v_enclosingvisible));
            alg_hold_top = rh_1573;
            (void)(alg_hold(alg_invoke(v_this, "ClaimInferred", (Value[]){v_thestmt}, 1)));
            alg_hold_top = rh_1573;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1573;
            (void)(alg_hold(alg_invoke(v_this, "AdoptInferred", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))}, 1))}, 1)));
            alg_hold_top = rh_1573;
            Value ret_123 = alg_nil();
            alg_root_top = rt_base;
            return ret_123;
            alg_hold_top = rh_1573;
            alg_root_top = rt_1572;
        }
    }
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("RaiseStmt"))))) {
        {
            int32_t rh_1583 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_thestmt, "Value"))}, 1)));
            alg_hold_top = rh_1583;
            Value ret_124 = alg_nil();
            alg_root_top = rt_base;
            return ret_124;
            alg_hold_top = rh_1583;
        }
    }
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("FunctionStmt"))))) {
        {
            int32_t rh_1584 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "CheckFunction", (Value[]){v_thestmt}, 1)));
            alg_hold_top = rh_1584;
            Value ret_125 = alg_nil();
            alg_root_top = rt_base;
            return ret_125;
            alg_hold_top = rh_1584;
        }
    }
    alg_hold_top = rh_1544;
    if (alg_truthy(alg_hold((or_slots[35] = alg_hold(alg_equal(v_kind, alg_literal("ObjectStmt"))), alg_truthy(or_slots[35]) ? or_slots[35] : alg_hold(alg_equal(v_kind, alg_literal("ClassStmt"))))))) {
        {
            int32_t rt_1585 = alg_root_top;
            int32_t rh_1586 = alg_hold_top;
            Value v_enclosing = alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"));
            (void)v_enclosing;
            alg_root(&v_enclosing, 1);
            alg_hold_top = rh_1586;
            (void)(alg_hold((q_29 = alg_hold(alg_property(v_this, "Lookup")), alg_set_property(q_29, "CurrentClassName", alg_hold(alg_cast_kind(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"), ALG_KIND_STRING, "String"))))));
            alg_hold_top = rh_1586;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
            alg_hold_top = rh_1586;
            {
                int32_t rt_1587 = alg_root_top;
                Value loop_126 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
                (void)loop_126;
                alg_root(&loop_126, 1);
                for (int32_t at_126 = 0; alg_iterable_more(loop_126, at_126); at_126++) {
                    alg_safe_point();
                    int32_t rt_1588 = alg_root_top;
                    Value v_field = alg_iterable_at(loop_126, at_126);
                    (void)v_field;
                    alg_root(&v_field, 1);
                    {
                        int32_t rh_1589 = alg_hold_top;
                        (void)(alg_hold((q_30 = alg_hold(alg_property(v_this, "Lookup")), q_31 = alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme")), alg_invoke(q_30, "SetType", (Value[]){q_31, alg_hold(alg_property(v_field, "TypeName"))}, 2))));
                        alg_hold_top = rh_1589;
                        (void)(alg_hold((q_32 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_33 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme")))), alg_invoke(q_32, "SetType", (Value[]){q_33, alg_hold(alg_property(v_field, "Generic"))}, 2))));
                        alg_hold_top = rh_1589;
                    }
                    alg_root_top = rt_1588;
                }
                alg_root_top = rt_1587;
            }
            alg_hold_top = rh_1586;
            {
                int32_t rt_1590 = alg_root_top;
                Value loop_127 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
                (void)loop_127;
                alg_root(&loop_127, 1);
                for (int32_t at_127 = 0; alg_iterable_more(loop_127, at_127); at_127++) {
                    alg_safe_point();
                    int32_t rt_1591 = alg_root_top;
                    Value v_method = alg_iterable_at(loop_127, at_127);
                    (void)v_method;
                    alg_root(&v_method, 1);
                    (void)(alg_hold(alg_invoke(v_this, "CheckFunction", (Value[]){v_method}, 1)));
                    alg_root_top = rt_1591;
                }
                alg_root_top = rt_1590;
            }
            alg_hold_top = rh_1586;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
            alg_hold_top = rh_1586;
            (void)(alg_hold(alg_set_property(alg_property(v_this, "Lookup"), "CurrentClassName", v_enclosing)));
            alg_hold_top = rh_1586;
            Value ret_128 = alg_nil();
            alg_root_top = rt_base;
            return ret_128;
            alg_hold_top = rh_1586;
            alg_root_top = rt_1585;
        }
    }
    alg_hold_top = rh_1544;
    Value ret_129 = alg_nil();
    alg_root_top = rt_base;
    return ret_129;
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
    int32_t rh_1592 = alg_hold_top;
    Value v_enclosing = alg_nil();
    (void)v_enclosing;
    alg_root(&v_enclosing, 1);
    alg_hold_top = rh_1592;
    Value v_enclosingname = alg_nil();
    (void)v_enclosingname;
    alg_root(&v_enclosingname, 1);
    alg_hold_top = rh_1592;
    (void)((v_enclosing = alg_property(v_this, "CurrentReturn")));
    alg_hold_top = rh_1592;
    (void)((v_enclosingname = alg_property(v_this, "CurrentReturnName")));
    alg_hold_top = rh_1592;
    (void)(alg_set_property(v_this, "CurrentReturn", alg_hold(alg_cast_kind(alg_property(v_thefunction, "ReturnType"), ALG_KIND_STRING, "String"))));
    alg_hold_top = rh_1592;
    (void)(alg_set_property(v_this, "CurrentReturnName", alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thefunction, "Name")), "Lexeme"))))));
    alg_hold_top = rh_1592;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "BeginScope", NULL, 0)));
    alg_hold_top = rh_1592;
    {
        int32_t rt_1593 = alg_root_top;
        int32_t rh_1594 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1594;
        {
            int32_t rh_1595 = alg_hold_top;
            for (; (alg_hold_top = rh_1595, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(alg_hold(alg_property(v_thefunction, "Params")), "Length"))))))); (alg_hold_top = rh_1595, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_1596 = alg_hold_top;
                    (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Lookup")), q_4 = alg_hold(alg_str(alg_hold(alg_property(alg_hold((q_1 = alg_hold(alg_property(v_thefunction, "Params")), alg_subscript_get(q_1, v_i))), "Lexeme")))), alg_invoke(q_3, "Bind", (Value[]){q_4, alg_hold(alg_str(alg_hold((q_2 = alg_hold(alg_property(v_thefunction, "ParamTypes")), alg_subscript_get(q_2, v_i)))))}, 2))));
                    alg_hold_top = rh_1596;
                    if (alg_truthy(alg_hold((q_5 = alg_hold(v_i), alg_less(q_5, alg_hold(alg_property(alg_hold(alg_property(v_thefunction, "ParamGenerics")), "Length"))))))) {
                        (void)(alg_hold((q_8 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), q_9 = alg_hold(alg_str(alg_hold(alg_property(alg_hold((q_6 = alg_hold(alg_property(v_thefunction, "Params")), alg_subscript_get(q_6, v_i))), "Lexeme")))), alg_invoke(q_8, "SetType", (Value[]){q_9, alg_hold(alg_str(alg_hold((q_7 = alg_hold(alg_property(v_thefunction, "ParamGenerics")), alg_subscript_get(q_7, v_i)))))}, 2))));
                    }
                    alg_hold_top = rh_1596;
                }
            }
        }
        alg_hold_top = rh_1594;
        alg_root_top = rt_1593;
    }
    alg_hold_top = rh_1592;
    {
        int32_t rt_1597 = alg_root_top;
        Value loop_130 = alg_iterable(alg_hold(alg_property(v_thefunction, "Body")));
        (void)loop_130;
        alg_root(&loop_130, 1);
        for (int32_t at_130 = 0; alg_iterable_more(loop_130, at_130); at_130++) {
            alg_safe_point();
            int32_t rt_1598 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_130, at_130);
            (void)v_statement;
            alg_root(&v_statement, 1);
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_statement}, 1)), alg_literal("FunctionStmt"))))) {
                (void)(alg_hold((q_10 = alg_hold(alg_property(v_this, "Lookup")), q_11 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_statement, "Name")), "Lexeme")))), alg_invoke(q_10, "Bind", (Value[]){q_11, alg_hold(alg_str(alg_hold(alg_property(v_statement, "ReturnType"))))}, 2))));
            }
            alg_root_top = rt_1598;
        }
        alg_root_top = rt_1597;
    }
    alg_hold_top = rh_1592;
    {
        int32_t rt_1599 = alg_root_top;
        Value loop_131 = alg_iterable(alg_hold(alg_property(v_thefunction, "Body")));
        (void)loop_131;
        alg_root(&loop_131, 1);
        for (int32_t at_131 = 0; alg_iterable_more(loop_131, at_131); at_131++) {
            alg_safe_point();
            int32_t rt_1600 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_131, at_131);
            (void)v_statement;
            alg_root(&v_statement, 1);
            (void)(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_statement}, 1)));
            alg_root_top = rt_1600;
        }
        alg_root_top = rt_1599;
    }
    alg_hold_top = rh_1592;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Lookup"), "EndScope", NULL, 0)));
    alg_hold_top = rh_1592;
    (void)(alg_set_property(v_this, "CurrentReturn", v_enclosing));
    alg_hold_top = rh_1592;
    (void)(alg_set_property(v_this, "CurrentReturnName", v_enclosingname));
    alg_hold_top = rh_1592;
    Value ret_132 = alg_nil();
    alg_root_top = rt_base;
    return ret_132;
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
    int32_t rh_1601 = alg_hold_top;
    Value v_count = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"));
    (void)v_count;
    alg_root(&v_count, 1);
    alg_hold_top = rh_1601;
    Value v_gathers = alg_bool(false);
    (void)v_gathers;
    alg_root(&v_gathers, 1);
    alg_hold_top = rh_1601;
    if (alg_truthy(alg_hold(alg_greater(v_count, alg_int(0))))) {
        (void)((v_gathers = alg_hold((or_slots[36] = alg_hold(alg_equal(alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold((q_0 = alg_hold(alg_property(v_thestmt, "ParamTypes")), alg_subscript_get(q_0, alg_hold(alg_subtract(v_count, alg_int(1))))))}, 1)), alg_literal("List"))), !alg_truthy(or_slots[36]) ? or_slots[36] : alg_hold(alg_not_equal(alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(v_thestmt, "ParamGenerics")), alg_subscript_get(q_1, alg_hold(alg_subtract(v_count, alg_int(1)))))))), alg_literal("")))))));
    }
    alg_hold_top = rh_1601;
    if (alg_truthy(v_gathers)) {
        {
            int32_t rh_1602 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Contains", (Value[]){v_folded}, 1)))))) {
                (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Variadics")), q_3 = alg_hold(v_folded), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_list())}, 2))));
            }
            alg_hold_top = rh_1602;
            (void)(alg_hold((q_4 = alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Get", (Value[]){v_folded}, 1)), alg_invoke(q_4, "Add", (Value[]){alg_hold(alg_subtract(v_count, alg_int(1)))}, 1))));
            alg_hold_top = rh_1602;
            Value ret_133 = alg_nil();
            alg_root_top = rt_base;
            return ret_133;
            alg_hold_top = rh_1602;
        }
    }
    alg_hold_top = rh_1601;
    Value v_key = alg_hold((q_5 = alg_hold(alg_add(v_folded, alg_char_value(47))), alg_add(q_5, alg_hold(alg_str(v_count)))));
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1601;
    Value v_taken = alg_int(0);
    (void)v_taken;
    alg_root(&v_taken, 1);
    alg_hold_top = rh_1601;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Arities"), "Contains", (Value[]){v_key}, 1)))) {
        (void)((v_taken = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Arities"), "Get", (Value[]){v_key}, 1), ALG_KIND_INTEGER, "Integer"))));
    }
    alg_hold_top = rh_1601;
    (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Arities")), q_7 = alg_hold(v_key), alg_invoke(q_6, "Put", (Value[]){q_7, alg_hold(alg_add(v_taken, alg_int(1)))}, 2))));
    alg_hold_top = rh_1601;
    Value ret_134 = alg_nil();
    alg_root_top = rt_base;
    return ret_134;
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
    int32_t rh_1603 = alg_hold_top;
    Value v_total = alg_nil();
    (void)v_total;
    alg_root(&v_total, 1);
    alg_hold_top = rh_1603;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1603;
    (void)((v_total = alg_int(0)));
    alg_hold_top = rh_1603;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(v_folded, alg_char_value(47))), alg_add(q_0, alg_hold(alg_str(v_count)))))));
    alg_hold_top = rh_1603;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Arities"), "Contains", (Value[]){v_key}, 1)))) {
        (void)((v_total = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Arities"), "Get", (Value[]){v_key}, 1), ALG_KIND_INTEGER, "Integer"))));
    }
    alg_hold_top = rh_1603;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Contains", (Value[]){v_folded}, 1)))) {
        {
            int32_t rt_1604 = alg_root_top;
            Value loop_135 = alg_iterable(alg_hold(alg_invoke(alg_property(v_this, "Variadics"), "Get", (Value[]){v_folded}, 1)));
            (void)loop_135;
            alg_root(&loop_135, 1);
            for (int32_t at_135 = 0; alg_iterable_more(loop_135, at_135); at_135++) {
                alg_safe_point();
                int32_t rt_1605 = alg_root_top;
                Value v_fixed = alg_iterable_at(loop_135, at_135);
                (void)v_fixed;
                alg_root(&v_fixed, 1);
                if (alg_truthy(alg_hold((q_1 = alg_hold(v_count), alg_greater_equal(q_1, (alg_cast_kind(v_fixed, ALG_KIND_INTEGER, "Integer"))))))) {
                    (void)((v_total = alg_hold(alg_add(v_total, alg_int(1)))));
                }
                alg_root_top = rt_1605;
            }
            alg_root_top = rt_1604;
        }
    }
    alg_hold_top = rh_1603;
    Value ret_136 = v_total;
    alg_root_top = rt_base;
    return ret_136;
    alg_hold_top = rh_1603;
    Value ret_137 = alg_nil();
    alg_root_top = rt_base;
    return ret_137;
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
    int32_t rh_1606 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1606;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1606;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1606;
    Value v_count = alg_nil();
    (void)v_count;
    alg_root(&v_count, 1);
    alg_hold_top = rh_1606;
    (void)((v_count = alg_hold(alg_cast_kind(alg_property(alg_hold(alg_property(v_theexpr, "Arguments")), "Length"), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1606;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("GetExpr"))))) {
        {
            int32_t rh_1607 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Extension")))), alg_literal(""))))) {
                Value ret_138 = alg_nil();
                alg_root_top = rt_base;
                return ret_138;
            }
            alg_hold_top = rh_1607;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Unit")), alg_literal(""))))) {
                Value ret_139 = alg_nil();
                alg_root_top = rt_base;
                return ret_139;
            }
            alg_hold_top = rh_1607;
            (void)((v_count = alg_hold(alg_add(v_count, alg_int(1)))));
            alg_hold_top = rh_1607;
        }
    } else {
        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("VariableExpr"))))) {
            Value ret_140 = alg_nil();
            alg_root_top = rt_base;
            return ret_140;
        }
    }
    alg_hold_top = rh_1606;
    {
        int32_t rt_1608 = alg_root_top;
        Value loop_141 = alg_iterable(alg_hold(alg_property(v_theexpr, "ArgumentNames")));
        (void)loop_141;
        alg_root(&loop_141, 1);
        for (int32_t at_141 = 0; alg_iterable_more(loop_141, at_141); at_141++) {
            alg_safe_point();
            int32_t rt_1609 = alg_root_top;
            Value v_argumentname = alg_iterable_at(loop_141, at_141);
            (void)v_argumentname;
            alg_root(&v_argumentname, 1);
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(v_argumentname)), alg_literal(""))))) {
                Value ret_142 = alg_nil();
                alg_root_top = rt_base;
                return ret_142;
            }
            alg_root_top = rt_1609;
        }
        alg_root_top = rt_1608;
    }
    alg_hold_top = rh_1606;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_1606;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Overloads"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_143 = alg_nil();
        alg_root_top = rt_base;
        return ret_143;
    }
    alg_hold_top = rh_1606;
    (void)((v_seen = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Overloads"), "Get", (Value[]){v_folded}, 1), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1606;
    if (alg_truthy(alg_hold(alg_less(v_seen, alg_int(2))))) {
        Value ret_144 = alg_nil();
        alg_root_top = rt_base;
        return ret_144;
    }
    alg_hold_top = rh_1606;
    (void)((v_seen = alg_hold(alg_invoke(v_this, "CandidatesFor", (Value[]){v_folded, v_count}, 2))));
    alg_hold_top = rh_1606;
    if (alg_truthy(alg_hold(alg_less(v_seen, alg_int(2))))) {
        Value ret_145 = alg_nil();
        alg_root_top = rt_base;
        return ret_145;
    }
    alg_hold_top = rh_1606;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber")))), alg_char_value(58))), alg_add(q_0, v_folded)))));
    alg_hold_top = rh_1606;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_146 = alg_nil();
        alg_root_top = rt_base;
        return ret_146;
    }
    alg_hold_top = rh_1606;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1606;
    (void)(alg_hold((q_5 = alg_hold(alg_singleton(k_console)), alg_invoke(q_5, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_1, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))))), alg_literal("' selects among "))), alg_add(q_4, alg_hold(alg_str(v_seen))))), alg_literal(" overloads at run time.")))}, 1))));
    alg_hold_top = rh_1606;
    Value ret_147 = alg_nil();
    alg_root_top = rt_base;
    return ret_147;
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
    int32_t rh_1610 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1610;
    Value v_count = alg_nil();
    (void)v_count;
    alg_root(&v_count, 1);
    alg_hold_top = rh_1610;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1610;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("VariableExpr"))))) {
        Value ret_148 = alg_nil();
        alg_root_top = rt_base;
        return ret_148;
    }
    alg_hold_top = rh_1610;
    {
        int32_t rt_1611 = alg_root_top;
        Value loop_149 = alg_iterable(alg_hold(alg_property(v_theexpr, "ArgumentNames")));
        (void)loop_149;
        alg_root(&loop_149, 1);
        for (int32_t at_149 = 0; alg_iterable_more(loop_149, at_149); at_149++) {
            alg_safe_point();
            int32_t rt_1612 = alg_root_top;
            Value v_argumentname = alg_iterable_at(loop_149, at_149);
            (void)v_argumentname;
            alg_root(&v_argumentname, 1);
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(v_argumentname)), alg_literal(""))))) {
                Value ret_150 = alg_nil();
                alg_root_top = rt_base;
                return ret_150;
            }
            alg_root_top = rt_1612;
        }
        alg_root_top = rt_1611;
    }
    alg_hold_top = rh_1610;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_1610;
    if (alg_truthy(alg_hold(alg_invoke((alg_declared(d_builtinVnames, "BUILTIN_NAMES"), v_builtinVnames), "Contains", (Value[]){v_folded}, 1)))) {
        Value ret_151 = alg_nil();
        alg_root_top = rt_base;
        return ret_151;
    }
    alg_hold_top = rh_1610;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Overloads"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_152 = alg_nil();
        alg_root_top = rt_base;
        return ret_152;
    }
    alg_hold_top = rh_1610;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")), alg_literal(""))))) {
        if (alg_truthy(alg_hold(alg_not_equal(alg_hold((q_0 = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")))), alg_invoke(v_this, "DeclaresMember", (Value[]){q_0, v_folded}, 2))), alg_literal(""))))) {
            Value ret_153 = alg_nil();
            alg_root_top = rt_base;
            return ret_153;
        }
    }
    alg_hold_top = rh_1610;
    if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_1, "Contains", (Value[]){v_folded}, 1))))) {
        Value ret_154 = alg_nil();
        alg_root_top = rt_base;
        return ret_154;
    }
    alg_hold_top = rh_1610;
    if (alg_truthy(alg_hold((q_2 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_2, "InScope", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))))) {
        Value ret_155 = alg_nil();
        alg_root_top = rt_base;
        return ret_155;
    }
    alg_hold_top = rh_1610;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "VisibleSubprograms"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_156 = alg_nil();
        alg_root_top = rt_base;
        return ret_156;
    }
    alg_hold_top = rh_1610;
    (void)((v_count = alg_hold(alg_cast_kind(alg_property(alg_hold(alg_property(v_theexpr, "Arguments")), "Length"), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1610;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_invoke(v_this, "CandidatesFor", (Value[]){v_folded, v_count}, 2)), alg_int(0))))) {
        Value ret_157 = alg_nil();
        alg_root_top = rt_base;
        return ret_157;
    }
    alg_hold_top = rh_1610;
    (void)((v_key = alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("arity:"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber")))))), alg_char_value(58))), alg_add(q_3, v_folded)))));
    alg_hold_top = rh_1610;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_158 = alg_nil();
        alg_root_top = rt_base;
        return ret_158;
    }
    alg_hold_top = rh_1610;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1610;
    (void)(alg_hold((q_8 = alg_hold(alg_singleton(k_console)), alg_invoke(q_8, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_7 = alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_4, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_5, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_6, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))))), alg_literal("' is called with "))), alg_add(q_7, alg_hold(alg_str(v_count))))), alg_literal(" argument(s), which no declaration of it takes.")))}, 1))));
    alg_hold_top = rh_1610;
    Value ret_159 = alg_nil();
    alg_root_top = rt_base;
    return ret_159;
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
    int32_t rh_1613 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1613;
    Value v_owner = alg_nil();
    (void)v_owner;
    alg_root(&v_owner, 1);
    alg_hold_top = rh_1613;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1613;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")), alg_literal(""))))) {
        Value ret_160 = alg_nil();
        alg_root_top = rt_base;
        return ret_160;
    }
    alg_hold_top = rh_1613;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("VariableExpr"))))) {
        Value ret_161 = alg_nil();
        alg_root_top = rt_base;
        return ret_161;
    }
    alg_hold_top = rh_1613;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_1613;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_0, "InScope", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1))))) {
        Value ret_162 = alg_nil();
        alg_root_top = rt_base;
        return ret_162;
    }
    alg_hold_top = rh_1613;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "VisibleSubprograms"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_163 = alg_nil();
        alg_root_top = rt_base;
        return ret_163;
    }
    alg_hold_top = rh_1613;
    (void)((v_owner = alg_hold((q_1 = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")))), alg_invoke(v_this, "DeclaresMember", (Value[]){q_1, v_folded}, 2)))));
    alg_hold_top = rh_1613;
    if (alg_truthy(alg_hold(alg_equal(v_owner, alg_literal(""))))) {
        Value ret_164 = alg_nil();
        alg_root_top = rt_base;
        return ret_164;
    }
    alg_hold_top = rh_1613;
    (void)((v_key = alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("member:"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber")))))), alg_char_value(58))), alg_add(q_2, v_folded)))));
    alg_hold_top = rh_1613;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_165 = alg_nil();
        alg_root_top = rt_base;
        return ret_165;
    }
    alg_hold_top = rh_1613;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1613;
    (void)(alg_hold((q_7 = alg_hold(alg_singleton(k_console)), alg_invoke(q_7, "Warn", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_3, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_4, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Paren")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_5, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))))), alg_literal("' is a member of "))), alg_add(q_6, v_owner))), alg_literal(", so the visible subprogram of that name is "))), alg_literal("called instead.")))}, 1))));
    alg_hold_top = rh_1613;
    Value ret_166 = alg_nil();
    alg_root_top = rt_base;
    return ret_166;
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
    int32_t rh_1614 = alg_hold_top;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1614;
    if (alg_truthy(alg_hold(alg_not_equal(v_thetype, alg_literal("Integer"))))) {
        Value ret_167 = alg_nil();
        alg_root_top = rt_base;
        return ret_167;
    }
    alg_hold_top = rh_1614;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(v_op, "LineNumber")))), alg_literal(":bits:"))), alg_add(q_0, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_op, "Lexeme"))))}, 1)))))));
    alg_hold_top = rh_1614;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_168 = alg_nil();
        alg_root_top = rt_base;
        return ret_168;
    }
    alg_hold_top = rh_1614;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1614;
    (void)(alg_hold((q_4 = alg_hold(alg_singleton(k_console)), alg_invoke(q_4, "Warn", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_1, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_op, "File"))))}, 1))), alg_char_value(58))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_property(v_op, "LineNumber"))))))), alg_literal(": an operand of '"))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(v_op, "Lexeme"))))))), alg_literal("' is an Integer, where '&', '|' and '~' "))), alg_literal("are the bitwise operators.")))}, 1))));
    alg_hold_top = rh_1614;
    Value ret_169 = alg_nil();
    alg_root_top = rt_base;
    return ret_169;
}

static Value m_typechecker_chaintext_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1615 = alg_hold_top;
    Value v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_theexpr}, 1));
    (void)v_kind;
    alg_root(&v_kind, 1);
    alg_hold_top = rh_1615;
    if (alg_truthy(alg_hold((or_slots[37] = alg_hold(alg_equal(v_kind, alg_literal("ChainExpr"))), alg_truthy(or_slots[37]) ? or_slots[37] : alg_hold(alg_equal(v_kind, alg_literal("GuardExpr"))))))) {
        Value ret_170 = alg_hold(alg_invoke(v_this, "ChainText", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1));
        alg_root_top = rt_base;
        return ret_170;
    }
    alg_hold_top = rh_1615;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VariableExpr"))))) {
        Value ret_171 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))));
        alg_root_top = rt_base;
        return ret_171;
    }
    alg_hold_top = rh_1615;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ThisExpr"))))) {
        Value ret_172 = alg_literal("this");
        alg_root_top = rt_base;
        return ret_172;
    }
    alg_hold_top = rh_1615;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("GetExpr"))))) {
        {
            int32_t rt_1616 = alg_root_top;
            int32_t rh_1617 = alg_hold_top;
            Value v_dot = alg_char_value(46);
            (void)v_dot;
            alg_root(&v_dot, 1);
            alg_hold_top = rh_1617;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)), alg_literal("GuardExpr"))))) {
                (void)((v_dot = alg_literal(".?")));
            }
            alg_hold_top = rh_1617;
            Value ret_173 = alg_hold((q_1 = alg_hold((q_0 = alg_hold(alg_invoke(v_this, "ChainText", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)), alg_add(q_0, v_dot))), alg_add(q_1, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))));
            alg_root_top = rt_base;
            return ret_173;
            alg_hold_top = rh_1617;
            alg_root_top = rt_1616;
        }
    }
    alg_hold_top = rh_1615;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("CallExpr"))))) {
        {
            int32_t rh_1618 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Arguments")), "Length")), alg_int(0))))) {
                Value ret_174 = alg_hold(alg_add(alg_hold(alg_invoke(v_this, "ChainText", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal(" ()")));
                alg_root_top = rt_base;
                return ret_174;
            }
            alg_hold_top = rh_1618;
            Value ret_175 = alg_hold(alg_add(alg_hold(alg_invoke(v_this, "ChainText", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal(" (...)")));
            alg_root_top = rt_base;
            return ret_175;
            alg_hold_top = rh_1618;
        }
    }
    alg_hold_top = rh_1615;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SubscriptExpr"))))) {
        Value ret_176 = alg_hold(alg_add(alg_hold(alg_invoke(v_this, "ChainText", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)), alg_literal("[...]")));
        alg_root_top = rt_base;
        return ret_176;
    }
    alg_hold_top = rh_1615;
    Value ret_177 = alg_literal("(...)");
    alg_root_top = rt_base;
    return ret_177;
    alg_hold_top = rh_1615;
    Value ret_178 = alg_nil();
    alg_root_top = rt_base;
    return ret_178;
}

static Value m_typechecker_firstguarded_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1619 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1619;
    Value v_each = v_theexpr;
    (void)v_each;
    alg_root(&v_each, 1);
    alg_hold_top = rh_1619;
    {
        int32_t rh_1620 = alg_hold_top;
        while ((alg_hold_top = rh_1620, alg_truthy(alg_hold(alg_not_equal(v_each, alg_nil()))))) {
            alg_safe_point();
            {
                int32_t rt_1621 = alg_root_top;
                int32_t rh_1622 = alg_hold_top;
                Value v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_each}, 1));
                (void)v_kind;
                alg_root(&v_kind, 1);
                alg_hold_top = rh_1622;
                if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("GuardExpr"))))) {
                    {
                        int32_t rh_1623 = alg_hold_top;
                        (void)((v_found = alg_hold(alg_property(v_each, "Expression"))));
                        alg_hold_top = rh_1623;
                        (void)((v_each = alg_hold(alg_property(v_each, "Expression"))));
                        alg_hold_top = rh_1623;
                    }
                } else {
                    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ChainExpr"))))) {
                        (void)((v_each = alg_hold(alg_property(v_each, "Expression"))));
                    } else {
                        if (alg_truthy(alg_hold((or_slots[38] = alg_hold(alg_equal(v_kind, alg_literal("GetExpr"))), alg_truthy(or_slots[38]) ? or_slots[38] : alg_hold(alg_equal(v_kind, alg_literal("SubscriptExpr"))))))) {
                            (void)((v_each = alg_hold(alg_property(v_each, "Obj"))));
                        } else {
                            if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("CallExpr"))))) {
                                (void)((v_each = alg_hold(alg_property(v_each, "Callee"))));
                            } else {
                                (void)((v_each = alg_nil()));
                            }
                        }
                    }
                }
                alg_hold_top = rh_1622;
                alg_root_top = rt_1621;
            }
        }
    }
    alg_hold_top = rh_1619;
    Value ret_179 = v_found;
    alg_root_top = rt_base;
    return ret_179;
    alg_hold_top = rh_1619;
    Value ret_180 = alg_nil();
    alg_root_top = rt_base;
    return ret_180;
}

static Value m_typechecker_warnifturned_3_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_op = alg_widen(args[0], "Token");
    (void)v_op;
    alg_root(&v_op, 1);
    Value v_operand = args[1];
    (void)v_operand;
    alg_root(&v_operand, 1);
    Value v_other = args[2];
    (void)v_other;
    alg_root(&v_other, 1);
    int32_t rh_1624 = alg_hold_top;
    Value v_chain = v_operand;
    (void)v_chain;
    alg_root(&v_chain, 1);
    alg_hold_top = rh_1624;
    {
        int32_t rh_1625 = alg_hold_top;
        while ((alg_hold_top = rh_1625, alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_chain}, 1)), alg_literal("GroupingExpr")))))) {
            alg_safe_point();
            (void)((v_chain = alg_hold(alg_property(v_chain, "Expression"))));
        }
    }
    alg_hold_top = rh_1624;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_chain}, 1)), alg_literal("ChainExpr"))))) {
        Value ret_181 = alg_nil();
        alg_root_top = rt_base;
        return ret_181;
    }
    alg_hold_top = rh_1624;
    if (alg_truthy(alg_hold((or_slots[40] = alg_hold((or_slots[39] = alg_hold(alg_not_equal(v_other, alg_nil())), !alg_truthy(or_slots[39]) ? or_slots[39] : alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_other}, 1)), alg_literal("LiteralExpr"))))), !alg_truthy(or_slots[40]) ? or_slots[40] : alg_hold(alg_equal(alg_hold(alg_property(v_other, "Value")), alg_nil())))))) {
        Value ret_182 = alg_nil();
        alg_root_top = rt_base;
        return ret_182;
    }
    alg_hold_top = rh_1624;
    Value v_key = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(v_op, "LineNumber")))), alg_literal(":turned:"))), alg_add(q_0, alg_hold(alg_invoke(v_this, "ChainText", (Value[]){v_chain}, 1)))));
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1624;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_183 = alg_nil();
        alg_root_top = rt_base;
        return ret_183;
    }
    alg_hold_top = rh_1624;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1624;
    Value v_answers = alg_literal("true");
    (void)v_answers;
    alg_root(&v_answers, 1);
    alg_hold_top = rh_1624;
    if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(v_op, "TypeOfToken")), alg_equal(q_1, e_tokentype_tokenVequal))))) {
        (void)((v_answers = alg_literal("false")));
    }
    alg_hold_top = rh_1624;
    (void)(alg_hold((q_8 = alg_hold(alg_singleton(k_console)), alg_invoke(q_8, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_7 = alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_2, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_op, "File"))))}, 1))), alg_char_value(58))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(v_op, "LineNumber"))))))), alg_literal(": '"))), alg_add(q_4, alg_hold(alg_invoke(v_this, "ChainText", (Value[]){v_chain}, 1))))), alg_literal("' is nil where "))), alg_add(q_5, alg_hold(alg_invoke(v_this, "ChainText", (Value[]){alg_hold(alg_invoke(v_this, "FirstGuarded", (Value[]){v_chain}, 1))}, 1))))), alg_literal(" is nil, so '"))), alg_add(q_6, alg_hold(alg_str(alg_hold(alg_property(v_op, "Lexeme"))))))), alg_literal("' answers "))), alg_add(q_7, v_answers))), alg_literal(" there.")))}, 1))));
    alg_hold_top = rh_1624;
    Value ret_184 = alg_nil();
    alg_root_top = rt_base;
    return ret_184;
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
    int32_t rh_1626 = alg_hold_top;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1626;
    if (alg_truthy(alg_hold(alg_equal(v_named, alg_literal(""))))) {
        Value ret_185 = alg_nil();
        alg_root_top = rt_base;
        return ret_185;
    }
    alg_hold_top = rh_1626;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(v_where, "LineNumber")))), alg_literal(":unchecked:"))), alg_add(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_named}, 1)))))));
    alg_hold_top = rh_1626;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_186 = alg_nil();
        alg_root_top = rt_base;
        return ret_186;
    }
    alg_hold_top = rh_1626;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1626;
    (void)(alg_hold((q_6 = alg_hold(alg_singleton(k_console)), alg_invoke(q_6, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_1, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_where, "File"))))}, 1))), alg_char_value(58))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_property(v_where, "LineNumber"))))))), alg_literal(": '"))), alg_add(q_3, v_named))), alg_literal("' "))), alg_add(q_4, v_said))), alg_char_value(32))), alg_add(q_5, v_declared))), alg_literal(", so an untyped expression here is not checked against it.")))}, 1))));
    alg_hold_top = rh_1626;
    Value ret_187 = alg_nil();
    alg_root_top = rt_base;
    return ret_187;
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
    int32_t rh_1627 = alg_hold_top;
    Value v_declaring = alg_nil();
    (void)v_declaring;
    alg_root(&v_declaring, 1);
    alg_hold_top = rh_1627;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1627;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Extension")))), alg_literal(""))))) {
        Value ret_188 = alg_nil();
        alg_root_top = rt_base;
        return ret_188;
    }
    alg_hold_top = rh_1627;
    (void)((v_declaring = alg_hold((q_0 = alg_hold(v_owner), alg_invoke(v_this, "DeclaresMember", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 2)))));
    alg_hold_top = rh_1627;
    if (alg_truthy(alg_hold(alg_equal(v_declaring, alg_literal(""))))) {
        Value ret_189 = alg_nil();
        alg_root_top = rt_base;
        return ret_189;
    }
    alg_hold_top = rh_1627;
    (void)((v_key = alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "LineNumber")))), alg_literal(":member:"))), alg_add(q_1, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)))))));
    alg_hold_top = rh_1627;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_190 = alg_nil();
        alg_root_top = rt_base;
        return ret_190;
    }
    alg_hold_top = rh_1627;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_1627;
    (void)(alg_hold((q_6 = alg_hold(alg_singleton(k_console)), alg_invoke(q_6, "Warn", (Value[]){alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_2, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "File"))))}, 1))), alg_char_value(58))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "LineNumber"))))))), alg_literal(": '"))), alg_add(q_4, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))))), alg_literal("' is a member of "))), alg_add(q_5, v_declaring))), alg_literal(", so the extension of that name is not reached.")))}, 1))));
    alg_hold_top = rh_1627;
    Value ret_191 = alg_nil();
    alg_root_top = rt_base;
    return ret_191;
}

static Value m_typechecker_reduce_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30, q_31, q_32, q_33, q_34, q_35, q_36, q_37, q_38, q_39, q_40;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1628 = alg_hold_top;
    Value v_kind = alg_nil();
    (void)v_kind;
    alg_root(&v_kind, 1);
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_theexpr, alg_nil())))) {
        Value ret_192 = alg_literal("");
        alg_root_top = rt_base;
        return ret_192;
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Cast")), alg_literal(""))))) {
        Value ret_193 = alg_hold(alg_cast_kind(alg_property(v_theexpr, "Cast"), ALG_KIND_STRING, "String"));
        alg_root_top = rt_base;
        return ret_193;
    }
    alg_hold_top = rh_1628;
    (void)((v_kind = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_theexpr}, 1))));
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("LiteralExpr"))))) {
        Value ret_194 = alg_hold(alg_invoke(v_this, "TypeOfValue", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
        alg_root_top = rt_base;
        return ret_194;
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("GroupingExpr"))))) {
        Value ret_195 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1));
        alg_root_top = rt_base;
        return ret_195;
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold((or_slots[41] = alg_hold(alg_equal(v_kind, alg_literal("GuardExpr"))), alg_truthy(or_slots[41]) ? or_slots[41] : alg_hold(alg_equal(v_kind, alg_literal("ChainExpr"))))))) {
        Value ret_196 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1));
        alg_root_top = rt_base;
        return ret_196;
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("VariableExpr"))))) {
        {
            int32_t rt_1629 = alg_root_top;
            int32_t rh_1630 = alg_hold_top;
            Value v_written = alg_hold((q_0 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_0, "GetType", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1)));
            (void)v_written;
            alg_root(&v_written, 1);
            alg_hold_top = rh_1630;
            if (alg_truthy(alg_hold((or_slots[42] = alg_hold(alg_not_equal(v_written, alg_literal(""))), !alg_truthy(or_slots[42]) ? or_slots[42] : alg_hold(alg_invoke(v_this, "UnreachableSubprogram", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)))))) {
                {
                    int32_t rt_1631 = alg_root_top;
                    int32_t rh_1632 = alg_hold_top;
                    Value v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1));
                    (void)v_folded;
                    alg_root(&v_folded, 1);
                    alg_hold_top = rh_1632;
                    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "TypeDeclarations"), "Contains", (Value[]){v_folded}, 1)))) {
                        (void)((v_written = alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "TypeDeclarations"), "Get", (Value[]){v_folded}, 1))))));
                    } else {
                        (void)((v_written = alg_literal("")));
                    }
                    alg_hold_top = rh_1632;
                    alg_root_top = rt_1631;
                }
            }
            alg_hold_top = rh_1630;
            if (alg_truthy(alg_hold(alg_not_equal(v_written, alg_literal(""))))) {
                Value ret_197 = v_written;
                alg_root_top = rt_base;
                return ret_197;
            }
            alg_hold_top = rh_1630;
            if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_1, "InScope", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1))))) {
                Value ret_198 = alg_hold((q_2 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_2, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)));
                alg_root_top = rt_base;
                return ret_198;
            }
            alg_hold_top = rh_1630;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName")), alg_literal(""))))) {
                {
                    int32_t rt_1633 = alg_root_top;
                    int32_t rh_1634 = alg_hold_top;
                    Value v_owner = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"))));
                    (void)v_owner;
                    alg_root(&v_owner, 1);
                    alg_hold_top = rh_1634;
                    {
                        int32_t rh_1635 = alg_hold_top;
                        while ((alg_hold_top = rh_1635, alg_truthy(alg_hold(alg_not_equal(v_owner, alg_literal("")))))) {
                            alg_safe_point();
                            {
                                int32_t rt_1636 = alg_root_top;
                                int32_t rh_1637 = alg_hold_top;
                                Value v_asfield = alg_hold((q_4 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_4, "GetType", (Value[]){alg_hold((q_3 = alg_hold(alg_add(v_owner, alg_literal("::"))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))))}, 1)));
                                (void)v_asfield;
                                alg_root(&v_asfield, 1);
                                alg_hold_top = rh_1637;
                                if (alg_truthy(alg_hold(alg_not_equal(v_asfield, alg_literal(""))))) {
                                    Value ret_199 = v_asfield;
                                    alg_root_top = rt_base;
                                    return ret_199;
                                }
                                alg_hold_top = rh_1637;
                                if (alg_truthy(alg_hold(alg_not(alg_hold((q_5 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_5, "Contains", (Value[]){v_owner}, 1))))))) {
                                    (void)((v_owner = alg_literal("")));
                                } else {
                                    (void)((v_owner = alg_hold(alg_str(alg_hold((q_6 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Parents")), alg_invoke(q_6, "Get", (Value[]){v_owner}, 1)))))));
                                }
                                alg_hold_top = rh_1637;
                                alg_root_top = rt_1636;
                            }
                        }
                    }
                    alg_hold_top = rh_1634;
                    alg_root_top = rt_1633;
                }
            }
            alg_hold_top = rh_1630;
            Value ret_200 = alg_hold((q_7 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Inferred")), alg_invoke(q_7, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)));
            alg_root_top = rt_base;
            return ret_200;
            alg_hold_top = rh_1630;
            alg_root_top = rt_1629;
        }
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("UnaryExpr"))))) {
        {
            int32_t rh_1638 = alg_hold_top;
            if (alg_truthy(alg_hold((q_8 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_8, e_tokentype_tokenVnot))))) {
                {
                    int32_t rh_1639 = alg_hold_top;
                    (void)(alg_hold((q_9 = alg_hold(alg_property(v_theexpr, "Op")), alg_invoke(v_this, "WarnIfTurned", (Value[]){q_9, alg_hold(alg_property(v_theexpr, "Right")), alg_nil()}, 3))));
                    alg_hold_top = rh_1639;
                    (void)(alg_hold((q_10 = alg_hold(alg_property(v_theexpr, "Op")), alg_invoke(v_this, "WarnIfBitwiseMeant", (Value[]){q_10, alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))}, 2))));
                    alg_hold_top = rh_1639;
                    Value ret_201 = alg_literal("Boolean");
                    alg_root_top = rt_base;
                    return ret_201;
                    alg_hold_top = rh_1639;
                }
            }
            alg_hold_top = rh_1638;
            Value ret_202 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1));
            alg_root_top = rt_base;
            return ret_202;
            alg_hold_top = rh_1638;
        }
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("IsExpr"))))) {
        {
            int32_t rh_1640 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
            alg_hold_top = rh_1640;
            if (alg_truthy(alg_hold(alg_not(alg_hold((q_11 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "DeclaredTypes")), alg_invoke(q_11, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "TypeName")), "Lexeme"))}, 1))}, 1))}, 1))))))) {
                {
                    int32_t rt_1641 = alg_root_top;
                    int32_t rh_1642 = alg_hold_top;
                    Value v_message = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Unknown type '"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "TypeName")), "Lexeme")))))), alg_literal("'.")));
                    (void)v_message;
                    alg_root(&v_message, 1);
                    alg_hold_top = rh_1642;
                    (void)(alg_hold((q_12 = alg_hold(alg_singleton(k_console)), q_13 = alg_hold(alg_property(v_theexpr, "TypeName")), alg_invoke(q_12, "Error", (Value[]){q_13, v_message}, 2))));
                    alg_hold_top = rh_1642;
                    alg_raise(v_message);
                    alg_hold_top = rh_1642;
                    alg_root_top = rt_1641;
                }
            }
            alg_hold_top = rh_1640;
            Value ret_203 = alg_literal("Boolean");
            alg_root_top = rt_base;
            return ret_203;
            alg_hold_top = rh_1640;
        }
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("BinaryExpr"))))) {
        Value ret_204 = alg_hold(alg_invoke(v_this, "ReduceBinary", (Value[]){v_theexpr}, 1));
        alg_root_top = rt_base;
        return ret_204;
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("LogicalExpr"))))) {
        {
            int32_t rt_1643 = alg_root_top;
            int32_t rh_1644 = alg_hold_top;
            Value v_side = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1));
            (void)v_side;
            alg_root(&v_side, 1);
            alg_hold_top = rh_1644;
            (void)(alg_hold((q_14 = alg_hold(alg_property(v_theexpr, "Op")), alg_invoke(v_this, "WarnIfBitwiseMeant", (Value[]){q_14, v_side}, 2))));
            alg_hold_top = rh_1644;
            (void)(alg_hold((q_15 = alg_hold(alg_property(v_theexpr, "Op")), alg_invoke(v_this, "WarnIfBitwiseMeant", (Value[]){q_15, alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))}, 2))));
            alg_hold_top = rh_1644;
            Value ret_205 = v_side;
            alg_root_top = rt_base;
            return ret_205;
            alg_hold_top = rh_1644;
            alg_root_top = rt_1643;
        }
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("AssignExpr"))))) {
        {
            int32_t rt_1645 = alg_root_top;
            int32_t rh_1646 = alg_hold_top;
            Value v_declared = alg_hold((q_16 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_16, "GetType", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1)));
            (void)v_declared;
            alg_root(&v_declared, 1);
            alg_hold_top = rh_1646;
            Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
            (void)v_actual;
            alg_root(&v_actual, 1);
            alg_hold_top = rh_1646;
            if (alg_truthy(alg_hold((or_slots[43] = alg_hold(alg_not_equal(v_declared, alg_literal(""))), !alg_truthy(or_slots[43]) ? or_slots[43] : alg_hold(alg_not_equal(v_declared, alg_literal("Any"))))))) {
                if (alg_truthy(alg_hold((or_slots[45] = alg_hold((or_slots[44] = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_slots[44]) ? or_slots[44] : alg_hold(alg_equal(v_actual, alg_literal("Any"))))), alg_truthy(or_slots[45]) ? or_slots[45] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){v_declared, v_actual}, 2)))))))) {
                    alg_raise(alg_hold((q_17 = alg_hold(alg_property(v_theexpr, "Name")), q_18 = alg_hold(v_declared), alg_invoke(v_this, "Mismatch", (Value[]){q_17, q_18, v_actual}, 3))));
                }
            }
            alg_hold_top = rh_1646;
            (void)(alg_hold(alg_set_property(v_theexpr, "Declared", v_declared)));
            alg_hold_top = rh_1646;
            (void)(alg_hold(alg_set_property(v_theexpr, "Actual", v_actual)));
            alg_hold_top = rh_1646;
            Value ret_206 = v_declared;
            alg_root_top = rt_base;
            return ret_206;
            alg_hold_top = rh_1646;
            alg_root_top = rt_1645;
        }
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("CallExpr"))))) {
        {
            int32_t rt_1647 = alg_root_top;
            int32_t rh_1648 = alg_hold_top;
            Value v_argtypes = alg_hold(alg_list());
            (void)v_argtypes;
            alg_root(&v_argtypes, 1);
            alg_hold_top = rh_1648;
            {
                int32_t rt_1649 = alg_root_top;
                Value loop_207 = alg_iterable(alg_hold(alg_property(v_theexpr, "Arguments")));
                (void)loop_207;
                alg_root(&loop_207, 1);
                for (int32_t at_207 = 0; alg_iterable_more(loop_207, at_207); at_207++) {
                    alg_safe_point();
                    int32_t rt_1650 = alg_root_top;
                    Value v_argument = alg_iterable_at(loop_207, at_207);
                    (void)v_argument;
                    alg_root(&v_argument, 1);
                    (void)(alg_hold((q_19 = alg_hold(v_argtypes), alg_invoke(q_19, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_argument}, 1))}, 1))));
                    alg_root_top = rt_1650;
                }
                alg_root_top = rt_1649;
            }
            alg_hold_top = rh_1648;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfDynamic", (Value[]){v_theexpr}, 1)));
            alg_hold_top = rh_1648;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfNoArity", (Value[]){v_theexpr}, 1)));
            alg_hold_top = rh_1648;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfMemberPassedOver", (Value[]){v_theexpr}, 1)));
            alg_hold_top = rh_1648;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)), alg_literal("GetExpr"))))) {
                {
                    int32_t rt_1651 = alg_root_top;
                    int32_t rh_1652 = alg_hold_top;
                    Value v_at = alg_hold(alg_invoke(v_this, "InsertedAt", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1));
                    (void)v_at;
                    alg_root(&v_at, 1);
                    alg_hold_top = rh_1652;
                    if (alg_truthy(alg_hold((or_slots[46] = alg_hold(alg_greater_equal(v_at, alg_int(0))), !alg_truthy(or_slots[46]) ? or_slots[46] : alg_hold((q_20 = alg_hold(v_at), alg_less(q_20, alg_hold(alg_property(v_argtypes, "Length"))))))))) {
                        (void)(alg_hold((q_21 = alg_hold(alg_invoke(v_this, "ElementOf", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Obj"))}, 1)), q_22 = alg_hold(alg_str(alg_hold(alg_subscript_get(v_argtypes, v_at)))), alg_invoke(v_this, "CheckElement", (Value[]){q_21, q_22, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name"))}, 3))));
                    }
                    alg_hold_top = rh_1652;
                    alg_root_top = rt_1651;
                }
            }
            alg_hold_top = rh_1648;
            Value ret_208 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1));
            alg_root_top = rt_base;
            return ret_208;
            alg_hold_top = rh_1648;
            alg_root_top = rt_1647;
        }
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("GetExpr"))))) {
        {
            int32_t rt_1653 = alg_root_top;
            int32_t rh_1654 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal("System"))))) {
                {
                    int32_t rh_1655 = alg_hold_top;
                    if (alg_truthy(alg_hold((q_23 = alg_hold(alg_property(v_this, "BuiltinTypes")), alg_invoke(q_23, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1))))) {
                        Value ret_209 = alg_hold(alg_str(alg_hold((q_24 = alg_hold(alg_property(v_this, "BuiltinTypes")), alg_invoke(q_24, "Get", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)))));
                        alg_root_top = rt_base;
                        return ret_209;
                    }
                    alg_hold_top = rh_1655;
                    Value ret_210 = alg_literal("");
                    alg_root_top = rt_base;
                    return ret_210;
                    alg_hold_top = rh_1655;
                }
            }
            alg_hold_top = rh_1654;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal(""))))) {
                Value ret_211 = alg_hold((q_25 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_25, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1)));
                alg_root_top = rt_base;
                return ret_211;
            }
            alg_hold_top = rh_1654;
            (void)(alg_hold((q_26 = alg_hold(alg_property(v_theexpr, "Obj")), alg_invoke(v_this, "CheckVisibility", (Value[]){q_26, alg_hold(alg_property(v_theexpr, "Name"))}, 2))));
            alg_hold_top = rh_1654;
            Value v_owner = alg_hold(alg_invoke(v_this, "TypeOfReceiver", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
            (void)v_owner;
            alg_root(&v_owner, 1);
            alg_hold_top = rh_1654;
            if (alg_truthy(alg_hold((or_slots[47] = alg_hold(alg_equal(v_owner, alg_literal(""))), alg_truthy(or_slots[47]) ? or_slots[47] : alg_hold(alg_equal(v_owner, alg_literal("Any"))))))) {
                Value ret_212 = alg_literal("");
                alg_root_top = rt_base;
                return ret_212;
            }
            alg_hold_top = rh_1654;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfShadowed", (Value[]){v_theexpr, v_owner}, 2)));
            alg_hold_top = rh_1654;
            Value ret_213 = alg_hold((q_28 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_28, "GetType", (Value[]){alg_hold((q_27 = alg_hold(alg_add(v_owner, alg_literal("::"))), alg_add(q_27, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))}, 1)));
            alg_root_top = rt_base;
            return ret_213;
            alg_hold_top = rh_1654;
            alg_root_top = rt_1653;
        }
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SetExpr"))))) {
        {
            int32_t rt_1656 = alg_root_top;
            int32_t rh_1657 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal(""))))) {
                Value ret_214 = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
                alg_root_top = rt_base;
                return ret_214;
            }
            alg_hold_top = rh_1657;
            (void)(alg_hold((q_29 = alg_hold(alg_property(v_theexpr, "Obj")), alg_invoke(v_this, "CheckVisibility", (Value[]){q_29, alg_hold(alg_property(v_theexpr, "Name"))}, 2))));
            alg_hold_top = rh_1657;
            Value v_owner = alg_hold(alg_invoke(v_this, "TypeOfReceiver", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
            (void)v_owner;
            alg_root(&v_owner, 1);
            alg_hold_top = rh_1657;
            Value v_actual = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
            (void)v_actual;
            alg_root(&v_actual, 1);
            alg_hold_top = rh_1657;
            if (alg_truthy(alg_hold((or_slots[48] = alg_hold(alg_equal(v_owner, alg_literal(""))), !alg_truthy(or_slots[48]) ? or_slots[48] : alg_is(alg_hold(alg_property(v_theexpr, "Obj")), "ThisExpr"))))) {
                (void)((v_owner = alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Lookup"), "CurrentClassName"))))));
            }
            alg_hold_top = rh_1657;
            if (alg_truthy(alg_hold((or_slots[49] = alg_hold(alg_not_equal(v_owner, alg_literal(""))), !alg_truthy(or_slots[49]) ? or_slots[49] : alg_hold(alg_not_equal(v_owner, alg_literal("Any"))))))) {
                {
                    int32_t rt_1658 = alg_root_top;
                    int32_t rh_1659 = alg_hold_top;
                    Value v_declaring = alg_hold((q_30 = alg_hold(v_owner), alg_invoke(v_this, "DeclaresProperty", (Value[]){q_30, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 2)));
                    (void)v_declaring;
                    alg_root(&v_declaring, 1);
                    alg_hold_top = rh_1659;
                    if (alg_truthy(alg_hold(alg_not_equal(v_declaring, alg_literal(""))))) {
                        alg_raise(alg_hold(alg_add(alg_hold((q_31 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))), alg_literal("' is a property of "))), alg_add(q_31, v_declaring))), alg_literal(" and cannot be assigned."))));
                    }
                    alg_hold_top = rh_1659;
                    Value v_declared = alg_hold((q_33 = alg_hold(alg_property(v_this, "Lookup")), alg_invoke(q_33, "GetType", (Value[]){alg_hold((q_32 = alg_hold(alg_add(v_owner, alg_literal("::"))), alg_add(q_32, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))}, 1)));
                    (void)v_declared;
                    alg_root(&v_declared, 1);
                    alg_hold_top = rh_1659;
                    if (alg_truthy(alg_hold((or_slots[51] = alg_hold((or_slots[50] = alg_hold(alg_not_equal(v_declared, alg_literal(""))), !alg_truthy(or_slots[50]) ? or_slots[50] : alg_hold(alg_not_equal(v_declared, alg_literal("Any"))))), !alg_truthy(or_slots[51]) ? or_slots[51] : alg_hold(alg_not_equal(v_actual, alg_literal(""))))))) {
                        if (alg_truthy(alg_hold((or_slots[52] = alg_hold(alg_equal(v_actual, alg_literal("Any"))), alg_truthy(or_slots[52]) ? or_slots[52] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Assignable", (Value[]){v_declared, v_actual}, 2)))))))) {
                            alg_raise(alg_hold((q_34 = alg_hold(alg_property(v_theexpr, "Name")), q_35 = alg_hold(v_declared), alg_invoke(v_this, "Mismatch", (Value[]){q_34, q_35, v_actual}, 3))));
                        }
                    }
                    alg_hold_top = rh_1659;
                    if (alg_truthy(alg_hold((or_slots[55] = alg_hold((or_slots[53] = alg_hold(alg_not_equal(v_declared, alg_literal(""))), !alg_truthy(or_slots[53]) ? or_slots[53] : alg_hold(alg_not_equal(v_declared, alg_literal("Any"))))), !alg_truthy(or_slots[55]) ? or_slots[55] : (alg_hold((or_slots[54] = alg_hold(alg_equal(v_actual, alg_literal(""))), alg_truthy(or_slots[54]) ? or_slots[54] : alg_hold(alg_equal(v_actual, alg_literal("Any")))))))))) {
                        (void)(alg_hold((q_36 = alg_hold(alg_property(v_theexpr, "Name")), q_37 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))), alg_invoke(v_this, "WarnUnchecked", (Value[]){q_36, q_37, v_declared, alg_literal("is declared")}, 4))));
                    }
                    alg_hold_top = rh_1659;
                    (void)(alg_hold(alg_set_property(v_theexpr, "Declared", v_declared)));
                    alg_hold_top = rh_1659;
                    (void)(alg_hold(alg_set_property(v_theexpr, "Actual", v_actual)));
                    alg_hold_top = rh_1659;
                    alg_root_top = rt_1658;
                }
            }
            alg_hold_top = rh_1657;
            Value ret_215 = v_actual;
            alg_root_top = rt_base;
            return ret_215;
            alg_hold_top = rh_1657;
            alg_root_top = rt_1656;
        }
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("ThisExpr"))))) {
        Value ret_216 = alg_literal("");
        alg_root_top = rt_base;
        return ret_216;
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("CollectionExpr"))))) {
        {
            int32_t rh_1660 = alg_hold_top;
            {
                int32_t rt_1661 = alg_root_top;
                Value loop_217 = alg_iterable(alg_hold(alg_property(v_theexpr, "Values")));
                (void)loop_217;
                alg_root(&loop_217, 1);
                for (int32_t at_217 = 0; alg_iterable_more(loop_217, at_217); at_217++) {
                    alg_safe_point();
                    int32_t rt_1662 = alg_root_top;
                    Value v_thevalue = alg_iterable_at(loop_217, at_217);
                    (void)v_thevalue;
                    alg_root(&v_thevalue, 1);
                    (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){v_thevalue}, 1)));
                    alg_root_top = rt_1662;
                }
                alg_root_top = rt_1661;
            }
            alg_hold_top = rh_1660;
            if (alg_truthy(alg_hold(alg_property(v_theexpr, "IsMap")))) {
                Value ret_218 = alg_literal("Map");
                alg_root_top = rt_base;
                return ret_218;
            }
            alg_hold_top = rh_1660;
            Value ret_219 = alg_literal("List");
            alg_root_top = rt_base;
            return ret_219;
            alg_hold_top = rh_1660;
        }
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SubscriptExpr"))))) {
        {
            int32_t rt_1663 = alg_root_top;
            int32_t rh_1664 = alg_hold_top;
            Value v_owner = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
            (void)v_owner;
            alg_root(&v_owner, 1);
            alg_hold_top = rh_1664;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1)));
            alg_hold_top = rh_1664;
            if (alg_truthy(alg_hold(alg_invoke(v_this, "IsTextType", (Value[]){v_owner}, 1)))) {
                Value ret_220 = alg_literal("Char");
                alg_root_top = rt_base;
                return ret_220;
            }
            alg_hold_top = rh_1664;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)), alg_literal("VariableExpr"))))) {
                Value ret_221 = alg_hold((q_38 = alg_hold(alg_property(alg_property(v_this, "Lookup"), "Generics")), alg_invoke(q_38, "GetType", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Obj")), "Name")), "Lexeme"))))}, 1)));
                alg_root_top = rt_base;
                return ret_221;
            }
            alg_hold_top = rh_1664;
            Value ret_222 = alg_literal("");
            alg_root_top = rt_base;
            return ret_222;
            alg_hold_top = rh_1664;
            alg_root_top = rt_1663;
        }
    }
    alg_hold_top = rh_1628;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("SetSubscriptExpr"))))) {
        {
            int32_t rt_1665 = alg_root_top;
            int32_t rh_1666 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
            alg_hold_top = rh_1666;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1)));
            alg_hold_top = rh_1666;
            Value v_stored = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
            (void)v_stored;
            alg_root(&v_stored, 1);
            alg_hold_top = rh_1666;
            (void)(alg_hold((q_39 = alg_hold(alg_invoke(v_this, "ElementOf", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)), q_40 = alg_hold(v_stored), alg_invoke(v_this, "CheckElement", (Value[]){q_39, q_40, alg_hold(alg_property(v_theexpr, "Bracket"))}, 3))));
            alg_hold_top = rh_1666;
            Value ret_223 = v_stored;
            alg_root_top = rt_base;
            return ret_223;
            alg_hold_top = rh_1666;
            alg_root_top = rt_1665;
        }
    }
    alg_hold_top = rh_1628;
    Value ret_224 = alg_literal("");
    alg_root_top = rt_base;
    return ret_224;
    alg_hold_top = rh_1628;
    Value ret_225 = alg_nil();
    alg_root_top = rt_base;
    return ret_225;
}

static Value m_typechecker_reducebinary_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1667 = alg_hold_top;
    Value v_left = alg_nil();
    (void)v_left;
    alg_root(&v_left, 1);
    alg_hold_top = rh_1667;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_1667;
    Value v_op = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken"));
    (void)v_op;
    alg_root(&v_op, 1);
    alg_hold_top = rh_1667;
    if (alg_truthy(alg_hold((or_slots[60] = alg_hold((or_slots[59] = alg_hold((or_slots[58] = alg_hold((or_slots[57] = alg_hold((or_slots[56] = alg_hold(alg_equal(v_op, e_tokentype_tokenVgreater)), alg_truthy(or_slots[56]) ? or_slots[56] : alg_hold(alg_equal(v_op, e_tokentype_tokenVgreaterVequal)))), alg_truthy(or_slots[57]) ? or_slots[57] : alg_hold(alg_equal(v_op, e_tokentype_tokenVless)))), alg_truthy(or_slots[58]) ? or_slots[58] : alg_hold(alg_equal(v_op, e_tokentype_tokenVlessVequal)))), alg_truthy(or_slots[59]) ? or_slots[59] : alg_hold(alg_equal(v_op, e_tokentype_tokenVequal)))), alg_truthy(or_slots[60]) ? or_slots[60] : alg_hold(alg_equal(v_op, e_tokentype_tokenVnotVequal)))))) {
        {
            int32_t rh_1668 = alg_hold_top;
            if (alg_truthy(alg_hold((or_slots[61] = alg_hold(alg_equal(v_op, e_tokentype_tokenVequal)), alg_truthy(or_slots[61]) ? or_slots[61] : alg_hold(alg_equal(v_op, e_tokentype_tokenVnotVequal)))))) {
                {
                    int32_t rh_1669 = alg_hold_top;
                    (void)(alg_hold((q_0 = alg_hold(alg_property(v_theexpr, "Op")), q_1 = alg_hold(alg_property(v_theexpr, "Left")), alg_invoke(v_this, "WarnIfTurned", (Value[]){q_0, q_1, alg_hold(alg_property(v_theexpr, "Right"))}, 3))));
                    alg_hold_top = rh_1669;
                    (void)(alg_hold((q_2 = alg_hold(alg_property(v_theexpr, "Op")), q_3 = alg_hold(alg_property(v_theexpr, "Right")), alg_invoke(v_this, "WarnIfTurned", (Value[]){q_2, q_3, alg_hold(alg_property(v_theexpr, "Left"))}, 3))));
                    alg_hold_top = rh_1669;
                }
            }
            alg_hold_top = rh_1668;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1)));
            alg_hold_top = rh_1668;
            (void)(alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1)));
            alg_hold_top = rh_1668;
            Value ret_226 = alg_literal("Boolean");
            alg_root_top = rt_base;
            return ret_226;
            alg_hold_top = rh_1668;
        }
    }
    alg_hold_top = rh_1667;
    (void)((v_left = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1))));
    alg_hold_top = rh_1667;
    (void)((v_right = alg_hold(alg_invoke(v_this, "Reduce", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))));
    alg_hold_top = rh_1667;
    if (alg_truthy(alg_hold((or_slots[64] = alg_hold((or_slots[63] = alg_hold((or_slots[62] = alg_hold(alg_equal(v_left, alg_literal(""))), alg_truthy(or_slots[62]) ? or_slots[62] : alg_hold(alg_equal(v_right, alg_literal(""))))), alg_truthy(or_slots[63]) ? or_slots[63] : alg_hold(alg_equal(v_left, alg_literal("Any"))))), alg_truthy(or_slots[64]) ? or_slots[64] : alg_hold(alg_equal(v_right, alg_literal("Any"))))))) {
        Value ret_227 = alg_literal("");
        alg_root_top = rt_base;
        return ret_227;
    }
    alg_hold_top = rh_1667;
    if (alg_truthy(alg_hold(alg_equal(v_op, e_tokentype_tokenVin)))) {
        Value ret_228 = alg_literal("Boolean");
        alg_root_top = rt_base;
        return ret_228;
    }
    alg_hold_top = rh_1667;
    if (alg_truthy(alg_hold((or_slots[66] = alg_hold(alg_equal(v_op, e_tokentype_tokenVplus)), !alg_truthy(or_slots[66]) ? or_slots[66] : (alg_hold((or_slots[65] = alg_hold(alg_invoke(v_this, "IsTextType", (Value[]){v_left}, 1)), alg_truthy(or_slots[65]) ? or_slots[65] : alg_hold(alg_invoke(v_this, "IsTextType", (Value[]){v_right}, 1))))))))) {
        Value ret_229 = alg_literal("String");
        alg_root_top = rt_base;
        return ret_229;
    }
    alg_hold_top = rh_1667;
    if (alg_truthy(alg_hold(alg_equal(v_op, e_tokentype_tokenVslash)))) {
        Value ret_230 = alg_literal("Double");
        alg_root_top = rt_base;
        return ret_230;
    }
    alg_hold_top = rh_1667;
    if (alg_truthy(alg_hold((or_slots[67] = alg_hold(alg_equal(v_op, e_tokentype_tokenVdiv)), alg_truthy(or_slots[67]) ? or_slots[67] : alg_hold(alg_equal(v_op, e_tokentype_tokenVmod)))))) {
        Value ret_231 = alg_literal("Integer");
        alg_root_top = rt_base;
        return ret_231;
    }
    alg_hold_top = rh_1667;
    if (alg_truthy(alg_hold((or_slots[68] = alg_hold(alg_equal(v_left, alg_literal("Double"))), alg_truthy(or_slots[68]) ? or_slots[68] : alg_hold(alg_equal(v_right, alg_literal("Double"))))))) {
        Value ret_232 = alg_literal("Double");
        alg_root_top = rt_base;
        return ret_232;
    }
    alg_hold_top = rh_1667;
    if (alg_truthy(alg_hold(alg_equal(v_left, v_right)))) {
        Value ret_233 = v_left;
        alg_root_top = rt_base;
        return ret_233;
    }
    alg_hold_top = rh_1667;
    Value ret_234 = alg_literal("");
    alg_root_top = rt_base;
    return ret_234;
    alg_hold_top = rh_1667;
    Value ret_235 = alg_nil();
    alg_root_top = rt_base;
    return ret_235;
}

static Value m_typechecker_istexttype_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thetype = alg_widen(args[0], "String");
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    int32_t rh_1670 = alg_hold_top;
    Value ret_236 = alg_hold((or_slots[69] = alg_hold(alg_equal(v_thetype, alg_literal("String"))), alg_truthy(or_slots[69]) ? or_slots[69] : alg_hold(alg_equal(v_thetype, alg_literal("Char")))));
    alg_root_top = rt_base;
    return ret_236;
    alg_hold_top = rh_1670;
    Value ret_237 = alg_nil();
    alg_root_top = rt_base;
    return ret_237;
}

static Value m_typechecker_typeofvalue_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_1671 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_value, alg_nil())))) {
        Value ret_238 = alg_literal("Nil");
        alg_root_top = rt_base;
        return ret_238;
    }
    alg_hold_top = rh_1671;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_BOOLEAN))) {
        Value ret_239 = alg_literal("Boolean");
        alg_root_top = rt_base;
        return ret_239;
    }
    alg_hold_top = rh_1671;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_INTEGER))) {
        Value ret_240 = alg_literal("Integer");
        alg_root_top = rt_base;
        return ret_240;
    }
    alg_hold_top = rh_1671;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_DOUBLE))) {
        Value ret_241 = alg_literal("Double");
        alg_root_top = rt_base;
        return ret_241;
    }
    alg_hold_top = rh_1671;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_CHAR))) {
        Value ret_242 = alg_literal("Char");
        alg_root_top = rt_base;
        return ret_242;
    }
    alg_hold_top = rh_1671;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_STRING))) {
        Value ret_243 = alg_literal("String");
        alg_root_top = rt_base;
        return ret_243;
    }
    alg_hold_top = rh_1671;
    Value ret_244 = alg_hold(alg_invoke(v_this, "ClassNameOf", (Value[]){v_value}, 1));
    alg_root_top = rt_base;
    return ret_244;
    alg_hold_top = rh_1671;
    Value ret_245 = alg_nil();
    alg_root_top = rt_base;
    return ret_245;
}

static Value m_typechecker_classnameof_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_obj = args[0];
    (void)v_obj;
    alg_root(&v_obj, 1);
    int32_t rh_1672 = alg_hold_top;
    {
        AlgFrame frame_246;
        alg_push_frame(&frame_246);
        if (ALG_SETJMP(frame_246.jump) == 0) {
            {
                int32_t rh_1673 = alg_hold_top;
                volatile Value ret_247 = alg_hold(alg_cast_kind(alg_property(v_obj, "ClassName"), ALG_KIND_STRING, "String"));
                alg_pop_frame();
                alg_root_top = rt_base;
                return ret_247;
                alg_hold_top = rh_1673;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_246.raised)) {
                alg_raise(frame_246.raised);
            }
            else {
                static const char *names_246[] = {"String"};
                int32_t which_246 = alg_handler(frame_246.raised, names_246, 1);
                if (which_246 == 0) {
                    {
                        int32_t rt_1674 = alg_root_top;
                        volatile Value v_e = frame_246.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        volatile Value ret_248 = alg_literal("");
                        alg_root_top = rt_base;
                        return ret_248;
                        alg_root_top = rt_1674;
                    }
                }
                else {
                    alg_raise(frame_246.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1672;
    volatile Value ret_249 = alg_nil();
    alg_root_top = rt_base;
    return ret_249;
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
    int32_t rh_1675 = alg_hold_top;
    volatile Value v_thescanner = alg_hold(alg_new(k_scanner, (Value[]){v_source}, 1));
    (void)v_thescanner;
    alg_root(&v_thescanner, 1);
    alg_hold_top = rh_1675;
    volatile Value v_theparser = alg_hold(alg_new(k_parser, (Value[]){alg_hold(alg_invoke(v_thescanner, "ScanTokens", NULL, 0))}, 1));
    (void)v_theparser;
    alg_root(&v_theparser, 1);
    alg_hold_top = rh_1675;
    {
        AlgFrame frame_250;
        alg_push_frame(&frame_250);
        if (ALG_SETJMP(frame_250.jump) == 0) {
            {
                int32_t rh_1676 = alg_hold_top;
                (void)(alg_hold((q_0 = alg_hold(alg_new(k_typechecker, NULL, 0)), alg_invoke(q_0, "Resolve", (Value[]){alg_hold(alg_invoke(v_theparser, "Parse", NULL, 0))}, 1))));
                alg_hold_top = rh_1676;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_250.raised)) {
                alg_raise(frame_250.raised);
            }
            else {
                static const char *names_250[] = {"String"};
                int32_t which_250 = alg_handler(frame_250.raised, names_250, 1);
                if (which_250 == 0) {
                    {
                        int32_t rt_1677 = alg_root_top;
                        volatile Value v_e = frame_250.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        volatile Value ret_251 = alg_bool(true);
                        alg_root_top = rt_base;
                        return ret_251;
                        alg_root_top = rt_1677;
                    }
                }
                else {
                    alg_raise(frame_250.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1675;
    volatile Value ret_252 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_252;
    alg_hold_top = rh_1675;
    volatile Value ret_253 = alg_nil();
    alg_root_top = rt_base;
    return ret_253;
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
    int32_t rh_1678 = alg_hold_top;
    Value v_thescanner = alg_hold(alg_new(k_scanner, (Value[]){v_source}, 1));
    (void)v_thescanner;
    alg_root(&v_thescanner, 1);
    alg_hold_top = rh_1678;
    Value v_theparser = alg_hold(alg_new(k_parser, (Value[]){alg_hold(alg_invoke(v_thescanner, "ScanTokens", NULL, 0))}, 1));
    (void)v_theparser;
    alg_root(&v_theparser, 1);
    alg_hold_top = rh_1678;
    Value v_thechecker = alg_hold(alg_new(k_typechecker, NULL, 0));
    (void)v_thechecker;
    alg_root(&v_thechecker, 1);
    alg_hold_top = rh_1678;
    (void)(alg_hold((q_0 = alg_hold(v_thechecker), alg_invoke(q_0, "Resolve", (Value[]){alg_hold(alg_invoke(v_theparser, "Parse", NULL, 0))}, 1))));
    alg_hold_top = rh_1678;
    Value ret_254 = alg_hold((q_1 = alg_hold(v_thechecker), q_2 = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1)), alg_invoke(q_1, "CandidatesFor", (Value[]){q_2, v_count}, 2)));
    alg_root_top = rt_base;
    return ret_254;
    alg_hold_top = rh_1678;
    Value ret_255 = alg_nil();
    alg_root_top = rt_base;
    return ret_255;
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
    alg_class_method(k_typelookup, "Bind", m_typelookup_bind_2_string_string, 2, t_typelookup_bind_2_string_string);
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
    alg_class_field(k_typechecker, "TypeDeclarations", "Map");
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
    alg_class_method(k_typechecker, "ChainText", m_typechecker_chaintext_1, 1, t_typechecker_chaintext_1);
    alg_class_method(k_typechecker, "FirstGuarded", m_typechecker_firstguarded_1, 1, t_typechecker_firstguarded_1);
    alg_class_method(k_typechecker, "WarnIfTurned", m_typechecker_warnifturned_3_token, 3, t_typechecker_warnifturned_3_token);
    alg_class_method(k_typechecker, "WarnUnchecked", m_typechecker_warnunchecked_4_token_string_string_string, 4, t_typechecker_warnunchecked_4_token_string_string_string);
    alg_class_method(k_typechecker, "WarnIfShadowed", m_typechecker_warnifshadowed_2_string, 2, t_typechecker_warnifshadowed_2_string);
    alg_class_method(k_typechecker, "Reduce", m_typechecker_reduce_1, 1, t_typechecker_reduce_1);
    alg_class_method(k_typechecker, "ReduceBinary", m_typechecker_reducebinary_1, 1, t_typechecker_reducebinary_1);
    alg_class_method(k_typechecker, "IsTextType", m_typechecker_istexttype_1_string, 1, t_typechecker_istexttype_1_string);
    alg_class_method(k_typechecker, "TypeOfValue", m_typechecker_typeofvalue_1, 1, t_typechecker_typeofvalue_1);
    alg_class_method(k_typechecker, "ClassNameOf", m_typechecker_classnameof_1, 1, t_typechecker_classnameof_1);
    fn_rejects = alg_closure("Rejects", f_rejects, NULL, 0, 1, t_f_rejects);
    fn_candidates = alg_closure("Candidates", f_candidates, NULL, 0, 3, t_f_candidates);
    int32_t rh_1415 = alg_hold_top;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    v_builtinVnames = alg_hold(f_foldedbuiltins(NULL, NULL, 0));
    d_builtinVnames = true;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    v_hider = alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("class Counter;"), alg_char_value(10))), alg_literal("private:"))), alg_char_value(10))), alg_literal("    var Count : Integer := 0;"))), alg_char_value(10))), alg_literal("begin"))), alg_char_value(10))), alg_literal("    procedure Bump();"))), alg_char_value(10))), alg_literal("    begin"))), alg_char_value(10))), alg_literal("        Count := Count + 1;"))), alg_char_value(10))), alg_literal("    end"))), alg_char_value(10))), alg_literal("private:"))), alg_char_value(10))), alg_literal("    procedure Advance();"))), alg_char_value(10))), alg_literal("    begin"))), alg_char_value(10))), alg_literal("    end"))), alg_char_value(10))), alg_literal("end"))), alg_char_value(10)));
    d_hider = true;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
    alg_hold_top = rh_1415;
}
