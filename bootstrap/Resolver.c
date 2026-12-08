/* Generated from Algol-24.  Do not edit. */
#include "Resolver.h"
#include "Expr.h"
#include "Interpreter.h"
#include "Parser.h"
#include "Scanner.h"
#include "Stmt.h"
#include "Token.h"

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
static Value or_0;
static Value or_1;
static Value or_2;
static Value or_3;
static Value or_4;
static Value or_5;
static Value or_6;
static const char *t_resolver_init_1_interpreter[] = { "TheInterpreter : Interpreter" };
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
static const char *t_resolver_visitsubscriptexpr_1_subscriptexpr[] = { "TheExpr : SubscriptExpr" };
static const char *t_resolver_visitsetsubscriptexpr_1_setsubscriptexpr[] = { "TheExpr : SetSubscriptExpr" };
static const char *t_resolver_visitcollectionexpr_1_collectionexpr[] = { "TheExpr : CollectionExpr" };
static const char *t_resolver_visitliteral_1_literalexpr[] = { "TheExpr : LiteralExpr" };
static const char *t_resolver_visitvariableexpr_1_variableexpr[] = { "TheExpr : VariableExpr" };
static const char *t_resolver_resolvebare_2_variableexpr_boolean[] = { "TheExpr : VariableExpr", "AsCallee : Boolean" };
static const char *t_resolver_checkduplicates_1_list[] = { "Statements : List" };
static const char *t_resolver_signatureof_1[] = { "TheStmt : Any" };
static const char *t_resolver_checkmethodduplicates_1_list[] = { "Methods : List" };
static const char *t_resolver_checkinheritance_1_list[] = { "Statements : List" };
static const char *t_resolver_resolveall_1_list[] = { "Statements : List" };
static const char *t_resolver_pushlabels_1_list[] = { "Statements : List" };
static const char *t_resolver_findlabel_1_string[] = { "Named : String" };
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
    alg_set_property(v_this, "Extensions", alg_nil());
    alg_set_property(v_this, "Exported", alg_nil());
    alg_set_property(v_this, "Collected", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "LabelScopes", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_resolver_init_1_interpreter(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theinterpreter = alg_widen(args[0], "Interpreter");
    (void)v_theinterpreter;
    alg_root(&v_theinterpreter, 1);
    int32_t rh_610 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "TheInterpreter", v_theinterpreter)));
    alg_hold_top = rh_610;
    (void)(alg_hold((q_0 = alg_hold(v_this), alg_set_property(q_0, "Scopes", alg_hold(alg_stack())))));
    alg_hold_top = rh_610;
    (void)(alg_hold((q_1 = alg_hold(v_this), alg_set_property(q_1, "Constants", alg_hold(alg_stack())))));
    alg_hold_top = rh_610;
    (void)(alg_hold((q_2 = alg_hold(v_this), alg_set_property(q_2, "GlobalConstants", alg_hold(alg_map())))));
    alg_hold_top = rh_610;
    (void)(alg_hold((q_3 = alg_hold(v_this), alg_set_property(q_3, "GlobalVariables", alg_hold(alg_set())))));
    alg_hold_top = rh_610;
    (void)(alg_hold((q_4 = alg_hold(v_this), alg_set_property(q_4, "ExportedBindings", alg_hold(alg_map())))));
    alg_hold_top = rh_610;
    (void)(alg_hold(alg_set_property(v_this, "CurrentFunction", e_functiontype_funVnone)));
    alg_hold_top = rh_610;
    (void)(alg_hold(alg_set_property(v_this, "CurrentClass", e_classtype_classVnone)));
    alg_hold_top = rh_610;
    (void)(alg_hold((q_5 = alg_hold(v_this), alg_set_property(q_5, "Units", alg_hold(alg_set())))));
    alg_hold_top = rh_610;
    (void)(alg_hold(alg_invoke(alg_hold(alg_property(v_this, "Units")), "Add", (Value[]){alg_literal("system")}, 1)));
    alg_hold_top = rh_610;
    (void)(alg_hold((q_6 = alg_hold(v_this), alg_set_property(q_6, "Dottable", alg_hold(alg_set())))));
    alg_hold_top = rh_610;
    (void)(alg_hold((q_7 = alg_hold(v_this), alg_set_property(q_7, "ClassFields", alg_hold(alg_map())))));
    alg_hold_top = rh_610;
    (void)(alg_hold((q_8 = alg_hold(v_this), alg_set_property(q_8, "ClassParents", alg_hold(alg_map())))));
    alg_hold_top = rh_610;
    (void)(alg_hold((q_9 = alg_hold(v_this), alg_set_property(q_9, "CurrentFields", alg_hold(alg_set())))));
    alg_hold_top = rh_610;
    (void)(alg_hold((q_10 = alg_hold(v_this), alg_set_property(q_10, "Extensions", alg_hold(alg_map())))));
    alg_hold_top = rh_610;
    (void)(alg_hold((q_11 = alg_hold(v_this), alg_set_property(q_11, "Exported", alg_hold(alg_map())))));
    alg_hold_top = rh_610;
    Value ret_0 = alg_nil();
    alg_root_top = rt_base;
    return ret_0;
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
    int32_t rh_611 = alg_hold_top;
    {
        int32_t rt_612 = alg_root_top;
        Value loop_1 = alg_iterable(v_statements);
        (void)loop_1;
        alg_root(&loop_1, 1);
        for (int32_t at_1 = 0; at_1 < alg_iterable_count(loop_1); at_1++) {
            alg_safe_point();
            int32_t rt_613 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_1, at_1);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_614 = alg_hold_top;
                if (alg_truthy(alg_hold(alg_not((alg_is_class(v_thestmt, k_functionstmt)))))) {
                    continue;
                }
                alg_hold_top = rh_614;
                if (alg_truthy(alg_hold(alg_property(v_thestmt, "IsExtension")))) {
                    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Extensions")), q_1 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1)), alg_invoke(q_0, "Put", (Value[]){q_1, v_unit}, 2))));
                }
                alg_hold_top = rh_614;
            }
            alg_root_top = rt_613;
        }
        alg_root_top = rt_612;
    }
    alg_hold_top = rh_611;
    Value ret_2 = alg_nil();
    alg_root_top = rt_base;
    return ret_2;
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
    int32_t rh_615 = alg_hold_top;
    Value v_hidden = alg_nil();
    (void)v_hidden;
    alg_root(&v_hidden, 1);
    alg_hold_top = rh_615;
    Value v_result = alg_nil();
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_615;
    (void)((v_hidden = alg_hold(alg_set())));
    alg_hold_top = rh_615;
    {
        int32_t rt_616 = alg_root_top;
        Value loop_3 = alg_iterable(alg_hold(alg_property(v_stmt, "PrivateNames")));
        (void)loop_3;
        alg_root(&loop_3, 1);
        for (int32_t at_3 = 0; at_3 < alg_iterable_count(loop_3); at_3++) {
            alg_safe_point();
            int32_t rt_617 = alg_root_top;
            Value v_thename = alg_iterable_at(loop_3, at_3);
            (void)v_thename;
            alg_root(&v_thename, 1);
            (void)(alg_hold((q_0 = alg_hold(v_hidden), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_thename}, 1))}, 1))));
            alg_root_top = rt_617;
        }
        alg_root_top = rt_616;
    }
    alg_hold_top = rh_615;
    (void)((v_result = alg_hold(alg_map())));
    alg_hold_top = rh_615;
    {
        int32_t rt_618 = alg_root_top;
        Value loop_4 = alg_iterable(alg_hold(alg_invoke(v_inner, "Keys", NULL, 0)));
        (void)loop_4;
        alg_root(&loop_4, 1);
        for (int32_t at_4 = 0; at_4 < alg_iterable_count(loop_4); at_4++) {
            alg_safe_point();
            int32_t rt_619 = alg_root_top;
            Value v_key = alg_iterable_at(loop_4, at_4);
            (void)v_key;
            alg_root(&v_key, 1);
            {
                int32_t rh_620 = alg_hold_top;
                if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(alg_hold(alg_invoke(v_inner, "Get", (Value[]){v_key}, 1)))), alg_literal(""))))) {
                    continue;
                }
                alg_hold_top = rh_620;
                if (alg_truthy(alg_hold(alg_invoke(v_hidden, "Contains", (Value[]){v_key}, 1)))) {
                    continue;
                }
                alg_hold_top = rh_620;
                (void)(alg_hold(alg_invoke(v_result, "Put", (Value[]){v_key, v_unit}, 2)));
                alg_hold_top = rh_620;
            }
            alg_root_top = rt_619;
        }
        alg_root_top = rt_618;
    }
    alg_hold_top = rh_615;
    Value ret_5 = v_result;
    alg_root_top = rt_base;
    return ret_5;
    alg_hold_top = rh_615;
    Value ret_6 = alg_nil();
    alg_root_top = rt_base;
    return ret_6;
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
    int32_t rh_621 = alg_hold_top;
    Value v_theirs = alg_nil();
    (void)v_theirs;
    alg_root(&v_theirs, 1);
    alg_hold_top = rh_621;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Exported"), "Contains", (Value[]){v_unit}, 1)))))) {
        Value ret_7 = alg_nil();
        alg_root_top = rt_base;
        return ret_7;
    }
    alg_hold_top = rh_621;
    (void)((v_theirs = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Exported"), "Get", (Value[]){v_unit}, 1), ALG_KIND_MAP, "Map"))));
    alg_hold_top = rh_621;
    {
        int32_t rt_622 = alg_root_top;
        Value loop_8 = alg_iterable(alg_hold(alg_invoke(v_theirs, "Keys", NULL, 0)));
        (void)loop_8;
        alg_root(&loop_8, 1);
        for (int32_t at_8 = 0; at_8 < alg_iterable_count(loop_8); at_8++) {
            alg_safe_point();
            int32_t rt_623 = alg_root_top;
            Value v_key = alg_iterable_at(loop_8, at_8);
            (void)v_key;
            alg_root(&v_key, 1);
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Extensions")), q_1 = alg_hold(v_key), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_str(alg_hold(alg_invoke(v_theirs, "Get", (Value[]){v_key}, 1))))}, 2))));
            alg_root_top = rt_623;
        }
        alg_root_top = rt_622;
    }
    alg_hold_top = rh_621;
    Value ret_9 = alg_nil();
    alg_root_top = rt_base;
    return ret_9;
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
    int32_t rh_624 = alg_hold_top;
    {
        int32_t rt_625 = alg_root_top;
        Value loop_10 = alg_iterable(v_statements);
        (void)loop_10;
        alg_root(&loop_10, 1);
        for (int32_t at_10 = 0; at_10 < alg_iterable_count(loop_10); at_10++) {
            alg_safe_point();
            int32_t rt_626 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_10, at_10);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_627 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_thestmt, k_objectstmt))) {
                    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Dottable")), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
                }
                alg_hold_top = rh_627;
                if (alg_truthy(alg_is_class(v_thestmt, k_enumstmt))) {
                    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Dottable")), alg_invoke(q_1, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
                }
                alg_hold_top = rh_627;
                if (alg_truthy(alg_is_class(v_thestmt, k_varstmt))) {
                    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Dottable")), alg_invoke(q_2, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
                }
                alg_hold_top = rh_627;
                if (alg_truthy(alg_is_class(v_thestmt, k_vargroupstmt))) {
                    {
                        int32_t rt_628 = alg_root_top;
                        Value loop_11 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                        (void)loop_11;
                        alg_root(&loop_11, 1);
                        for (int32_t at_11 = 0; at_11 < alg_iterable_count(loop_11); at_11++) {
                            alg_safe_point();
                            int32_t rt_629 = alg_root_top;
                            Value v_thename = alg_iterable_at(loop_11, at_11);
                            (void)v_thename;
                            alg_root(&v_thename, 1);
                            (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Dottable")), alg_invoke(q_3, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_thename, "Lexeme"))}, 1))}, 1))));
                            alg_root_top = rt_629;
                        }
                        alg_root_top = rt_628;
                    }
                }
                alg_hold_top = rh_627;
                if (alg_truthy(alg_hold((or_0 = alg_is_class(v_thestmt, k_classstmt), alg_truthy(or_0) ? or_0 : alg_is_class(v_thestmt, k_objectstmt))))) {
                    (void)(alg_hold(alg_invoke(v_this, "ClaimFields", (Value[]){v_thestmt}, 1)));
                }
                alg_hold_top = rh_627;
                if (alg_truthy(alg_hold((or_1 = alg_is_class(v_thestmt, k_modulestmt), !alg_truthy(or_1) ? or_1 : alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))))) {
                    (void)(alg_hold(alg_invoke(v_this, "CollectDottable", (Value[]){alg_hold(alg_property(v_thestmt, "Statements"))}, 1)));
                }
                alg_hold_top = rh_627;
            }
            alg_root_top = rt_626;
        }
        alg_root_top = rt_625;
    }
    alg_hold_top = rh_624;
    Value ret_12 = alg_nil();
    alg_root_top = rt_base;
    return ret_12;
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
    int32_t rh_630 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_630;
    Value v_own = alg_nil();
    (void)v_own;
    alg_root(&v_own, 1);
    alg_hold_top = rh_630;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))));
    alg_hold_top = rh_630;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "ClassFields"), "Contains", (Value[]){v_folded}, 1)))) {
        {
            int32_t rh_631 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "ClassFields")), q_1 = alg_hold(v_folded), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_set())}, 2))));
            alg_hold_top = rh_631;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "ClassParents"), "Put", (Value[]){v_folded, alg_literal("")}, 2)));
            alg_hold_top = rh_631;
            Value ret_13 = alg_nil();
            alg_root_top = rt_base;
            return ret_13;
            alg_hold_top = rh_631;
        }
    }
    alg_hold_top = rh_630;
    (void)((v_own = alg_hold(alg_set())));
    alg_hold_top = rh_630;
    {
        int32_t rt_632 = alg_root_top;
        Value loop_14 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
        (void)loop_14;
        alg_root(&loop_14, 1);
        for (int32_t at_14 = 0; at_14 < alg_iterable_count(loop_14); at_14++) {
            alg_safe_point();
            int32_t rt_633 = alg_root_top;
            Value v_field = alg_iterable_at(loop_14, at_14);
            (void)v_field;
            alg_root(&v_field, 1);
            (void)(alg_hold((q_2 = alg_hold(v_own), alg_invoke(q_2, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_root_top = rt_633;
        }
        alg_root_top = rt_632;
    }
    alg_hold_top = rh_630;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "ClassFields"), "Put", (Value[]){v_folded, v_own}, 2)));
    alg_hold_top = rh_630;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "Superclass")), alg_nil())))) {
        (void)(alg_hold(alg_invoke(alg_property(v_this, "ClassParents"), "Put", (Value[]){v_folded, alg_literal("")}, 2)));
    } else {
        (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "ClassParents")), q_4 = alg_hold(v_folded), alg_invoke(q_3, "Put", (Value[]){q_4, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Superclass")), "Name")), "Lexeme"))}, 1))}, 2))));
    }
    alg_hold_top = rh_630;
    Value ret_15 = alg_nil();
    alg_root_top = rt_base;
    return ret_15;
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
    int32_t rh_634 = alg_hold_top;
    Value v_gathered = alg_nil();
    (void)v_gathered;
    alg_root(&v_gathered, 1);
    alg_hold_top = rh_634;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_634;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_634;
    (void)((v_gathered = alg_hold(alg_set())));
    alg_hold_top = rh_634;
    (void)((v_seen = alg_hold(alg_set())));
    alg_hold_top = rh_634;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))));
    alg_hold_top = rh_634;
    {
        int32_t rh_635 = alg_hold_top;
        while ((alg_hold_top = rh_635, alg_truthy(alg_hold((or_2 = alg_hold(alg_not_equal(v_folded, alg_literal(""))), !alg_truthy(or_2) ? or_2 : alg_hold(alg_not(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_folded}, 1))))))))) {
            alg_safe_point();
            {
                int32_t rh_636 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_folded}, 1)));
                alg_hold_top = rh_636;
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "ClassFields"), "Contains", (Value[]){v_folded}, 1)))) {
                    {
                        int32_t rt_637 = alg_root_top;
                        Value loop_16 = alg_iterable((alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "ClassFields"), "Get", (Value[]){v_folded}, 1), ALG_KIND_SET, "Set"))));
                        (void)loop_16;
                        alg_root(&loop_16, 1);
                        for (int32_t at_16 = 0; at_16 < alg_iterable_count(loop_16); at_16++) {
                            alg_safe_point();
                            int32_t rt_638 = alg_root_top;
                            Value v_each = alg_iterable_at(loop_16, at_16);
                            (void)v_each;
                            alg_root(&v_each, 1);
                            (void)(alg_hold((q_0 = alg_hold(v_gathered), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(v_each))}, 1))));
                            alg_root_top = rt_638;
                        }
                        alg_root_top = rt_637;
                    }
                }
                alg_hold_top = rh_636;
                if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "ClassParents"), "Contains", (Value[]){v_folded}, 1)))))) {
                    (void)((v_folded = alg_literal("")));
                } else {
                    (void)((v_folded = alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "ClassParents"), "Get", (Value[]){v_folded}, 1))))));
                }
                alg_hold_top = rh_636;
            }
        }
    }
    alg_hold_top = rh_634;
    Value ret_17 = v_gathered;
    alg_root_top = rt_base;
    return ret_17;
    alg_hold_top = rh_634;
    Value ret_18 = alg_nil();
    alg_root_top = rt_base;
    return ret_18;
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
    int32_t rh_639 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not((alg_is_class(v_obj, k_variableexpr)))))) {
        Value ret_19 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_19;
    }
    alg_hold_top = rh_639;
    Value v_name = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_obj, "Name")), "Lexeme"))));
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_639;
    if (alg_truthy(alg_hold(alg_not(alg_hold((q_0 = alg_hold(alg_property(v_this, "Units")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))))) {
        Value ret_20 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_20;
    }
    alg_hold_top = rh_639;
    if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(v_this, "Dottable")), alg_invoke(q_1, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))) {
        Value ret_21 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_21;
    }
    alg_hold_top = rh_639;
    if (alg_truthy(alg_hold((q_2 = alg_hold(alg_property(v_this, "CurrentFields")), alg_invoke(q_2, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))) {
        Value ret_22 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_22;
    }
    alg_hold_top = rh_639;
    {
        int32_t rt_640 = alg_root_top;
        int32_t rh_641 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_641;
        {
            int32_t rh_642 = alg_hold_top;
            for (; (alg_hold_top = rh_642, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_642, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_3 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_3, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))) {
                    Value ret_23 = alg_bool(false);
                    alg_root_top = rt_base;
                    return ret_23;
                }
            }
        }
        alg_hold_top = rh_641;
        alg_root_top = rt_640;
    }
    alg_hold_top = rh_639;
    Value ret_24 = alg_bool(true);
    alg_root_top = rt_base;
    return ret_24;
    alg_hold_top = rh_639;
    Value ret_25 = alg_nil();
    alg_root_top = rt_base;
    return ret_25;
}

