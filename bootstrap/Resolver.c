/* Generated from Algol-24.  Do not edit. */
#include "Resolver.h"
#include "Console.h"
#include "Expr.h"
#include "Interpreter.h"
#include "Parser.h"
#include "Scanner.h"
#include "SourceCode.h"
#include "Stmt.h"
#include "Token.h"

static ALG_PER_CARRIER Value or_slots[11];

Value e_functiontype;
Value e_functiontype_funVnone;
Value e_functiontype_funVfunction;
Value e_functiontype_funVmethod;
Value e_functiontype_funVinitializer;
Value e_classtype;
Value e_classtype_classVnone;
Value e_classtype_classVclass;
Value e_classtype_classVsubclass;
Value k_resolver;
static const char *t_resolver_init_1_interpreter[] = { "TheInterpreter : Interpreter" };
static const char *t_resolver_fail_2_token_string[] = { "Where : Token", "Message : String" };
static const char *t_resolver_collectextensions_2_list_string[] = { "Statements : List", "Unit : String" };
static const char *t_resolver_ownextensions_3_map_modulestmt_string[] = { "Inner : Map", "Stmt : ModuleStmt", "Unit : String" };
static const char *t_resolver_adoptextensions_1_string[] = { "Unit : String" };
static const char *t_resolver_collectdottable_1_list[] = { "Statements : List" };
static const char *t_resolver_claimfields_1[] = { "TheStmt : Any" };
static const char *t_resolver_fieldsofchain_1_string[] = { "Name : String" };
static const char *t_resolver_isunitqualifier_1[] = { "Obj : Any" };
static const char *t_resolver_visitblockstmt_1_blockstmt[] = { "Stmt : BlockStmt" };
static const char *t_resolver_visitclassstmt_1_classstmt[] = { "Stmt : ClassStmt" };
static const char *t_resolver_visitobjectstmt_1_objectstmt[] = { "Stmt : ObjectStmt" };
static const char *t_resolver_visitsubrangestmt_1_subrangestmt[] = { "Stmt : SubrangeStmt" };
static const char *t_resolver_visitenumstmt_1_enumstmt[] = { "Stmt : EnumStmt" };
static const char *t_resolver_visitexpressionstmt_1_expressionstmt[] = { "Stmt : ExpressionStmt" };
static const char *t_resolver_visitifstmt_1_ifstmt[] = { "Stmt : IfStmt" };
static const char *t_resolver_visittrystmt_1_trystmt[] = { "Stmt : TryStmt" };
static const char *t_resolver_visitmodulestmt_1_modulestmt[] = { "Stmt : ModuleStmt" };
static const char *t_resolver_visitforinstmt_1_forinstmt[] = { "Stmt : ForInStmt" };
static const char *t_resolver_visitbreakstmt_1_breakstmt[] = { "Stmt : BreakStmt" };
static const char *t_resolver_visitcontinuestmt_1_continuestmt[] = { "Stmt : ContinueStmt" };
static const char *t_resolver_visitlabelstmt_1_labelstmt[] = { "Stmt : LabelStmt" };
static const char *t_resolver_visitraisestmt_1_raisestmt[] = { "Stmt : RaiseStmt" };
static const char *t_resolver_visitreturnstmt_1_returnstmt[] = { "Stmt : ReturnStmt" };
static const char *t_resolver_visitwhilestmt_1_whilestmt[] = { "Stmt : WhileStmt" };
static const char *t_resolver_visitfunctionstmt_1_functionstmt[] = { "Stmt : FunctionStmt" };
static const char *t_resolver_visitvarstmt_1_varstmt[] = { "Stmt : VarStmt" };
static const char *t_resolver_visitvargroupstmt_1_vargroupstmt[] = { "Stmt : VarGroupStmt" };
static const char *t_resolver_visitassignexpr_1_assignexpr[] = { "TheExpr : AssignExpr" };
static const char *t_resolver_visitbinary_1_binaryexpr[] = { "TheExpr : BinaryExpr" };
static const char *t_resolver_visitlogical_1_logicalexpr[] = { "TheExpr : LogicalExpr" };
static const char *t_resolver_visitunary_1_unaryexpr[] = { "TheExpr : UnaryExpr" };
static const char *t_resolver_visitcall_1_callexpr[] = { "TheExpr : CallExpr" };
static const char *t_resolver_visitgetexpr_1_getexpr[] = { "TheExpr : GetExpr" };
static const char *t_resolver_visitsetexpr_1_setexpr[] = { "TheExpr : SetExpr" };
static const char *t_resolver_visitsuperexpr_1_superexpr[] = { "TheExpr : SuperExpr" };
static const char *t_resolver_visitthisexpr_1_thisexpr[] = { "TheExpr : ThisExpr" };
static const char *t_resolver_visitisexpr_1_isexpr[] = { "TheExpr : IsExpr" };
static const char *t_resolver_visitgrouping_1_groupingexpr[] = { "TheExpr : GroupingExpr" };
static const char *t_resolver_visitguard_1_guardexpr[] = { "TheExpr : GuardExpr" };
static const char *t_resolver_visitchain_1_chainexpr[] = { "TheExpr : ChainExpr" };
static const char *t_resolver_visitsubscriptexpr_1_subscriptexpr[] = { "TheExpr : SubscriptExpr" };
static const char *t_resolver_visitsetsubscriptexpr_1_setsubscriptexpr[] = { "TheExpr : SetSubscriptExpr" };
static const char *t_resolver_visitcollectionexpr_1_collectionexpr[] = { "TheExpr : CollectionExpr" };
static const char *t_resolver_visitliteral_1_literalexpr[] = { "TheExpr : LiteralExpr" };
static const char *t_resolver_visitvariableexpr_1_variableexpr[] = { "TheExpr : VariableExpr" };
static const char *t_resolver_resolvebare_2_variableexpr_boolean[] = { "TheExpr : VariableExpr", "AsCallee : Boolean" };
static const char *t_resolver_checkduplicates_1_list[] = { "Statements : List" };
static const char *t_resolver_signatureof_1[] = { "TheStmt : Any" };
static const char *t_resolver_checkmethodduplicates_1_list[] = { "Methods : List" };
static const char *t_resolver_checkfieldduplicates_1_list[] = { "Fields : List" };
static const char *t_resolver_checkinheritance_1_list[] = { "Statements : List" };
static const char *t_resolver_resolveall_1_list[] = { "Statements : List" };
static const char *t_resolver_pushlabels_1_list[] = { "Statements : List" };
static const char *t_resolver_findlabel_1_string[] = { "Named : String" };
static const char *t_resolver_labelscopeof_1_string[] = { "Named : String" };
static const char *t_resolver_visitgotostmt_1_gotostmt[] = { "Stmt : GotoStmt" };
static const char *t_resolver_resolve_1[] = { "TheExpr : Any" };
static const char *t_resolver_resolvefunction_2_functionstmt_functiontype[] = { "TheFunction : FunctionStmt", "TypeOfFunction : FunctionType" };
static const char *t_resolver_declare_1_token[] = { "Name : Token" };
static const char *t_resolver_declarebinding_2_token_boolean[] = { "Name : Token", "IsConstant : Boolean" };
static const char *t_resolver_isconstant_1_token[] = { "Name : Token" };
static const char *t_resolver_bindingsof_1_list[] = { "Statements : List" };
static const char *t_resolver_publicbindings_1_modulestmt[] = { "Stmt : ModuleStmt" };
static const char *t_resolver_adoptbindings_1_map[] = { "Theirs : Map" };
static const char *t_resolver_adoptbindingsof_1_string[] = { "Unit : String" };
static const char *t_resolver_inascope_1_token[] = { "Name : Token" };
static const char *t_resolver_fieldfirstfor_1_token[] = { "Name : Token" };
static const char *t_resolver_warniffieldhidden_1_token[] = { "Name : Token" };
static const char *t_resolver_define_1_token[] = { "Name : Token" };
static const char *t_resolver_resolvelocal_2_expr_token[] = { "TheExpr : Expr", "Name : Token" };

static Value i_resolver(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "TheInterpreter", alg_nil());
    alg_set_property(v_this, "Scopes", alg_nil());
    alg_set_property(v_this, "Constants", alg_nil());
    alg_set_property(v_this, "GlobalConstants", alg_nil());
    alg_set_property(v_this, "GlobalVariables", alg_nil());
    alg_set_property(v_this, "ExportedBindings", alg_nil());
    alg_set_property(v_this, "CurrentFunction", alg_nil());
    alg_set_property(v_this, "CurrentClass", alg_nil());
    alg_set_property(v_this, "Units", alg_nil());
    alg_set_property(v_this, "Dottable", alg_nil());
    alg_set_property(v_this, "ClassFields", alg_nil());
    alg_set_property(v_this, "ClassParents", alg_nil());
    alg_set_property(v_this, "CurrentFields", alg_nil());
    alg_set_property(v_this, "CurrentClassName", alg_nil());
    alg_set_property(v_this, "Warned", alg_nil());
    alg_set_property(v_this, "Extensions", alg_nil());
    alg_set_property(v_this, "Exported", alg_nil());
    alg_set_property(v_this, "Collected", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "LabelScopes", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_set_property(v_this, "FinallyDepth", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "FinallyLoops", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "FinallyLabels", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "LoopDepth", alg_widen(alg_int(0), "Integer"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_resolver_init_1_interpreter(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theinterpreter = alg_widen(args[0], "Interpreter");
    (void)v_theinterpreter;
    alg_root(&v_theinterpreter, 1);
    int32_t rh_638 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "TheInterpreter", v_theinterpreter)));
    alg_hold_top = rh_638;
    (void)(alg_hold((q_0 = alg_hold(v_this), alg_set_property(q_0, "Scopes", alg_hold(alg_stack())))));
    alg_hold_top = rh_638;
    (void)(alg_hold((q_1 = alg_hold(v_this), alg_set_property(q_1, "Constants", alg_hold(alg_stack())))));
    alg_hold_top = rh_638;
    (void)(alg_hold((q_2 = alg_hold(v_this), alg_set_property(q_2, "GlobalConstants", alg_hold(alg_map())))));
    alg_hold_top = rh_638;
    (void)(alg_hold((q_3 = alg_hold(v_this), alg_set_property(q_3, "GlobalVariables", alg_hold(alg_set())))));
    alg_hold_top = rh_638;
    (void)(alg_hold((q_4 = alg_hold(v_this), alg_set_property(q_4, "ExportedBindings", alg_hold(alg_map())))));
    alg_hold_top = rh_638;
    (void)(alg_hold(alg_set_property(v_this, "CurrentFunction", e_functiontype_funVnone)));
    alg_hold_top = rh_638;
    (void)(alg_hold(alg_set_property(v_this, "CurrentClass", e_classtype_classVnone)));
    alg_hold_top = rh_638;
    (void)(alg_hold((q_5 = alg_hold(v_this), alg_set_property(q_5, "Units", alg_hold(alg_set())))));
    alg_hold_top = rh_638;
    (void)(alg_hold(alg_invoke(alg_hold(alg_property(v_this, "Units")), "Add", (Value[]){alg_literal("system")}, 1)));
    alg_hold_top = rh_638;
    (void)(alg_hold((q_6 = alg_hold(v_this), alg_set_property(q_6, "Dottable", alg_hold(alg_set())))));
    alg_hold_top = rh_638;
    (void)(alg_hold((q_7 = alg_hold(v_this), alg_set_property(q_7, "ClassFields", alg_hold(alg_map())))));
    alg_hold_top = rh_638;
    (void)(alg_hold((q_8 = alg_hold(v_this), alg_set_property(q_8, "ClassParents", alg_hold(alg_map())))));
    alg_hold_top = rh_638;
    (void)(alg_hold((q_9 = alg_hold(v_this), alg_set_property(q_9, "CurrentFields", alg_hold(alg_set())))));
    alg_hold_top = rh_638;
    (void)(alg_hold(alg_set_property(v_this, "CurrentClassName", alg_literal(""))));
    alg_hold_top = rh_638;
    (void)(alg_hold((q_10 = alg_hold(v_this), alg_set_property(q_10, "Warned", alg_hold(alg_set())))));
    alg_hold_top = rh_638;
    (void)(alg_hold((q_11 = alg_hold(v_this), alg_set_property(q_11, "Extensions", alg_hold(alg_map())))));
    alg_hold_top = rh_638;
    (void)(alg_hold((q_12 = alg_hold(v_this), alg_set_property(q_12, "Exported", alg_hold(alg_map())))));
    alg_hold_top = rh_638;
    Value ret_0 = alg_nil();
    alg_root_top = rt_base;
    return ret_0;
}

static Value m_resolver_fail_2_token_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_where = alg_widen(args[0], "Token");
    (void)v_where;
    alg_root(&v_where, 1);
    Value v_message = alg_widen(args[1], "String");
    (void)v_message;
    alg_root(&v_message, 1);
    int32_t rh_639 = alg_hold_top;
    (void)(alg_hold(alg_invoke(alg_singleton(k_console), "Error", (Value[]){v_where, v_message}, 2)));
    alg_hold_top = rh_639;
    Value ret_1 = v_message;
    alg_root_top = rt_base;
    return ret_1;
    alg_hold_top = rh_639;
    Value ret_2 = alg_nil();
    alg_root_top = rt_base;
    return ret_2;
}

static Value m_resolver_collectextensions_2_list_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    Value v_unit = alg_widen(args[1], "String");
    (void)v_unit;
    alg_root(&v_unit, 1);
    int32_t rh_640 = alg_hold_top;
    {
        int32_t rt_641 = alg_root_top;
        Value loop_3 = alg_iterable(v_statements);
        (void)loop_3;
        alg_root(&loop_3, 1);
        for (int32_t at_3 = 0; alg_iterable_more(loop_3, at_3); at_3++) {
            alg_safe_point();
            int32_t rt_642 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_3, at_3);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_643 = alg_hold_top;
                if (alg_truthy(alg_hold(alg_not((alg_is_class(v_thestmt, k_functionstmt)))))) {
                    continue;
                }
                alg_hold_top = rh_643;
                if (alg_truthy(alg_hold(alg_property(v_thestmt, "IsExtension")))) {
                    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Extensions")), q_1 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1)), alg_invoke(q_0, "Put", (Value[]){q_1, v_unit}, 2))));
                }
                alg_hold_top = rh_643;
            }
            alg_root_top = rt_642;
        }
        alg_root_top = rt_641;
    }
    alg_hold_top = rh_640;
    Value ret_4 = alg_nil();
    alg_root_top = rt_base;
    return ret_4;
}

static Value m_resolver_ownextensions_3_map_modulestmt_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_inner = alg_widen(args[0], "Map");
    (void)v_inner;
    alg_root(&v_inner, 1);
    Value v_stmt = alg_widen(args[1], "ModuleStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    Value v_unit = alg_widen(args[2], "String");
    (void)v_unit;
    alg_root(&v_unit, 1);
    int32_t rh_644 = alg_hold_top;
    Value v_hidden = alg_nil();
    (void)v_hidden;
    alg_root(&v_hidden, 1);
    alg_hold_top = rh_644;
    Value v_result = alg_nil();
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_644;
    (void)((v_hidden = alg_hold(alg_set())));
    alg_hold_top = rh_644;
    {
        int32_t rt_645 = alg_root_top;
        Value loop_5 = alg_iterable(alg_hold(alg_property(v_stmt, "PrivateNames")));
        (void)loop_5;
        alg_root(&loop_5, 1);
        for (int32_t at_5 = 0; alg_iterable_more(loop_5, at_5); at_5++) {
            alg_safe_point();
            int32_t rt_646 = alg_root_top;
            Value v_thename = alg_iterable_at(loop_5, at_5);
            (void)v_thename;
            alg_root(&v_thename, 1);
            (void)(alg_hold((q_0 = alg_hold(v_hidden), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_thename}, 1))}, 1))));
            alg_root_top = rt_646;
        }
        alg_root_top = rt_645;
    }
    alg_hold_top = rh_644;
    (void)((v_result = alg_hold(alg_map())));
    alg_hold_top = rh_644;
    {
        int32_t rt_647 = alg_root_top;
        Value loop_6 = alg_iterable(alg_hold(alg_invoke(v_inner, "Keys", NULL, 0)));
        (void)loop_6;
        alg_root(&loop_6, 1);
        for (int32_t at_6 = 0; alg_iterable_more(loop_6, at_6); at_6++) {
            alg_safe_point();
            int32_t rt_648 = alg_root_top;
            Value v_key = alg_iterable_at(loop_6, at_6);
            (void)v_key;
            alg_root(&v_key, 1);
            {
                int32_t rh_649 = alg_hold_top;
                if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(alg_hold(alg_invoke(v_inner, "Get", (Value[]){v_key}, 1)))), alg_literal(""))))) {
                    continue;
                }
                alg_hold_top = rh_649;
                if (alg_truthy(alg_hold(alg_invoke(v_hidden, "Contains", (Value[]){v_key}, 1)))) {
                    continue;
                }
                alg_hold_top = rh_649;
                (void)(alg_hold(alg_invoke(v_result, "Put", (Value[]){v_key, v_unit}, 2)));
                alg_hold_top = rh_649;
            }
            alg_root_top = rt_648;
        }
        alg_root_top = rt_647;
    }
    alg_hold_top = rh_644;
    Value ret_7 = v_result;
    alg_root_top = rt_base;
    return ret_7;
    alg_hold_top = rh_644;
    Value ret_8 = alg_nil();
    alg_root_top = rt_base;
    return ret_8;
}