static Value m_resolver_visitblockstmt_1_blockstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "BlockStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_643 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "BeginScope", NULL, 0)));
    alg_hold_top = rh_643;
    (void)(alg_hold(alg_invoke(v_this, "ResolveAll", (Value[]){alg_hold(alg_property(v_stmt, "Statements"))}, 1)));
    alg_hold_top = rh_643;
    (void)(alg_hold(alg_invoke(v_this, "EndScope", NULL, 0)));
    alg_hold_top = rh_643;
    Value ret_26 = alg_nil();
    alg_root_top = rt_base;
    return ret_26;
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
    int32_t rh_644 = alg_hold_top;
    Value v_enclosingclass = alg_nil();
    (void)v_enclosingclass;
    alg_root(&v_enclosingclass, 1);
    alg_hold_top = rh_644;
    Value v_enclosingfields = alg_nil();
    (void)v_enclosingfields;
    alg_root(&v_enclosingfields, 1);
    alg_hold_top = rh_644;
    (void)((v_enclosingclass = alg_property(v_this, "CurrentClass")));
    alg_hold_top = rh_644;
    (void)(alg_set_property(v_this, "CurrentClass", e_classtype_classVclass));
    alg_hold_top = rh_644;
    (void)((v_enclosingfields = alg_property(v_this, "CurrentFields")));
    alg_hold_top = rh_644;
    (void)(alg_set_property(v_this, "CurrentFields", alg_hold(alg_invoke(v_this, "FieldsOfChain", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_stmt, "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_644;
    (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_644;
    (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_644;
    if (alg_truthy(alg_hold((or_3 = alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Superclass")), alg_nil())), !alg_truthy(or_3) ? or_3 : alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_property(v_stmt, "Name")), "Lexeme")), alg_equal(q_0, alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_stmt, "Superclass")), "Name")), "Lexeme"))))))))) {
        {
            int32_t rh_645 = alg_hold_top;
            alg_raise(alg_literal("A class can't inherit from itself."));
            alg_hold_top = rh_645;
        }
    }
    alg_hold_top = rh_644;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Superclass")), alg_nil())))) {
        {
            int32_t rh_646 = alg_hold_top;
            (void)(alg_set_property(v_this, "CurrentClass", e_classtype_classVsubclass));
            alg_hold_top = rh_646;
            (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Superclass"))}, 1)));
            alg_hold_top = rh_646;
        }
    }
    alg_hold_top = rh_644;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Superclass")), alg_nil())))) {
        {
            int32_t rh_647 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "BeginScope", NULL, 0)));
            alg_hold_top = rh_647;
            (void)(alg_hold(alg_invoke(alg_hold(alg_invoke(alg_property(v_this, "Scopes"), "Peek", NULL, 0)), "Put", (Value[]){alg_literal("super"), alg_bool(true)}, 2)));
            alg_hold_top = rh_647;
        }
    }
    alg_hold_top = rh_644;
    (void)(alg_hold(alg_invoke(v_this, "BeginScope", NULL, 0)));
    alg_hold_top = rh_644;
    (void)(alg_hold(alg_invoke(alg_hold(alg_invoke(alg_property(v_this, "Scopes"), "Peek", NULL, 0)), "Put", (Value[]){alg_literal("this"), alg_bool(true)}, 2)));
    alg_hold_top = rh_644;
    {
        int32_t rt_648 = alg_root_top;
        Value loop_27 = alg_iterable(alg_hold(alg_property(v_stmt, "Methods")));
        (void)loop_27;
        alg_root(&loop_27, 1);
        for (int32_t at_27 = 0; at_27 < alg_iterable_count(loop_27); at_27++) {
            alg_safe_point();
            int32_t rt_649 = alg_root_top;
            Value v_method = alg_iterable_at(loop_27, at_27);
            (void)v_method;
            alg_root(&v_method, 1);
            {
                int32_t rt_650 = alg_root_top;
                int32_t rh_651 = alg_hold_top;
                Value v_declaration = e_functiontype_funVfunction;
                (void)v_declaration;
                alg_root(&v_declaration, 1);
                alg_hold_top = rh_651;
                if (alg_truthy(alg_hold(alg_equal(alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))}, 1)), alg_literal("init"))))) {
                    {
                        int32_t rh_652 = alg_hold_top;
                        (void)((v_declaration = e_functiontype_funVinitializer));
                        alg_hold_top = rh_652;
                    }
                }
                alg_hold_top = rh_651;
                (void)(alg_hold(alg_invoke(v_this, "ResolveFunction", (Value[]){v_method, v_declaration}, 2)));
                alg_hold_top = rh_651;
                alg_root_top = rt_650;
            }
            alg_root_top = rt_649;
        }
        alg_root_top = rt_648;
    }
    alg_hold_top = rh_644;
    (void)(alg_hold(alg_invoke(v_this, "EndScope", NULL, 0)));
    alg_hold_top = rh_644;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Superclass")), alg_nil())))) {
        (void)(alg_hold(alg_invoke(v_this, "EndScope", NULL, 0)));
    }
    alg_hold_top = rh_644;
    (void)(alg_set_property(v_this, "CurrentClass", v_enclosingclass));
    alg_hold_top = rh_644;
    (void)(alg_set_property(v_this, "CurrentFields", v_enclosingfields));
    alg_hold_top = rh_644;
    Value ret_28 = alg_nil();
    alg_root_top = rt_base;
    return ret_28;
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
    int32_t rh_653 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "VisitClassStmt", (Value[]){alg_hold((q_0 = alg_hold(alg_property(v_stmt, "Name")), q_1 = alg_hold(alg_property(v_stmt, "Superclass")), q_2 = alg_hold(alg_property(v_stmt, "Methods")), alg_new(k_classstmt, (Value[]){q_0, q_1, q_2, alg_hold(alg_property(v_stmt, "Fields"))}, 4)))}, 1)));
    alg_hold_top = rh_653;
    Value ret_29 = alg_nil();
    alg_root_top = rt_base;
    return ret_29;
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
    int32_t rh_654 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_654;
    (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_654;
    (void)(alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_property(v_stmt, "Name")), "Lexeme")), q_1 = alg_hold(alg_property(v_stmt, "Low")), f_definesubrange(NULL, (Value[]){q_0, q_1, alg_hold(alg_property(v_stmt, "High"))}, 3))));
    alg_hold_top = rh_654;
    Value ret_30 = alg_nil();
    alg_root_top = rt_base;
    return ret_30;
}

static Value m_resolver_visitenumstmt_1_enumstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "EnumStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_655 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_655;
    (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_655;
    {
        int32_t rt_656 = alg_root_top;
        Value loop_31 = alg_iterable(alg_hold(alg_property(v_stmt, "Members")));
        (void)loop_31;
        alg_root(&loop_31, 1);
        for (int32_t at_31 = 0; at_31 < alg_iterable_count(loop_31); at_31++) {
            alg_safe_point();
            int32_t rt_657 = alg_root_top;
            Value v_member = alg_iterable_at(loop_31, at_31);
            (void)v_member;
            alg_root(&v_member, 1);
            {
                int32_t rh_658 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){v_member}, 1)));
                alg_hold_top = rh_658;
                (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){v_member}, 1)));
                alg_hold_top = rh_658;
            }
            alg_root_top = rt_657;
        }
        alg_root_top = rt_656;
    }
    alg_hold_top = rh_655;
    Value ret_32 = alg_nil();
    alg_root_top = rt_base;
    return ret_32;
}

static Value m_resolver_visitexpressionstmt_1_expressionstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "ExpressionStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_659 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Expression"))}, 1)));
    alg_hold_top = rh_659;
    Value ret_33 = alg_nil();
    alg_root_top = rt_base;
    return ret_33;
}

static Value m_resolver_visitifstmt_1_ifstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "IfStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_660 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Condition"))}, 1)));
    alg_hold_top = rh_660;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "ThenBranch"))}, 1)));
    alg_hold_top = rh_660;
    if (alg_truthy((alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "ElseBranch")), alg_nil()))))) {
        (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "ElseBranch"))}, 1)));
    }
    alg_hold_top = rh_660;
    Value ret_34 = alg_nil();
    alg_root_top = rt_base;
    return ret_34;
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
    int32_t rh_661 = alg_hold_top;
    Value v_keys = alg_nil();
    (void)v_keys;
    alg_root(&v_keys, 1);
    alg_hold_top = rh_661;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "TryBlock"))}, 1)));
    alg_hold_top = rh_661;
    (void)((v_keys = alg_hold(alg_invoke(alg_hold(alg_property(v_stmt, "Handlers")), "Keys", NULL, 0))));
    alg_hold_top = rh_661;
    {
        int32_t rt_662 = alg_root_top;
        Value loop_35 = alg_iterable(v_keys);
        (void)loop_35;
        alg_root(&loop_35, 1);
        for (int32_t at_35 = 0; at_35 < alg_iterable_count(loop_35); at_35++) {
            alg_safe_point();
            int32_t rt_663 = alg_root_top;
            Value v_key = alg_iterable_at(loop_35, at_35);
            (void)v_key;
            alg_root(&v_key, 1);
            (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(alg_hold((q_0 = alg_hold(alg_property(v_stmt, "Handlers")), alg_invoke(q_0, "Get", (Value[]){v_key}, 1))), "Body"))}, 1)));
            alg_root_top = rt_663;
        }
        alg_root_top = rt_662;
    }
    alg_hold_top = rh_661;
    Value ret_36 = alg_nil();
    alg_root_top = rt_base;
    return ret_36;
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
    int32_t rh_664 = alg_hold_top;
    Value v_enclosing = alg_nil();
    (void)v_enclosing;
    alg_root(&v_enclosing, 1);
    alg_hold_top = rh_664;
    Value v_outer = alg_nil();
    (void)v_outer;
    alg_root(&v_outer, 1);
    alg_hold_top = rh_664;
    Value v_inner = alg_nil();
    (void)v_inner;
    alg_root(&v_inner, 1);
    alg_hold_top = rh_664;
    Value v_unit = alg_nil();
    (void)v_unit;
    alg_root(&v_unit, 1);
    alg_hold_top = rh_664;
    Value v_wasconst = alg_nil();
    (void)v_wasconst;
    alg_root(&v_wasconst, 1);
    alg_hold_top = rh_664;
    Value v_wasvar = alg_nil();
    (void)v_wasvar;
    alg_root(&v_wasvar, 1);
    alg_hold_top = rh_664;
    (void)((v_unit = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_stmt, "UnitName"))}, 1))));
    alg_hold_top = rh_664;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_stmt, "Statements")), alg_nil())))) {
        {
            int32_t rh_665 = alg_hold_top;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Units"), "Add", (Value[]){v_unit}, 1)));
            alg_hold_top = rh_665;
            (void)(alg_hold(alg_invoke(v_this, "AdoptExtensions", (Value[]){v_unit}, 1)));
            alg_hold_top = rh_665;
            (void)(alg_hold(alg_invoke(v_this, "AdoptBindingsOf", (Value[]){v_unit}, 1)));
            alg_hold_top = rh_665;
            Value ret_37 = alg_nil();
            alg_root_top = rt_base;
            return ret_37;
            alg_hold_top = rh_665;
        }
    }
    alg_hold_top = rh_664;
    (void)((v_enclosing = alg_property(v_this, "Units")));
    alg_hold_top = rh_664;
    (void)(alg_set_property(v_this, "Units", alg_hold(alg_set())));
    alg_hold_top = rh_664;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Units"), "Add", (Value[]){alg_literal("system")}, 1)));
    alg_hold_top = rh_664;
    (void)((v_outer = alg_property(v_this, "Extensions")));
    alg_hold_top = rh_664;
    (void)(alg_set_property(v_this, "Extensions", alg_hold(alg_map())));
    alg_hold_top = rh_664;
    (void)(alg_hold(alg_invoke(v_this, "CollectExtensions", (Value[]){alg_hold(alg_property(v_stmt, "Statements")), alg_literal("")}, 2)));
    alg_hold_top = rh_664;
    (void)((v_wasconst = alg_property(v_this, "GlobalConstants")));
    alg_hold_top = rh_664;
    (void)((v_wasvar = alg_property(v_this, "GlobalVariables")));
    alg_hold_top = rh_664;
    (void)(alg_set_property(v_this, "GlobalConstants", alg_hold(alg_map())));
    alg_hold_top = rh_664;
    (void)(alg_set_property(v_this, "GlobalVariables", alg_hold(alg_set())));
    alg_hold_top = rh_664;
    (void)(alg_hold(alg_invoke(v_this, "AdoptBindings", (Value[]){alg_hold(alg_invoke(v_this, "BindingsOf", (Value[]){alg_hold(alg_property(v_stmt, "Statements"))}, 1))}, 1)));
    alg_hold_top = rh_664;
    (void)(alg_hold(alg_invoke(v_this, "ResolveAll", (Value[]){alg_hold(alg_property(v_stmt, "Statements"))}, 1)));
    alg_hold_top = rh_664;
    (void)((v_inner = alg_property(v_this, "Extensions")));
    alg_hold_top = rh_664;
    (void)(alg_set_property(v_this, "Units", v_enclosing));
    alg_hold_top = rh_664;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Units"), "Add", (Value[]){v_unit}, 1)));
    alg_hold_top = rh_664;
    (void)(alg_set_property(v_this, "GlobalConstants", v_wasconst));
    alg_hold_top = rh_664;
    (void)(alg_set_property(v_this, "GlobalVariables", v_wasvar));
    alg_hold_top = rh_664;
    (void)(alg_set_property(v_this, "Extensions", v_outer));
    alg_hold_top = rh_664;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Exported")), q_1 = alg_hold(v_unit), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_invoke(v_this, "OwnExtensions", (Value[]){v_inner, v_stmt, v_unit}, 3))}, 2))));
    alg_hold_top = rh_664;
    (void)(alg_hold(alg_invoke(v_this, "AdoptExtensions", (Value[]){v_unit}, 1)));
    alg_hold_top = rh_664;
    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "ExportedBindings")), q_3 = alg_hold(v_unit), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_invoke(v_this, "PublicBindings", (Value[]){v_stmt}, 1))}, 2))));
    alg_hold_top = rh_664;
    (void)(alg_hold(alg_invoke(v_this, "AdoptBindingsOf", (Value[]){v_unit}, 1)));
    alg_hold_top = rh_664;
    Value ret_38 = alg_nil();
    alg_root_top = rt_base;
    return ret_38;
}

static Value m_resolver_visitforinstmt_1_forinstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "ForInStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_666 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Iterable"))}, 1)));
    alg_hold_top = rh_666;
    (void)(alg_hold(alg_invoke(v_this, "BeginScope", NULL, 0)));
    alg_hold_top = rh_666;
    (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_666;
    (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_666;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Body"))}, 1)));
    alg_hold_top = rh_666;
    (void)(alg_hold(alg_invoke(v_this, "EndScope", NULL, 0)));
    alg_hold_top = rh_666;
    Value ret_39 = alg_nil();
    alg_root_top = rt_base;
    return ret_39;
}

static Value m_resolver_visitbreakstmt_1_breakstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "BreakStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_667 = alg_hold_top;
    Value ret_40 = alg_nil();
    alg_root_top = rt_base;
    return ret_40;
}

static Value m_resolver_visitcontinuestmt_1_continuestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "ContinueStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_668 = alg_hold_top;
    Value ret_41 = alg_nil();
    alg_root_top = rt_base;
    return ret_41;
}

static Value m_resolver_visitlabelstmt_1_labelstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "LabelStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_669 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Inner"))}, 1)));
    alg_hold_top = rh_669;
    Value ret_42 = alg_nil();
    alg_root_top = rt_base;
    return ret_42;
}

static Value m_resolver_visitraisestmt_1_raisestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "RaiseStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_670 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Value"))}, 1)));
    alg_hold_top = rh_670;
    Value ret_43 = alg_nil();
    alg_root_top = rt_base;
    return ret_43;
}

static Value m_resolver_visitreturnstmt_1_returnstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "ReturnStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_671 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "CurrentFunction"), e_functiontype_funVnone)))) {
        {
            int32_t rh_672 = alg_hold_top;
            alg_raise(alg_literal("Can't return from top-level code."));
            alg_hold_top = rh_672;
        }
    }
    alg_hold_top = rh_671;
    if (alg_truthy((alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Value")), alg_nil()))))) {
        {
            int32_t rh_673 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "CurrentFunction"), e_functiontype_funVinitializer)))) {
                {
                    int32_t rh_674 = alg_hold_top;
                    alg_raise(alg_literal("Can't return a value from an initializer."));
                    alg_hold_top = rh_674;
                }
            }
            alg_hold_top = rh_673;
            (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Value"))}, 1)));
            alg_hold_top = rh_673;
        }
    }
    alg_hold_top = rh_671;
    Value ret_44 = alg_nil();
    alg_root_top = rt_base;
    return ret_44;
}

static Value m_resolver_visitwhilestmt_1_whilestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "WhileStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_675 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Condition"))}, 1)));
    alg_hold_top = rh_675;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Body"))}, 1)));
    alg_hold_top = rh_675;
    Value ret_45 = alg_nil();
    alg_root_top = rt_base;
    return ret_45;
}