static Value m_resolver_adoptextensions_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_unit = alg_widen(args[0], "String");
    (void)v_unit;
    alg_root(&v_unit, 1);
    int32_t rh_650 = alg_hold_top;
    Value v_theirs = alg_nil();
    (void)v_theirs;
    alg_root(&v_theirs, 1);
    alg_hold_top = rh_650;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Exported"), "Contains", (Value[]){v_unit}, 1)))))) {
        Value ret_9 = alg_nil();
        alg_root_top = rt_base;
        return ret_9;
    }
    alg_hold_top = rh_650;
    (void)((v_theirs = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Exported"), "Get", (Value[]){v_unit}, 1), ALG_KIND_MAP, "Map"))));
    alg_hold_top = rh_650;
    {
        int32_t rt_651 = alg_root_top;
        Value loop_10 = alg_iterable(alg_hold(alg_invoke(v_theirs, "Keys", NULL, 0)));
        (void)loop_10;
        alg_root(&loop_10, 1);
        for (int32_t at_10 = 0; alg_iterable_more(loop_10, at_10); at_10++) {
            alg_safe_point();
            int32_t rt_652 = alg_root_top;
            Value v_key = alg_iterable_at(loop_10, at_10);
            (void)v_key;
            alg_root(&v_key, 1);
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Extensions")), q_1 = alg_hold(v_key), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_str(alg_hold(alg_invoke(v_theirs, "Get", (Value[]){v_key}, 1))))}, 2))));
            alg_root_top = rt_652;
        }
        alg_root_top = rt_651;
    }
    alg_hold_top = rh_650;
    Value ret_11 = alg_nil();
    alg_root_top = rt_base;
    return ret_11;
}

static Value m_resolver_collectdottable_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_653 = alg_hold_top;
    {
        int32_t rt_654 = alg_root_top;
        Value loop_12 = alg_iterable(v_statements);
        (void)loop_12;
        alg_root(&loop_12, 1);
        for (int32_t at_12 = 0; alg_iterable_more(loop_12, at_12); at_12++) {
            alg_safe_point();
            int32_t rt_655 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_12, at_12);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_656 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_thestmt, k_objectstmt))) {
                    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Dottable")), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
                }
                alg_hold_top = rh_656;
                if (alg_truthy(alg_is_class(v_thestmt, k_enumstmt))) {
                    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Dottable")), alg_invoke(q_1, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
                }
                alg_hold_top = rh_656;
                if (alg_truthy(alg_is_class(v_thestmt, k_varstmt))) {
                    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Dottable")), alg_invoke(q_2, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
                }
                alg_hold_top = rh_656;
                if (alg_truthy(alg_is_class(v_thestmt, k_vargroupstmt))) {
                    {
                        int32_t rt_657 = alg_root_top;
                        Value loop_13 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                        (void)loop_13;
                        alg_root(&loop_13, 1);
                        for (int32_t at_13 = 0; alg_iterable_more(loop_13, at_13); at_13++) {
                            alg_safe_point();
                            int32_t rt_658 = alg_root_top;
                            Value v_thename = alg_iterable_at(loop_13, at_13);
                            (void)v_thename;
                            alg_root(&v_thename, 1);
                            (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Dottable")), alg_invoke(q_3, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_thename, "Lexeme"))}, 1))}, 1))));
                            alg_root_top = rt_658;
                        }
                        alg_root_top = rt_657;
                    }
                }
                alg_hold_top = rh_656;
                if (alg_truthy(alg_hold((or_slots[0] = alg_is_class(v_thestmt, k_classstmt), alg_truthy(or_slots[0]) ? or_slots[0] : alg_is_class(v_thestmt, k_objectstmt))))) {
                    (void)(alg_hold(alg_invoke(v_this, "ClaimFields", (Value[]){v_thestmt}, 1)));
                }
                alg_hold_top = rh_656;
                if (alg_truthy(alg_hold((or_slots[1] = alg_is_class(v_thestmt, k_modulestmt), !alg_truthy(or_slots[1]) ? or_slots[1] : alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))))) {
                    (void)(alg_hold(alg_invoke(v_this, "CollectDottable", (Value[]){alg_hold(alg_property(v_thestmt, "Statements"))}, 1)));
                }
                alg_hold_top = rh_656;
            }
            alg_root_top = rt_655;
        }
        alg_root_top = rt_654;
    }
    alg_hold_top = rh_653;
    Value ret_14 = alg_nil();
    alg_root_top = rt_base;
    return ret_14;
}

static Value m_resolver_claimfields_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_659 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_659;
    Value v_own = alg_nil();
    (void)v_own;
    alg_root(&v_own, 1);
    alg_hold_top = rh_659;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))));
    alg_hold_top = rh_659;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "ClassFields"), "Contains", (Value[]){v_folded}, 1)))) {
        {
            int32_t rh_660 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "ClassFields")), q_1 = alg_hold(v_folded), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_set())}, 2))));
            alg_hold_top = rh_660;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "ClassParents"), "Put", (Value[]){v_folded, alg_literal("")}, 2)));
            alg_hold_top = rh_660;
            Value ret_15 = alg_nil();
            alg_root_top = rt_base;
            return ret_15;
            alg_hold_top = rh_660;
        }
    }
    alg_hold_top = rh_659;
    (void)((v_own = alg_hold(alg_set())));
    alg_hold_top = rh_659;
    {
        int32_t rt_661 = alg_root_top;
        Value loop_16 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
        (void)loop_16;
        alg_root(&loop_16, 1);
        for (int32_t at_16 = 0; alg_iterable_more(loop_16, at_16); at_16++) {
            alg_safe_point();
            int32_t rt_662 = alg_root_top;
            Value v_field = alg_iterable_at(loop_16, at_16);
            (void)v_field;
            alg_root(&v_field, 1);
            (void)(alg_hold((q_2 = alg_hold(v_own), alg_invoke(q_2, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_root_top = rt_662;
        }
        alg_root_top = rt_661;
    }
    alg_hold_top = rh_659;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "ClassFields"), "Put", (Value[]){v_folded, v_own}, 2)));
    alg_hold_top = rh_659;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "Superclass")), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "ClassParents"), "Put", (Value[]){v_folded, alg_literal("")}, 2)));
    } else {
        (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "ClassParents")), q_4 = alg_hold(v_folded), alg_invoke(q_3, "Put", (Value[]){q_4, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Superclass")), "Name")), "Lexeme"))}, 1))}, 2))));
    }
    alg_hold_top = rh_659;
    Value ret_17 = alg_nil();
    alg_root_top = rt_base;
    return ret_17;
}

static Value m_resolver_fieldsofchain_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_663 = alg_hold_top;
    Value v_gathered = alg_nil();
    (void)v_gathered;
    alg_root(&v_gathered, 1);
    alg_hold_top = rh_663;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_663;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_663;
    (void)((v_gathered = alg_hold(alg_set())));
    alg_hold_top = rh_663;
    (void)((v_seen = alg_hold(alg_set())));
    alg_hold_top = rh_663;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))));
    alg_hold_top = rh_663;
    {
        int32_t rh_664 = alg_hold_top;
        while ((alg_hold_top = rh_664, alg_truthy(alg_hold((or_slots[2] = alg_hold(alg_not_equal(v_folded, alg_literal(""))), !alg_truthy(or_slots[2]) ? or_slots[2] : alg_hold(alg_not(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_folded}, 1))))))))) {
            alg_safe_point();
            {
                int32_t rh_665 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_folded}, 1)));
                alg_hold_top = rh_665;
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "ClassFields"), "Contains", (Value[]){v_folded}, 1)))) {
                    {
                        int32_t rt_666 = alg_root_top;
                        Value loop_18 = alg_iterable((alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "ClassFields"), "Get", (Value[]){v_folded}, 1), ALG_KIND_SET, "Set"))));
                        (void)loop_18;
                        alg_root(&loop_18, 1);
                        for (int32_t at_18 = 0; alg_iterable_more(loop_18, at_18); at_18++) {
                            alg_safe_point();
                            int32_t rt_667 = alg_root_top;
                            Value v_each = alg_iterable_at(loop_18, at_18);
                            (void)v_each;
                            alg_root(&v_each, 1);
                            (void)(alg_hold((q_0 = alg_hold(v_gathered), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(v_each))}, 1))));
                            alg_root_top = rt_667;
                        }
                        alg_root_top = rt_666;
                    }
                }
                alg_hold_top = rh_665;
                if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "ClassParents"), "Contains", (Value[]){v_folded}, 1)))))) {
                    (void)((v_folded = alg_literal("")));
                } else {
                    (void)((v_folded = alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "ClassParents"), "Get", (Value[]){v_folded}, 1))))));
                }
                alg_hold_top = rh_665;
            }
        }
    }
    alg_hold_top = rh_663;
    Value ret_19 = v_gathered;
    alg_root_top = rt_base;
    return ret_19;
    alg_hold_top = rh_663;
    Value ret_20 = alg_nil();
    alg_root_top = rt_base;
    return ret_20;
}

static Value m_resolver_isunitqualifier_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_obj = args[0];
    (void)v_obj;
    alg_root(&v_obj, 1);
    int32_t rh_668 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not((alg_is_class(v_obj, k_variableexpr)))))) {
        Value ret_21 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_21;
    }
    alg_hold_top = rh_668;
    Value v_name = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_obj, "Name")), "Lexeme"))));
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_668;
    if (alg_truthy(alg_hold(alg_not(alg_hold((q_0 = alg_hold(alg_property(v_this, "Units")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))))) {
        Value ret_22 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_22;
    }
    alg_hold_top = rh_668;
    if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(v_this, "Dottable")), alg_invoke(q_1, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))) {
        Value ret_23 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_23;
    }
    alg_hold_top = rh_668;
    if (alg_truthy(alg_hold((q_2 = alg_hold(alg_property(v_this, "CurrentFields")), alg_invoke(q_2, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))) {
        Value ret_24 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_24;
    }
    alg_hold_top = rh_668;
    {
        int32_t rt_669 = alg_root_top;
        int32_t rh_670 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_670;
        {
            int32_t rh_671 = alg_hold_top;
            for (; (alg_hold_top = rh_671, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_671, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_3 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_3, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))) {
                    Value ret_25 = alg_bool(false);
                    alg_root_top = rt_base;
                    return ret_25;
                }
            }
        }
        alg_hold_top = rh_670;
        alg_root_top = rt_669;
    }
    alg_hold_top = rh_668;
    Value ret_26 = alg_bool(true);
    alg_root_top = rt_base;
    return ret_26;
    alg_hold_top = rh_668;
    Value ret_27 = alg_nil();
    alg_root_top = rt_base;
    return ret_27;
}

static Value m_resolver_visitblockstmt_1_blockstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "BlockStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_672 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "BeginScope", NULL, 0)));
    alg_hold_top = rh_672;
    (void)(alg_hold(alg_invoke(v_this, "ResolveAll", (Value[]){alg_hold(alg_property(v_stmt, "Statements"))}, 1)));
    alg_hold_top = rh_672;
    (void)(alg_hold(alg_invoke(v_this, "EndScope", NULL, 0)));
    alg_hold_top = rh_672;
    Value ret_28 = alg_nil();
    alg_root_top = rt_base;
    return ret_28;
}

static Value m_resolver_visitclassstmt_1_classstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "ClassStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_673 = alg_hold_top;
    Value v_enclosingclass = alg_nil();
    (void)v_enclosingclass;
    alg_root(&v_enclosingclass, 1);
    alg_hold_top = rh_673;
    Value v_enclosingfields = alg_nil();
    (void)v_enclosingfields;
    alg_root(&v_enclosingfields, 1);
    alg_hold_top = rh_673;
    Value v_enclosingname = alg_nil();
    (void)v_enclosingname;
    alg_root(&v_enclosingname, 1);
    alg_hold_top = rh_673;
    (void)((v_enclosingclass = alg_property(v_this, "CurrentClass")));
    alg_hold_top = rh_673;
    (void)(alg_set_property(v_this, "CurrentClass", e_classtype_classVclass));
    alg_hold_top = rh_673;
    (void)((v_enclosingfields = alg_property(v_this, "CurrentFields")));
    alg_hold_top = rh_673;
    (void)(alg_set_property(v_this, "CurrentFields", alg_hold(alg_invoke(v_this, "FieldsOfChain", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_stmt, "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_673;
    (void)((v_enclosingname = alg_property(v_this, "CurrentClassName")));
    alg_hold_top = rh_673;
    (void)(alg_set_property(v_this, "CurrentClassName", alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_stmt, "Name")), "Lexeme"))))));
    alg_hold_top = rh_673;
    (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_673;
    (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_673;
    (void)(alg_hold(alg_invoke(v_this, "CheckFieldDuplicates", (Value[]){alg_hold(alg_property(v_stmt, "Fields"))}, 1)));
    alg_hold_top = rh_673;
    (void)(alg_hold(alg_invoke(v_this, "CheckMethodDuplicates", (Value[]){alg_hold(alg_property(v_stmt, "Methods"))}, 1)));
    alg_hold_top = rh_673;
    if (alg_truthy(alg_hold((or_slots[3] = alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Superclass")), alg_nil())), !alg_truthy(or_slots[3]) ? or_slots[3] : alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_property(v_stmt, "Name")), "Lexeme")), alg_equal(q_0, alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_stmt, "Superclass")), "Name")), "Lexeme"))))))))) {
        {
            int32_t rh_674 = alg_hold_top;
            alg_raise(alg_hold(alg_invoke(v_this, "Fail", (Value[]){alg_hold(alg_property(v_stmt, "Name")), alg_literal("A class can't inherit from itself.")}, 2)));
            alg_hold_top = rh_674;
        }
    }
    alg_hold_top = rh_673;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Superclass")), alg_nil())))) {
        {
            int32_t rh_675 = alg_hold_top;
            (void)(alg_set_property(v_this, "CurrentClass", e_classtype_classVsubclass));
            alg_hold_top = rh_675;
            (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Superclass"))}, 1)));
            alg_hold_top = rh_675;
        }
    }
    alg_hold_top = rh_673;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Superclass")), alg_nil())))) {
        {
            int32_t rh_676 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "BeginScope", NULL, 0)));
            alg_hold_top = rh_676;
            (void)(alg_hold(alg_invoke(alg_hold(alg_invoke(alg_property(v_this, "Scopes"), "Peek", NULL, 0)), "Put", (Value[]){alg_literal("super"), alg_bool(true)}, 2)));
            alg_hold_top = rh_676;
        }
    }
    alg_hold_top = rh_673;
    (void)(alg_hold(alg_invoke(v_this, "BeginScope", NULL, 0)));
    alg_hold_top = rh_673;
    (void)(alg_hold(alg_invoke(alg_hold(alg_invoke(alg_property(v_this, "Scopes"), "Peek", NULL, 0)), "Put", (Value[]){alg_literal("this"), alg_bool(true)}, 2)));
    alg_hold_top = rh_673;
    {
        int32_t rt_677 = alg_root_top;
        Value loop_29 = alg_iterable(alg_hold(alg_property(v_stmt, "Methods")));
        (void)loop_29;
        alg_root(&loop_29, 1);
        for (int32_t at_29 = 0; alg_iterable_more(loop_29, at_29); at_29++) {
            alg_safe_point();
            int32_t rt_678 = alg_root_top;
            Value v_method = alg_iterable_at(loop_29, at_29);
            (void)v_method;
            alg_root(&v_method, 1);
            {
                int32_t rt_679 = alg_root_top;
                int32_t rh_680 = alg_hold_top;
                Value v_declaration = e_functiontype_funVfunction;
                (void)v_declaration;
                alg_root(&v_declaration, 1);
                alg_hold_top = rh_680;
                if (alg_truthy(alg_hold(alg_equal(alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))}, 1)), alg_literal("init"))))) {
                    {
                        int32_t rh_681 = alg_hold_top;
                        (void)((v_declaration = e_functiontype_funVinitializer));
                        alg_hold_top = rh_681;
                    }
                }
                alg_hold_top = rh_680;
                (void)(alg_hold(alg_invoke(v_this, "ResolveFunction", (Value[]){v_method, v_declaration}, 2)));
                alg_hold_top = rh_680;
                alg_root_top = rt_679;
            }
            alg_root_top = rt_678;
        }
        alg_root_top = rt_677;
    }
    alg_hold_top = rh_673;
    (void)(alg_hold(alg_invoke(v_this, "EndScope", NULL, 0)));
    alg_hold_top = rh_673;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Superclass")), alg_nil())))) {
        (void)(alg_hold(alg_invoke(v_this, "EndScope", NULL, 0)));
    }
    alg_hold_top = rh_673;
    (void)(alg_set_property(v_this, "CurrentClass", v_enclosingclass));
    alg_hold_top = rh_673;
    (void)(alg_set_property(v_this, "CurrentFields", v_enclosingfields));
    alg_hold_top = rh_673;
    (void)(alg_set_property(v_this, "CurrentClassName", v_enclosingname));
    alg_hold_top = rh_673;
    Value ret_30 = alg_nil();
    alg_root_top = rt_base;
    return ret_30;
}