static Value m_resolver_visitfunctionstmt_1_functionstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "FunctionStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_676 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_676;
    (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_676;
    (void)(alg_hold(alg_invoke(v_this, "ResolveFunction", (Value[]){v_stmt, e_functiontype_funVfunction}, 2)));
    alg_hold_top = rh_676;
    Value ret_46 = alg_nil();
    alg_root_top = rt_base;
    return ret_46;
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
    int32_t rh_677 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_stmt, "Name")), alg_invoke(v_this, "DeclareBinding", (Value[]){q_0, alg_hold(alg_property(v_stmt, "IsConstant"))}, 2))));
    alg_hold_top = rh_677;
    if (alg_truthy((alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Initializer")), alg_nil()))))) {
        {
            int32_t rh_678 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Initializer"))}, 1)));
            alg_hold_top = rh_678;
        }
    }
    alg_hold_top = rh_677;
    (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){alg_hold(alg_property(v_stmt, "Name"))}, 1)));
    alg_hold_top = rh_677;
    Value ret_47 = alg_nil();
    alg_root_top = rt_base;
    return ret_47;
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
    int32_t rh_679 = alg_hold_top;
    {
        int32_t rt_680 = alg_root_top;
        Value loop_48 = alg_iterable(alg_hold(alg_property(v_stmt, "Names")));
        (void)loop_48;
        alg_root(&loop_48, 1);
        for (int32_t at_48 = 0; at_48 < alg_iterable_count(loop_48); at_48++) {
            alg_safe_point();
            int32_t rt_681 = alg_root_top;
            Value v_name = alg_iterable_at(loop_48, at_48);
            (void)v_name;
            alg_root(&v_name, 1);
            (void)(alg_hold((q_0 = alg_hold(v_name), alg_invoke(v_this, "DeclareBinding", (Value[]){q_0, alg_hold(alg_property(v_stmt, "IsConstant"))}, 2))));
            alg_root_top = rt_681;
        }
        alg_root_top = rt_680;
    }
    alg_hold_top = rh_679;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Initializer")), alg_nil())))) {
        (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_stmt, "Initializer"))}, 1)));
    }
    alg_hold_top = rh_679;
    {
        int32_t rt_682 = alg_root_top;
        Value loop_49 = alg_iterable(alg_hold(alg_property(v_stmt, "Names")));
        (void)loop_49;
        alg_root(&loop_49, 1);
        for (int32_t at_49 = 0; at_49 < alg_iterable_count(loop_49); at_49++) {
            alg_safe_point();
            int32_t rt_683 = alg_root_top;
            Value v_thename = alg_iterable_at(loop_49, at_49);
            (void)v_thename;
            alg_root(&v_thename, 1);
            (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){v_thename}, 1)));
            alg_root_top = rt_683;
        }
        alg_root_top = rt_682;
    }
    alg_hold_top = rh_679;
    Value ret_50 = alg_nil();
    alg_root_top = rt_base;
    return ret_50;
}

static Value m_resolver_visitassignexpr_1_assignexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "AssignExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_684 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(v_theexpr), alg_set_property(q_0, "FieldFirst", alg_hold(alg_invoke(v_this, "FieldFirstFor", (Value[]){alg_hold(alg_property(v_theexpr, "Name"))}, 1))))));
    alg_hold_top = rh_684;
    if (alg_truthy(alg_hold((or_4 = alg_hold(alg_not(alg_hold(alg_property(v_theexpr, "FieldFirst")))), !alg_truthy(or_4) ? or_4 : alg_hold(alg_invoke(v_this, "IsConstant", (Value[]){alg_hold(alg_property(v_theexpr, "Name"))}, 1)))))) {
        alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Can't assign to constant '"), alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))), alg_literal("'."))));
    }
    alg_hold_top = rh_684;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1)));
    alg_hold_top = rh_684;
    (void)(alg_hold((q_1 = alg_hold(v_theexpr), alg_invoke(v_this, "ResolveLocal", (Value[]){q_1, alg_hold(alg_property(v_theexpr, "Name"))}, 2))));
    alg_hold_top = rh_684;
    Value ret_51 = alg_nil();
    alg_root_top = rt_base;
    return ret_51;
}

static Value m_resolver_visitbinary_1_binaryexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "BinaryExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_685 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1)));
    alg_hold_top = rh_685;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1)));
    alg_hold_top = rh_685;
    Value ret_52 = alg_nil();
    alg_root_top = rt_base;
    return ret_52;
}

static Value m_resolver_visitlogical_1_logicalexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "LogicalExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_686 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1)));
    alg_hold_top = rh_686;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1)));
    alg_hold_top = rh_686;
    Value ret_53 = alg_nil();
    alg_root_top = rt_base;
    return ret_53;
}

static Value m_resolver_visitunary_1_unaryexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "UnaryExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_687 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1)));
    alg_hold_top = rh_687;
    Value ret_54 = alg_nil();
    alg_root_top = rt_base;
    return ret_54;
}

static Value m_resolver_visitcall_1_callexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "CallExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_688 = alg_hold_top;
    if (alg_truthy(alg_is_class(alg_hold(alg_property(v_theexpr, "Callee")), k_variableexpr))) {
        (void)(alg_hold(alg_invoke(v_this, "ResolveBare", (Value[]){alg_hold(alg_property(v_theexpr, "Callee")), alg_bool(true)}, 2)));
    } else {
        (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1)));
    }
    alg_hold_top = rh_688;
    {
        int32_t rt_689 = alg_root_top;
        Value loop_55 = alg_iterable(alg_hold(alg_property(v_theexpr, "Arguments")));
        (void)loop_55;
        alg_root(&loop_55, 1);
        for (int32_t at_55 = 0; at_55 < alg_iterable_count(loop_55); at_55++) {
            alg_safe_point();
            int32_t rt_690 = alg_root_top;
            Value v_argument = alg_iterable_at(loop_55, at_55);
            (void)v_argument;
            alg_root(&v_argument, 1);
            {
                int32_t rh_691 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){v_argument}, 1)));
                alg_hold_top = rh_691;
            }
            alg_root_top = rt_690;
        }
        alg_root_top = rt_689;
    }
    alg_hold_top = rh_688;
    Value ret_56 = alg_nil();
    alg_root_top = rt_base;
    return ret_56;
}

static Value m_resolver_visitgetexpr_1_getexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "GetExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_692 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_692;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsUnitQualifier", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)))) {
        {
            int32_t rh_693 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(v_theexpr), alg_set_property(q_0, "Unit", alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Obj")), "Name")), "Lexeme"))))))));
            alg_hold_top = rh_693;
            Value ret_57 = alg_nil();
            alg_root_top = rt_base;
            return ret_57;
            alg_hold_top = rh_693;
        }
    }
    alg_hold_top = rh_692;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1))));
    alg_hold_top = rh_692;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Extensions"), "Contains", (Value[]){v_folded}, 1)))) {
        {
            int32_t rh_694 = alg_hold_top;
            (void)(alg_hold((q_1 = alg_hold(v_theexpr), alg_set_property(q_1, "Extension", alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))))));
            alg_hold_top = rh_694;
            (void)(alg_hold((q_2 = alg_hold(v_theexpr), alg_set_property(q_2, "ExtensionUnit", alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "Extensions"), "Get", (Value[]){v_folded}, 1))))))));
            alg_hold_top = rh_694;
        }
    }
    alg_hold_top = rh_692;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
    alg_hold_top = rh_692;
    Value ret_58 = alg_nil();
    alg_root_top = rt_base;
    return ret_58;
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
    int32_t rh_695 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsUnitQualifier", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)))) {
        {
            int32_t rh_696 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(v_theexpr), alg_set_property(q_0, "Unit", alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Obj")), "Name")), "Lexeme"))))))));
            alg_hold_top = rh_696;
            (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1)));
            alg_hold_top = rh_696;
            Value ret_59 = alg_nil();
            alg_root_top = rt_base;
            return ret_59;
            alg_hold_top = rh_696;
        }
    }
    alg_hold_top = rh_695;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1)));
    alg_hold_top = rh_695;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
    alg_hold_top = rh_695;
    Value ret_60 = alg_nil();
    alg_root_top = rt_base;
    return ret_60;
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
    int32_t rh_697 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "CurrentClass"), e_classtype_classVnone)))) {
        alg_raise(alg_literal("Can't use 'super' outside a class."));
    } else {
        if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "CurrentClass"), e_classtype_classVsubclass)))) {
            alg_raise(alg_literal("Can't use 'super' in a class with no superclass."));
        }
    }
    alg_hold_top = rh_697;
    (void)(alg_hold((q_0 = alg_hold(v_theexpr), alg_invoke(v_this, "ResolveLocal", (Value[]){q_0, alg_hold(alg_property(v_theexpr, "Keyword"))}, 2))));
    alg_hold_top = rh_697;
    Value ret_61 = alg_nil();
    alg_root_top = rt_base;
    return ret_61;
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
    int32_t rh_698 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "CurrentClass"), e_classtype_classVnone)))) {
        {
            int32_t rh_699 = alg_hold_top;
            alg_raise(alg_literal("Can't use 'this' outside a class."));
            alg_hold_top = rh_699;
        }
    }
    alg_hold_top = rh_698;
    (void)(alg_hold((q_0 = alg_hold(v_theexpr), alg_invoke(v_this, "ResolveLocal", (Value[]){q_0, alg_hold(alg_property(v_theexpr, "Keyword"))}, 2))));
    alg_hold_top = rh_698;
    Value ret_62 = alg_nil();
    alg_root_top = rt_base;
    return ret_62;
}

static Value m_resolver_visitisexpr_1_isexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "IsExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_700 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
    alg_hold_top = rh_700;
    Value ret_63 = alg_nil();
    alg_root_top = rt_base;
    return ret_63;
}

static Value m_resolver_visitgrouping_1_groupingexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "GroupingExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_701 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1)));
    alg_hold_top = rh_701;
    Value ret_64 = alg_nil();
    alg_root_top = rt_base;
    return ret_64;
}

static Value m_resolver_visitsubscriptexpr_1_subscriptexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "SubscriptExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_702 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
    alg_hold_top = rh_702;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1)));
    alg_hold_top = rh_702;
    Value ret_65 = alg_nil();
    alg_root_top = rt_base;
    return ret_65;
}

static Value m_resolver_visitsetsubscriptexpr_1_setsubscriptexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "SetSubscriptExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_703 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)));
    alg_hold_top = rh_703;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1)));
    alg_hold_top = rh_703;
    (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1)));
    alg_hold_top = rh_703;
    Value ret_66 = alg_nil();
    alg_root_top = rt_base;
    return ret_66;
}

static Value m_resolver_visitcollectionexpr_1_collectionexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "CollectionExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_704 = alg_hold_top;
    {
        int32_t rt_705 = alg_root_top;
        Value loop_67 = alg_iterable(alg_hold(alg_property(v_theexpr, "Keys")));
        (void)loop_67;
        alg_root(&loop_67, 1);
        for (int32_t at_67 = 0; at_67 < alg_iterable_count(loop_67); at_67++) {
            alg_safe_point();
            int32_t rt_706 = alg_root_top;
            Value v_key = alg_iterable_at(loop_67, at_67);
            (void)v_key;
            alg_root(&v_key, 1);
            (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){v_key}, 1)));
            alg_root_top = rt_706;
        }
        alg_root_top = rt_705;
    }
    alg_hold_top = rh_704;
    {
        int32_t rt_707 = alg_root_top;
        Value loop_68 = alg_iterable(alg_hold(alg_property(v_theexpr, "Values")));
        (void)loop_68;
        alg_root(&loop_68, 1);
        for (int32_t at_68 = 0; at_68 < alg_iterable_count(loop_68); at_68++) {
            alg_safe_point();
            int32_t rt_708 = alg_root_top;
            Value v_value = alg_iterable_at(loop_68, at_68);
            (void)v_value;
            alg_root(&v_value, 1);
            (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){v_value}, 1)));
            alg_root_top = rt_708;
        }
        alg_root_top = rt_707;
    }
    alg_hold_top = rh_704;
    Value ret_69 = alg_nil();
    alg_root_top = rt_base;
    return ret_69;
}

static Value m_resolver_visitliteral_1_literalexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "LiteralExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_709 = alg_hold_top;
    Value ret_70 = alg_nil();
    alg_root_top = rt_base;
    return ret_70;
}

static Value m_resolver_visitvariableexpr_1_variableexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "VariableExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_710 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "ResolveBare", (Value[]){v_theexpr, alg_bool(false)}, 2)));
    alg_hold_top = rh_710;
    Value ret_71 = alg_nil();
    alg_root_top = rt_base;
    return ret_71;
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
    int32_t rh_711 = alg_hold_top;
    if (alg_truthy(alg_hold((or_5 = alg_hold(alg_not(alg_hold(alg_property(alg_property(v_this, "Scopes"), "IsEmpty")))), !alg_truthy(or_5) ? or_5 : alg_hold(alg_equal(alg_hold((q_0 = alg_hold(alg_invoke(alg_property(v_this, "Scopes"), "Peek", NULL, 0)), alg_invoke(q_0, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1))}, 1))), alg_bool(false))))))) {
        {
            int32_t rh_712 = alg_hold_top;
            alg_raise(alg_literal("Can't read local variable in its own initializer."));
            alg_hold_top = rh_712;
        }
    }
    alg_hold_top = rh_711;
    if (alg_truthy(alg_hold(alg_not(v_ascallee)))) {
        (void)(alg_hold((q_1 = alg_hold(v_theexpr), alg_set_property(q_1, "FieldFirst", alg_hold(alg_invoke(v_this, "FieldFirstFor", (Value[]){alg_hold(alg_property(v_theexpr, "Name"))}, 1))))));
    }
    alg_hold_top = rh_711;
    (void)(alg_hold((q_2 = alg_hold(v_theexpr), alg_invoke(v_this, "ResolveLocal", (Value[]){q_2, alg_hold(alg_property(v_theexpr, "Name"))}, 2))));
    alg_hold_top = rh_711;
    Value ret_72 = alg_nil();
    alg_root_top = rt_base;
    return ret_72;
}

static Value m_resolver_checkduplicates_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_713 = alg_hold_top;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_713;
    Value v_memberowner = alg_nil();
    (void)v_memberowner;
    alg_root(&v_memberowner, 1);
    alg_hold_top = rh_713;
    Value v_signatures = alg_nil();
    (void)v_signatures;
    alg_root(&v_signatures, 1);
    alg_hold_top = rh_713;
    (void)((v_seen = alg_hold(alg_set())));
    alg_hold_top = rh_713;
    (void)((v_memberowner = alg_hold(alg_map())));
    alg_hold_top = rh_713;
    (void)((v_signatures = alg_hold(alg_map())));
    alg_hold_top = rh_713;
    {
        int32_t rt_714 = alg_root_top;
        Value loop_73 = alg_iterable(v_statements);
        (void)loop_73;
        alg_root(&loop_73, 1);
        for (int32_t at_73 = 0; at_73 < alg_iterable_count(loop_73); at_73++) {
            alg_safe_point();
            int32_t rt_715 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_73, at_73);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_716 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_thestmt, k_modulestmt))) {
                    {
                        int32_t rh_717 = alg_hold_top;
                        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))) {
                            (void)(alg_hold(alg_invoke(v_this, "CheckDuplicates", (Value[]){alg_hold(alg_property(v_thestmt, "Statements"))}, 1)));
                        }
                        alg_hold_top = rh_717;
                    }
                } else {
                    {
                        int32_t rt_718 = alg_root_top;
                        int32_t rh_719 = alg_hold_top;
                        Value v_thename = alg_literal("");
                        (void)v_thename;
                        alg_root(&v_thename, 1);
                        alg_hold_top = rh_719;
                        Value v_written = alg_literal("");
                        (void)v_written;
                        alg_root(&v_written, 1);
                        alg_hold_top = rh_719;
                        if (alg_truthy(alg_is_class(v_thestmt, k_functionstmt))) {
                            {
                                int32_t rt_720 = alg_root_top;
                                int32_t rh_721 = alg_hold_top;
                                Value v_fnname = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1));
                                (void)v_fnname;
                                alg_root(&v_fnname, 1);
                                alg_hold_top = rh_721;
                                Value v_signature = alg_hold(alg_invoke(v_this, "SignatureOf", (Value[]){v_thestmt}, 1));
                                (void)v_signature;
                                alg_root(&v_signature, 1);
                                alg_hold_top = rh_721;
                                if (alg_truthy(alg_hold((or_6 = alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_fnname}, 1)), alg_truthy(or_6) ? or_6 : alg_hold(alg_invoke(v_memberowner, "Contains", (Value[]){v_fnname}, 1)))))) {
                                    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))))), alg_literal("' is already defined."))));
                                }
                                alg_hold_top = rh_721;
                                if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_signatures, "Contains", (Value[]){v_fnname}, 1)))))) {
                                    (void)(alg_hold((q_0 = alg_hold(v_signatures), q_1 = alg_hold(v_fnname), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_list())}, 2))));
                                }
                                alg_hold_top = rh_721;
                                Value v_taken = alg_hold(alg_invoke(v_signatures, "Get", (Value[]){v_fnname}, 1));
                                (void)v_taken;
                                alg_root(&v_taken, 1);
                                alg_hold_top = rh_721;
                                {
                                    int32_t rt_722 = alg_root_top;
                                    Value loop_74 = alg_iterable(v_taken);
                                    (void)loop_74;
                                    alg_root(&loop_74, 1);
                                    for (int32_t at_74 = 0; at_74 < alg_iterable_count(loop_74); at_74++) {
                                        alg_safe_point();
                                        int32_t rt_723 = alg_root_top;
                                        Value v_item = alg_iterable_at(loop_74, at_74);
                                        (void)v_item;
                                        alg_root(&v_item, 1);
                                        if (alg_truthy(alg_hold((q_2 = alg_hold(alg_str(v_item)), alg_equal(q_2, v_signature))))) {
                                            alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))))), alg_literal("' is already defined."))));
                                        }
                                        alg_root_top = rt_723;
                                    }
                                    alg_root_top = rt_722;
                                }
                                alg_hold_top = rh_721;
                                (void)(alg_hold(alg_invoke(v_taken, "Add", (Value[]){v_signature}, 1)));
                                alg_hold_top = rh_721;
                                alg_root_top = rt_720;
                            }
                        }
                        alg_hold_top = rh_719;
                        if (alg_truthy(alg_is_class(v_thestmt, k_classstmt))) {
                            (void)((v_thename = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))));
                        }
                        alg_hold_top = rh_719;
                        if (alg_truthy(alg_is_class(v_thestmt, k_objectstmt))) {
                            (void)((v_thename = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))));
                        }
                        alg_hold_top = rh_719;
                        if (alg_truthy(alg_is_class(v_thestmt, k_varstmt))) {
                            (void)((v_thename = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))));
                        }
                        alg_hold_top = rh_719;
                        if (alg_truthy(alg_is_class(v_thestmt, k_classstmt))) {
                            (void)(alg_hold(alg_invoke(v_this, "CheckMethodDuplicates", (Value[]){alg_hold(alg_property(v_thestmt, "Methods"))}, 1)));
                        }
                        alg_hold_top = rh_719;
                        if (alg_truthy(alg_is_class(v_thestmt, k_objectstmt))) {
                            (void)(alg_hold(alg_invoke(v_this, "CheckMethodDuplicates", (Value[]){alg_hold(alg_property(v_thestmt, "Methods"))}, 1)));
                        }
                        alg_hold_top = rh_719;
                        if (alg_truthy(alg_hold(alg_not_equal(v_thename, alg_literal(""))))) {
                            (void)((v_written = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))));
                        }
                        alg_hold_top = rh_719;
                        if (alg_truthy(alg_is_class(v_thestmt, k_enumstmt))) {
                            {
                                int32_t rt_724 = alg_root_top;
                                int32_t rh_725 = alg_hold_top;
                                Value v_owner = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1));
                                (void)v_owner;
                                alg_root(&v_owner, 1);
                                alg_hold_top = rh_725;
                                {
                                    int32_t rt_726 = alg_root_top;
                                    Value loop_75 = alg_iterable(alg_hold(alg_property(v_thestmt, "Members")));
                                    (void)loop_75;
                                    alg_root(&loop_75, 1);
                                    for (int32_t at_75 = 0; at_75 < alg_iterable_count(loop_75); at_75++) {
                                        alg_safe_point();
                                        int32_t rt_727 = alg_root_top;
                                        Value v_themember = alg_iterable_at(loop_75, at_75);
                                        (void)v_themember;
                                        alg_root(&v_themember, 1);
                                        {
                                            int32_t rt_728 = alg_root_top;
                                            int32_t rh_729 = alg_hold_top;
                                            Value v_member = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_themember, "Lexeme"))}, 1));
                                            (void)v_member;
                                            alg_root(&v_member, 1);
                                            alg_hold_top = rh_729;
                                            Value v_aswritten = alg_hold(alg_str(alg_hold(alg_property(v_themember, "Lexeme"))));
                                            (void)v_aswritten;
                                            alg_root(&v_aswritten, 1);
                                            alg_hold_top = rh_729;
                                            if (alg_truthy(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_member}, 1)))) {
                                                alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_aswritten)), alg_literal("' is already defined."))));
                                            }
                                            alg_hold_top = rh_729;
                                            if (alg_truthy(alg_hold(alg_invoke(v_memberowner, "Contains", (Value[]){v_member}, 1)))) {
                                                if (alg_truthy(alg_hold((q_3 = alg_hold(alg_str(alg_hold(alg_invoke(v_memberowner, "Get", (Value[]){v_member}, 1)))), alg_equal(q_3, v_owner))))) {
                                                    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_aswritten)), alg_literal("' is already defined."))));
                                                }
                                            }
                                            alg_hold_top = rh_729;
                                            (void)(alg_hold(alg_invoke(v_memberowner, "Put", (Value[]){v_member, v_owner}, 2)));
                                            alg_hold_top = rh_729;
                                            alg_root_top = rt_728;
                                        }
                                        alg_root_top = rt_727;
                                    }
                                    alg_root_top = rt_726;
                                }
                                alg_hold_top = rh_725;
                                (void)((v_thename = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))));
                                alg_hold_top = rh_725;
                                (void)((v_written = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))));
                                alg_hold_top = rh_725;
                                alg_root_top = rt_724;
                            }
                        }
                        alg_hold_top = rh_719;
                        if (alg_truthy(alg_is_class(v_thestmt, k_vargroupstmt))) {
                            {
                                int32_t rt_730 = alg_root_top;
                                Value loop_76 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                                (void)loop_76;
                                alg_root(&loop_76, 1);
                                for (int32_t at_76 = 0; at_76 < alg_iterable_count(loop_76); at_76++) {
                                    alg_safe_point();
                                    int32_t rt_731 = alg_root_top;
                                    Value v_eachname = alg_iterable_at(loop_76, at_76);
                                    (void)v_eachname;
                                    alg_root(&v_eachname, 1);
                                    {
                                        int32_t rt_732 = alg_root_top;
                                        int32_t rh_733 = alg_hold_top;
                                        Value v_each = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_eachname, "Lexeme"))}, 1));
                                        (void)v_each;
                                        alg_root(&v_each, 1);
                                        alg_hold_top = rh_733;
                                        if (alg_truthy(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_each}, 1)))) {
                                            alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(v_eachname, "Lexeme")))))), alg_literal("' is already defined."))));
                                        }
                                        alg_hold_top = rh_733;
                                        if (alg_truthy(alg_hold(alg_invoke(v_memberowner, "Contains", (Value[]){v_each}, 1)))) {
                                            alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(v_eachname, "Lexeme")))))), alg_literal("' is already defined."))));
                                        }
                                        alg_hold_top = rh_733;
                                        if (alg_truthy(alg_hold(alg_invoke(v_signatures, "Contains", (Value[]){v_each}, 1)))) {
                                            alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(v_eachname, "Lexeme")))))), alg_literal("' is already defined."))));
                                        }
                                        alg_hold_top = rh_733;
                                        (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_each}, 1)));
                                        alg_hold_top = rh_733;
                                        alg_root_top = rt_732;
                                    }
                                    alg_root_top = rt_731;
                                }
                                alg_root_top = rt_730;
                            }
                        }
                        alg_hold_top = rh_719;
                        if (alg_truthy(alg_hold(alg_not_equal(v_thename, alg_literal(""))))) {
                            {
                                int32_t rh_734 = alg_hold_top;
                                if (alg_truthy(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_thename}, 1)))) {
                                    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_written)), alg_literal("' is already defined."))));
                                }
                                alg_hold_top = rh_734;
                                if (alg_truthy(alg_hold(alg_invoke(v_memberowner, "Contains", (Value[]){v_thename}, 1)))) {
                                    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_written)), alg_literal("' is already defined."))));
                                }
                                alg_hold_top = rh_734;
                                if (alg_truthy(alg_hold(alg_invoke(v_signatures, "Contains", (Value[]){v_thename}, 1)))) {
                                    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_written)), alg_literal("' is already defined."))));
                                }
                                alg_hold_top = rh_734;
                                (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_thename}, 1)));
                                alg_hold_top = rh_734;
                            }
                        }
                        alg_hold_top = rh_719;
                        alg_root_top = rt_718;
                    }
                }
                alg_hold_top = rh_716;
            }
            alg_root_top = rt_715;
        }
        alg_root_top = rt_714;
    }
    alg_hold_top = rh_713;
    Value ret_77 = alg_nil();
    alg_root_top = rt_base;
    return ret_77;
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
    int32_t rh_735 = alg_hold_top;
    Value v_text = alg_nil();
    (void)v_text;
    alg_root(&v_text, 1);
    alg_hold_top = rh_735;
    (void)((v_text = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"))))));
    alg_hold_top = rh_735;
    {
        int32_t rt_736 = alg_root_top;
        int32_t rh_737 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_737;
        {
            int32_t rh_738 = alg_hold_top;
            for (; (alg_hold_top = rh_738, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"))))))); (alg_hold_top = rh_738, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_739 = alg_root_top;
                    int32_t rh_740 = alg_hold_top;
                    Value v_declared = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(v_thestmt, "ParamTypes")), alg_subscript_get(q_1, v_i)))));
                    (void)v_declared;
                    alg_root(&v_declared, 1);
                    alg_hold_top = rh_740;
                    if (alg_truthy(alg_hold(alg_equal(v_declared, alg_literal(""))))) {
                        (void)((v_declared = alg_literal("Any")));
                    }
                    alg_hold_top = rh_740;
                    (void)((v_text = alg_hold((q_2 = alg_hold(alg_add(v_text, alg_char_value(47))), alg_add(q_2, alg_hold(f_foldcase(NULL, (Value[]){v_declared}, 1)))))));
                    alg_hold_top = rh_740;
                    alg_root_top = rt_739;
                }
            }
        }
        alg_hold_top = rh_737;
        alg_root_top = rt_736;
    }
    alg_hold_top = rh_735;
    Value ret_78 = v_text;
    alg_root_top = rt_base;
    return ret_78;
    alg_hold_top = rh_735;
    Value ret_79 = alg_nil();
    alg_root_top = rt_base;
    return ret_79;
}