static Value m_resolver_visitobjectstmt_1_objectstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "ObjectStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_682 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "VisitClassStmt", (Value[]){alg_hold((q_0 = alg_hold(alg_property(v_stmt, "Name")), q_1 = alg_hold(alg_property(v_stmt, "Superclass")), q_2 = alg_hold(alg_property(v_stmt, "Methods")), alg_new(k_classstmt, (Value[]){q_0, q_1, q_2, alg_hold(alg_property(v_stmt, "Fields"))}, 4)))}, 1)));
    alg_hold_top = rh_682;
    Value ret_31 = alg_nil();
    alg_root_top = rt_base;
    return ret_31;
}

static Value m_resolver_visitsubrangestmt_1_subrangestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "SubrangeStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_683 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_683;
    (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_683;
    (void)(alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_property(v_stmt, "Name")), "Lexeme")), q_1 = alg_hold(alg_property(v_stmt, "Low")), f_definesubrange(NULL, (Value[]){q_0, q_1, alg_hold(alg_property(v_stmt, "High"))}, 3))));
    alg_hold_top = rh_683;
    Value ret_32 = alg_nil();
    alg_root_top = rt_base;
    return ret_32;
}

static Value m_resolver_visitenumstmt_1_enumstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "EnumStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_684 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_684;
    (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_684;
    {
        int32_t rt_685 = alg_root_top;
        Value loop_33 = alg_iterable(alg_hold(alg_property(v_stmt, "Members")));
        (void)loop_33;
        alg_root(&loop_33, 1);
        for (int32_t at_33 = 0; alg_iterable_more(loop_33, at_33); at_33++) {
            alg_safe_point();
            int32_t rt_686 = alg_root_top;
            Value v_member = alg_iterable_at(loop_33, at_33);
            (void)v_member;
            alg_root(&v_member, 1);
            {
                int32_t rh_687 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){v_member}, 1)));
                alg_hold_top = rh_687;
                (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){v_member}, 1)));
                alg_hold_top = rh_687;
            }
            alg_root_top = rt_686;
        }
        alg_root_top = rt_685;
    }
    alg_hold_top = rh_684;
    Value ret_34 = alg_nil();
    alg_root_top = rt_base;
    return ret_34;
}

static Value m_resolver_visitexpressionstmt_1_expressionstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "ExpressionStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_688 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Expression"))}, 1)));
    alg_hold_top = rh_688;
    Value ret_35 = alg_nil();
    alg_root_top = rt_base;
    return ret_35;
}

static Value m_resolver_visitifstmt_1_ifstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "IfStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_689 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Condition"))}, 1)));
    alg_hold_top = rh_689;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "ThenBranch"))}, 1)));
    alg_hold_top = rh_689;
    if (alg_truthy((alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "ElseBranch")), alg_nil()))))) {
        (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "ElseBranch"))}, 1)));
    }
    alg_hold_top = rh_689;
    Value ret_36 = alg_nil();
    alg_root_top = rt_base;
    return ret_36;
}

static Value m_resolver_visittrystmt_1_trystmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "TryStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_690 = alg_hold_top;
    Value v_keys = alg_nil();
    (void)v_keys;
    alg_root(&v_keys, 1);
    alg_hold_top = rh_690;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "TryBlock"))}, 1)));
    alg_hold_top = rh_690;
    (void)((v_keys = alg_hold(alg_invoke(alg_hold(alg_property(v_stmt, "Handlers")), "Keys", NULL, 0))));
    alg_hold_top = rh_690;
    {
        int32_t rt_691 = alg_root_top;
        Value loop_37 = alg_iterable(v_keys);
        (void)loop_37;
        alg_root(&loop_37, 1);
        for (int32_t at_37 = 0; alg_iterable_more(loop_37, at_37); at_37++) {
            alg_safe_point();
            int32_t rt_692 = alg_root_top;
            Value v_key = alg_iterable_at(loop_37, at_37);
            (void)v_key;
            alg_root(&v_key, 1);
            {
                int32_t rt_693 = alg_root_top;
                int32_t rh_694 = alg_hold_top;
                Value v_handler = alg_hold((q_0 = alg_hold(alg_property(v_stmt, "Handlers")), alg_invoke(q_0, "Get", (Value[]){v_key}, 1)));
                (void)v_handler;
                alg_root(&v_handler, 1);
                alg_hold_top = rh_694;
                (void)(alg_hold(alg_invoke(v_this, "BeginScope", NULL, 0)));
                alg_hold_top = rh_694;
                if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_handler, "NameToken")), alg_nil())))) {
                    {
                        int32_t rh_695 = alg_hold_top;
                        (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){alg_hold(alg_property(v_handler, "NameToken"))}, 1)));
                        alg_hold_top = rh_695;
                        (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){alg_hold(alg_property(v_handler, "NameToken"))}, 1)));
                        alg_hold_top = rh_695;
                    }
                }
                alg_hold_top = rh_694;
                (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_handler, "Body"))}, 1)));
                alg_hold_top = rh_694;
                (void)(alg_hold(alg_invoke(v_this, "EndScope", NULL, 0)));
                alg_hold_top = rh_694;
                alg_root_top = rt_693;
            }
            alg_root_top = rt_692;
        }
        alg_root_top = rt_691;
    }
    alg_hold_top = rh_690;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Ending")), alg_nil())))) {
        {
            int32_t rt_696 = alg_root_top;
            int32_t rh_697 = alg_hold_top;
            Value v_wasdepth = alg_property(v_this, "FinallyDepth");
            (void)v_wasdepth;
            alg_root(&v_wasdepth, 1);
            alg_hold_top = rh_697;
            Value v_wasloops = alg_property(v_this, "FinallyLoops");
            (void)v_wasloops;
            alg_root(&v_wasloops, 1);
            alg_hold_top = rh_697;
            Value v_waslabels = alg_property(v_this, "FinallyLabels");
            (void)v_waslabels;
            alg_root(&v_waslabels, 1);
            alg_hold_top = rh_697;
            (void)(alg_set_property(v_this, "FinallyDepth", alg_hold(alg_add(alg_property(v_this, "FinallyDepth"), alg_int(1)))));
            alg_hold_top = rh_697;
            (void)(alg_set_property(v_this, "FinallyLoops", alg_property(v_this, "LoopDepth")));
            alg_hold_top = rh_697;
            (void)(alg_set_property(v_this, "FinallyLabels", alg_hold(alg_property(alg_property(v_this, "LabelScopes"), "Length"))));
            alg_hold_top = rh_697;
            (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Ending"))}, 1)));
            alg_hold_top = rh_697;
            (void)(alg_set_property(v_this, "FinallyDepth", v_wasdepth));
            alg_hold_top = rh_697;
            (void)(alg_set_property(v_this, "FinallyLoops", v_wasloops));
            alg_hold_top = rh_697;
            (void)(alg_set_property(v_this, "FinallyLabels", v_waslabels));
            alg_hold_top = rh_697;
            alg_root_top = rt_696;
        }
    }
    alg_hold_top = rh_690;
    Value ret_38 = alg_nil();
    alg_root_top = rt_base;
    return ret_38;
}

static Value m_resolver_visitmodulestmt_1_modulestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "ModuleStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_698 = alg_hold_top;
    Value v_enclosing = alg_nil();
    (void)v_enclosing;
    alg_root(&v_enclosing, 1);
    alg_hold_top = rh_698;
    Value v_outer = alg_nil();
    (void)v_outer;
    alg_root(&v_outer, 1);
    alg_hold_top = rh_698;
    Value v_inner = alg_nil();
    (void)v_inner;
    alg_root(&v_inner, 1);
    alg_hold_top = rh_698;
    Value v_unit = alg_nil();
    (void)v_unit;
    alg_root(&v_unit, 1);
    alg_hold_top = rh_698;
    Value v_wasconst = alg_nil();
    (void)v_wasconst;
    alg_root(&v_wasconst, 1);
    alg_hold_top = rh_698;
    Value v_wasvar = alg_nil();
    (void)v_wasvar;
    alg_root(&v_wasvar, 1);
    alg_hold_top = rh_698;
    (void)((v_unit = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_stmt, "UnitName"))}, 1))));
    alg_hold_top = rh_698;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_stmt, "Statements")), alg_nil())))) {
        {
            int32_t rh_699 = alg_hold_top;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Units"), "Add", (Value[]){v_unit}, 1)));
            alg_hold_top = rh_699;
            (void)(alg_hold(alg_invoke(v_this, "AdoptExtensions", (Value[]){v_unit}, 1)));
            alg_hold_top = rh_699;
            (void)(alg_hold(alg_invoke(v_this, "AdoptBindingsOf", (Value[]){v_unit}, 1)));
            alg_hold_top = rh_699;
            Value ret_39 = alg_nil();
            alg_root_top = rt_base;
            return ret_39;
            alg_hold_top = rh_699;
        }
    }
    alg_hold_top = rh_698;
    (void)((v_enclosing = alg_property(v_this, "Units")));
    alg_hold_top = rh_698;
    (void)(alg_set_property(v_this, "Units", alg_hold(alg_set())));
    alg_hold_top = rh_698;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Units"), "Add", (Value[]){alg_literal("system")}, 1)));
    alg_hold_top = rh_698;
    (void)((v_outer = alg_property(v_this, "Extensions")));
    alg_hold_top = rh_698;
    (void)(alg_set_property(v_this, "Extensions", alg_hold(alg_map())));
    alg_hold_top = rh_698;
    (void)(alg_hold(alg_invoke(v_this, "CollectExtensions", (Value[]){alg_hold(alg_property(v_stmt, "Statements")), alg_literal("")}, 2)));
    alg_hold_top = rh_698;
    (void)((v_wasconst = alg_property(v_this, "GlobalConstants")));
    alg_hold_top = rh_698;
    (void)((v_wasvar = alg_property(v_this, "GlobalVariables")));
    alg_hold_top = rh_698;
    (void)(alg_set_property(v_this, "GlobalConstants", alg_hold(alg_map())));
    alg_hold_top = rh_698;
    (void)(alg_set_property(v_this, "GlobalVariables", alg_hold(alg_set())));
    alg_hold_top = rh_698;
    (void)(alg_hold(alg_invoke(v_this, "AdoptBindings", (Value[]){alg_hold(alg_invoke(v_this, "BindingsOf", (Value[]){alg_hold(alg_property(v_stmt, "Statements"))}, 1))}, 1)));
    alg_hold_top = rh_698;
    (void)(alg_hold(alg_invoke(v_this, "ResolveAll", (Value[]){alg_hold(alg_property(v_stmt, "Statements"))}, 1)));
    alg_hold_top = rh_698;
    (void)((v_inner = alg_property(v_this, "Extensions")));
    alg_hold_top = rh_698;
    (void)(alg_set_property(v_this, "Units", v_enclosing));
    alg_hold_top = rh_698;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Units"), "Add", (Value[]){v_unit}, 1)));
    alg_hold_top = rh_698;
    (void)(alg_set_property(v_this, "GlobalConstants", v_wasconst));
    alg_hold_top = rh_698;
    (void)(alg_set_property(v_this, "GlobalVariables", v_wasvar));
    alg_hold_top = rh_698;
    (void)(alg_set_property(v_this, "Extensions", v_outer));
    alg_hold_top = rh_698;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Exported")), q_1 = alg_hold(v_unit), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_invoke(v_this, "OwnExtensions", (Value[]){v_inner, v_stmt, v_unit}, 3))}, 2))));
    alg_hold_top = rh_698;
    (void)(alg_hold(alg_invoke(v_this, "AdoptExtensions", (Value[]){v_unit}, 1)));
    alg_hold_top = rh_698;
    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "ExportedBindings")), q_3 = alg_hold(v_unit), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_invoke(v_this, "PublicBindings", (Value[]){v_stmt}, 1))}, 2))));
    alg_hold_top = rh_698;
    (void)(alg_hold(alg_invoke(v_this, "AdoptBindingsOf", (Value[]){v_unit}, 1)));
    alg_hold_top = rh_698;
    Value ret_40 = alg_nil();
    alg_root_top = rt_base;
    return ret_40;
}

static Value m_resolver_visitforinstmt_1_forinstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "ForInStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_700 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Iterable"))}, 1)));
    alg_hold_top = rh_700;
    (void)(alg_hold(alg_invoke(v_this, "BeginScope", NULL, 0)));
    alg_hold_top = rh_700;
    (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_700;
    (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_700;
    (void)(alg_set_property(v_this, "LoopDepth", alg_hold(alg_add(alg_property(v_this, "LoopDepth"), alg_int(1)))));
    alg_hold_top = rh_700;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Body"))}, 1)));
    alg_hold_top = rh_700;
    (void)(alg_set_property(v_this, "LoopDepth", alg_hold(alg_subtract(alg_property(v_this, "LoopDepth"), alg_int(1)))));
    alg_hold_top = rh_700;
    (void)(alg_hold(alg_invoke(v_this, "EndScope", NULL, 0)));
    alg_hold_top = rh_700;
    Value ret_41 = alg_nil();
    alg_root_top = rt_base;
    return ret_41;
}

static Value m_resolver_visitbreakstmt_1_breakstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "BreakStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_701 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[4] = alg_hold(alg_greater(alg_property(v_this, "FinallyDepth"), alg_int(0))), !alg_truthy(or_slots[4]) ? or_slots[4] : alg_hold(alg_less_equal(alg_property(v_this, "LoopDepth"), alg_property(v_this, "FinallyLoops"))))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Fail", (Value[]){alg_hold(alg_property(v_stmt, "Keyword")), alg_literal("Can't leave a 'finally' by 'break'.")}, 2)));
    }
    alg_hold_top = rh_701;
    Value ret_42 = alg_nil();
    alg_root_top = rt_base;
    return ret_42;
}

static Value m_resolver_visitcontinuestmt_1_continuestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "ContinueStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_702 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[5] = alg_hold(alg_greater(alg_property(v_this, "FinallyDepth"), alg_int(0))), !alg_truthy(or_slots[5]) ? or_slots[5] : alg_hold(alg_less_equal(alg_property(v_this, "LoopDepth"), alg_property(v_this, "FinallyLoops"))))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Fail", (Value[]){alg_hold(alg_property(v_stmt, "Keyword")), alg_literal("Can't leave a 'finally' by 'continue'.")}, 2)));
    }
    alg_hold_top = rh_702;
    Value ret_43 = alg_nil();
    alg_root_top = rt_base;
    return ret_43;
}

static Value m_resolver_visitlabelstmt_1_labelstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "LabelStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_703 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Inner"))}, 1)));
    alg_hold_top = rh_703;
    Value ret_44 = alg_nil();
    alg_root_top = rt_base;
    return ret_44;
}

static Value m_resolver_visitraisestmt_1_raisestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "RaiseStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_704 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Value"))}, 1)));
    alg_hold_top = rh_704;
    Value ret_45 = alg_nil();
    alg_root_top = rt_base;
    return ret_45;
}

static Value m_resolver_visitreturnstmt_1_returnstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "ReturnStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_705 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "CurrentFunction"), e_functiontype_funVnone)))) {
        {
            int32_t rh_706 = alg_hold_top;
            alg_raise(alg_hold(alg_invoke(v_this, "Fail", (Value[]){alg_hold(alg_property(v_stmt, "Keyword")), alg_literal("Can't return from top-level code.")}, 2)));
            alg_hold_top = rh_706;
        }
    }
    alg_hold_top = rh_705;
    if (alg_truthy(alg_hold(alg_greater(alg_property(v_this, "FinallyDepth"), alg_int(0))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Fail", (Value[]){alg_hold(alg_property(v_stmt, "Keyword")), alg_literal("Can't leave a 'finally' by 'Exit'.")}, 2)));
    }
    alg_hold_top = rh_705;
    if (alg_truthy((alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Value")), alg_nil()))))) {
        {
            int32_t rh_707 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "CurrentFunction"), e_functiontype_funVinitializer)))) {
                {
                    int32_t rh_708 = alg_hold_top;
                    alg_raise(alg_hold(alg_invoke(v_this, "Fail", (Value[]){alg_hold(alg_property(v_stmt, "Keyword")), alg_literal("Can't return a value from an initializer.")}, 2)));
                    alg_hold_top = rh_708;
                }
            }
            alg_hold_top = rh_707;
            (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Value"))}, 1)));
            alg_hold_top = rh_707;
        }
    }
    alg_hold_top = rh_705;
    Value ret_46 = alg_nil();
    alg_root_top = rt_base;
    return ret_46;
}

static Value m_resolver_visitwhilestmt_1_whilestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "WhileStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_709 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Condition"))}, 1)));
    alg_hold_top = rh_709;
    (void)(alg_set_property(v_this, "LoopDepth", alg_hold(alg_add(alg_property(v_this, "LoopDepth"), alg_int(1)))));
    alg_hold_top = rh_709;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Body"))}, 1)));
    alg_hold_top = rh_709;
    (void)(alg_set_property(v_this, "LoopDepth", alg_hold(alg_subtract(alg_property(v_this, "LoopDepth"), alg_int(1)))));
    alg_hold_top = rh_709;
    Value ret_47 = alg_nil();
    alg_root_top = rt_base;
    return ret_47;
}