static Value m_resolver_checkmethodduplicates_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_methods = alg_widen(args[0], "List");
    (void)v_methods;
    alg_root(&v_methods, 1);
    int32_t rh_741 = alg_hold_top;
    Value v_signatures = alg_nil();
    (void)v_signatures;
    alg_root(&v_signatures, 1);
    alg_hold_top = rh_741;
    (void)((v_signatures = alg_hold(alg_map())));
    alg_hold_top = rh_741;
    {
        int32_t rt_742 = alg_root_top;
        Value loop_80 = alg_iterable(v_methods);
        (void)loop_80;
        alg_root(&loop_80, 1);
        for (int32_t at_80 = 0; at_80 < alg_iterable_count(loop_80); at_80++) {
            alg_safe_point();
            int32_t rt_743 = alg_root_top;
            Value v_method = alg_iterable_at(loop_80, at_80);
            (void)v_method;
            alg_root(&v_method, 1);
            {
                int32_t rt_744 = alg_root_top;
                int32_t rh_745 = alg_hold_top;
                Value v_fnname = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))}, 1));
                (void)v_fnname;
                alg_root(&v_fnname, 1);
                alg_hold_top = rh_745;
                Value v_signature = alg_hold(alg_invoke(v_this, "SignatureOf", (Value[]){v_method}, 1));
                (void)v_signature;
                alg_root(&v_signature, 1);
                alg_hold_top = rh_745;
                if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_signatures, "Contains", (Value[]){v_fnname}, 1)))))) {
                    (void)(alg_hold((q_0 = alg_hold(v_signatures), q_1 = alg_hold(v_fnname), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_list())}, 2))));
                }
                alg_hold_top = rh_745;
                Value v_taken = alg_hold(alg_invoke(v_signatures, "Get", (Value[]){v_fnname}, 1));
                (void)v_taken;
                alg_root(&v_taken, 1);
                alg_hold_top = rh_745;
                {
                    int32_t rt_746 = alg_root_top;
                    Value loop_81 = alg_iterable(v_taken);
                    (void)loop_81;
                    alg_root(&loop_81, 1);
                    for (int32_t at_81 = 0; at_81 < alg_iterable_count(loop_81); at_81++) {
                        alg_safe_point();
                        int32_t rt_747 = alg_root_top;
                        Value v_item = alg_iterable_at(loop_81, at_81);
                        (void)v_item;
                        alg_root(&v_item, 1);
                        if (alg_truthy(alg_hold((q_2 = alg_hold(alg_str(v_item)), alg_equal(q_2, v_signature))))) {
                            alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme")))))), alg_literal("' is already defined."))));
                        }
                        alg_root_top = rt_747;
                    }
                    alg_root_top = rt_746;
                }
                alg_hold_top = rh_745;
                (void)(alg_hold(alg_invoke(v_taken, "Add", (Value[]){v_signature}, 1)));
                alg_hold_top = rh_745;
                alg_root_top = rt_744;
            }
            alg_root_top = rt_743;
        }
        alg_root_top = rt_742;
    }
    alg_hold_top = rh_741;
    Value ret_82 = alg_nil();
    alg_root_top = rt_base;
    return ret_82;
}

static Value m_resolver_checkinheritance_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_748 = alg_hold_top;
    Value v_parent = alg_nil();
    (void)v_parent;
    alg_root(&v_parent, 1);
    alg_hold_top = rh_748;
    (void)((v_parent = alg_hold(alg_map())));
    alg_hold_top = rh_748;
    {
        int32_t rt_749 = alg_root_top;
        Value loop_83 = alg_iterable(v_statements);
        (void)loop_83;
        alg_root(&loop_83, 1);
        for (int32_t at_83 = 0; at_83 < alg_iterable_count(loop_83); at_83++) {
            alg_safe_point();
            int32_t rt_750 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_83, at_83);
            (void)v_statement;
            alg_root(&v_statement, 1);
            if (alg_truthy(alg_is_class(v_statement, k_classstmt))) {
                if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_statement, "Superclass")), alg_nil())))) {
                    (void)(alg_hold((q_0 = alg_hold(v_parent), q_1 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_statement, "Name")), "Lexeme"))}, 1)), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_statement, "Superclass")), "Name")), "Lexeme"))}, 1))}, 2))));
                }
            }
            alg_root_top = rt_750;
        }
        alg_root_top = rt_749;
    }
    alg_hold_top = rh_748;
    {
        int32_t rt_751 = alg_root_top;
        Value loop_84 = alg_iterable(alg_hold(alg_invoke(v_parent, "Keys", NULL, 0)));
        (void)loop_84;
        alg_root(&loop_84, 1);
        for (int32_t at_84 = 0; at_84 < alg_iterable_count(loop_84); at_84++) {
            alg_safe_point();
            int32_t rt_752 = alg_root_top;
            Value v_name = alg_iterable_at(loop_84, at_84);
            (void)v_name;
            alg_root(&v_name, 1);
            {
                int32_t rt_753 = alg_root_top;
                int32_t rh_754 = alg_hold_top;
                Value v_seen = alg_hold(alg_set());
                (void)v_seen;
                alg_root(&v_seen, 1);
                alg_hold_top = rh_754;
                Value v_at = alg_hold(alg_str(v_name));
                (void)v_at;
                alg_root(&v_at, 1);
                alg_hold_top = rh_754;
                {
                    int32_t rh_755 = alg_hold_top;
                    while ((alg_hold_top = rh_755, alg_truthy(alg_hold(alg_invoke(v_parent, "Contains", (Value[]){v_at}, 1))))) {
                        alg_safe_point();
                        {
                            int32_t rh_756 = alg_hold_top;
                            if (alg_truthy(alg_hold(alg_invoke(v_seen, "Contains", (Value[]){v_at}, 1)))) {
                                alg_raise(alg_literal("A class can't inherit from itself."));
                            }
                            alg_hold_top = rh_756;
                            (void)(alg_hold(alg_invoke(v_seen, "Add", (Value[]){v_at}, 1)));
                            alg_hold_top = rh_756;
                            (void)((v_at = alg_hold(alg_str(alg_hold(alg_invoke(v_parent, "Get", (Value[]){v_at}, 1))))));
                            alg_hold_top = rh_756;
                        }
                    }
                }
                alg_hold_top = rh_754;
                alg_root_top = rt_753;
            }
            alg_root_top = rt_752;
        }
        alg_root_top = rt_751;
    }
    alg_hold_top = rh_748;
    Value ret_85 = alg_nil();
    alg_root_top = rt_base;
    return ret_85;
}

static Value m_resolver_resolveall_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_757 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_property(v_this, "Collected"))))) {
        {
            int32_t rh_758 = alg_hold_top;
            (void)(alg_set_property(v_this, "Collected", alg_bool(true)));
            alg_hold_top = rh_758;
            (void)(alg_hold(alg_invoke(v_this, "CollectDottable", (Value[]){v_statements}, 1)));
            alg_hold_top = rh_758;
            (void)(alg_hold(alg_invoke(v_this, "CollectExtensions", (Value[]){v_statements, alg_literal("")}, 2)));
            alg_hold_top = rh_758;
            (void)(alg_hold(alg_invoke(v_this, "AdoptBindings", (Value[]){alg_hold(alg_invoke(v_this, "BindingsOf", (Value[]){v_statements}, 1))}, 1)));
            alg_hold_top = rh_758;
            (void)(alg_hold(alg_invoke(v_this, "CheckDuplicates", (Value[]){v_statements}, 1)));
            alg_hold_top = rh_758;
            (void)(alg_hold(alg_invoke(v_this, "CheckInheritance", (Value[]){v_statements}, 1)));
            alg_hold_top = rh_758;
        }
    }
    alg_hold_top = rh_757;
    (void)(alg_hold(alg_invoke(v_this, "PushLabels", (Value[]){v_statements}, 1)));
    alg_hold_top = rh_757;
    {
        int32_t rt_759 = alg_root_top;
        Value loop_86 = alg_iterable(v_statements);
        (void)loop_86;
        alg_root(&loop_86, 1);
        for (int32_t at_86 = 0; at_86 < alg_iterable_count(loop_86); at_86++) {
            alg_safe_point();
            int32_t rt_760 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_86, at_86);
            (void)v_statement;
            alg_root(&v_statement, 1);
            {
                int32_t rh_761 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_this, "Resolve", (Value[]){v_statement}, 1)));
                alg_hold_top = rh_761;
            }
            alg_root_top = rt_760;
        }
        alg_root_top = rt_759;
    }
    alg_hold_top = rh_757;
    (void)(alg_hold(alg_invoke(v_this, "PopLabels", NULL, 0)));
    alg_hold_top = rh_757;
    Value ret_87 = alg_nil();
    alg_root_top = rt_base;
    return ret_87;
}