static Value m_resolver_visitfunctionstmt_1_functionstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "FunctionStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_710 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_710;
    (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_710;
    (void)(alg_hold(alg_invoke(v_this, "ResolveFunction", (Value[]){v_stmt, e_functiontype_funVfunction}, 2)));
    alg_hold_top = rh_710;
    Value ret_48 = alg_nil();
    alg_root_top = rt_base;
    return ret_48;
}

static Value m_resolver_visitvarstmt_1_varstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "VarStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_711 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_stmt, "Name")), alg_invoke(v_this, "DeclareBinding", (Value[]){q_0, alg_hold(alg_property(v_stmt, "IsConstant"))}, 2))));
    alg_hold_top = rh_711;
    if (alg_truthy((alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Initializer")), alg_nil()))))) {
        {
            int32_t rh_712 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Initializer"))}, 1)));
            alg_hold_top = rh_712;
        }
    }
    alg_hold_top = rh_711;
    (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_711;
    Value ret_49 = alg_nil();
    alg_root_top = rt_base;
    return ret_49;
}

static Value m_resolver_visitvargroupstmt_1_vargroupstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "VarGroupStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_713 = alg_hold_top;
    {
        int32_t rt_714 = alg_root_top;
        Value loop_50 = alg_iterable(alg_hold(alg_property(v_stmt, "Names")));
        (void)loop_50;
        alg_root(&loop_50, 1);
        for (int32_t at_50 = 0; alg_iterable_more(loop_50, at_50); at_50++) {
            alg_safe_point();
            int32_t rt_715 = alg_root_top;
            Value v_name = alg_iterable_at(loop_50, at_50);
            (void)v_name;
            alg_root(&v_name, 1);
            (void)(alg_hold((q_0 = alg_hold(v_name), alg_invoke(v_this, "DeclareBinding", (Value[]){q_0, alg_hold(alg_property(v_stmt, "IsConstant"))}, 2))));
            alg_root_top = rt_715;
        }
        alg_root_top = rt_714;
    }
    alg_hold_top = rh_713;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Initializer")), alg_nil())))) {
        (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Initializer"))}, 1)));
    }
    alg_hold_top = rh_713;
    {
        int32_t rt_716 = alg_root_top;
        Value loop_51 = alg_iterable(alg_hold(alg_property(v_stmt, "Names")));
        (void)loop_51;
        alg_root(&loop_51, 1);
        for (int32_t at_51 = 0; alg_iterable_more(loop_51, at_51); at_51++) {
            alg_safe_point();
            int32_t rt_717 = alg_root_top;
            Value v_thename = alg_iterable_at(loop_51, at_51);
            (void)v_thename;
            alg_root(&v_thename, 1);
            (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){v_thename}, 1)));
            alg_root_top = rt_717;
        }
        alg_root_top = rt_716;
    }
    alg_hold_top = rh_713;
    Value ret_52 = alg_nil();
    alg_root_top = rt_base;
    return ret_52;
}

static Value m_resolver_visitassignexpr_1_assignexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "AssignExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_718 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(v_theexpr), alg_set_property(q_0, "FieldFirst", alg_hold(alg_invoke(v_this, "FieldFirstFor", (Value[]){alg_hold(alg_property(v_theexpr, "Name"))}, 1))))));
    alg_hold_top = rh_718;
    (void)(alg_hold(alg_invoke(v_this, "WarnIfFieldHidden", (Value[]){alg_hold(alg_property(v_theexpr, "Name"))}, 1)));
    alg_hold_top = rh_718;
    if (alg_truthy(alg_hold((or_slots[6] = alg_hold(alg_not(alg_hold(alg_property(v_theexpr, "FieldFirst")))), !alg_truthy(or_slots[6]) ? or_slots[6] : alg_hold(alg_invoke(v_this, "IsConstant", (Value[]){alg_hold(alg_property(v_theexpr, "Name"))}, 1)))))) {
        alg_raise(alg_hold((q_1 = alg_hold(alg_property(v_theexpr, "Name")), alg_invoke(v_this, "Fail", (Value[]){q_1, alg_hold(alg_add(alg_hold(alg_add(alg_literal("Can't assign to constant '"), alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))), alg_literal("'.")))}, 2))));
    }
    alg_hold_top = rh_718;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1)));
    alg_hold_top = rh_718;
    (void)(alg_hold((q_2 = alg_hold(v_theexpr), alg_invoke(v_this, "ResolveLocal", (Value[]){q_2, alg_hold(alg_property(v_theexpr, "Name"))}, 2))));
    alg_hold_top = rh_718;
    Value ret_53 = alg_nil();
    alg_root_top = rt_base;
    return ret_53;
}

static Value m_resolver_visitbinary_1_binaryexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "BinaryExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_719 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1)));
    alg_hold_top = rh_719;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1)));
    alg_hold_top = rh_719;
    Value ret_54 = alg_nil();
    alg_root_top = rt_base;
    return ret_54;
}

static Value m_resolver_visitlogical_1_logicalexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "LogicalExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_720 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1)));
    alg_hold_top = rh_720;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1)));
    alg_hold_top = rh_720;
    Value ret_55 = alg_nil();
    alg_root_top = rt_base;
    return ret_55;
}

static Value m_resolver_visitunary_1_unaryexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "UnaryExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_721 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1)));
    alg_hold_top = rh_721;
    Value ret_56 = alg_nil();
    alg_root_top = rt_base;
    return ret_56;
}

static Value m_resolver_visitcall_1_callexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "CallExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_722 = alg_hold_top;
    if (alg_truthy(alg_is_class(alg_hold(alg_property(v_theexpr, "Callee")), k_variableexpr))) {
        (void)(alg_hold(alg_invoke(v_this, "ResolveBare", (Value[]){alg_hold(alg_property(v_theexpr, "Callee")), alg_bool(true)}, 2)));
    } else {
        (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)));
    }
    alg_hold_top = rh_722;
    {
        int32_t rt_723 = alg_root_top;
        Value loop_57 = alg_iterable(alg_hold(alg_property(v_theexpr, "Arguments")));
        (void)loop_57;
        alg_root(&loop_57, 1);
        for (int32_t at_57 = 0; alg_iterable_more(loop_57, at_57); at_57++) {
            alg_safe_point();
            int32_t rt_724 = alg_root_top;
            Value v_argument = alg_iterable_at(loop_57, at_57);
            (void)v_argument;
            alg_root(&v_argument, 1);
            {
                int32_t rh_725 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){v_argument}, 1)));
                alg_hold_top = rh_725;
            }
            alg_root_top = rt_724;
        }
        alg_root_top = rt_723;
    }
    alg_hold_top = rh_722;
    Value ret_58 = alg_nil();
    alg_root_top = rt_base;
    return ret_58;
}

static Value m_resolver_visitgetexpr_1_getexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "GetExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_726 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_726;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsUnitQualifier", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)))) {
        {
            int32_t rh_727 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(v_theexpr), alg_set_property(q_0, "Unit", alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Obj")), "Name")), "Lexeme"))))))));
            alg_hold_top = rh_727;
            Value ret_59 = alg_nil();
            alg_root_top = rt_base;
            return ret_59;
            alg_hold_top = rh_727;
        }
    }
    alg_hold_top = rh_726;
    if (alg_truthy(alg_hold((or_slots[7] = alg_is_class(alg_hold(alg_property(v_theexpr, "Obj")), k_guardexpr), !alg_truthy(or_slots[7]) ? or_slots[7] : alg_hold(alg_invoke(v_this, "IsUnitQualifier", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Obj")), "Expression"))}, 1)))))) {
        alg_raise(alg_hold((q_1 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Obj")), "Mark")), alg_invoke(v_this, "Fail", (Value[]){q_1, alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Obj")), "Expression")), "Name")), "Lexeme")))))), alg_literal("' is a unit and never nil, so '.?' cannot follow it.")))}, 2))));
    }
    alg_hold_top = rh_726;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1))));
    alg_hold_top = rh_726;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Extensions"), "Contains", (Value[]){v_folded}, 1)))) {
        {
            int32_t rh_728 = alg_hold_top;
            (void)(alg_hold((q_2 = alg_hold(v_theexpr), alg_set_property(q_2, "Extension", alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))))));
            alg_hold_top = rh_728;
            (void)(alg_hold((q_3 = alg_hold(v_theexpr), alg_set_property(q_3, "ExtensionUnit", alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "Extensions"), "Get", (Value[]){v_folded}, 1))))))));
            alg_hold_top = rh_728;
        }
    }
    alg_hold_top = rh_726;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
    alg_hold_top = rh_726;
    Value ret_60 = alg_nil();
    alg_root_top = rt_base;
    return ret_60;
}

static Value m_resolver_visitsetexpr_1_setexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "SetExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_729 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsUnitQualifier", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)))) {
        {
            int32_t rh_730 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(v_theexpr), alg_set_property(q_0, "Unit", alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Obj")), "Name")), "Lexeme"))))))));
            alg_hold_top = rh_730;
            (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1)));
            alg_hold_top = rh_730;
            Value ret_61 = alg_nil();
            alg_root_top = rt_base;
            return ret_61;
            alg_hold_top = rh_730;
        }
    }
    alg_hold_top = rh_729;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1)));
    alg_hold_top = rh_729;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
    alg_hold_top = rh_729;
    Value ret_62 = alg_nil();
    alg_root_top = rt_base;
    return ret_62;
}

static Value m_resolver_visitsuperexpr_1_superexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "SuperExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_731 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "CurrentClass"), e_classtype_classVnone)))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Fail", (Value[]){alg_hold(alg_property(v_theexpr, "Keyword")), alg_literal("Can't use 'super' outside a class.")}, 2)));
    } else {
        if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "CurrentClass"), e_classtype_classVsubclass)))) {
            alg_raise(alg_hold(alg_invoke(v_this, "Fail", (Value[]){alg_hold(alg_property(v_theexpr, "Keyword")), alg_literal("Can't use 'super' in a class with no superclass.")}, 2)));
        }
    }
    alg_hold_top = rh_731;
    (void)(alg_hold((q_0 = alg_hold(v_theexpr), alg_invoke(v_this, "ResolveLocal", (Value[]){q_0, alg_hold(alg_property(v_theexpr, "Keyword"))}, 2))));
    alg_hold_top = rh_731;
    Value ret_63 = alg_nil();
    alg_root_top = rt_base;
    return ret_63;
}

static Value m_resolver_visitthisexpr_1_thisexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "ThisExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_732 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "CurrentClass"), e_classtype_classVnone)))) {
        {
            int32_t rh_733 = alg_hold_top;
            alg_raise(alg_hold(alg_invoke(v_this, "Fail", (Value[]){alg_hold(alg_property(v_theexpr, "Keyword")), alg_literal("Can't use 'this' outside a class.")}, 2)));
            alg_hold_top = rh_733;
        }
    }
    alg_hold_top = rh_732;
    (void)(alg_hold((q_0 = alg_hold(v_theexpr), alg_invoke(v_this, "ResolveLocal", (Value[]){q_0, alg_hold(alg_property(v_theexpr, "Keyword"))}, 2))));
    alg_hold_top = rh_732;
    Value ret_64 = alg_nil();
    alg_root_top = rt_base;
    return ret_64;
}

static Value m_resolver_visitisexpr_1_isexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "IsExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_734 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
    alg_hold_top = rh_734;
    Value ret_65 = alg_nil();
    alg_root_top = rt_base;
    return ret_65;
}

static Value m_resolver_visitgrouping_1_groupingexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "GroupingExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_735 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1)));
    alg_hold_top = rh_735;
    Value ret_66 = alg_nil();
    alg_root_top = rt_base;
    return ret_66;
}

static Value m_resolver_visitguard_1_guardexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "GuardExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_736 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1)));
    alg_hold_top = rh_736;
    Value ret_67 = alg_nil();
    alg_root_top = rt_base;
    return ret_67;
}

static Value m_resolver_visitchain_1_chainexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "ChainExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_737 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1)));
    alg_hold_top = rh_737;
    Value ret_68 = alg_nil();
    alg_root_top = rt_base;
    return ret_68;
}

static Value m_resolver_visitsubscriptexpr_1_subscriptexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "SubscriptExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_738 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
    alg_hold_top = rh_738;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1)));
    alg_hold_top = rh_738;
    Value ret_69 = alg_nil();
    alg_root_top = rt_base;
    return ret_69;
}

static Value m_resolver_visitsetsubscriptexpr_1_setsubscriptexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "SetSubscriptExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_739 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
    alg_hold_top = rh_739;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1)));
    alg_hold_top = rh_739;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1)));
    alg_hold_top = rh_739;
    Value ret_70 = alg_nil();
    alg_root_top = rt_base;
    return ret_70;
}

static Value m_resolver_visitcollectionexpr_1_collectionexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "CollectionExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_740 = alg_hold_top;
    {
        int32_t rt_741 = alg_root_top;
        Value loop_71 = alg_iterable(alg_hold(alg_property(v_theexpr, "Keys")));
        (void)loop_71;
        alg_root(&loop_71, 1);
        for (int32_t at_71 = 0; alg_iterable_more(loop_71, at_71); at_71++) {
            alg_safe_point();
            int32_t rt_742 = alg_root_top;
            Value v_key = alg_iterable_at(loop_71, at_71);
            (void)v_key;
            alg_root(&v_key, 1);
            (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){v_key}, 1)));
            alg_root_top = rt_742;
        }
        alg_root_top = rt_741;
    }
    alg_hold_top = rh_740;
    {
        int32_t rt_743 = alg_root_top;
        Value loop_72 = alg_iterable(alg_hold(alg_property(v_theexpr, "Values")));
        (void)loop_72;
        alg_root(&loop_72, 1);
        for (int32_t at_72 = 0; alg_iterable_more(loop_72, at_72); at_72++) {
            alg_safe_point();
            int32_t rt_744 = alg_root_top;
            Value v_value = alg_iterable_at(loop_72, at_72);
            (void)v_value;
            alg_root(&v_value, 1);
            (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){v_value}, 1)));
            alg_root_top = rt_744;
        }
        alg_root_top = rt_743;
    }
    alg_hold_top = rh_740;
    Value ret_73 = alg_nil();
    alg_root_top = rt_base;
    return ret_73;
}

static Value m_resolver_visitliteral_1_literalexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "LiteralExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_745 = alg_hold_top;
    Value ret_74 = alg_nil();
    alg_root_top = rt_base;
    return ret_74;
}

static Value m_resolver_visitvariableexpr_1_variableexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "VariableExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_746 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "ResolveBare", (Value[]){v_theexpr, alg_bool(false)}, 2)));
    alg_hold_top = rh_746;
    Value ret_75 = alg_nil();
    alg_root_top = rt_base;
    return ret_75;
}

static Value m_resolver_resolvebare_2_variableexpr_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "VariableExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    Value v_ascallee = alg_widen(args[1], "Boolean");
    (void)v_ascallee;
    alg_root(&v_ascallee, 1);
    int32_t rh_747 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[8] = alg_hold(alg_not(alg_hold(alg_property(alg_property(v_this, "Scopes"), "IsEmpty")))), !alg_truthy(or_slots[8]) ? or_slots[8] : alg_hold(alg_equal(alg_hold((q_0 = alg_hold(alg_invoke(alg_property(v_this, "Scopes"), "Peek", NULL, 0)), alg_invoke(q_0, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1))}, 1))), alg_bool(false))))))) {
        {
            int32_t rh_748 = alg_hold_top;
            alg_raise(alg_hold(alg_invoke(v_this, "Fail", (Value[]){alg_hold(alg_property(v_theexpr, "Name")), alg_literal("Can't read local variable in its own initializer.")}, 2)));
            alg_hold_top = rh_748;
        }
    }
    alg_hold_top = rh_747;
    if (alg_truthy(alg_hold(alg_not(v_ascallee)))) {
        {
            int32_t rh_749 = alg_hold_top;
            (void)(alg_hold((q_1 = alg_hold(v_theexpr), alg_set_property(q_1, "FieldFirst", alg_hold(alg_invoke(v_this, "FieldFirstFor", (Value[]){alg_hold(alg_property(v_theexpr, "Name"))}, 1))))));
            alg_hold_top = rh_749;
            (void)(alg_hold(alg_invoke(v_this, "WarnIfFieldHidden", (Value[]){alg_hold(alg_property(v_theexpr, "Name"))}, 1)));
            alg_hold_top = rh_749;
        }
    }
    alg_hold_top = rh_747;
    (void)(alg_hold((q_2 = alg_hold(v_theexpr), alg_invoke(v_this, "ResolveLocal", (Value[]){q_2, alg_hold(alg_property(v_theexpr, "Name"))}, 2))));
    alg_hold_top = rh_747;
    Value ret_76 = alg_nil();
    alg_root_top = rt_base;
    return ret_76;
}