static Value m_resolver_pushlabels_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_762 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_762;
    (void)((v_found = alg_hold(alg_list())));
    alg_hold_top = rh_762;
    {
        int32_t rt_763 = alg_root_top;
        Value loop_88 = alg_iterable(v_statements);
        (void)loop_88;
        alg_root(&loop_88, 1);
        for (int32_t at_88 = 0; at_88 < alg_iterable_count(loop_88); at_88++) {
            alg_safe_point();
            int32_t rt_764 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_88, at_88);
            (void)v_statement;
            alg_root(&v_statement, 1);
            if (alg_truthy(alg_is_class(v_statement, k_labelstmt))) {
                (void)(alg_hold(alg_invoke(v_found, "Add", (Value[]){v_statement}, 1)));
            }
            alg_root_top = rt_764;
        }
        alg_root_top = rt_763;
    }
    alg_hold_top = rh_762;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "LabelScopes"), "Add", (Value[]){v_found}, 1)));
    alg_hold_top = rh_762;
    Value ret_89 = alg_nil();
    alg_root_top = rt_base;
    return ret_89;
}

static Value m_resolver_poplabels_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_765 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "LabelScopes")), alg_invoke(q_0, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LabelScopes"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_765;
    Value ret_90 = alg_nil();
    alg_root_top = rt_base;
    return ret_90;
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
    int32_t rh_766 = alg_hold_top;
    {
        int32_t rt_767 = alg_root_top;
        int32_t rh_768 = alg_hold_top;
        Value v_s = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LabelScopes"), "Length")), alg_int(1)));
        (void)v_s;
        alg_root(&v_s, 1);
        alg_hold_top = rh_768;
        {
            int32_t rh_769 = alg_hold_top;
            for (; (alg_hold_top = rh_769, alg_truthy(alg_hold(alg_greater_equal(v_s, alg_int(0))))); (alg_hold_top = rh_769, (v_s = alg_hold(alg_subtract(v_s, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_770 = alg_root_top;
                    int32_t rh_771 = alg_hold_top;
                    Value v_scope = alg_hold(alg_subscript_get(alg_property(v_this, "LabelScopes"), v_s));
                    (void)v_scope;
                    alg_root(&v_scope, 1);
                    alg_hold_top = rh_771;
                    {
                        int32_t rt_772 = alg_root_top;
                        Value loop_91 = alg_iterable(v_scope);
                        (void)loop_91;
                        alg_root(&loop_91, 1);
                        for (int32_t at_91 = 0; at_91 < alg_iterable_count(loop_91); at_91++) {
                            alg_safe_point();
                            int32_t rt_773 = alg_root_top;
                            Value v_each = alg_iterable_at(loop_91, at_91);
                            (void)v_each;
                            alg_root(&v_each, 1);
                            if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_each, "Name")), "Lexeme"))))}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_named}, 1))))))) {
                                Value ret_92 = v_each;
                                alg_root_top = rt_base;
                                return ret_92;
                            }
                            alg_root_top = rt_773;
                        }
                        alg_root_top = rt_772;
                    }
                    alg_hold_top = rh_771;
                    alg_root_top = rt_770;
                }
            }
        }
        alg_hold_top = rh_768;
        alg_root_top = rt_767;
    }
    alg_hold_top = rh_766;
    Value ret_93 = alg_nil();
    alg_root_top = rt_base;
    return ret_93;
    alg_hold_top = rh_766;
    Value ret_94 = alg_nil();
    alg_root_top = rt_base;
    return ret_94;
}

static Value m_resolver_visitgotostmt_1_gotostmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "GotoStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_774 = alg_hold_top;
    Value v_target = alg_nil();
    (void)v_target;
    alg_root(&v_target, 1);
    alg_hold_top = rh_774;
    (void)((v_target = alg_hold(alg_invoke(v_this, "FindLabel", (Value[]){alg_hold(alg_property(v_stmt, "Label"))}, 1))));
    alg_hold_top = rh_774;
    if (alg_truthy(alg_hold(alg_equal(v_target, alg_nil())))) {
        alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("No label '"), alg_hold(alg_property(v_stmt, "Label")))), alg_literal("' is in scope."))));
    }
    alg_hold_top = rh_774;
    (void)(alg_hold(alg_set_property(v_target, "Targeted", alg_bool(true))));
    alg_hold_top = rh_774;
    Value ret_95 = alg_nil();
    alg_root_top = rt_base;
    return ret_95;
}

static Value m_resolver_resolve_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_775 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_theexpr, "Accept", (Value[]){v_this}, 1)));
    alg_hold_top = rh_775;
    Value ret_96 = alg_nil();
    alg_root_top = rt_base;
    return ret_96;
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
    int32_t rh_776 = alg_hold_top;
    Value v_enclosingfunction = alg_nil();
    (void)v_enclosingfunction;
    alg_root(&v_enclosingfunction, 1);
    alg_hold_top = rh_776;
    (void)((v_enclosingfunction = alg_property(v_this, "CurrentFunction")));
    alg_hold_top = rh_776;
    (void)(alg_set_property(v_this, "CurrentFunction", v_typeoffunction));
    alg_hold_top = rh_776;
    (void)(alg_hold(alg_invoke(v_this, "BeginScope", NULL, 0)));
    alg_hold_top = rh_776;
    {
        int32_t rt_777 = alg_root_top;
        Value loop_97 = alg_iterable(alg_hold(alg_property(v_thefunction, "Params")));
        (void)loop_97;
        alg_root(&loop_97, 1);
        for (int32_t at_97 = 0; at_97 < alg_iterable_count(loop_97); at_97++) {
            alg_safe_point();
            int32_t rt_778 = alg_root_top;
            Value v_param = alg_iterable_at(loop_97, at_97);
            (void)v_param;
            alg_root(&v_param, 1);
            {
                int32_t rh_779 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_this, "Declare", (Value[]){v_param}, 1)));
                alg_hold_top = rh_779;
                (void)(alg_hold(alg_invoke(v_this, "Define", (Value[]){v_param}, 1)));
                alg_hold_top = rh_779;
            }
            alg_root_top = rt_778;
        }
        alg_root_top = rt_777;
    }
    alg_hold_top = rh_776;
    Value v_enclosinglabels = alg_property(v_this, "LabelScopes");
    (void)v_enclosinglabels;
    alg_root(&v_enclosinglabels, 1);
    alg_hold_top = rh_776;
    (void)(alg_set_property(v_this, "LabelScopes", alg_hold(alg_list())));
    alg_hold_top = rh_776;
    (void)(alg_hold(alg_invoke(v_this, "ResolveAll", (Value[]){alg_hold(alg_property(v_thefunction, "Body"))}, 1)));
    alg_hold_top = rh_776;
    (void)(alg_set_property(v_this, "LabelScopes", v_enclosinglabels));
    alg_hold_top = rh_776;
    (void)(alg_hold(alg_invoke(v_this, "EndScope", NULL, 0)));
    alg_hold_top = rh_776;
    (void)(alg_set_property(v_this, "CurrentFunction", v_enclosingfunction));
    alg_hold_top = rh_776;
    Value ret_98 = alg_nil();
    alg_root_top = rt_base;
    return ret_98;
}

static Value m_resolver_beginscope_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_780 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Scopes")), alg_invoke(q_0, "Push", (Value[]){alg_hold(alg_map())}, 1))));
    alg_hold_top = rh_780;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Constants")), alg_invoke(q_1, "Push", (Value[]){alg_hold(alg_map())}, 1))));
    alg_hold_top = rh_780;
    Value ret_99 = alg_nil();
    alg_root_top = rt_base;
    return ret_99;
}

static Value m_resolver_endscope_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_781 = alg_hold_top;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Scopes"), "Pop", NULL, 0)));
    alg_hold_top = rh_781;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Constants"), "Pop", NULL, 0)));
    alg_hold_top = rh_781;
    Value ret_100 = alg_nil();
    alg_root_top = rt_base;
    return ret_100;
}

static Value m_resolver_declare_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_782 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "DeclareBinding", (Value[]){v_name, alg_bool(false)}, 2)));
    alg_hold_top = rh_782;
    Value ret_101 = alg_nil();
    alg_root_top = rt_base;
    return ret_101;
}