static Value m_resolver_checkduplicates_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_750 = alg_hold_top;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_750;
    Value v_memberowner = alg_nil();
    (void)v_memberowner;
    alg_root(&v_memberowner, 1);
    alg_hold_top = rh_750;
    Value v_signatures = alg_nil();
    (void)v_signatures;
    alg_root(&v_signatures, 1);
    alg_hold_top = rh_750;
    (void)((v_seen = alg_hold(alg_set())));
    alg_hold_top = rh_750;
    (void)((v_memberowner = alg_hold(alg_map())));
    alg_hold_top = rh_750;
    (void)((v_signatures = alg_hold(alg_map())));
    alg_hold_top = rh_750;
    {
        int32_t rt_751 = alg_root_top;
        Value loop_77 = alg_iterable(v_statements);
        (void)loop_77;
        alg_root(&loop_77, 1);
        for (int32_t at_77 = 0; alg_iterable_more(loop_77, at_77); at_77++) {
            alg_safe_point();
            int32_t rt_752 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_77, at_77);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_753 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_thestmt, k_modulestmt))) {
                    {
                        int32_t rh_754 = alg_hold_top;
                        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))) {
                            (void)(alg_hold(alg_invoke(v_this, "CheckDuplicates", (Value[]){alg_hold(alg_property(v_thestmt, "Statements"))}, 1)));
                        }
                        alg_hold_top = rh_754;
                    }
                } else {
                    {
                        int32_t rt_755 = alg_root_top;
                        int32_t rh_756 = alg_hold_top;
                        Value v_thename = alg_literal("");
                        (void)v_thename;
                        alg_root(&v_thename, 1);
                        alg_hold_top = rh_756;
                        Value v_written = alg_literal("");
                        (void)v_written;
                        alg_root(&v_written, 1);
                        alg_hold_top = rh_756;
                        if (alg_truthy(alg_is_class(v_thestmt, k_functionstmt))) {
                            {
                                int32_t rt_757 = alg_root_top;
                                int32_t rh_758 = alg_hold_top;
                                Value v_fnname = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1));
                                (void)v_fnname;
                                alg_root(&v_fnname, 1);
                                alg_hold_top = rh_758;
                                Value v_signature = alg_hold(alg_invoke(v_this, "SignatureOf", (Value[]){v_thestmt}, 1));
                                (void)v_signature;
                                alg_root(&v_signature, 1);
                                alg_hold_top = rh_758;
                                if (alg_truthy(alg_hold((or_slots[9] = alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_fnname}, 1)), alg_truthy(or_slots[9]) ? or_slots[9] : alg_hold(alg_invoke(v_memberowner, "Contains", (Value[]){v_fnname}, 1)))))) {
                                    alg_raise(alg_hold((q_0 = alg_hold(alg_property(v_thestmt, "Name")), alg_invoke(v_this, "Fail", (Value[]){q_0, alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))))), alg_literal("' is already defined.")))}, 2))));
                                }
                                alg_hold_top = rh_758;
                                if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_signatures, "Contains", (Value[]){v_fnname}, 1)))))) {
                                    (void)(alg_hold((q_1 = alg_hold(v_signatures), q_2 = alg_hold(v_fnname), alg_invoke(q_1, "Put", (Value[]){q_2, alg_hold(alg_list())}, 2))));
                                }
                                alg_hold_top = rh_758;
                                Value v_taken = alg_hold(alg_invoke(v_signatures, "Get", (Value[]){v_fnname}, 1));
                                (void)v_taken;
                                alg_root(&v_taken, 1);
                                alg_hold_top = rh_758;
                                {
                                    int32_t rt_759 = alg_root_top;
                                    Value loop_78 = alg_iterable(v_taken);
                                    (void)loop_78;
                                    alg_root(&loop_78, 1);
                                    for (int32_t at_78 = 0; alg_iterable_more(loop_78, at_78); at_78++) {
                                        alg_safe_point();
                                        int32_t rt_760 = alg_root_top;
                                        Value v_item = alg_iterable_at(loop_78, at_78);
                                        (void)v_item;
                                        alg_root(&v_item, 1);
                                        if (alg_truthy(alg_hold((q_3 = alg_hold(alg_str(v_item)), alg_equal(q_3, v_signature))))) {
                                            alg_raise(alg_hold((q_4 = alg_hold(alg_property(v_thestmt, "Name")), alg_invoke(v_this, "Fail", (Value[]){q_4, alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))))), alg_literal("' is already defined.")))}, 2))));
                                        }
                                        alg_root_top = rt_760;
                                    }
                                    alg_root_top = rt_759;
                                }
                                alg_hold_top = rh_758;
                                (void)(alg_hold(alg_invoke(v_taken, "Add", (Value[]){v_signature}, 1)));
                                alg_hold_top = rh_758;
                                alg_root_top = rt_757;
                            }
                        }
                        alg_hold_top = rh_756;
                        if (alg_truthy(alg_is_class(v_thestmt, k_classstmt))) {
                            (void)((v_thename = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))));
                        }
                        alg_hold_top = rh_756;
                        if (alg_truthy(alg_is_class(v_thestmt, k_objectstmt))) {
                            (void)((v_thename = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))));
                        }
                        alg_hold_top = rh_756;
                        if (alg_truthy(alg_is_class(v_thestmt, k_varstmt))) {
                            (void)((v_thename = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))));
                        }
                        alg_hold_top = rh_756;
                        if (alg_truthy(alg_hold(alg_not_equal(v_thename, alg_literal(""))))) {
                            (void)((v_written = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))));
                        }
                        alg_hold_top = rh_756;
                        if (alg_truthy(alg_is_class(v_thestmt, k_enumstmt))) {
                            {
                                int32_t rt_761 = alg_root_top;
                                int32_t rh_762 = alg_hold_top;
                                Value v_owner = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1));
                                (void)v_owner;
                                alg_root(&v_owner, 1);
                                alg_hold_top = rh_762;
                                {
                                    int32_t rt_763 = alg_root_top;
                                    Value loop_79 = alg_iterable(alg_hold(alg_property(v_thestmt, "Members")));
                                    (void)loop_79;
                                    alg_root(&loop_79, 1);
                                    for (int32_t at_79 = 0; alg_iterable_more(loop_79, at_79); at_79++) {
                                        alg_safe_point();
                                        int32_t rt_764 = alg_root_top;
                                        Value v_themember = alg_iterable_at(loop_79, at_79);
                                        (void)v_themember;
                                        alg_root(&v_themember, 1);
                                        {
                                            int32_t rt_765 = alg_root_top;
                                            int32_t rh_766 = alg_hold_top;
                                            Value v_member = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_themember, "Lexeme"))}, 1));
                                            (void)v_member;
                                            alg_root(&v_member, 1);
                                            alg_hold_top = rh_766;
                                            Value v_aswritten = alg_hold(alg_str(alg_hold(alg_property(v_themember, "Lexeme"))));
                                            (void)v_aswritten;
                                            alg_root(&v_aswritten, 1);
                                            alg_hold_top = rh_766;
                                            if (alg_truthy(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_member}, 1)))) {
                                                alg_raise(alg_hold((q_5 = alg_hold(v_themember), alg_invoke(v_this, "Fail", (Value[]){q_5, alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_aswritten)), alg_literal("' is already defined.")))}, 2))));
                                            }
                                            alg_hold_top = rh_766;
                                            if (alg_truthy(alg_hold(alg_invoke(v_memberowner, "Contains", (Value[]){v_member}, 1)))) {
                                                if (alg_truthy(alg_hold((q_6 = alg_hold(alg_str(alg_hold(alg_invoke(v_memberowner, "Get", (Value[]){v_member}, 1)))), alg_equal(q_6, v_owner))))) {
                                                    alg_raise(alg_hold((q_7 = alg_hold(v_themember), alg_invoke(v_this, "Fail", (Value[]){q_7, alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_aswritten)), alg_literal("' is already defined.")))}, 2))));
                                                }
                                            }
                                            alg_hold_top = rh_766;
                                            (void)(alg_hold(alg_invoke(v_memberowner, "Put", (Value[]){v_member, v_owner}, 2)));
                                            alg_hold_top = rh_766;
                                            alg_root_top = rt_765;
                                        }
                                        alg_root_top = rt_764;
                                    }
                                    alg_root_top = rt_763;
                                }
                                alg_hold_top = rh_762;
                                (void)((v_thename = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))));
                                alg_hold_top = rh_762;
                                (void)((v_written = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))));
                                alg_hold_top = rh_762;
                                alg_root_top = rt_761;
                            }
                        }
                        alg_hold_top = rh_756;
                        if (alg_truthy(alg_is_class(v_thestmt, k_vargroupstmt))) {
                            {
                                int32_t rt_767 = alg_root_top;
                                Value loop_80 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                                (void)loop_80;
                                alg_root(&loop_80, 1);
                                for (int32_t at_80 = 0; alg_iterable_more(loop_80, at_80); at_80++) {
                                    alg_safe_point();
                                    int32_t rt_768 = alg_root_top;
                                    Value v_eachname = alg_iterable_at(loop_80, at_80);
                                    (void)v_eachname;
                                    alg_root(&v_eachname, 1);
                                    {
                                        int32_t rt_769 = alg_root_top;
                                        int32_t rh_770 = alg_hold_top;
                                        Value v_each = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_eachname, "Lexeme"))}, 1));
                                        (void)v_each;
                                        alg_root(&v_each, 1);
                                        alg_hold_top = rh_770;
                                        if (alg_truthy(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_each}, 1)))) {
                                            alg_raise(alg_hold((q_8 = alg_hold(v_eachname), alg_invoke(v_this, "Fail", (Value[]){q_8, alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(v_eachname, "Lexeme")))))), alg_literal("' is already defined.")))}, 2))));
                                        }
                                        alg_hold_top = rh_770;
                                        if (alg_truthy(alg_hold(alg_invoke(v_memberowner, "Contains", (Value[]){v_each}, 1)))) {
                                            alg_raise(alg_hold((q_9 = alg_hold(v_eachname), alg_invoke(v_this, "Fail", (Value[]){q_9, alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(v_eachname, "Lexeme")))))), alg_literal("' is already defined.")))}, 2))));
                                        }
                                        alg_hold_top = rh_770;
                                        if (alg_truthy(alg_hold(alg_invoke(v_signatures, "Contains", (Value[]){v_each}, 1)))) {
                                            alg_raise(alg_hold((q_10 = alg_hold(v_eachname), alg_invoke(v_this, "Fail", (Value[]){q_10, alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(v_eachname, "Lexeme")))))), alg_literal("' is already defined.")))}, 2))));
                                        }
                                        alg_hold_top = rh_770;
                                        (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_each}, 1)));
                                        alg_hold_top = rh_770;
                                        alg_root_top = rt_769;
                                    }
                                    alg_root_top = rt_768;
                                }
                                alg_root_top = rt_767;
                            }
                        }
                        alg_hold_top = rh_756;
                        if (alg_truthy(alg_hold(alg_not_equal(v_thename, alg_literal(""))))) {
                            {
                                int32_t rh_771 = alg_hold_top;
                                if (alg_truthy(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_thename}, 1)))) {
                                    alg_raise(alg_hold((q_11 = alg_hold(alg_property(v_thestmt, "Name")), alg_invoke(v_this, "Fail", (Value[]){q_11, alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_written)), alg_literal("' is already defined.")))}, 2))));
                                }
                                alg_hold_top = rh_771;
                                if (alg_truthy(alg_hold(alg_invoke(v_memberowner, "Contains", (Value[]){v_thename}, 1)))) {
                                    alg_raise(alg_hold((q_12 = alg_hold(alg_property(v_thestmt, "Name")), alg_invoke(v_this, "Fail", (Value[]){q_12, alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_written)), alg_literal("' is already defined.")))}, 2))));
                                }
                                alg_hold_top = rh_771;
                                if (alg_truthy(alg_hold(alg_invoke(v_signatures, "Contains", (Value[]){v_thename}, 1)))) {
                                    alg_raise(alg_hold((q_13 = alg_hold(alg_property(v_thestmt, "Name")), alg_invoke(v_this, "Fail", (Value[]){q_13, alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_written)), alg_literal("' is already defined.")))}, 2))));
                                }
                                alg_hold_top = rh_771;
                                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_thename}, 1)));
                                alg_hold_top = rh_771;
                            }
                        }
                        alg_hold_top = rh_756;
                        alg_root_top = rt_755;
                    }
                }
                alg_hold_top = rh_753;
            }
            alg_root_top = rt_752;
        }
        alg_root_top = rt_751;
    }
    alg_hold_top = rh_750;
    Value ret_81 = alg_nil();
    alg_root_top = rt_base;
    return ret_81;
}

static Value m_resolver_signatureof_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_772 = alg_hold_top;
    Value v_text = alg_nil();
    (void)v_text;
    alg_root(&v_text, 1);
    alg_hold_top = rh_772;
    (void)((v_text = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"))))));
    alg_hold_top = rh_772;
    {
        int32_t rt_773 = alg_root_top;
        int32_t rh_774 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_774;
        {
            int32_t rh_775 = alg_hold_top;
            for (; (alg_hold_top = rh_775, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"))))))); (alg_hold_top = rh_775, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_776 = alg_root_top;
                    int32_t rh_777 = alg_hold_top;
                    Value v_declared = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(v_thestmt, "ParamTypes")), alg_subscript_get(q_1, v_i)))));
                    (void)v_declared;
                    alg_root(&v_declared, 1);
                    alg_hold_top = rh_777;
                    if (alg_truthy(alg_hold(alg_equal(v_declared, alg_literal(""))))) {
                        (void)((v_declared = alg_literal("Any")));
                    }
                    alg_hold_top = rh_777;
                    (void)((v_text = alg_hold((q_2 = alg_hold(alg_add(v_text, alg_char_value(47))), alg_add(q_2, alg_hold(f_foldcase(NULL, (Value[]){v_declared}, 1)))))));
                    alg_hold_top = rh_777;
                    alg_root_top = rt_776;
                }
            }
        }
        alg_hold_top = rh_774;
        alg_root_top = rt_773;
    }
    alg_hold_top = rh_772;
    Value ret_82 = v_text;
    alg_root_top = rt_base;
    return ret_82;
    alg_hold_top = rh_772;
    Value ret_83 = alg_nil();
    alg_root_top = rt_base;
    return ret_83;
}

static Value m_resolver_checkmethodduplicates_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_methods = alg_widen(args[0], "List");
    (void)v_methods;
    alg_root(&v_methods, 1);
    int32_t rh_778 = alg_hold_top;
    Value v_signatures = alg_nil();
    (void)v_signatures;
    alg_root(&v_signatures, 1);
    alg_hold_top = rh_778;
    (void)((v_signatures = alg_hold(alg_map())));
    alg_hold_top = rh_778;
    {
        int32_t rt_779 = alg_root_top;
        Value loop_84 = alg_iterable(v_methods);
        (void)loop_84;
        alg_root(&loop_84, 1);
        for (int32_t at_84 = 0; alg_iterable_more(loop_84, at_84); at_84++) {
            alg_safe_point();
            int32_t rt_780 = alg_root_top;
            Value v_method = alg_iterable_at(loop_84, at_84);
            (void)v_method;
            alg_root(&v_method, 1);
            {
                int32_t rt_781 = alg_root_top;
                int32_t rh_782 = alg_hold_top;
                Value v_fnname = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))}, 1));
                (void)v_fnname;
                alg_root(&v_fnname, 1);
                alg_hold_top = rh_782;
                Value v_signature = alg_hold(alg_invoke(v_this, "SignatureOf", (Value[]){v_method}, 1));
                (void)v_signature;
                alg_root(&v_signature, 1);
                alg_hold_top = rh_782;
                if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_signatures, "Contains", (Value[]){v_fnname}, 1)))))) {
                    (void)(alg_hold((q_0 = alg_hold(v_signatures), q_1 = alg_hold(v_fnname), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_list())}, 2))));
                }
                alg_hold_top = rh_782;
                Value v_taken = alg_hold(alg_invoke(v_signatures, "Get", (Value[]){v_fnname}, 1));
                (void)v_taken;
                alg_root(&v_taken, 1);
                alg_hold_top = rh_782;
                {
                    int32_t rt_783 = alg_root_top;
                    Value loop_85 = alg_iterable(v_taken);
                    (void)loop_85;
                    alg_root(&loop_85, 1);
                    for (int32_t at_85 = 0; alg_iterable_more(loop_85, at_85); at_85++) {
                        alg_safe_point();
                        int32_t rt_784 = alg_root_top;
                        Value v_item = alg_iterable_at(loop_85, at_85);
                        (void)v_item;
                        alg_root(&v_item, 1);
                        if (alg_truthy(alg_hold((q_2 = alg_hold(alg_str(v_item)), alg_equal(q_2, v_signature))))) {
                            alg_raise(alg_hold((q_3 = alg_hold(alg_property(v_method, "Name")), alg_invoke(v_this, "Fail", (Value[]){q_3, alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme")))))), alg_literal("' is already defined.")))}, 2))));
                        }
                        alg_root_top = rt_784;
                    }
                    alg_root_top = rt_783;
                }
                alg_hold_top = rh_782;
                (void)(alg_hold(alg_invoke(v_taken, "Add", (Value[]){v_signature}, 1)));
                alg_hold_top = rh_782;
                alg_root_top = rt_781;
            }
            alg_root_top = rt_780;
        }
        alg_root_top = rt_779;
    }
    alg_hold_top = rh_778;
    Value ret_86 = alg_nil();
    alg_root_top = rt_base;
    return ret_86;
}

static Value m_resolver_checkfieldduplicates_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_fields = alg_widen(args[0], "List");
    (void)v_fields;
    alg_root(&v_fields, 1);
    int32_t rh_785 = alg_hold_top;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_785;
    (void)((v_seen = alg_hold(alg_set())));
    alg_hold_top = rh_785;
    {
        int32_t rt_786 = alg_root_top;
        Value loop_87 = alg_iterable(v_fields);
        (void)loop_87;
        alg_root(&loop_87, 1);
        for (int32_t at_87 = 0; alg_iterable_more(loop_87, at_87); at_87++) {
            alg_safe_point();
            int32_t rt_787 = alg_root_top;
            Value v_field = alg_iterable_at(loop_87, at_87);
            (void)v_field;
            alg_root(&v_field, 1);
            {
                int32_t rt_788 = alg_root_top;
                int32_t rh_789 = alg_hold_top;
                Value v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme"))}, 1));
                (void)v_folded;
                alg_root(&v_folded, 1);
                alg_hold_top = rh_789;
                if (alg_truthy(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_folded}, 1)))) {
                    alg_raise(alg_hold((q_0 = alg_hold(alg_property(v_field, "Name")), alg_invoke(v_this, "Fail", (Value[]){q_0, alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme")))))), alg_literal("' is already defined.")))}, 2))));
                }
                alg_hold_top = rh_789;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_folded}, 1)));
                alg_hold_top = rh_789;
                alg_root_top = rt_788;
            }
            alg_root_top = rt_787;
        }
        alg_root_top = rt_786;
    }
    alg_hold_top = rh_785;
    Value ret_88 = alg_nil();
    alg_root_top = rt_base;
    return ret_88;
}

static Value m_resolver_checkinheritance_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_790 = alg_hold_top;
    Value v_parent = alg_nil();
    (void)v_parent;
    alg_root(&v_parent, 1);
    alg_hold_top = rh_790;
    Value v_named = alg_nil();
    (void)v_named;
    alg_root(&v_named, 1);
    alg_hold_top = rh_790;
    (void)((v_parent = alg_hold(alg_map())));
    alg_hold_top = rh_790;
    (void)((v_named = alg_hold(alg_map())));
    alg_hold_top = rh_790;
    {
        int32_t rt_791 = alg_root_top;
        Value loop_89 = alg_iterable(v_statements);
        (void)loop_89;
        alg_root(&loop_89, 1);
        for (int32_t at_89 = 0; alg_iterable_more(loop_89, at_89); at_89++) {
            alg_safe_point();
            int32_t rt_792 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_89, at_89);
            (void)v_statement;
            alg_root(&v_statement, 1);
            if (alg_truthy(alg_is_class(v_statement, k_classstmt))) {
                if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_statement, "Superclass")), alg_nil())))) {
                    {
                        int32_t rh_793 = alg_hold_top;
                        (void)(alg_hold((q_0 = alg_hold(v_parent), q_1 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_statement, "Name")), "Lexeme"))}, 1)), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_statement, "Superclass")), "Name")), "Lexeme"))}, 1))}, 2))));
                        alg_hold_top = rh_793;
                        (void)(alg_hold((q_2 = alg_hold(v_named), q_3 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_statement, "Name")), "Lexeme"))}, 1)), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_property(v_statement, "Name"))}, 2))));
                        alg_hold_top = rh_793;
                    }
                }
            }
            alg_root_top = rt_792;
        }
        alg_root_top = rt_791;
    }
    alg_hold_top = rh_790;
    {
        int32_t rt_794 = alg_root_top;
        Value loop_90 = alg_iterable(alg_hold(alg_invoke(v_parent, "Keys", NULL, 0)));
        (void)loop_90;
        alg_root(&loop_90, 1);
        for (int32_t at_90 = 0; alg_iterable_more(loop_90, at_90); at_90++) {
            alg_safe_point();
            int32_t rt_795 = alg_root_top;
            Value v_name = alg_iterable_at(loop_90, at_90);
            (void)v_name;
            alg_root(&v_name, 1);
            {
                int32_t rt_796 = alg_root_top;
                int32_t rh_797 = alg_hold_top;
                Value v_seen = alg_hold(alg_set());
                (void)v_seen;
                alg_root(&v_seen, 1);
                alg_hold_top = rh_797;
                Value v_at = alg_hold(alg_str(v_name));
                (void)v_at;
                alg_root(&v_at, 1);
                alg_hold_top = rh_797;
                {
                    int32_t rh_798 = alg_hold_top;
                    while ((alg_hold_top = rh_798, alg_truthy(alg_hold(alg_invoke(v_parent, "Contains", (Value[]){v_at}, 1))))) {
                        alg_safe_point();
                        {
                            int32_t rh_799 = alg_hold_top;
                            if (alg_truthy(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_at}, 1)))) {
                                alg_raise(alg_hold(alg_invoke(v_this, "Fail", (Value[]){alg_hold(alg_cast_class((q_4 = alg_hold(v_named), alg_invoke(q_4, "Get", (Value[]){alg_hold(alg_str(v_name))}, 1)), k_token, "Token")), alg_literal("A class can't inherit from itself.")}, 2)));
                            }
                            alg_hold_top = rh_799;
                            (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_at}, 1)));
                            alg_hold_top = rh_799;
                            (void)((v_at = alg_hold(alg_str(alg_hold(alg_invoke(v_parent, "Get", (Value[]){v_at}, 1))))));
                            alg_hold_top = rh_799;
                        }
                    }
                }
                alg_hold_top = rh_797;
                alg_root_top = rt_796;
            }
            alg_root_top = rt_795;
        }
        alg_root_top = rt_794;
    }
    alg_hold_top = rh_790;
    Value ret_91 = alg_nil();
    alg_root_top = rt_base;
    return ret_91;
}

static Value m_resolver_resolveall_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_800 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_property(v_this, "Collected"))))) {
        {
            int32_t rh_801 = alg_hold_top;
            (void)(alg_set_property(v_this, "Collected", alg_bool(true)));
            alg_hold_top = rh_801;
            (void)(alg_hold(alg_invoke(v_this, "CollectDottable", (Value[]){v_statements}, 1)));
            alg_hold_top = rh_801;
            (void)(alg_hold(alg_invoke(v_this, "CollectExtensions", (Value[]){v_statements, alg_literal("")}, 2)));
            alg_hold_top = rh_801;
            (void)(alg_hold(alg_invoke(v_this, "AdoptBindings", (Value[]){alg_hold(alg_invoke(v_this, "BindingsOf", (Value[]){v_statements}, 1))}, 1)));
            alg_hold_top = rh_801;
            (void)(alg_hold(alg_invoke(v_this, "CheckDuplicates", (Value[]){v_statements}, 1)));
            alg_hold_top = rh_801;
            (void)(alg_hold(alg_invoke(v_this, "CheckInheritance", (Value[]){v_statements}, 1)));
            alg_hold_top = rh_801;
        }
    }
    alg_hold_top = rh_800;
    (void)(alg_hold(alg_invoke(v_this, "PushLabels", (Value[]){v_statements}, 1)));
    alg_hold_top = rh_800;
    {
        int32_t rt_802 = alg_root_top;
        Value loop_92 = alg_iterable(v_statements);
        (void)loop_92;
        alg_root(&loop_92, 1);
        for (int32_t at_92 = 0; alg_iterable_more(loop_92, at_92); at_92++) {
            alg_safe_point();
            int32_t rt_803 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_92, at_92);
            (void)v_statement;
            alg_root(&v_statement, 1);
            {
                int32_t rh_804 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){v_statement}, 1)));
                alg_hold_top = rh_804;
            }
            alg_root_top = rt_803;
        }
        alg_root_top = rt_802;
    }
    alg_hold_top = rh_800;
    (void)(alg_hold(alg_invoke(v_this, "PopLabels", NULL, 0)));
    alg_hold_top = rh_800;
    Value ret_93 = alg_nil();
    alg_root_top = rt_base;
    return ret_93;
}

static Value m_resolver_pushlabels_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_805 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_805;
    (void)((v_found = alg_hold(alg_list())));
    alg_hold_top = rh_805;
    {
        int32_t rt_806 = alg_root_top;
        Value loop_94 = alg_iterable(v_statements);
        (void)loop_94;
        alg_root(&loop_94, 1);
        for (int32_t at_94 = 0; alg_iterable_more(loop_94, at_94); at_94++) {
            alg_safe_point();
            int32_t rt_807 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_94, at_94);
            (void)v_statement;
            alg_root(&v_statement, 1);
            if (alg_truthy(alg_is_class(v_statement, k_labelstmt))) {
                (void)(alg_hold(alg_invoke(v_found, "Add", (Value[]){v_statement}, 1)));
            }
            alg_root_top = rt_807;
        }
        alg_root_top = rt_806;
    }
    alg_hold_top = rh_805;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "LabelScopes"), "Add", (Value[]){v_found}, 1)));
    alg_hold_top = rh_805;
    Value ret_95 = alg_nil();
    alg_root_top = rt_base;
    return ret_95;
}

static Value m_resolver_poplabels_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_808 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "LabelScopes")), alg_invoke(q_0, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LabelScopes"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_808;
    Value ret_96 = alg_nil();
    alg_root_top = rt_base;
    return ret_96;
}

static Value m_resolver_findlabel_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_named = alg_widen(args[0], "String");
    (void)v_named;
    alg_root(&v_named, 1);
    int32_t rh_809 = alg_hold_top;
    {
        int32_t rt_810 = alg_root_top;
        int32_t rh_811 = alg_hold_top;
        Value v_s = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LabelScopes"), "Length")), alg_int(1)));
        (void)v_s;
        alg_root(&v_s, 1);
        alg_hold_top = rh_811;
        {
            int32_t rh_812 = alg_hold_top;
            for (; (alg_hold_top = rh_812, alg_truthy(alg_hold(alg_greater_equal(v_s, alg_int(0))))); (alg_hold_top = rh_812, (v_s = alg_hold(alg_subtract(v_s, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_813 = alg_root_top;
                    int32_t rh_814 = alg_hold_top;
                    Value v_scope = alg_hold(alg_subscript_get(alg_property(v_this, "LabelScopes"), v_s));
                    (void)v_scope;
                    alg_root(&v_scope, 1);
                    alg_hold_top = rh_814;
                    {
                        int32_t rt_815 = alg_root_top;
                        Value loop_97 = alg_iterable(v_scope);
                        (void)loop_97;
                        alg_root(&loop_97, 1);
                        for (int32_t at_97 = 0; alg_iterable_more(loop_97, at_97); at_97++) {
                            alg_safe_point();
                            int32_t rt_816 = alg_root_top;
                            Value v_each = alg_iterable_at(loop_97, at_97);
                            (void)v_each;
                            alg_root(&v_each, 1);
                            if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_each, "Name")), "Lexeme"))))}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_named}, 1))))))) {
                                Value ret_98 = v_each;
                                alg_root_top = rt_base;
                                return ret_98;
                            }
                            alg_root_top = rt_816;
                        }
                        alg_root_top = rt_815;
                    }
                    alg_hold_top = rh_814;
                    alg_root_top = rt_813;
                }
            }
        }
        alg_hold_top = rh_811;
        alg_root_top = rt_810;
    }
    alg_hold_top = rh_809;
    Value ret_99 = alg_nil();
    alg_root_top = rt_base;
    return ret_99;
    alg_hold_top = rh_809;
    Value ret_100 = alg_nil();
    alg_root_top = rt_base;
    return ret_100;
}

static Value m_resolver_labelscopeof_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_named = alg_widen(args[0], "String");
    (void)v_named;
    alg_root(&v_named, 1);
    int32_t rh_817 = alg_hold_top;
    {
        int32_t rt_818 = alg_root_top;
        int32_t rh_819 = alg_hold_top;
        Value v_s = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LabelScopes"), "Length")), alg_int(1)));
        (void)v_s;
        alg_root(&v_s, 1);
        alg_hold_top = rh_819;
        {
            int32_t rh_820 = alg_hold_top;
            for (; (alg_hold_top = rh_820, alg_truthy(alg_hold(alg_greater_equal(v_s, alg_int(0))))); (alg_hold_top = rh_820, (v_s = alg_hold(alg_subtract(v_s, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_821 = alg_root_top;
                    int32_t rh_822 = alg_hold_top;
                    Value v_scope = alg_hold(alg_subscript_get(alg_property(v_this, "LabelScopes"), v_s));
                    (void)v_scope;
                    alg_root(&v_scope, 1);
                    alg_hold_top = rh_822;
                    {
                        int32_t rt_823 = alg_root_top;
                        Value loop_101 = alg_iterable(v_scope);
                        (void)loop_101;
                        alg_root(&loop_101, 1);
                        for (int32_t at_101 = 0; alg_iterable_more(loop_101, at_101); at_101++) {
                            alg_safe_point();
                            int32_t rt_824 = alg_root_top;
                            Value v_each = alg_iterable_at(loop_101, at_101);
                            (void)v_each;
                            alg_root(&v_each, 1);
                            if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_each, "Name")), "Lexeme"))))}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_named}, 1))))))) {
                                Value ret_102 = v_s;
                                alg_root_top = rt_base;
                                return ret_102;
                            }
                            alg_root_top = rt_824;
                        }
                        alg_root_top = rt_823;
                    }
                    alg_hold_top = rh_822;
                    alg_root_top = rt_821;
                }
            }
        }
        alg_hold_top = rh_819;
        alg_root_top = rt_818;
    }
    alg_hold_top = rh_817;
    Value ret_103 = alg_hold(alg_negate(alg_int(1)));
    alg_root_top = rt_base;
    return ret_103;
    alg_hold_top = rh_817;
    Value ret_104 = alg_nil();
    alg_root_top = rt_base;
    return ret_104;
}

static Value m_resolver_visitgotostmt_1_gotostmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "GotoStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_825 = alg_hold_top;
    Value v_target = alg_nil();
    (void)v_target;
    alg_root(&v_target, 1);
    alg_hold_top = rh_825;
    (void)((v_target = alg_hold(alg_invoke(v_this, "FindLabel", (Value[]){alg_hold(alg_property(v_stmt, "Label"))}, 1))));
    alg_hold_top = rh_825;
    if (alg_truthy(alg_hold(alg_equal(v_target, alg_nil())))) {
        alg_raise(alg_hold((q_0 = alg_hold(alg_property(v_stmt, "Keyword")), alg_invoke(v_this, "Fail", (Value[]){q_0, alg_hold(alg_add(alg_hold(alg_add(alg_literal("No label '"), alg_hold(alg_property(v_stmt, "Label")))), alg_literal("' is in scope.")))}, 2))));
    }
    alg_hold_top = rh_825;
    if (alg_truthy(alg_hold((or_slots[10] = alg_hold(alg_greater(alg_property(v_this, "FinallyDepth"), alg_int(0))), !alg_truthy(or_slots[10]) ? or_slots[10] : alg_hold((q_1 = alg_hold(alg_invoke(v_this, "LabelScopeOf", (Value[]){alg_hold(alg_property(v_stmt, "Label"))}, 1)), alg_less(q_1, alg_property(v_this, "FinallyLabels")))))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Fail", (Value[]){alg_hold(alg_property(v_stmt, "Keyword")), alg_literal("Can't leave a 'finally' by 'goto'.")}, 2)));
    }
    alg_hold_top = rh_825;
    (void)(alg_hold(alg_set_property(v_target, "Targeted", alg_bool(true))));
    alg_hold_top = rh_825;
    Value ret_105 = alg_nil();
    alg_root_top = rt_base;
    return ret_105;
}

static Value m_resolver_resolve_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_826 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_theexpr, "Accept", (Value[]){v_this}, 1)));
    alg_hold_top = rh_826;
    Value ret_106 = alg_nil();
    alg_root_top = rt_base;
    return ret_106;
}