static Value m_resolver_declarebinding_2_token_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_isconstant = alg_widen(args[1], "Boolean");
    (void)v_isconstant;
    alg_root(&v_isconstant, 1);
    int32_t rh_783 = alg_hold_top;
    Value v_scope = alg_nil();
    (void)v_scope;
    alg_root(&v_scope, 1);
    alg_hold_top = rh_783;
    if (alg_truthy(alg_hold(alg_property(alg_property(v_this, "Scopes"), "IsEmpty")))) {
        {
            int32_t rh_784 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "GlobalConstants")), q_1 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1)), alg_invoke(q_0, "Put", (Value[]){q_1, v_isconstant}, 2))));
            alg_hold_top = rh_784;
            Value ret_102 = alg_nil();
            alg_root_top = rt_base;
            return ret_102;
            alg_hold_top = rh_784;
        }
    }
    alg_hold_top = rh_783;
    (void)((v_scope = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Scopes"), "Peek", NULL, 0), ALG_KIND_MAP, "Map"))));
    alg_hold_top = rh_783;
    if (alg_truthy(alg_hold((q_2 = alg_hold(v_scope), alg_invoke(q_2, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))) {
        {
            int32_t rh_785 = alg_hold_top;
            alg_raise(alg_literal("Already a variable with this name in this scope."));
            alg_hold_top = rh_785;
        }
    }
    alg_hold_top = rh_783;
    (void)(alg_hold((q_3 = alg_hold(v_scope), alg_invoke(q_3, "Put", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1)), alg_bool(false)}, 2))));
    alg_hold_top = rh_783;
    (void)(alg_hold((q_4 = alg_hold(alg_invoke(alg_property(v_this, "Constants"), "Peek", NULL, 0)), q_5 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1)), alg_invoke(q_4, "Put", (Value[]){q_5, v_isconstant}, 2))));
    alg_hold_top = rh_783;
    Value ret_103 = alg_nil();
    alg_root_top = rt_base;
    return ret_103;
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
    int32_t rh_786 = alg_hold_top;
    Value v_lexeme = alg_nil();
    (void)v_lexeme;
    alg_root(&v_lexeme, 1);
    alg_hold_top = rh_786;
    (void)((v_lexeme = alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme"))))));
    alg_hold_top = rh_786;
    {
        int32_t rt_787 = alg_root_top;
        int32_t rh_788 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Constants"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_788;
        {
            int32_t rh_789 = alg_hold_top;
            for (; (alg_hold_top = rh_789, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_789, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Constants"), v_i)), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_lexeme}, 1))}, 1))))) {
                    Value ret_104 = alg_hold((q_1 = alg_hold(alg_subscript_get(alg_property(v_this, "Constants"), v_i)), alg_invoke(q_1, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_lexeme}, 1))}, 1)));
                    alg_root_top = rt_base;
                    return ret_104;
                }
            }
        }
        alg_hold_top = rh_788;
        alg_root_top = rt_787;
    }
    alg_hold_top = rh_786;
    if (alg_truthy(alg_hold((q_2 = alg_hold(alg_property(v_this, "GlobalConstants")), alg_invoke(q_2, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_lexeme}, 1))}, 1))))) {
        Value ret_105 = alg_hold((q_3 = alg_hold(alg_property(v_this, "GlobalConstants")), alg_invoke(q_3, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_lexeme}, 1))}, 1)));
        alg_root_top = rt_base;
        return ret_105;
    }
    alg_hold_top = rh_786;
    Value ret_106 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_106;
    alg_hold_top = rh_786;
    Value ret_107 = alg_nil();
    alg_root_top = rt_base;
    return ret_107;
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
    int32_t rh_790 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_790;
    (void)((v_found = alg_hold(alg_map())));
    alg_hold_top = rh_790;
    {
        int32_t rt_791 = alg_root_top;
        Value loop_108 = alg_iterable(v_statements);
        (void)loop_108;
        alg_root(&loop_108, 1);
        for (int32_t at_108 = 0; at_108 < alg_iterable_count(loop_108); at_108++) {
            alg_safe_point();
            int32_t rt_792 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_108, at_108);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_793 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_thestmt, k_varstmt))) {
                    (void)(alg_hold((q_0 = alg_hold(v_found), q_1 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1)), alg_invoke(q_0, "Put", (Value[]){q_1, alg_hold(alg_property(v_thestmt, "IsConstant"))}, 2))));
                }
                alg_hold_top = rh_793;
                if (alg_truthy(alg_is_class(v_thestmt, k_vargroupstmt))) {
                    {
                        int32_t rt_794 = alg_root_top;
                        Value loop_109 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                        (void)loop_109;
                        alg_root(&loop_109, 1);
                        for (int32_t at_109 = 0; at_109 < alg_iterable_count(loop_109); at_109++) {
                            alg_safe_point();
                            int32_t rt_795 = alg_root_top;
                            Value v_thename = alg_iterable_at(loop_109, at_109);
                            (void)v_thename;
                            alg_root(&v_thename, 1);
                            (void)(alg_hold((q_2 = alg_hold(v_found), q_3 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_thename, "Lexeme"))}, 1)), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_property(v_thestmt, "IsConstant"))}, 2))));
                            alg_root_top = rt_795;
                        }
                        alg_root_top = rt_794;
                    }
                }
                alg_hold_top = rh_793;
            }
            alg_root_top = rt_792;
        }
        alg_root_top = rt_791;
    }
    alg_hold_top = rh_790;
    Value ret_110 = v_found;
    alg_root_top = rt_base;
    return ret_110;
    alg_hold_top = rh_790;
    Value ret_111 = alg_nil();
    alg_root_top = rt_base;
    return ret_111;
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
    int32_t rh_796 = alg_hold_top;
    Value v_hidden = alg_nil();
    (void)v_hidden;
    alg_root(&v_hidden, 1);
    alg_hold_top = rh_796;
    Value v_mine = alg_nil();
    (void)v_mine;
    alg_root(&v_mine, 1);
    alg_hold_top = rh_796;
    Value v_result = alg_nil();
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_796;
    (void)((v_hidden = alg_hold(alg_set())));
    alg_hold_top = rh_796;
    {
        int32_t rt_797 = alg_root_top;
        Value loop_112 = alg_iterable(alg_hold(alg_property(v_stmt, "PrivateNames")));
        (void)loop_112;
        alg_root(&loop_112, 1);
        for (int32_t at_112 = 0; at_112 < alg_iterable_count(loop_112); at_112++) {
            alg_safe_point();
            int32_t rt_798 = alg_root_top;
            Value v_thename = alg_iterable_at(loop_112, at_112);
            (void)v_thename;
            alg_root(&v_thename, 1);
            (void)(alg_hold((q_0 = alg_hold(v_hidden), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_thename}, 1))}, 1))));
            alg_root_top = rt_798;
        }
        alg_root_top = rt_797;
    }
    alg_hold_top = rh_796;
    (void)((v_mine = alg_hold(alg_invoke(v_this, "BindingsOf", (Value[]){alg_hold(alg_property(v_stmt, "Statements"))}, 1))));
    alg_hold_top = rh_796;
    (void)((v_result = alg_hold(alg_map())));
    alg_hold_top = rh_796;
    {
        int32_t rt_799 = alg_root_top;
        Value loop_113 = alg_iterable(alg_hold(alg_invoke(v_mine, "Keys", NULL, 0)));
        (void)loop_113;
        alg_root(&loop_113, 1);
        for (int32_t at_113 = 0; at_113 < alg_iterable_count(loop_113); at_113++) {
            alg_safe_point();
            int32_t rt_800 = alg_root_top;
            Value v_key = alg_iterable_at(loop_113, at_113);
            (void)v_key;
            alg_root(&v_key, 1);
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_hidden, "Contains", (Value[]){v_key}, 1)))))) {
                (void)(alg_hold((q_1 = alg_hold(v_result), q_2 = alg_hold(v_key), alg_invoke(q_1, "Put", (Value[]){q_2, alg_hold(alg_invoke(v_mine, "Get", (Value[]){v_key}, 1))}, 2))));
            }
            alg_root_top = rt_800;
        }
        alg_root_top = rt_799;
    }
    alg_hold_top = rh_796;
    Value ret_114 = v_result;
    alg_root_top = rt_base;
    return ret_114;
    alg_hold_top = rh_796;
    Value ret_115 = alg_nil();
    alg_root_top = rt_base;
    return ret_115;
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
    int32_t rh_801 = alg_hold_top;
    {
        int32_t rt_802 = alg_root_top;
        Value loop_116 = alg_iterable(alg_hold(alg_invoke(v_theirs, "Keys", NULL, 0)));
        (void)loop_116;
        alg_root(&loop_116, 1);
        for (int32_t at_116 = 0; at_116 < alg_iterable_count(loop_116); at_116++) {
            alg_safe_point();
            int32_t rt_803 = alg_root_top;
            Value v_key = alg_iterable_at(loop_116, at_116);
            (void)v_key;
            alg_root(&v_key, 1);
            {
                int32_t rh_804 = alg_hold_top;
                (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "GlobalVariables")), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(v_key))}, 1))));
                alg_hold_top = rh_804;
                (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "GlobalConstants")), q_2 = alg_hold(alg_str(v_key)), alg_invoke(q_1, "Put", (Value[]){q_2, alg_hold(alg_invoke(v_theirs, "Get", (Value[]){v_key}, 1))}, 2))));
                alg_hold_top = rh_804;
            }
            alg_root_top = rt_803;
        }
        alg_root_top = rt_802;
    }
    alg_hold_top = rh_801;
    Value ret_117 = alg_nil();
    alg_root_top = rt_base;
    return ret_117;
}

static Value m_resolver_adoptbindingsof_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_unit = alg_widen(args[0], "String");
    (void)v_unit;
    alg_root(&v_unit, 1);
    int32_t rh_805 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "ExportedBindings"), "Contains", (Value[]){v_unit}, 1)))))) {
        Value ret_118 = alg_nil();
        alg_root_top = rt_base;
        return ret_118;
    }
    alg_hold_top = rh_805;
    (void)(alg_hold(alg_invoke(v_this, "AdoptBindings", (Value[]){alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "ExportedBindings"), "Get", (Value[]){v_unit}, 1), ALG_KIND_MAP, "Map"))}, 1)));
    alg_hold_top = rh_805;
    Value ret_119 = alg_nil();
    alg_root_top = rt_base;
    return ret_119;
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
    int32_t rh_806 = alg_hold_top;
    {
        int32_t rt_807 = alg_root_top;
        int32_t rh_808 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_808;
        {
            int32_t rh_809 = alg_hold_top;
            for (; (alg_hold_top = rh_809, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_809, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))) {
                    Value ret_120 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_120;
                }
            }
        }
        alg_hold_top = rh_808;
        alg_root_top = rt_807;
    }
    alg_hold_top = rh_806;
    Value ret_121 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_121;
    alg_hold_top = rh_806;
    Value ret_122 = alg_nil();
    alg_root_top = rt_base;
    return ret_122;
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
    int32_t rh_810 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "CurrentClass"), e_classtype_classVnone)))) {
        Value ret_123 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_123;
    }
    alg_hold_top = rh_810;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "InAScope", (Value[]){v_name}, 1)))) {
        Value ret_124 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_124;
    }
    alg_hold_top = rh_810;
    Value ret_125 = alg_hold(alg_not(alg_hold((q_0 = alg_hold(alg_property(v_this, "GlobalVariables")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1)))));
    alg_root_top = rt_base;
    return ret_125;
    alg_hold_top = rh_810;
    Value ret_126 = alg_nil();
    alg_root_top = rt_base;
    return ret_126;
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
    int32_t rh_811 = alg_hold_top;
    Value v_scope = alg_nil();
    (void)v_scope;
    alg_root(&v_scope, 1);
    alg_hold_top = rh_811;
    if (alg_truthy(alg_hold(alg_property(alg_property(v_this, "Scopes"), "IsEmpty")))) {
        Value ret_127 = alg_nil();
        alg_root_top = rt_base;
        return ret_127;
    }
    alg_hold_top = rh_811;
    (void)((v_scope = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Scopes"), "Peek", NULL, 0), ALG_KIND_MAP, "Map"))));
    alg_hold_top = rh_811;
    (void)(alg_hold((q_0 = alg_hold(v_scope), alg_invoke(q_0, "Put", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1)), alg_bool(true)}, 2))));
    alg_hold_top = rh_811;
    Value ret_128 = alg_nil();
    alg_root_top = rt_base;
    return ret_128;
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
    int32_t rh_812 = alg_hold_top;
    {
        int32_t rt_813 = alg_root_top;
        int32_t rh_814 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_814;
        {
            int32_t rh_815 = alg_hold_top;
            for (; (alg_hold_top = rh_815, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_815, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_816 = alg_hold_top;
                    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "Scopes"), v_i)), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))) {
                        {
                            int32_t rh_817 = alg_hold_top;
                            (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "TheInterpreter")), q_3 = alg_hold(v_theexpr), alg_invoke(q_2, "Resolve", (Value[]){q_3, alg_hold((q_1 = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Scopes"), "Length")), alg_int(1))), alg_subtract(q_1, v_i)))}, 2))));
                            alg_hold_top = rh_817;
                            Value ret_129 = alg_nil();
                            alg_root_top = rt_base;
                            return ret_129;
                            alg_hold_top = rh_817;
                        }
                    }
                    alg_hold_top = rh_816;
                }
            }
        }
        alg_hold_top = rh_814;
        alg_root_top = rt_813;
    }
    alg_hold_top = rh_812;
    Value ret_130 = alg_nil();
    alg_root_top = rt_base;
    return ret_130;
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
    alg_class_field(k_resolver, "Extensions", "Map");
    alg_class_field(k_resolver, "Exported", "Map");
    alg_class_field(k_resolver, "Collected", "Boolean");
    alg_class_field(k_resolver, "LabelScopes", "List");
    alg_class_initializer(k_resolver, i_resolver);
    alg_class_method(k_resolver, "Init", m_resolver_init_1_interpreter, 1, t_resolver_init_1_interpreter);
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
    alg_class_method(k_resolver, "VisitSubscriptExpr", m_resolver_visitsubscriptexpr_1_subscriptexpr, 1, t_resolver_visitsubscriptexpr_1_subscriptexpr);
    alg_class_method(k_resolver, "VisitSetSubscriptExpr", m_resolver_visitsetsubscriptexpr_1_setsubscriptexpr, 1, t_resolver_visitsetsubscriptexpr_1_setsubscriptexpr);
    alg_class_method(k_resolver, "VisitCollectionExpr", m_resolver_visitcollectionexpr_1_collectionexpr, 1, t_resolver_visitcollectionexpr_1_collectionexpr);
    alg_class_method(k_resolver, "VisitLiteral", m_resolver_visitliteral_1_literalexpr, 1, t_resolver_visitliteral_1_literalexpr);
    alg_class_method(k_resolver, "VisitVariableExpr", m_resolver_visitvariableexpr_1_variableexpr, 1, t_resolver_visitvariableexpr_1_variableexpr);
    alg_class_method(k_resolver, "ResolveBare", m_resolver_resolvebare_2_variableexpr_boolean, 2, t_resolver_resolvebare_2_variableexpr_boolean);
    alg_class_method(k_resolver, "CheckDuplicates", m_resolver_checkduplicates_1_list, 1, t_resolver_checkduplicates_1_list);
    alg_class_method(k_resolver, "SignatureOf", m_resolver_signatureof_1, 1, t_resolver_signatureof_1);
    alg_class_method(k_resolver, "CheckMethodDuplicates", m_resolver_checkmethodduplicates_1_list, 1, t_resolver_checkmethodduplicates_1_list);
    alg_class_method(k_resolver, "CheckInheritance", m_resolver_checkinheritance_1_list, 1, t_resolver_checkinheritance_1_list);
    alg_class_method(k_resolver, "ResolveAll", m_resolver_resolveall_1_list, 1, t_resolver_resolveall_1_list);
    alg_class_method(k_resolver, "PushLabels", m_resolver_pushlabels_1_list, 1, t_resolver_pushlabels_1_list);
    alg_class_method(k_resolver, "PopLabels", m_resolver_poplabels_0, 0, NULL);
    alg_class_method(k_resolver, "FindLabel", m_resolver_findlabel_1_string, 1, t_resolver_findlabel_1_string);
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
    alg_class_method(k_resolver, "Define", m_resolver_define_1_token, 1, t_resolver_define_1_token);
    alg_class_method(k_resolver, "ResolveLocal", m_resolver_resolvelocal_2_expr_token, 2, t_resolver_resolvelocal_2_expr_token);
    int32_t rh_609 = alg_hold_top;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
    alg_hold_top = rh_609;
}