static Value m_resolver_resolvefunction_2_functionstmt_functiontype(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thefunction = alg_widen(args[0], "FunctionStmt");
    (void)v_thefunction;
    alg_root(&v_thefunction, 1);
    Value v_typeoffunction = alg_widen(args[1], "FunctionType");
    (void)v_typeoffunction;
    alg_root(&v_typeoffunction, 1);
    int32_t rh_827 = alg_hold_top;
    Value v_enclosingfunction = alg_nil();
    (void)v_enclosingfunction;
    alg_root(&v_enclosingfunction, 1);
    alg_hold_top = rh_827;
    (void)((v_enclosingfunction = alg_property(v_this, "CurrentFunction")));
    alg_hold_top = rh_827;
    (void)(alg_set_property(v_this, "CurrentFunction", v_typeoffunction));
    alg_hold_top = rh_827;
    (void)(alg_hold(alg_invoke(v_this, "BeginScope", NULL, 0)));
    alg_hold_top = rh_827;
    {
        int32_t rt_828 = alg_root_top;
        Value loop_107 = alg_iterable(alg_hold(alg_property(v_thefunction, "Params")));
        (void)loop_107;
        alg_root(&loop_107, 1);
        for (int32_t at_107 = 0; alg_iterable_more(loop_107, at_107); at_107++) {
            alg_safe_point();
            int32_t rt_829 = alg_root_top;
            Value v_param = alg_iterable_at(loop_107, at_107);
            (void)v_param;
            alg_root(&v_param, 1);
            {
                int32_t rh_830 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){v_param}, 1)));
                alg_hold_top = rh_830;
                (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){v_param}, 1)));
                alg_hold_top = rh_830;
            }
            alg_root_top = rt_829;
        }
        alg_root_top = rt_828;
    }
    alg_hold_top = rh_827;
    Value v_enclosinglabels = alg_property(v_this, "LabelScopes");
    (void)v_enclosinglabels;
    alg_root(&v_enclosinglabels, 1);
    alg_hold_top = rh_827;
    (void)(alg_set_property(v_this, "LabelScopes", alg_hold(alg_list())));
    alg_hold_top = rh_827;
    Value v_enclosingfinally = alg_property(v_this, "FinallyDepth");
    (void)v_enclosingfinally;
    alg_root(&v_enclosingfinally, 1);
    alg_hold_top = rh_827;
    Value v_enclosingloops = alg_property(v_this, "LoopDepth");
    (void)v_enclosingloops;
    alg_root(&v_enclosingloops, 1);
    alg_hold_top = rh_827;
    (void)(alg_set_property(v_this, "FinallyDepth", alg_int(0)));
    alg_hold_top = rh_827;
    (void)(alg_set_property(v_this, "LoopDepth", alg_int(0)));
    alg_hold_top = rh_827;
    (void)(alg_hold(alg_invoke(v_this, "ResolveAll", (Value[]){alg_hold(alg_property(v_thefunction, "Body"))}, 1)));
    alg_hold_top = rh_827;
    (void)(alg_set_property(v_this, "FinallyDepth", v_enclosingfinally));
    alg_hold_top = rh_827;
    (void)(alg_set_property(v_this, "LoopDepth", v_enclosingloops));
    alg_hold_top = rh_827;
    (void)(alg_set_property(v_this, "LabelScopes", v_enclosinglabels));
    alg_hold_top = rh_827;
    (void)(alg_hold(alg_invoke(v_this, "EndScope", NULL, 0)));
    alg_hold_top = rh_827;
    (void)(alg_set_property(v_this, "CurrentFunction", v_enclosingfunction));
    alg_hold_top = rh_827;
    Value ret_108 = alg_nil();
    alg_root_top = rt_base;
    return ret_108;
}

static Value m_resolver_beginscope_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_831 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Scopes")), alg_invoke(q_0, "Push", (Value[]){alg_hold(alg_map())}, 1))));
    alg_hold_top = rh_831;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Constants")), alg_invoke(q_1, "Push", (Value[]){alg_hold(alg_map())}, 1))));
    alg_hold_top = rh_831;
    Value ret_109 = alg_nil();
    alg_root_top = rt_base;
    return ret_109;
}

static Value m_resolver_endscope_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_832 = alg_hold_top;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Scopes"), "Pop", NULL, 0)));
    alg_hold_top = rh_832;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Constants"), "Pop", NULL, 0)));
    alg_hold_top = rh_832;
    Value ret_110 = alg_nil();
    alg_root_top = rt_base;
    return ret_110;
}

static Value m_resolver_declare_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_833 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "DeclareBinding", (Value[]){v_name, alg_bool(false)}, 2)));
    alg_hold_top = rh_833;
    Value ret_111 = alg_nil();
    alg_root_top = rt_base;
    return ret_111;
}

static Value m_resolver_declarebinding_2_token_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_isconstant = alg_widen(args[1], "Boolean");
    (void)v_isconstant;
    alg_root(&v_isconstant, 1);
    int32_t rh_834 = alg_hold_top;
    Value v_scope = alg_nil();
    (void)v_scope;
    alg_root(&v_scope, 1);
    alg_hold_top = rh_834;
    if (alg_truthy(alg_hold(alg_property(alg_property(v_this, "Scopes"), "IsEmpty")))) {
        {
            int32_t rh_835 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "GlobalConstants")), q_1 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1)), alg_invoke(q_0, "Put", (Value[]){q_1, v_isconstant}, 2))));
            alg_hold_top = rh_835;
            Value ret_112 = alg_nil();
            alg_root_top = rt_base;
            return ret_112;
            alg_hold_top = rh_835;
        }
    }
    alg_hold_top = rh_834;
    (void)((v_scope = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Scopes"), "Peek", NULL, 0), ALG_KIND_MAP, "Map"))));
    alg_hold_top = rh_834;
    if (alg_truthy(alg_hold((q_2 = alg_hold(v_scope), alg_invoke(q_2, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))) {
        {
            int32_t rh_836 = alg_hold_top;
            alg_raise(alg_hold((q_3 = alg_hold(v_name), alg_invoke(v_this, "Fail", (Value[]){q_3, alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme")))))), alg_literal("' is already defined.")))}, 2))));
            alg_hold_top = rh_836;
        }
    }
    alg_hold_top = rh_834;
    (void)(alg_hold((q_4 = alg_hold(v_scope), alg_invoke(q_4, "Put", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1)), alg_bool(false)}, 2))));
    alg_hold_top = rh_834;
    (void)(alg_hold((q_5 = alg_hold(alg_invoke(alg_property(v_this, "Constants"), "Peek", NULL, 0)), q_6 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1)), alg_invoke(q_5, "Put", (Value[]){q_6, v_isconstant}, 2))));
    alg_hold_top = rh_834;
    Value ret_113 = alg_nil();
    alg_root_top = rt_base;
    return ret_113;
}

static Value m_resolver_isconstant_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_837 = alg_hold_top;
    Value v_lexeme = alg_nil();
    (void)v_lexeme;
    alg_root(&v_lexeme, 1);
    alg_hold_top = rh_837;
    (void)((v_lexeme = alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme"))))));
    alg_hold_top = rh_837;
    {
        int32_t rt_838 = alg_root_top;
        int32_t rh_839 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Constants"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_839;
        {
            int32_t rh_840 = alg_hold_top;
            for (; (alg_hold_top = rh_840, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_840, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Constants"), v_i)), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_lexeme}, 1))}, 1))))) {
                    Value ret_114 = alg_hold(alg_cast_kind((q_1 = alg_hold(alg_subscript_get(alg_property(v_this, "Constants"), v_i)), alg_invoke(q_1, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_lexeme}, 1))}, 1)), ALG_KIND_BOOLEAN, "Boolean"));
                    alg_root_top = rt_base;
                    return ret_114;
                }
            }
        }
        alg_hold_top = rh_839;
        alg_root_top = rt_838;
    }
    alg_hold_top = rh_837;
    if (alg_truthy(alg_hold((q_2 = alg_hold(alg_property(v_this, "GlobalConstants")), alg_invoke(q_2, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_lexeme}, 1))}, 1))))) {
        Value ret_115 = alg_hold(alg_cast_kind((q_3 = alg_hold(alg_property(v_this, "GlobalConstants")), alg_invoke(q_3, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_lexeme}, 1))}, 1)), ALG_KIND_BOOLEAN, "Boolean"));
        alg_root_top = rt_base;
        return ret_115;
    }
    alg_hold_top = rh_837;
    Value ret_116 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_116;
    alg_hold_top = rh_837;
    Value ret_117 = alg_nil();
    alg_root_top = rt_base;
    return ret_117;
}

static Value m_resolver_bindingsof_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_841 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_841;
    (void)((v_found = alg_hold(alg_map())));
    alg_hold_top = rh_841;
    {
        int32_t rt_842 = alg_root_top;
        Value loop_118 = alg_iterable(v_statements);
        (void)loop_118;
        alg_root(&loop_118, 1);
        for (int32_t at_118 = 0; alg_iterable_more(loop_118, at_118); at_118++) {
            alg_safe_point();
            int32_t rt_843 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_118, at_118);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_844 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_thestmt, k_varstmt))) {
                    (void)(alg_hold((q_0 = alg_hold(v_found), q_1 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1)), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_property(v_thestmt, "IsConstant"))}, 2))));
                }
                alg_hold_top = rh_844;
                if (alg_truthy(alg_is_class(v_thestmt, k_vargroupstmt))) {
                    {
                        int32_t rt_845 = alg_root_top;
                        Value loop_119 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                        (void)loop_119;
                        alg_root(&loop_119, 1);
                        for (int32_t at_119 = 0; alg_iterable_more(loop_119, at_119); at_119++) {
                            alg_safe_point();
                            int32_t rt_846 = alg_root_top;
                            Value v_thename = alg_iterable_at(loop_119, at_119);
                            (void)v_thename;
                            alg_root(&v_thename, 1);
                            (void)(alg_hold((q_2 = alg_hold(v_found), q_3 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_thename, "Lexeme"))}, 1)), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_property(v_thestmt, "IsConstant"))}, 2))));
                            alg_root_top = rt_846;
                        }
                        alg_root_top = rt_845;
                    }
                }
                alg_hold_top = rh_844;
            }
            alg_root_top = rt_843;
        }
        alg_root_top = rt_842;
    }
    alg_hold_top = rh_841;
    Value ret_120 = v_found;
    alg_root_top = rt_base;
    return ret_120;
    alg_hold_top = rh_841;
    Value ret_121 = alg_nil();
    alg_root_top = rt_base;
    return ret_121;
}

static Value m_resolver_publicbindings_1_modulestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "ModuleStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_847 = alg_hold_top;
    Value v_hidden = alg_nil();
    (void)v_hidden;
    alg_root(&v_hidden, 1);
    alg_hold_top = rh_847;
    Value v_mine = alg_nil();
    (void)v_mine;
    alg_root(&v_mine, 1);
    alg_hold_top = rh_847;
    Value v_result = alg_nil();
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_847;
    (void)((v_hidden = alg_hold(alg_set())));
    alg_hold_top = rh_847;
    {
        int32_t rt_848 = alg_root_top;
        Value loop_122 = alg_iterable(alg_hold(alg_property(v_stmt, "PrivateNames")));
        (void)loop_122;
        alg_root(&loop_122, 1);
        for (int32_t at_122 = 0; alg_iterable_more(loop_122, at_122); at_122++) {
            alg_safe_point();
            int32_t rt_849 = alg_root_top;
            Value v_thename = alg_iterable_at(loop_122, at_122);
            (void)v_thename;
            alg_root(&v_thename, 1);
            (void)(alg_hold((q_0 = alg_hold(v_hidden), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_thename}, 1))}, 1))));
            alg_root_top = rt_849;
        }
        alg_root_top = rt_848;
    }
    alg_hold_top = rh_847;
    (void)((v_mine = alg_hold(alg_invoke(v_this, "BindingsOf", (Value[]){alg_hold(alg_property(v_stmt, "Statements"))}, 1))));
    alg_hold_top = rh_847;
    (void)((v_result = alg_hold(alg_map())));
    alg_hold_top = rh_847;
    {
        int32_t rt_850 = alg_root_top;
        Value loop_123 = alg_iterable(alg_hold(alg_invoke(v_mine, "Keys", NULL, 0)));
        (void)loop_123;
        alg_root(&loop_123, 1);
        for (int32_t at_123 = 0; alg_iterable_more(loop_123, at_123); at_123++) {
            alg_safe_point();
            int32_t rt_851 = alg_root_top;
            Value v_key = alg_iterable_at(loop_123, at_123);
            (void)v_key;
            alg_root(&v_key, 1);
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_hidden, "Contains", (Value[]){v_key}, 1)))))) {
                (void)(alg_hold((q_1 = alg_hold(v_result), q_2 = alg_hold(v_key), alg_invoke(q_1, "Put", (Value[]){q_2, alg_hold(alg_invoke(v_mine, "Get", (Value[]){v_key}, 1))}, 2))));
            }
            alg_root_top = rt_851;
        }
        alg_root_top = rt_850;
    }
    alg_hold_top = rh_847;
    Value ret_124 = v_result;
    alg_root_top = rt_base;
    return ret_124;
    alg_hold_top = rh_847;
    Value ret_125 = alg_nil();
    alg_root_top = rt_base;
    return ret_125;
}

static Value m_resolver_adoptbindings_1_map(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theirs = alg_widen(args[0], "Map");
    (void)v_theirs;
    alg_root(&v_theirs, 1);
    int32_t rh_852 = alg_hold_top;
    {
        int32_t rt_853 = alg_root_top;
        Value loop_126 = alg_iterable(alg_hold(alg_invoke(v_theirs, "Keys", NULL, 0)));
        (void)loop_126;
        alg_root(&loop_126, 1);
        for (int32_t at_126 = 0; alg_iterable_more(loop_126, at_126); at_126++) {
            alg_safe_point();
            int32_t rt_854 = alg_root_top;
            Value v_key = alg_iterable_at(loop_126, at_126);
            (void)v_key;
            alg_root(&v_key, 1);
            {
                int32_t rh_855 = alg_hold_top;
                (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "GlobalVariables")), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(v_key))}, 1))));
                alg_hold_top = rh_855;
                (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "GlobalConstants")), q_2 = alg_hold(alg_str(v_key)), alg_invoke(q_1, "Put", (Value[]){q_2, alg_hold(alg_invoke(v_theirs, "Get", (Value[]){v_key}, 1))}, 2))));
                alg_hold_top = rh_855;
            }
            alg_root_top = rt_854;
        }
        alg_root_top = rt_853;
    }
    alg_hold_top = rh_852;
    Value ret_127 = alg_nil();
    alg_root_top = rt_base;
    return ret_127;
}

static Value m_resolver_adoptbindingsof_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_unit = alg_widen(args[0], "String");
    (void)v_unit;
    alg_root(&v_unit, 1);
    int32_t rh_856 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "ExportedBindings"), "Contains", (Value[]){v_unit}, 1)))))) {
        Value ret_128 = alg_nil();
        alg_root_top = rt_base;
        return ret_128;
    }
    alg_hold_top = rh_856;
    (void)(alg_hold(alg_invoke(v_this, "AdoptBindings", (Value[]){alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "ExportedBindings"), "Get", (Value[]){v_unit}, 1), ALG_KIND_MAP, "Map"))}, 1)));
    alg_hold_top = rh_856;
    Value ret_129 = alg_nil();
    alg_root_top = rt_base;
    return ret_129;
}

static Value m_resolver_inascope_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_857 = alg_hold_top;
    {
        int32_t rt_858 = alg_root_top;
        int32_t rh_859 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_859;
        {
            int32_t rh_860 = alg_hold_top;
            for (; (alg_hold_top = rh_860, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_860, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))) {
                    Value ret_130 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_130;
                }
            }
        }
        alg_hold_top = rh_859;
        alg_root_top = rt_858;
    }
    alg_hold_top = rh_857;
    Value ret_131 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_131;
    alg_hold_top = rh_857;
    Value ret_132 = alg_nil();
    alg_root_top = rt_base;
    return ret_132;
}

static Value m_resolver_fieldfirstfor_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_861 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "CurrentClass"), e_classtype_classVnone)))) {
        Value ret_133 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_133;
    }
    alg_hold_top = rh_861;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "InAScope", (Value[]){v_name}, 1)))) {
        Value ret_134 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_134;
    }
    alg_hold_top = rh_861;
    Value ret_135 = alg_hold(alg_not(alg_hold((q_0 = alg_hold(alg_property(v_this, "GlobalVariables")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1)))));
    alg_root_top = rt_base;
    return ret_135;
    alg_hold_top = rh_861;
    Value ret_136 = alg_nil();
    alg_root_top = rt_base;
    return ret_136;
}

static Value m_resolver_warniffieldhidden_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_862 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "CurrentClass"), e_classtype_classVnone)))) {
        Value ret_137 = alg_nil();
        alg_root_top = rt_base;
        return ret_137;
    }
    alg_hold_top = rh_862;
    Value v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1));
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_862;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "CurrentFields"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_138 = alg_nil();
        alg_root_top = rt_base;
        return ret_138;
    }
    alg_hold_top = rh_862;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "GlobalVariables"), "Contains", (Value[]){v_folded}, 1)))))) {
        Value ret_139 = alg_nil();
        alg_root_top = rt_base;
        return ret_139;
    }
    alg_hold_top = rh_862;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "InAScope", (Value[]){v_name}, 1)))) {
        Value ret_140 = alg_nil();
        alg_root_top = rt_base;
        return ret_140;
    }
    alg_hold_top = rh_862;
    Value v_where = alg_hold((q_1 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_0, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_name, "File"))))}, 1))), alg_char_value(58))), alg_add(q_1, alg_hold(alg_str(alg_hold(alg_property(v_name, "LineNumber")))))));
    (void)v_where;
    alg_root(&v_where, 1);
    alg_hold_top = rh_862;
    Value v_key = alg_hold((q_2 = alg_hold(alg_add(v_where, alg_char_value(58))), alg_add(q_2, alg_hold(alg_str(v_folded)))));
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_862;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_141 = alg_nil();
        alg_root_top = rt_base;
        return ret_141;
    }
    alg_hold_top = rh_862;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
    alg_hold_top = rh_862;
    (void)(alg_hold((q_5 = alg_hold(alg_singleton(k_console)), alg_invoke(q_5, "Warn", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(v_where, alg_literal(": '"))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme"))))))), alg_literal("' is a field of "))), alg_add(q_4, alg_property(v_this, "CurrentClassName")))), alg_literal(", so the visible variable of that "))), alg_literal("name is used instead.")))}, 1))));
    alg_hold_top = rh_862;
    Value ret_142 = alg_nil();
    alg_root_top = rt_base;
    return ret_142;
}

static Value m_resolver_define_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_863 = alg_hold_top;
    Value v_scope = alg_nil();
    (void)v_scope;
    alg_root(&v_scope, 1);
    alg_hold_top = rh_863;
    if (alg_truthy(alg_hold(alg_property(alg_property(v_this, "Scopes"), "IsEmpty")))) {
        Value ret_143 = alg_nil();
        alg_root_top = rt_base;
        return ret_143;
    }
    alg_hold_top = rh_863;
    (void)((v_scope = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Scopes"), "Peek", NULL, 0), ALG_KIND_MAP, "Map"))));
    alg_hold_top = rh_863;
    (void)(alg_hold((q_0 = alg_hold(v_scope), alg_invoke(q_0, "Put", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1)), alg_bool(true)}, 2))));
    alg_hold_top = rh_863;
    Value ret_144 = alg_nil();
    alg_root_top = rt_base;
    return ret_144;
}

static Value m_resolver_resolvelocal_2_expr_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "Expr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    Value v_name = alg_widen(args[1], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_864 = alg_hold_top;
    {
        int32_t rt_865 = alg_root_top;
        int32_t rh_866 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_866;
        {
            int32_t rh_867 = alg_hold_top;
            for (; (alg_hold_top = rh_867, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_867, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_868 = alg_hold_top;
                    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))) {
                        {
                            int32_t rh_869 = alg_hold_top;
                            (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "TheInterpreter")), q_3 = alg_hold(v_theexpr), alg_invoke(q_2, "Resolve", (Value[]){q_3, alg_hold((q_1 = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1))), alg_subtract(q_1, v_i)))}, 2))));
                            alg_hold_top = rh_869;
                            Value ret_145 = alg_nil();
                            alg_root_top = rt_base;
                            return ret_145;
                            alg_hold_top = rh_869;
                        }
                    }
                    alg_hold_top = rh_868;
                }
            }
        }
        alg_hold_top = rh_866;
        alg_root_top = rt_865;
    }
    alg_hold_top = rh_864;
    Value ret_146 = alg_nil();
    alg_root_top = rt_base;
    return ret_146;
}

static Value *roots_Resolver[] = {
    &e_functiontype,
    &e_functiontype_funVnone,
    &e_functiontype_funVfunction,
    &e_functiontype_funVmethod,
    &e_functiontype_funVinitializer,
    &e_classtype,
    &e_classtype_classVnone,
    &e_classtype_classVclass,
    &e_classtype_classVsubclass,
    &k_resolver,
};

void init_Resolver(void) {
    alg_roots(roots_Resolver, 10);
    k_resolver = alg_class("Resolver", alg_nil());
    e_functiontype = alg_enum_type("FunctionType");
    e_functiontype_funVnone = alg_enum_member(e_functiontype, "FUN_NONE");
    e_functiontype_funVfunction = alg_enum_member(e_functiontype, "FUN_FUNCTION");
    e_functiontype_funVmethod = alg_enum_member(e_functiontype, "FUN_METHOD");
    e_functiontype_funVinitializer = alg_enum_member(e_functiontype, "FUN_INITIALIZER");
    e_classtype = alg_enum_type("ClassType");
    e_classtype_classVnone = alg_enum_member(e_classtype, "CLASS_NONE");
    e_classtype_classVclass = alg_enum_member(e_classtype, "CLASS_CLASS");
    e_classtype_classVsubclass = alg_enum_member(e_classtype, "CLASS_SUBCLASS");
    alg_class_field(k_resolver, "TheInterpreter", "Interpreter");
    alg_class_field(k_resolver, "Scopes", "Stack");
    alg_class_field(k_resolver, "Constants", "Stack");
    alg_class_field(k_resolver, "GlobalConstants", "Map");
    alg_class_field(k_resolver, "GlobalVariables", "Set");
    alg_class_field(k_resolver, "ExportedBindings", "Map");
    alg_class_field(k_resolver, "CurrentFunction", "FunctionType");
    alg_class_field(k_resolver, "CurrentClass", "ClassType");
    alg_class_field(k_resolver, "Units", "Set");
    alg_class_field(k_resolver, "Dottable", "Set");
    alg_class_field(k_resolver, "ClassFields", "Map");
    alg_class_field(k_resolver, "ClassParents", "Map");
    alg_class_field(k_resolver, "CurrentFields", "Set");
    alg_class_field(k_resolver, "CurrentClassName", "String");
    alg_class_field(k_resolver, "Warned", "Set");
    alg_class_field(k_resolver, "Extensions", "Map");
    alg_class_field(k_resolver, "Exported", "Map");
    alg_class_field(k_resolver, "Collected", "Boolean");
    alg_class_field(k_resolver, "LabelScopes", "List");
    alg_class_field(k_resolver, "FinallyDepth", "Integer");
    alg_class_field(k_resolver, "FinallyLoops", "Integer");
    alg_class_field(k_resolver, "FinallyLabels", "Integer");
    alg_class_field(k_resolver, "LoopDepth", "Integer");
    alg_class_initializer(k_resolver, i_resolver);
    alg_class_method(k_resolver, "Init", m_resolver_init_1_interpreter, 1, t_resolver_init_1_interpreter);
    alg_class_method(k_resolver, "Fail", m_resolver_fail_2_token_string, 2, t_resolver_fail_2_token_string);
    alg_class_method(k_resolver, "CollectExtensions", m_resolver_collectextensions_2_list_string, 2, t_resolver_collectextensions_2_list_string);
    alg_class_method(k_resolver, "OwnExtensions", m_resolver_ownextensions_3_map_modulestmt_string, 3, t_resolver_ownextensions_3_map_modulestmt_string);
    alg_class_method(k_resolver, "AdoptExtensions", m_resolver_adoptextensions_1_string, 1, t_resolver_adoptextensions_1_string);
    alg_class_method(k_resolver, "CollectDottable", m_resolver_collectdottable_1_list, 1, t_resolver_collectdottable_1_list);
    alg_class_method(k_resolver, "ClaimFields", m_resolver_claimfields_1, 1, t_resolver_claimfields_1);
    alg_class_method(k_resolver, "FieldsOfChain", m_resolver_fieldsofchain_1_string, 1, t_resolver_fieldsofchain_1_string);
    alg_class_method(k_resolver, "IsUnitQualifier", m_resolver_isunitqualifier_1, 1, t_resolver_isunitqualifier_1);
    alg_class_method(k_resolver, "VisitBlockStmt", m_resolver_visitblockstmt_1_blockstmt, 1, t_resolver_visitblockstmt_1_blockstmt);
    alg_class_method(k_resolver, "VisitClassStmt", m_resolver_visitclassstmt_1_classstmt, 1, t_resolver_visitclassstmt_1_classstmt);
    alg_class_method(k_resolver, "VisitObjectStmt", m_resolver_visitobjectstmt_1_objectstmt, 1, t_resolver_visitobjectstmt_1_objectstmt);
    alg_class_method(k_resolver, "VisitSubrangeStmt", m_resolver_visitsubrangestmt_1_subrangestmt, 1, t_resolver_visitsubrangestmt_1_subrangestmt);
    alg_class_method(k_resolver, "VisitEnumStmt", m_resolver_visitenumstmt_1_enumstmt, 1, t_resolver_visitenumstmt_1_enumstmt);
    alg_class_method(k_resolver, "VisitExpressionStmt", m_resolver_visitexpressionstmt_1_expressionstmt, 1, t_resolver_visitexpressionstmt_1_expressionstmt);
    alg_class_method(k_resolver, "VisitIfStmt", m_resolver_visitifstmt_1_ifstmt, 1, t_resolver_visitifstmt_1_ifstmt);
    alg_class_method(k_resolver, "VisitTryStmt", m_resolver_visittrystmt_1_trystmt, 1, t_resolver_visittrystmt_1_trystmt);
    alg_class_method(k_resolver, "VisitModuleStmt", m_resolver_visitmodulestmt_1_modulestmt, 1, t_resolver_visitmodulestmt_1_modulestmt);
    alg_class_method(k_resolver, "VisitForInStmt", m_resolver_visitforinstmt_1_forinstmt, 1, t_resolver_visitforinstmt_1_forinstmt);
    alg_class_method(k_resolver, "VisitBreakStmt", m_resolver_visitbreakstmt_1_breakstmt, 1, t_resolver_visitbreakstmt_1_breakstmt);
    alg_class_method(k_resolver, "VisitContinueStmt", m_resolver_visitcontinuestmt_1_continuestmt, 1, t_resolver_visitcontinuestmt_1_continuestmt);
    alg_class_method(k_resolver, "VisitLabelStmt", m_resolver_visitlabelstmt_1_labelstmt, 1, t_resolver_visitlabelstmt_1_labelstmt);
    alg_class_method(k_resolver, "VisitRaiseStmt", m_resolver_visitraisestmt_1_raisestmt, 1, t_resolver_visitraisestmt_1_raisestmt);
    alg_class_method(k_resolver, "VisitReturnStmt", m_resolver_visitreturnstmt_1_returnstmt, 1, t_resolver_visitreturnstmt_1_returnstmt);
    alg_class_method(k_resolver, "VisitWhileStmt", m_resolver_visitwhilestmt_1_whilestmt, 1, t_resolver_visitwhilestmt_1_whilestmt);
    alg_class_method(k_resolver, "VisitFunctionStmt", m_resolver_visitfunctionstmt_1_functionstmt, 1, t_resolver_visitfunctionstmt_1_functionstmt);
    alg_class_method(k_resolver, "VisitVarStmt", m_resolver_visitvarstmt_1_varstmt, 1, t_resolver_visitvarstmt_1_varstmt);
    alg_class_method(k_resolver, "VisitVarGroupStmt", m_resolver_visitvargroupstmt_1_vargroupstmt, 1, t_resolver_visitvargroupstmt_1_vargroupstmt);
    alg_class_method(k_resolver, "VisitAssignExpr", m_resolver_visitassignexpr_1_assignexpr, 1, t_resolver_visitassignexpr_1_assignexpr);
    alg_class_method(k_resolver, "VisitBinary", m_resolver_visitbinary_1_binaryexpr, 1, t_resolver_visitbinary_1_binaryexpr);
    alg_class_method(k_resolver, "VisitLogical", m_resolver_visitlogical_1_logicalexpr, 1, t_resolver_visitlogical_1_logicalexpr);
    alg_class_method(k_resolver, "VisitUnary", m_resolver_visitunary_1_unaryexpr, 1, t_resolver_visitunary_1_unaryexpr);
    alg_class_method(k_resolver, "VisitCall", m_resolver_visitcall_1_callexpr, 1, t_resolver_visitcall_1_callexpr);
    alg_class_method(k_resolver, "VisitGetExpr", m_resolver_visitgetexpr_1_getexpr, 1, t_resolver_visitgetexpr_1_getexpr);
    alg_class_method(k_resolver, "VisitSetExpr", m_resolver_visitsetexpr_1_setexpr, 1, t_resolver_visitsetexpr_1_setexpr);
    alg_class_method(k_resolver, "VisitSuperExpr", m_resolver_visitsuperexpr_1_superexpr, 1, t_resolver_visitsuperexpr_1_superexpr);
    alg_class_method(k_resolver, "VisitThisExpr", m_resolver_visitthisexpr_1_thisexpr, 1, t_resolver_visitthisexpr_1_thisexpr);
    alg_class_method(k_resolver, "VisitIsExpr", m_resolver_visitisexpr_1_isexpr, 1, t_resolver_visitisexpr_1_isexpr);
    alg_class_method(k_resolver, "VisitGrouping", m_resolver_visitgrouping_1_groupingexpr, 1, t_resolver_visitgrouping_1_groupingexpr);
    alg_class_method(k_resolver, "VisitGuard", m_resolver_visitguard_1_guardexpr, 1, t_resolver_visitguard_1_guardexpr);
    alg_class_method(k_resolver, "VisitChain", m_resolver_visitchain_1_chainexpr, 1, t_resolver_visitchain_1_chainexpr);
    alg_class_method(k_resolver, "VisitSubscriptExpr", m_resolver_visitsubscriptexpr_1_subscriptexpr, 1, t_resolver_visitsubscriptexpr_1_subscriptexpr);
    alg_class_method(k_resolver, "VisitSetSubscriptExpr", m_resolver_visitsetsubscriptexpr_1_setsubscriptexpr, 1, t_resolver_visitsetsubscriptexpr_1_setsubscriptexpr);
    alg_class_method(k_resolver, "VisitCollectionExpr", m_resolver_visitcollectionexpr_1_collectionexpr, 1, t_resolver_visitcollectionexpr_1_collectionexpr);
    alg_class_method(k_resolver, "VisitLiteral", m_resolver_visitliteral_1_literalexpr, 1, t_resolver_visitliteral_1_literalexpr);
    alg_class_method(k_resolver, "VisitVariableExpr", m_resolver_visitvariableexpr_1_variableexpr, 1, t_resolver_visitvariableexpr_1_variableexpr);
    alg_class_method(k_resolver, "ResolveBare", m_resolver_resolvebare_2_variableexpr_boolean, 2, t_resolver_resolvebare_2_variableexpr_boolean);
    alg_class_method(k_resolver, "CheckDuplicates", m_resolver_checkduplicates_1_list, 1, t_resolver_checkduplicates_1_list);
    alg_class_method(k_resolver, "SignatureOf", m_resolver_signatureof_1, 1, t_resolver_signatureof_1);
    alg_class_method(k_resolver, "CheckMethodDuplicates", m_resolver_checkmethodduplicates_1_list, 1, t_resolver_checkmethodduplicates_1_list);
    alg_class_method(k_resolver, "CheckFieldDuplicates", m_resolver_checkfieldduplicates_1_list, 1, t_resolver_checkfieldduplicates_1_list);
    alg_class_method(k_resolver, "CheckInheritance", m_resolver_checkinheritance_1_list, 1, t_resolver_checkinheritance_1_list);
    alg_class_method(k_resolver, "ResolveAll", m_resolver_resolveall_1_list, 1, t_resolver_resolveall_1_list);
    alg_class_method(k_resolver, "PushLabels", m_resolver_pushlabels_1_list, 1, t_resolver_pushlabels_1_list);
    alg_class_method(k_resolver, "PopLabels", m_resolver_poplabels_0, 0, NULL);
    alg_class_method(k_resolver, "FindLabel", m_resolver_findlabel_1_string, 1, t_resolver_findlabel_1_string);
    alg_class_method(k_resolver, "LabelScopeOf", m_resolver_labelscopeof_1_string, 1, t_resolver_labelscopeof_1_string);
    alg_class_method(k_resolver, "VisitGotoStmt", m_resolver_visitgotostmt_1_gotostmt, 1, t_resolver_visitgotostmt_1_gotostmt);
    alg_class_method(k_resolver, "Resolve", m_resolver_resolve_1, 1, t_resolver_resolve_1);
    alg_class_method(k_resolver, "ResolveFunction", m_resolver_resolvefunction_2_functionstmt_functiontype, 2, t_resolver_resolvefunction_2_functionstmt_functiontype);
    alg_class_method(k_resolver, "BeginScope", m_resolver_beginscope_0, 0, NULL);
    alg_class_method(k_resolver, "EndScope", m_resolver_endscope_0, 0, NULL);
    alg_class_method(k_resolver, "Declare", m_resolver_declare_1_token, 1, t_resolver_declare_1_token);
    alg_class_method(k_resolver, "DeclareBinding", m_resolver_declarebinding_2_token_boolean, 2, t_resolver_declarebinding_2_token_boolean);
    alg_class_method(k_resolver, "IsConstant", m_resolver_isconstant_1_token, 1, t_resolver_isconstant_1_token);
    alg_class_method(k_resolver, "BindingsOf", m_resolver_bindingsof_1_list, 1, t_resolver_bindingsof_1_list);
    alg_class_method(k_resolver, "PublicBindings", m_resolver_publicbindings_1_modulestmt, 1, t_resolver_publicbindings_1_modulestmt);
    alg_class_method(k_resolver, "AdoptBindings", m_resolver_adoptbindings_1_map, 1, t_resolver_adoptbindings_1_map);
    alg_class_method(k_resolver, "AdoptBindingsOf", m_resolver_adoptbindingsof_1_string, 1, t_resolver_adoptbindingsof_1_string);
    alg_class_method(k_resolver, "InAScope", m_resolver_inascope_1_token, 1, t_resolver_inascope_1_token);
    alg_class_method(k_resolver, "FieldFirstFor", m_resolver_fieldfirstfor_1_token, 1, t_resolver_fieldfirstfor_1_token);
    alg_class_method(k_resolver, "WarnIfFieldHidden", m_resolver_warniffieldhidden_1_token, 1, t_resolver_warniffieldhidden_1_token);
    alg_class_method(k_resolver, "Define", m_resolver_define_1_token, 1, t_resolver_define_1_token);
    alg_class_method(k_resolver, "ResolveLocal", m_resolver_resolvelocal_2_expr_token, 2, t_resolver_resolvelocal_2_expr_token);
    int32_t rh_637 = alg_hold_top;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
    alg_hold_top = rh_637;
}
