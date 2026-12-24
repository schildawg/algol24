/* Generated from Algol-24.  Do not edit. */
#include "Interpreter.h"
#include "Console.h"
#include "TestReport.h"
#include "Environment.h"
#include "Expr.h"
#include "ObjBuffer.h"
#include "ObjCoroutine.h"
#include "ObjClass.h"
#include "ObjCollection.h"
#include "ObjEnum.h"
#include "ObjFile.h"
#include "ObjFunction.h"
#include "ObjInstance.h"
#include "Parser.h"
#include "Resolver.h"
#include "Scanner.h"
#include "Stmt.h"
#include "Token.h"
#include "TokenType.h"

static ALG_PER_CARRIER Value or_slots[86];

Value f_setprogramarguments(Value *cells, Value *args, int32_t count);
Value f_suppressoutput(Value *cells, Value *args, int32_t count);
Value f_rendered(Value *cells, Value *args, int32_t count);
Value f_hostsequence(Value *cells, Value *args, int32_t count);
Value f_stringify(Value *cells, Value *args, int32_t count);
Value f_parsednumber(Value *cells, Value *args, int32_t count);
Value f_labelat(Value *cells, Value *args, int32_t count);
Value f_names(Value *cells, Value *args, int32_t count);
Value f_uncaughttext(Value *cells, Value *args, int32_t count);
Value v_programarguments;
bool d_programarguments;
Value fn_setprogramarguments;
static const char *t_f_setprogramarguments[] = { "Arguments : List" };
Value v_outputsuppressed;
bool d_outputsuppressed;
Value fn_suppressoutput;
static const char *t_f_suppressoutput[] = { "Suppress : Boolean" };
Value fn_rendered;
static const char *t_f_rendered[] = { "TheInterpreter : Any", "Arguments : List" };
Value fn_hostsequence;
static const char *t_f_hostsequence[] = { "Value : Any" };
Value fn_stringify;
static const char *t_f_stringify[] = { "TheInterpreter : Any", "Value : Any" };
Value v_typeVvalues;
bool d_typeVvalues;
Value v_interpVsiteVfile;
bool d_interpVsiteVfile;
Value v_interpVsiteVline;
bool d_interpVsiteVline;
Value k_native;
static const char *t_native_init_2_string_integer[] = { "Name : String", "TheArity : Integer" };
static const char *t_native_call_2[] = { "TheInterpreter : Any", "Arguments : Any" };
Value fn_parsednumber;
static const char *t_f_parsednumber[] = { "Text : String" };
Value k_chainstop;
Value v_chainVstopped;
bool d_chainVstopped;
Value k_interpreter;
static const char *t_f_pass_in_m_interpreter_visitforinstmt_1_forinstmt[] = { "Element : Any" };
static const char *t_interpreter_hoist_1_list[] = { "Statements : List" };
static const char *t_interpreter_hoistedclass_1_string[] = { "Name : String" };
static const char *t_interpreter_interpret_1_list[] = { "Statements : List" };
static const char *t_interpreter_hoisttests_11_list_list_map_boolean_environment_map_string_list_map_set_boolean[] = { "Statements : List", "Tests : List", "ByName : Map", "Define : Boolean", "Scope : Environment", "DeclaredIn : Map", "File : String", "Files : List", "ByFile : Map", "Hoisted : Set", "Collect : Boolean" };
static const char *t_interpreter_runtests_2_list_string[] = { "Statements : List", "FileName : String" };
static const char *t_interpreter_visitliteral_1_literalexpr[] = { "TheExpr : LiteralExpr" };
static const char *t_interpreter_visitlogical_1_logicalexpr[] = { "TheExpr : LogicalExpr" };
static const char *t_interpreter_visitgrouping_1_groupingexpr[] = { "TheExpr : GroupingExpr" };
static const char *t_interpreter_visitguard_1_guardexpr[] = { "TheExpr : GuardExpr" };
static const char *t_interpreter_visitchain_1_chainexpr[] = { "TheExpr : ChainExpr" };
static const char *t_interpreter_visitunary_1_unaryexpr[] = { "TheExpr : UnaryExpr" };
static const char *t_interpreter_visitcollectionexpr_1_collectionexpr[] = { "TheExpr : CollectionExpr" };
static const char *t_interpreter_visitsubscriptexpr_1_subscriptexpr[] = { "TheExpr : SubscriptExpr" };
static const char *t_interpreter_visitsetsubscriptexpr_1_setsubscriptexpr[] = { "TheExpr : SetSubscriptExpr" };
static const char *t_interpreter_istext_1[] = { "Obj : Any" };
static const char *t_interpreter_insubrange_2_string[] = { "Value : Any", "TheName : String" };
static const char *t_interpreter_satisfiestype_2_string[] = { "Value : Any", "TheName : String" };
static const char *t_interpreter_visitisexpr_1_isexpr[] = { "TheExpr : IsExpr" };
static const char *t_interpreter_visitvariableexpr_1_variableexpr[] = { "TheExpr : VariableExpr" };
static const char *t_interpreter_receiverfield_1_token[] = { "Name : Token" };
static const char *t_interpreter_receivermember_1_token[] = { "Name : Token" };
static const char *t_interpreter_thisfield_2_token_string[] = { "Name : Token", "Original : String" };
static const char *t_interpreter_setthisfield_3_token_string[] = { "Name : Token", "Value : Any", "Original : String" };
static const char *t_interpreter_setreceiverfield_2_token[] = { "Name : Token", "Value : Any" };
static const char *t_interpreter_lookupvariable_2_token_expr[] = { "Name : Token", "TheExpr : Expr" };
static const char *t_interpreter_shown_1[] = { "Value : Any" };
static const char *t_interpreter_suggestunit_2_token_string[] = { "Name : Token", "Message : String" };
static const char *t_interpreter_integerdivide_2[] = { "Left : Any", "Right : Any" };
static const char *t_interpreter_remainder_2[] = { "Left : Any", "Right : Any" };
static const char *t_interpreter_bitwise_1[] = { "Op : Any" };
static const char *t_interpreter_arithmetic_1[] = { "Op : Any" };
static const char *t_interpreter_orders_1[] = { "Op : Any" };
static const char *t_interpreter_visitbinary_1_binaryexpr[] = { "TheExpr : BinaryExpr" };
static const char *t_interpreter_arranged_3_list_list[] = { "Callee : Any", "Arguments : List", "Names : List" };
static const char *t_interpreter_visitcall_1_callexpr[] = { "TheExpr : CallExpr" };
static const char *t_interpreter_assignqualified_3_string_token[] = { "Unit : String", "Name : Token", "Value : Any" };
static const char *t_interpreter_qualified_2_string_token[] = { "Unit : String", "Name : Token" };
static const char *t_interpreter_responds_2_token[] = { "Obj : Any", "Name : Token" };
static const char *t_interpreter_extensionnamed_1_getexpr[] = { "TheExpr : GetExpr" };
static const char *t_interpreter_visitgetexpr_1_getexpr[] = { "TheExpr : GetExpr" };
static const char *t_interpreter_visitsetexpr_1_setexpr[] = { "TheExpr : SetExpr" };
static const char *t_interpreter_visitsuperexpr_1_superexpr[] = { "TheExpr : SuperExpr" };
static const char *t_interpreter_visitthisexpr_1_thisexpr[] = { "TheExpr : ThisExpr" };
static const char *t_interpreter_classnameof_1[] = { "Obj : Any" };
static const char *t_interpreter_istruthy_1[] = { "Obj : Any" };
static const char *t_interpreter_isequal_2[] = { "A : Any", "B : Any" };
static const char *t_interpreter_widen_2_string[] = { "Value : Any", "Declared : String" };
static const char *t_interpreter_evaluate_1_expr[] = { "TheExpr : Expr" };
static const char *t_interpreter_execute_1_stmt[] = { "TheStmt : Stmt" };
static const char *t_interpreter_resolve_2_expr_integer[] = { "TheExpr : Expr", "Depth : Integer" };
static const char *t_interpreter_executeblock_2_list_environment[] = { "Statements : List", "NewEnv : Environment" };
static const char *t_interpreter_visitblockstmt_1_blockstmt[] = { "TheStmt : BlockStmt" };
static const char *t_interpreter_visitclassstmt_1_classstmt[] = { "TheStmt : ClassStmt" };
static const char *t_interpreter_visitobjectstmt_1_objectstmt[] = { "TheStmt : ObjectStmt" };
static const char *t_interpreter_visitsubrangestmt_1_subrangestmt[] = { "TheStmt : SubrangeStmt" };
static const char *t_interpreter_visitenumstmt_1_enumstmt[] = { "TheStmt : EnumStmt" };
static const char *t_interpreter_visitexpressionstmt_1_expressionstmt[] = { "Stmt : ExpressionStmt" };
static const char *t_interpreter_visitfunctionstmt_1_functionstmt[] = { "TheStmt : FunctionStmt" };
static const char *t_interpreter_visitifstmt_1_ifstmt[] = { "Stmt : IfStmt" };
static const char *t_interpreter_visitwhilestmt_1_whilestmt[] = { "Stmt : WhileStmt" };
static const char *t_interpreter_contains_2[] = { "Collection : Any", "Value : Any" };
static const char *t_interpreter_iscallable_1[] = { "Value : Any" };
static const char *t_interpreter_switched_1_list[] = { "Saved : List" };
static const char *t_interpreter_gives_1_list[] = { "Arguments : List" };
static const char *t_interpreter_across_2_string[] = { "Handle : Any", "Named : String" };
static const char *t_interpreter_elementsof_2_token[] = { "Where : Token", "Target : Any" };
static const char *t_interpreter_walkslazily_1[] = { "Target : Any" };
static const char *t_interpreter_advanced_1[] = { "Target : Any" };
static const char *t_interpreter_currentof_1[] = { "Target : Any" };
static const char *t_interpreter_visitforinstmt_1_forinstmt[] = { "TheStmt : ForInStmt" };
static const char *t_interpreter_visitbreakstmt_1_breakstmt[] = { "TheStmt : BreakStmt" };
static const char *t_interpreter_visitcontinuestmt_1_continuestmt[] = { "TheStmt : ContinueStmt" };
static const char *t_interpreter_visitlabelstmt_1_labelstmt[] = { "TheStmt : LabelStmt" };
static const char *t_interpreter_visitgotostmt_1_gotostmt[] = { "TheStmt : GotoStmt" };
static const char *t_interpreter_visitmodulestmt_1_modulestmt[] = { "TheStmt : ModuleStmt" };
static const char *t_interpreter_visitraisestmt_1_raisestmt[] = { "TheStmt : RaiseStmt" };
static const char *t_interpreter_findhandler_2_map[] = { "Handlers : Map", "Value : Any" };
static const char *t_interpreter_handle_3_trystmt[] = { "TheStmt : TryStmt", "Value : Any", "Original : Any" };
static const char *t_interpreter_visittrystmt_1_trystmt[] = { "TheStmt : TryStmt" };
static const char *t_interpreter_visitreturnstmt_1_returnstmt[] = { "Stmt : ReturnStmt" };
static const char *t_interpreter_visitvarstmt_1_varstmt[] = { "Stmt : VarStmt" };
static const char *t_interpreter_visitvargroupstmt_1_vargroupstmt[] = { "TheStmt : VarGroupStmt" };
static const char *t_interpreter_visitassignexpr_1_assignexpr[] = { "Expr : AssignExpr" };
Value k_broke;
static const char *t_broke_init_1_string[] = { "Label : String" };
Value k_continued;
static const char *t_continued_init_1_string[] = { "Label : String" };
Value k_jumped;
static const char *t_jumped_init_1_string[] = { "Label : String" };
Value fn_labelat;
static const char *t_f_labelat[] = { "Statements : List", "Named : String" };
Value fn_names;
static const char *t_f_names[] = { "Wanted : String", "Loop : String" };
Value fn_uncaughttext;
static const char *t_f_uncaughttext[] = { "Value : Any" };
Value k_raised;
static const char *t_raised_init_1[] = { "Value : Any" };
Value k_return;
static const char *t_return_init_1[] = { "Value : Any" };

Value f_setprogramarguments(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_arguments = alg_param_of(args[0], "List", "SetProgramArguments");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_871 = alg_hold_top;
    (void)((alg_declared(d_programarguments, "ProgramArguments"), (v_programarguments = v_arguments)));
    alg_hold_top = rh_871;
    Value ret_0 = alg_nil();
    alg_root_top = rt_base;
    return ret_0;
}

Value f_suppressoutput(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_suppress = alg_param_of(args[0], "Boolean", "SuppressOutput");
    (void)v_suppress;
    alg_root(&v_suppress, 1);
    int32_t rh_872 = alg_hold_top;
    (void)((alg_declared(d_outputsuppressed, "OutputSuppressed"), (v_outputsuppressed = v_suppress)));
    alg_hold_top = rh_872;
    Value ret_1 = alg_nil();
    alg_root_top = rt_base;
    return ret_1;
}

Value f_rendered(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 2);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_theinterpreter = args[0];
    (void)v_theinterpreter;
    alg_root(&v_theinterpreter, 1);
    Value v_arguments = alg_param_of(args[1], "List", "Rendered");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_873 = alg_hold_top;
    Value v_line = alg_nil();
    (void)v_line;
    alg_root(&v_line, 1);
    alg_hold_top = rh_873;
    (void)((v_line = alg_literal("")));
    alg_hold_top = rh_873;
    {
        int32_t rt_874 = alg_root_top;
        Value loop_2 = alg_iterable(v_arguments);
        (void)loop_2;
        alg_root(&loop_2, 1);
        for (int32_t at_2 = 0; alg_iterable_more(loop_2, at_2); at_2++) {
            alg_safe_point();
            int32_t rt_875 = alg_root_top;
            Value v_argument = alg_iterable_at(loop_2, at_2);
            (void)v_argument;
            alg_root(&v_argument, 1);
            (void)((v_line = alg_hold((q_0 = alg_hold(v_line), alg_add(q_0, alg_hold(f_stringify(NULL, (Value[]){v_theinterpreter, v_argument}, 2)))))));
            alg_root_top = rt_875;
        }
        alg_root_top = rt_874;
    }
    alg_hold_top = rh_873;
    Value ret_3 = v_line;
    alg_root_top = rt_base;
    return ret_3;
    alg_hold_top = rh_873;
    Value ret_4 = alg_nil();
    alg_root_top = rt_base;
    return ret_4;
}

Value f_hostsequence(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_876 = alg_hold_top;
    if (alg_truthy(alg_is_class(v_value, k_objcollection))) {
        Value ret_5 = alg_hold(alg_property(v_value, "Items"));
        alg_root_top = rt_base;
        return ret_5;
    }
    alg_hold_top = rh_876;
    Value ret_6 = v_value;
    alg_root_top = rt_base;
    return ret_6;
    alg_hold_top = rh_876;
    Value ret_7 = alg_nil();
    alg_root_top = rt_base;
    return ret_7;
}

Value f_stringify(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7;
    alg_arity(count, 2);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_theinterpreter = args[0];
    (void)v_theinterpreter;
    alg_root(&v_theinterpreter, 1);
    Value v_value = args[1];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_877 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_value, alg_nil())))) {
        Value ret_8 = alg_literal("nil");
        alg_root_top = rt_base;
        return ret_8;
    }
    alg_hold_top = rh_877;
    if (alg_truthy(alg_is_class(v_value, k_objinstance))) {
        {
            int32_t rt_878 = alg_root_top;
            int32_t rh_879 = alg_hold_top;
            Value v_method = alg_hold(alg_invoke(alg_hold(alg_property(v_value, "Klass")), "MethodOfArity", (Value[]){alg_literal("tostring"), alg_int(0)}, 2));
            (void)v_method;
            alg_root(&v_method, 1);
            alg_hold_top = rh_879;
            if (alg_truthy(alg_hold(alg_not_equal(v_method, alg_nil())))) {
                Value ret_9 = alg_hold((q_2 = alg_hold(v_theinterpreter), f_stringify(NULL, (Value[]){q_2, alg_hold((q_0 = alg_hold(alg_invoke(v_method, "Bind", (Value[]){v_value}, 1)), q_1 = alg_hold(v_theinterpreter), alg_invoke(q_0, "Call", (Value[]){q_1, alg_hold(alg_list())}, 2)))}, 2)));
                alg_root_top = rt_base;
                return ret_9;
            }
            alg_hold_top = rh_879;
            alg_root_top = rt_878;
        }
    }
    alg_hold_top = rh_877;
    if (alg_truthy(alg_is_class(v_value, k_objcollection))) {
        {
            int32_t rt_880 = alg_root_top;
            int32_t rh_881 = alg_hold_top;
            Value v_result = alg_char_value(91);
            (void)v_result;
            alg_root(&v_result, 1);
            alg_hold_top = rh_881;
            Value v_first = alg_bool(true);
            (void)v_first;
            alg_root(&v_first, 1);
            alg_hold_top = rh_881;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_value, "Kind")), alg_literal("Map"))))) {
                {
                    int32_t rt_882 = alg_root_top;
                    Value loop_10 = alg_iterable(alg_hold(alg_invoke(alg_hold(alg_property(v_value, "Pairs")), "Keys", NULL, 0)));
                    (void)loop_10;
                    alg_root(&loop_10, 1);
                    for (int32_t at_10 = 0; alg_iterable_more(loop_10, at_10); at_10++) {
                        alg_safe_point();
                        int32_t rt_883 = alg_root_top;
                        Value v_key = alg_iterable_at(loop_10, at_10);
                        (void)v_key;
                        alg_root(&v_key, 1);
                        {
                            int32_t rh_884 = alg_hold_top;
                            if (alg_truthy(alg_hold(alg_not(v_first)))) {
                                (void)((v_result = alg_hold(alg_add(v_result, alg_literal(", ")))));
                            }
                            alg_hold_top = rh_884;
                            (void)((v_first = alg_bool(false)));
                            alg_hold_top = rh_884;
                            (void)((v_result = alg_hold((q_6 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(v_result), alg_add(q_3, alg_hold(f_stringify(NULL, (Value[]){v_theinterpreter, v_key}, 2))))), alg_char_value(58))), alg_add(q_6, alg_hold((q_5 = alg_hold(v_theinterpreter), f_stringify(NULL, (Value[]){q_5, alg_hold((q_4 = alg_hold(alg_property(v_value, "Pairs")), alg_invoke(q_4, "Get", (Value[]){v_key}, 1)))}, 2))))))));
                            alg_hold_top = rh_884;
                        }
                        alg_root_top = rt_883;
                    }
                    alg_root_top = rt_882;
                }
            } else {
                {
                    int32_t rt_885 = alg_root_top;
                    Value loop_11 = alg_iterable(alg_hold(alg_property(v_value, "Items")));
                    (void)loop_11;
                    alg_root(&loop_11, 1);
                    for (int32_t at_11 = 0; alg_iterable_more(loop_11, at_11); at_11++) {
                        alg_safe_point();
                        int32_t rt_886 = alg_root_top;
                        Value v_element = alg_iterable_at(loop_11, at_11);
                        (void)v_element;
                        alg_root(&v_element, 1);
                        {
                            int32_t rh_887 = alg_hold_top;
                            if (alg_truthy(alg_hold(alg_not(v_first)))) {
                                (void)((v_result = alg_hold(alg_add(v_result, alg_literal(", ")))));
                            }
                            alg_hold_top = rh_887;
                            (void)((v_first = alg_bool(false)));
                            alg_hold_top = rh_887;
                            (void)((v_result = alg_hold((q_7 = alg_hold(v_result), alg_add(q_7, alg_hold(f_stringify(NULL, (Value[]){v_theinterpreter, v_element}, 2)))))));
                            alg_hold_top = rh_887;
                        }
                        alg_root_top = rt_886;
                    }
                    alg_root_top = rt_885;
                }
            }
            alg_hold_top = rh_881;
            Value ret_12 = alg_hold(alg_add(v_result, alg_char_value(93)));
            alg_root_top = rt_base;
            return ret_12;
            alg_hold_top = rh_881;
            alg_root_top = rt_880;
        }
    }
    alg_hold_top = rh_877;
    Value ret_13 = alg_hold(alg_str(v_value));
    alg_root_top = rt_base;
    return ret_13;
    alg_hold_top = rh_877;
    Value ret_14 = alg_nil();
    alg_root_top = rt_base;
    return ret_14;
}

static Value i_native(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Name", alg_nil());
    alg_set_property(v_this, "TheArity", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_native_init_2_string_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_thearity = alg_widen(args[1], "Integer");
    (void)v_thearity;
    alg_root(&v_thearity, 1);
    int32_t rh_888 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_888;
    (void)(alg_hold(alg_set_property(v_this, "TheArity", v_thearity)));
    alg_hold_top = rh_888;
    Value ret_15 = alg_nil();
    alg_root_top = rt_base;
    return ret_15;
}

static Value m_native_arity_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_889 = alg_hold_top;
    Value ret_16 = alg_property(v_this, "TheArity");
    alg_root_top = rt_base;
    return ret_16;
    alg_hold_top = rh_889;
    Value ret_17 = alg_nil();
    alg_root_top = rt_base;
    return ret_17;
}

static Value m_native_tostring_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_890 = alg_hold_top;
    Value ret_18 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("<fn "), alg_property(v_this, "Name"))), alg_char_value(62)));
    alg_root_top = rt_base;
    return ret_18;
    alg_hold_top = rh_890;
    Value ret_19 = alg_nil();
    alg_root_top = rt_base;
    return ret_19;
}

static Value m_native_call_2(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30, q_31, q_32, q_33, q_34, q_35, q_36, q_37, q_38, q_39, q_40, q_41, q_42, q_43, q_44, q_45, q_46, q_47, q_48, q_49, q_50, q_51, q_52, q_53, q_54, q_55, q_56;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theinterpreter = args[0];
    (void)v_theinterpreter;
    alg_root(&v_theinterpreter, 1);
    Value v_arguments = args[1];
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_891 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("clock"))))) {
        Value ret_20 = alg_hold(alg_clock());
        alg_root_top = rt_base;
        return ret_20;
    } else {
        if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Collect"))))) {
            Value ret_21 = alg_hold(alg_collected());
            alg_root_top = rt_base;
            return ret_21;
        } else {
            if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Handoff"))))) {
                Value ret_22 = alg_hold(alg_handoff(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))));
                alg_root_top = rt_base;
                return ret_22;
            } else {
                if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Fields"))))) {
                    {
                        int32_t rt_892 = alg_root_top;
                        int32_t rh_893 = alg_hold_top;
                        Value v_shaped = alg_hold(alg_new(k_objcollection, (Value[]){alg_literal("Map")}, 1));
                        (void)v_shaped;
                        alg_root(&v_shaped, 1);
                        alg_hold_top = rh_893;
                        if (alg_truthy(alg_is_class(alg_hold(alg_subscript_get(v_arguments, alg_int(0))), k_objinstance))) {
                            (void)(alg_hold((q_0 = alg_hold(alg_property((alg_hold(alg_cast_class(alg_subscript_get(v_arguments, alg_int(0)), k_objinstance, "ObjInstance"))), "Klass")), alg_invoke(q_0, "FieldsInto", (Value[]){alg_hold(alg_property(v_shaped, "Pairs"))}, 1))));
                        } else {
                            if (alg_truthy(alg_is_class(alg_hold(alg_subscript_get(v_arguments, alg_int(0))), k_objclass))) {
                                (void)(alg_hold((q_1 = alg_hold((alg_hold(alg_cast_class(alg_subscript_get(v_arguments, alg_int(0)), k_objclass, "ObjClass")))), alg_invoke(q_1, "FieldsInto", (Value[]){alg_hold(alg_property(v_shaped, "Pairs"))}, 1))));
                            }
                        }
                        alg_hold_top = rh_893;
                        Value ret_23 = v_shaped;
                        alg_root_top = rt_base;
                        return ret_23;
                        alg_hold_top = rh_893;
                        alg_root_top = rt_892;
                    }
                } else {
                    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("TypeOf"))))) {
                        {
                            int32_t rt_894 = alg_root_top;
                            int32_t rh_895 = alg_hold_top;
                            Value v_asked = alg_hold(alg_subscript_get(v_arguments, alg_int(0)));
                            (void)v_asked;
                            alg_root(&v_asked, 1);
                            alg_hold_top = rh_895;
                            if (alg_truthy(alg_hold(alg_equal(v_asked, alg_nil())))) {
                                Value ret_24 = alg_nil();
                                alg_root_top = rt_base;
                                return ret_24;
                            }
                            alg_hold_top = rh_895;
                            if (alg_truthy(alg_is_class(v_asked, k_objclass))) {
                                Value ret_25 = v_asked;
                                alg_root_top = rt_base;
                                return ret_25;
                            }
                            alg_hold_top = rh_895;
                            if (alg_truthy(alg_is_class(v_asked, k_objinstance))) {
                                Value ret_26 = alg_hold(alg_property((alg_cast_class(v_asked, k_objinstance, "ObjInstance")), "Klass"));
                                alg_root_top = rt_base;
                                return ret_26;
                            }
                            alg_hold_top = rh_895;
                            Value v_named = alg_hold(f_typenameof(NULL, (Value[]){v_asked}, 1));
                            (void)v_named;
                            alg_root(&v_named, 1);
                            alg_hold_top = rh_895;
                            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke((alg_declared(d_typeVvalues, "TYPE_VALUES"), v_typeVvalues), "Contains", (Value[]){v_named}, 1)))))) {
                                {
                                    int32_t rt_896 = alg_root_top;
                                    int32_t rh_897 = alg_hold_top;
                                    Value v_made = alg_hold((q_2 = alg_hold(v_named), q_3 = alg_hold(alg_map()), alg_new(k_objclass, (Value[]){q_2, alg_nil(), q_3, alg_hold(alg_list())}, 4)));
                                    (void)v_made;
                                    alg_root(&v_made, 1);
                                    alg_hold_top = rh_897;
                                    (void)(alg_hold(alg_set_property(v_made, "IsType", alg_bool(true))));
                                    alg_hold_top = rh_897;
                                    (void)(alg_hold(alg_invoke((alg_declared(d_typeVvalues, "TYPE_VALUES"), v_typeVvalues), "Put", (Value[]){v_named, v_made}, 2)));
                                    alg_hold_top = rh_897;
                                    alg_root_top = rt_896;
                                }
                            }
                            alg_hold_top = rh_895;
                            Value ret_27 = alg_hold(alg_invoke((alg_declared(d_typeVvalues, "TYPE_VALUES"), v_typeVvalues), "Get", (Value[]){v_named}, 1));
                            alg_root_top = rt_base;
                            return ret_27;
                            alg_hold_top = rh_895;
                            alg_root_top = rt_894;
                        }
                    } else {
                        if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Member"))))) {
                            {
                                int32_t rt_898 = alg_root_top;
                                int32_t rh_899 = alg_hold_top;
                                Value v_on = alg_hold(alg_subscript_get(v_arguments, alg_int(0)));
                                (void)v_on;
                                alg_root(&v_on, 1);
                                alg_hold_top = rh_899;
                                Value v_asking = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(1)))))}, 1));
                                (void)v_asking;
                                alg_root(&v_asking, 1);
                                alg_hold_top = rh_899;
                                if (alg_truthy(alg_is_class(v_on, k_objinstance))) {
                                    {
                                        int32_t rt_900 = alg_root_top;
                                        int32_t rh_901 = alg_hold_top;
                                        Value v_it = alg_cast_class(v_on, k_objinstance, "ObjInstance");
                                        (void)v_it;
                                        alg_root(&v_it, 1);
                                        alg_hold_top = rh_901;
                                        if (alg_truthy(alg_hold((q_4 = alg_hold(v_asking), alg_equal(q_4, alg_hold(f_foldcase(NULL, (Value[]){alg_literal("ClassName")}, 1))))))) {
                                            Value ret_28 = alg_hold(alg_property(alg_hold(alg_property(v_it, "Klass")), "Name"));
                                            alg_root_top = rt_base;
                                            return ret_28;
                                        }
                                        alg_hold_top = rh_901;
                                        Value v_computed = alg_hold((q_5 = alg_hold(alg_property(v_it, "Klass")), alg_invoke(q_5, "MethodOfArity", (Value[]){v_asking, alg_int(0)}, 2)));
                                        (void)v_computed;
                                        alg_root(&v_computed, 1);
                                        alg_hold_top = rh_901;
                                        if (alg_truthy(alg_hold((or_slots[1] = alg_hold((or_slots[0] = alg_hold(alg_not_equal(v_computed, alg_nil())), !alg_truthy(or_slots[0]) ? or_slots[0] : alg_hold(alg_property(alg_hold(alg_property(v_computed, "Declaration")), "IsProperty")))), !alg_truthy(or_slots[1]) ? or_slots[1] : alg_hold(alg_not(alg_hold((q_6 = alg_hold(alg_property(v_it, "Fields")), alg_invoke(q_6, "Contains", (Value[]){v_asking}, 1))))))))) {
                                            Value ret_29 = alg_hold((q_7 = alg_hold(alg_invoke(v_computed, "Bind", (Value[]){v_it}, 1)), q_8 = alg_hold(v_theinterpreter), alg_invoke(q_7, "Call", (Value[]){q_8, alg_hold(alg_list())}, 2)));
                                            alg_root_top = rt_base;
                                            return ret_29;
                                        }
                                        alg_hold_top = rh_901;
                                        if (alg_truthy(alg_hold((q_9 = alg_hold(alg_property(v_it, "Fields")), alg_invoke(q_9, "Contains", (Value[]){v_asking}, 1))))) {
                                            Value ret_30 = alg_hold((q_10 = alg_hold(alg_property(v_it, "Fields")), alg_invoke(q_10, "Get", (Value[]){v_asking}, 1)));
                                            alg_root_top = rt_base;
                                            return ret_30;
                                        }
                                        alg_hold_top = rh_901;
                                        Value v_bound = alg_hold((q_11 = alg_hold(alg_property(v_it, "Klass")), alg_invoke(q_11, "FindMethod", (Value[]){v_asking}, 1)));
                                        (void)v_bound;
                                        alg_root(&v_bound, 1);
                                        alg_hold_top = rh_901;
                                        if (alg_truthy(alg_hold(alg_not_equal(v_bound, alg_nil())))) {
                                            Value ret_31 = alg_hold(alg_invoke(v_bound, "Bind", (Value[]){v_it}, 1));
                                            alg_root_top = rt_base;
                                            return ret_31;
                                        }
                                        alg_hold_top = rh_901;
                                        alg_root_top = rt_900;
                                    }
                                }
                                alg_hold_top = rh_899;
                                alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined property '"), alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(1))))))), alg_literal("'."))));
                                alg_hold_top = rh_899;
                                alg_root_top = rt_898;
                            }
                        } else {
                            if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Invoke"))))) {
                                {
                                    int32_t rt_902 = alg_root_top;
                                    int32_t rh_903 = alg_hold_top;
                                    Value v_onto = alg_hold(alg_subscript_get(v_arguments, alg_int(0)));
                                    (void)v_onto;
                                    alg_root(&v_onto, 1);
                                    alg_hold_top = rh_903;
                                    Value v_called = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(1)))))}, 1));
                                    (void)v_called;
                                    alg_root(&v_called, 1);
                                    alg_hold_top = rh_903;
                                    if (alg_truthy(alg_hold(alg_not((alg_is_class(alg_hold(alg_subscript_get(v_arguments, alg_int(2))), k_objcollection)))))) {
                                        alg_raise(alg_literal("Invoke expects a List of arguments."));
                                    }
                                    alg_hold_top = rh_903;
                                    Value v_given = alg_hold(alg_property((alg_hold(alg_cast_class(alg_subscript_get(v_arguments, alg_int(2)), k_objcollection, "ObjCollection"))), "Items"));
                                    (void)v_given;
                                    alg_root(&v_given, 1);
                                    alg_hold_top = rh_903;
                                    if (alg_truthy(alg_is_class(v_onto, k_objinstance))) {
                                        {
                                            int32_t rt_904 = alg_root_top;
                                            int32_t rh_905 = alg_hold_top;
                                            Value v_that = alg_cast_class(v_onto, k_objinstance, "ObjInstance");
                                            (void)v_that;
                                            alg_root(&v_that, 1);
                                            alg_hold_top = rh_905;
                                            Value v_maybe = alg_hold((q_12 = alg_hold(alg_property(v_that, "Klass")), alg_invoke(q_12, "MethodOfArity", (Value[]){v_called, alg_int(0)}, 2)));
                                            (void)v_maybe;
                                            alg_root(&v_maybe, 1);
                                            alg_hold_top = rh_905;
                                            if (alg_truthy(alg_hold((or_slots[2] = alg_hold(alg_not_equal(v_maybe, alg_nil())), !alg_truthy(or_slots[2]) ? or_slots[2] : alg_hold(alg_property(alg_hold(alg_property(v_maybe, "Declaration")), "IsProperty")))))) {
                                                alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(1))))))), alg_literal("' is a property; read it rather than calling it."))));
                                            }
                                            alg_hold_top = rh_905;
                                            Value v_chosen = alg_hold((q_13 = alg_hold(alg_property(v_that, "Klass")), q_14 = alg_hold(v_called), alg_invoke(q_13, "FindOverload", (Value[]){q_14, v_given}, 2)));
                                            (void)v_chosen;
                                            alg_root(&v_chosen, 1);
                                            alg_hold_top = rh_905;
                                            if (alg_truthy(alg_hold(alg_equal(v_chosen, alg_nil())))) {
                                                {
                                                    int32_t rh_906 = alg_hold_top;
                                                    if (alg_truthy(alg_hold(alg_equal(alg_hold((q_15 = alg_hold(alg_property(v_that, "Klass")), alg_invoke(q_15, "FindMethod", (Value[]){v_called}, 1))), alg_nil())))) {
                                                        alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined property '"), alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(1))))))), alg_literal("'."))));
                                                    }
                                                    alg_hold_top = rh_906;
                                                    alg_raise(alg_hold((q_17 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_that, "Klass")), "Name")))), q_18 = alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(1))))), q_19 = alg_hold((q_16 = alg_hold(alg_property(v_that, "Klass")), alg_invoke(q_16, "CandidatesOf", (Value[]){v_called}, 1))), f_nomatch(NULL, (Value[]){q_17, q_18, q_19, alg_hold(alg_property(v_given, "Length"))}, 4))));
                                                    alg_hold_top = rh_906;
                                                }
                                            }
                                            alg_hold_top = rh_905;
                                            Value ret_32 = alg_hold((q_20 = alg_hold(alg_invoke(v_chosen, "Bind", (Value[]){v_that}, 1)), q_21 = alg_hold(v_theinterpreter), alg_invoke(q_20, "Call", (Value[]){q_21, v_given}, 2)));
                                            alg_root_top = rt_base;
                                            return ret_32;
                                            alg_hold_top = rh_905;
                                            alg_root_top = rt_904;
                                        }
                                    }
                                    alg_hold_top = rh_903;
                                    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined property '"), alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(1))))))), alg_literal("'."))));
                                    alg_hold_top = rh_903;
                                    alg_root_top = rt_902;
                                }
                            } else {
                                if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("New"))))) {
                                    {
                                        int32_t rh_907 = alg_hold_top;
                                        if (alg_truthy(alg_hold(alg_not((alg_is_class(alg_hold(alg_subscript_get(v_arguments, alg_int(1))), k_objcollection)))))) {
                                            alg_raise(alg_literal("New expects a List of arguments."));
                                        }
                                        alg_hold_top = rh_907;
                                        if (alg_truthy(alg_hold(alg_not((alg_is_class(alg_hold(alg_subscript_get(v_arguments, alg_int(0))), k_objclass)))))) {
                                            alg_raise(alg_literal("Can only construct a class."));
                                        }
                                        alg_hold_top = rh_907;
                                        Value ret_33 = alg_hold((q_22 = alg_hold((alg_hold(alg_cast_class(alg_subscript_get(v_arguments, alg_int(0)), k_objclass, "ObjClass")))), q_23 = alg_hold(v_theinterpreter), alg_invoke(q_22, "Call", (Value[]){q_23, alg_hold(alg_property((alg_hold(alg_cast_class(alg_subscript_get(v_arguments, alg_int(1)), k_objcollection, "ObjCollection"))), "Items"))}, 2)));
                                        alg_root_top = rt_base;
                                        return ret_33;
                                        alg_hold_top = rh_907;
                                    }
                                } else {
                                    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("SetMember"))))) {
                                        {
                                            int32_t rt_908 = alg_root_top;
                                            int32_t rh_909 = alg_hold_top;
                                            Value v_onto = alg_hold(alg_subscript_get(v_arguments, alg_int(0)));
                                            (void)v_onto;
                                            alg_root(&v_onto, 1);
                                            alg_hold_top = rh_909;
                                            if (alg_truthy(alg_hold(alg_not((alg_is_class(v_onto, k_objinstance)))))) {
                                                alg_raise(alg_literal("Only instances have fields."));
                                            }
                                            alg_hold_top = rh_909;
                                            Value v_that = alg_cast_class(v_onto, k_objinstance, "ObjInstance");
                                            (void)v_that;
                                            alg_root(&v_that, 1);
                                            alg_hold_top = rh_909;
                                            Value v_written = alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(1)))));
                                            (void)v_written;
                                            alg_root(&v_written, 1);
                                            alg_hold_top = rh_909;
                                            Value v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_written}, 1));
                                            (void)v_folded;
                                            alg_root(&v_folded, 1);
                                            alg_hold_top = rh_909;
                                            Value v_maybe = alg_hold((q_24 = alg_hold(alg_property(v_that, "Klass")), alg_invoke(q_24, "MethodOfArity", (Value[]){v_folded, alg_int(0)}, 2)));
                                            (void)v_maybe;
                                            alg_root(&v_maybe, 1);
                                            alg_hold_top = rh_909;
                                            if (alg_truthy(alg_hold((or_slots[3] = alg_hold(alg_not_equal(v_maybe, alg_nil())), !alg_truthy(or_slots[3]) ? or_slots[3] : alg_hold(alg_property(alg_hold(alg_property(v_maybe, "Declaration")), "IsProperty")))))) {
                                                alg_raise(alg_hold(alg_add(alg_hold((q_25 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_written)), alg_literal("' is a property of "))), alg_add(q_25, alg_hold(alg_property(alg_hold(alg_property(v_that, "Klass")), "Name"))))), alg_literal(" and cannot be assigned."))));
                                            }
                                            alg_hold_top = rh_909;
                                            if (alg_truthy(alg_hold(alg_not(alg_hold((q_26 = alg_hold(alg_property(v_that, "Fields")), alg_invoke(q_26, "Contains", (Value[]){v_folded}, 1))))))) {
                                                alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined property '"), v_written)), alg_literal("'."))));
                                            }
                                            alg_hold_top = rh_909;
                                            Value v_value = alg_hold((q_28 = alg_hold(v_theinterpreter), q_29 = alg_hold(alg_subscript_get(v_arguments, alg_int(2))), alg_invoke(q_28, "Widen", (Value[]){q_29, alg_hold((q_27 = alg_hold(alg_property(v_that, "Klass")), alg_invoke(q_27, "DeclaredTypeOf", (Value[]){v_folded}, 1)))}, 2)));
                                            (void)v_value;
                                            alg_root(&v_value, 1);
                                            alg_hold_top = rh_909;
                                            (void)(alg_hold((q_30 = alg_hold(alg_property(v_that, "Fields")), q_31 = alg_hold(v_folded), alg_invoke(q_30, "Put", (Value[]){q_31, v_value}, 2))));
                                            alg_hold_top = rh_909;
                                            Value ret_34 = v_value;
                                            alg_root_top = rt_base;
                                            return ret_34;
                                            alg_hold_top = rh_909;
                                            alg_root_top = rt_908;
                                        }
                                    } else {
                                        if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Length"))))) {
                                            {
                                                int32_t rh_910 = alg_hold_top;
                                                if (alg_truthy(alg_is_class(alg_hold(alg_subscript_get(v_arguments, alg_int(0))), k_objcollection))) {
                                                    alg_raise(alg_literal("Length expects text; use .Length for a collection."));
                                                }
                                                alg_hold_top = rh_910;
                                                Value ret_35 = alg_hold(alg_text_length(alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))))));
                                                alg_root_top = rt_base;
                                                return ret_35;
                                                alg_hold_top = rh_910;
                                            }
                                        } else {
                                            if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Copy"))))) {
                                                Value ret_36 = alg_hold((q_32 = alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(0))))), q_33 = alg_hold(alg_subscript_get(v_arguments, alg_int(1))), alg_copy(q_32, q_33, alg_hold(alg_subscript_get(v_arguments, alg_int(2))))));
                                                alg_root_top = rt_base;
                                                return ret_36;
                                            } else {
                                                if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Coroutine"))))) {
                                                    Value ret_37 = alg_hold((q_34 = alg_hold(alg_subscript_get(v_arguments, alg_int(0))), alg_new(k_objcoroutine, (Value[]){q_34, v_theinterpreter}, 2)));
                                                    alg_root_top = rt_base;
                                                    return ret_37;
                                                } else {
                                                    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Yield"))))) {
                                                        {
                                                            int32_t rh_911 = alg_hold_top;
                                                            if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(v_arguments, "Length")), alg_int(1))))) {
                                                                alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expected 0 or 1 arguments but got "), alg_hold(alg_str(alg_hold(alg_property(v_arguments, "Length")))))), alg_char_value(46))));
                                                            }
                                                            alg_hold_top = rh_911;
                                                            Value ret_38 = alg_hold(alg_invoke(v_theinterpreter, "Gives", (Value[]){v_arguments}, 1));
                                                            alg_root_top = rt_base;
                                                            return ret_38;
                                                            alg_hold_top = rh_911;
                                                        }
                                                    } else {
                                                        if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Pos"))))) {
                                                            {
                                                                int32_t rh_912 = alg_hold_top;
                                                                if (alg_truthy(alg_hold((or_slots[4] = alg_hold(alg_less(alg_hold(alg_property(v_arguments, "Length")), alg_int(2))), alg_truthy(or_slots[4]) ? or_slots[4] : alg_hold(alg_greater(alg_hold(alg_property(v_arguments, "Length")), alg_int(3))))))) {
                                                                    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expected 2 or 3 arguments but got "), alg_hold(alg_str(alg_hold(alg_property(v_arguments, "Length")))))), alg_char_value(46))));
                                                                }
                                                                alg_hold_top = rh_912;
                                                                if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(2))))) {
                                                                    Value ret_39 = alg_hold((q_35 = alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(0))))), alg_pos(q_35, alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(1))))))));
                                                                    alg_root_top = rt_base;
                                                                    return ret_39;
                                                                }
                                                                alg_hold_top = rh_912;
                                                                Value ret_40 = alg_hold((q_36 = alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(0))))), q_37 = alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(1))))), alg_pos_from(q_36, q_37, alg_hold(alg_subscript_get(v_arguments, alg_int(2))))));
                                                                alg_root_top = rt_base;
                                                                return ret_40;
                                                                alg_hold_top = rh_912;
                                                            }
                                                        } else {
                                                            if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("ToUpper"))))) {
                                                                Value ret_41 = alg_hold(alg_to_upper(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))));
                                                                alg_root_top = rt_base;
                                                                return ret_41;
                                                            } else {
                                                                if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("ToLower"))))) {
                                                                    Value ret_42 = alg_hold(alg_to_lower(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))));
                                                                    alg_root_top = rt_base;
                                                                    return ret_42;
                                                                } else {
                                                                    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Str"))))) {
                                                                        {
                                                                            int32_t rh_913 = alg_hold_top;
                                                                            if (alg_truthy(alg_hold((or_slots[5] = alg_hold(alg_less(alg_hold(alg_property(v_arguments, "Length")), alg_int(1))), alg_truthy(or_slots[5]) ? or_slots[5] : alg_hold(alg_greater(alg_hold(alg_property(v_arguments, "Length")), alg_int(3))))))) {
                                                                                alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expected 1, 2 or 3 arguments but got "), alg_hold(alg_str(alg_hold(alg_property(v_arguments, "Length")))))), alg_char_value(46))));
                                                                            }
                                                                            alg_hold_top = rh_913;
                                                                            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(1))))) {
                                                                                Value ret_43 = alg_hold((q_38 = alg_hold(v_theinterpreter), f_stringify(NULL, (Value[]){q_38, alg_hold(alg_subscript_get(v_arguments, alg_int(0)))}, 2)));
                                                                                alg_root_top = rt_base;
                                                                                return ret_43;
                                                                            }
                                                                            alg_hold_top = rh_913;
                                                                            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(2))))) {
                                                                                Value ret_44 = alg_hold((q_39 = alg_hold(alg_subscript_get(v_arguments, alg_int(0))), alg_str_fixed(q_39, alg_hold(alg_subscript_get(v_arguments, alg_int(1))))));
                                                                                alg_root_top = rt_base;
                                                                                return ret_44;
                                                                            }
                                                                            alg_hold_top = rh_913;
                                                                            Value ret_45 = alg_hold((q_40 = alg_hold(alg_subscript_get(v_arguments, alg_int(0))), q_41 = alg_hold(alg_subscript_get(v_arguments, alg_int(1))), alg_str_padded(q_40, q_41, alg_hold(alg_subscript_get(v_arguments, alg_int(2))))));
                                                                            alg_root_top = rt_base;
                                                                            return ret_45;
                                                                            alg_hold_top = rh_913;
                                                                        }
                                                                    } else {
                                                                        if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Array"))))) {
                                                                            {
                                                                                int32_t rt_914 = alg_root_top;
                                                                                int32_t rh_915 = alg_hold_top;
                                                                                Value v_thearray = alg_hold(alg_new(k_objcollection, (Value[]){alg_literal("Array")}, 1));
                                                                                (void)v_thearray;
                                                                                alg_root(&v_thearray, 1);
                                                                                alg_hold_top = rh_915;
                                                                                (void)(alg_hold((q_42 = alg_hold(v_thearray), alg_invoke(q_42, "Allocate", (Value[]){alg_hold(alg_subscript_get(v_arguments, alg_int(0)))}, 1))));
                                                                                alg_hold_top = rh_915;
                                                                                Value ret_46 = v_thearray;
                                                                                alg_root_top = rt_base;
                                                                                return ret_46;
                                                                                alg_hold_top = rh_915;
                                                                                alg_root_top = rt_914;
                                                                            }
                                                                        } else {
                                                                            if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("List"))))) {
                                                                                Value ret_47 = alg_hold(alg_new(k_objcollection, (Value[]){alg_literal("List")}, 1));
                                                                                alg_root_top = rt_base;
                                                                                return ret_47;
                                                                            } else {
                                                                                if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Map"))))) {
                                                                                    Value ret_48 = alg_hold(alg_new(k_objcollection, (Value[]){alg_literal("Map")}, 1));
                                                                                    alg_root_top = rt_base;
                                                                                    return ret_48;
                                                                                } else {
                                                                                    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Stack"))))) {
                                                                                        Value ret_49 = alg_hold(alg_new(k_objcollection, (Value[]){alg_literal("Stack")}, 1));
                                                                                        alg_root_top = rt_base;
                                                                                        return ret_49;
                                                                                    } else {
                                                                                        if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Set"))))) {
                                                                                            {
                                                                                                int32_t rt_916 = alg_root_top;
                                                                                                int32_t rh_917 = alg_hold_top;
                                                                                                if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(v_arguments, "Length")), alg_int(1))))) {
                                                                                                    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expected 0 or 1 arguments but got "), alg_hold(alg_str(alg_hold(alg_property(v_arguments, "Length")))))), alg_char_value(46))));
                                                                                                }
                                                                                                alg_hold_top = rh_917;
                                                                                                Value v_theset = alg_hold(alg_new(k_objcollection, (Value[]){alg_literal("Set")}, 1));
                                                                                                (void)v_theset;
                                                                                                alg_root(&v_theset, 1);
                                                                                                alg_hold_top = rh_917;
                                                                                                if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(1))))) {
                                                                                                    {
                                                                                                        int32_t rt_918 = alg_root_top;
                                                                                                        int32_t rh_919 = alg_hold_top;
                                                                                                        Value v_from = alg_hold(alg_subscript_get(v_arguments, alg_int(0)));
                                                                                                        (void)v_from;
                                                                                                        alg_root(&v_from, 1);
                                                                                                        alg_hold_top = rh_919;
                                                                                                        if (alg_truthy(alg_hold((or_slots[6] = alg_hold(alg_not((alg_is_class(v_from, k_objcollection)))), alg_truthy(or_slots[6]) ? or_slots[6] : alg_hold(alg_not_equal(alg_hold(alg_property(v_from, "Kind")), alg_literal("List"))))))) {
                                                                                                            alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Set expects (List) but got ("), alg_hold(f_typenameof(NULL, (Value[]){v_from}, 1)))), alg_literal(")."))));
                                                                                                        }
                                                                                                        alg_hold_top = rh_919;
                                                                                                        {
                                                                                                            int32_t rt_920 = alg_root_top;
                                                                                                            Value loop_50 = alg_iterable(alg_hold(alg_property(v_from, "Items")));
                                                                                                            (void)loop_50;
                                                                                                            alg_root(&loop_50, 1);
                                                                                                            for (int32_t at_50 = 0; alg_iterable_more(loop_50, at_50); at_50++) {
                                                                                                                alg_safe_point();
                                                                                                                int32_t rt_921 = alg_root_top;
                                                                                                                Value v_item = alg_iterable_at(loop_50, at_50);
                                                                                                                (void)v_item;
                                                                                                                alg_root(&v_item, 1);
                                                                                                                (void)(alg_hold((q_43 = alg_hold(v_theset), alg_invoke(q_43, "Invoke", (Value[]){alg_literal("add"), alg_hold(alg_list_keep(alg_hold(alg_list()), v_item))}, 2))));
                                                                                                                alg_root_top = rt_921;
                                                                                                            }
                                                                                                            alg_root_top = rt_920;
                                                                                                        }
                                                                                                        alg_hold_top = rh_919;
                                                                                                        alg_root_top = rt_918;
                                                                                                    }
                                                                                                }
                                                                                                alg_hold_top = rh_917;
                                                                                                Value ret_51 = v_theset;
                                                                                                alg_root_top = rt_base;
                                                                                                return ret_51;
                                                                                                alg_hold_top = rh_917;
                                                                                                alg_root_top = rt_916;
                                                                                            }
                                                                                        } else {
                                                                                            if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Write"))))) {
                                                                                                {
                                                                                                    int32_t rh_922 = alg_hold_top;
                                                                                                    if (alg_truthy(alg_hold(alg_not((alg_declared(d_outputsuppressed, "OutputSuppressed"), v_outputsuppressed))))) {
                                                                                                        (void)(alg_write(alg_hold(f_rendered(NULL, (Value[]){v_theinterpreter, v_arguments}, 2))));
                                                                                                    }
                                                                                                    alg_hold_top = rh_922;
                                                                                                    Value ret_52 = alg_nil();
                                                                                                    alg_root_top = rt_base;
                                                                                                    return ret_52;
                                                                                                    alg_hold_top = rh_922;
                                                                                                }
                                                                                            } else {
                                                                                                if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("WriteLn"))))) {
                                                                                                    {
                                                                                                        int32_t rh_923 = alg_hold_top;
                                                                                                        if (alg_truthy(alg_hold(alg_not((alg_declared(d_outputsuppressed, "OutputSuppressed"), v_outputsuppressed))))) {
                                                                                                            (void)(alg_writeln(alg_hold(f_rendered(NULL, (Value[]){v_theinterpreter, v_arguments}, 2))));
                                                                                                        }
                                                                                                        alg_hold_top = rh_923;
                                                                                                        Value ret_53 = alg_nil();
                                                                                                        alg_root_top = rt_base;
                                                                                                        return ret_53;
                                                                                                        alg_hold_top = rh_923;
                                                                                                    }
                                                                                                } else {
                                                                                                    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("ErrorLn"))))) {
                                                                                                        {
                                                                                                            int32_t rh_924 = alg_hold_top;
                                                                                                            if (alg_truthy(alg_hold(alg_not((alg_declared(d_outputsuppressed, "OutputSuppressed"), v_outputsuppressed))))) {
                                                                                                                (void)(alg_stderr_line(alg_hold(f_rendered(NULL, (Value[]){v_theinterpreter, v_arguments}, 2))));
                                                                                                            }
                                                                                                            alg_hold_top = rh_924;
                                                                                                            Value ret_54 = alg_nil();
                                                                                                            alg_root_top = rt_base;
                                                                                                            return ret_54;
                                                                                                            alg_hold_top = rh_924;
                                                                                                        }
                                                                                                    } else {
                                                                                                        if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Halt"))))) {
                                                                                                            {
                                                                                                                int32_t rh_925 = alg_hold_top;
                                                                                                                (void)(alg_halt(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))));
                                                                                                                alg_hold_top = rh_925;
                                                                                                                Value ret_55 = alg_nil();
                                                                                                                alg_root_top = rt_base;
                                                                                                                return ret_55;
                                                                                                                alg_hold_top = rh_925;
                                                                                                            }
                                                                                                        } else {
                                                                                                            if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Foreign"))))) {
                                                                                                                Value ret_56 = alg_hold((q_44 = alg_hold(alg_subscript_get(v_arguments, alg_int(0))), q_45 = alg_hold(alg_subscript_get(v_arguments, alg_int(1))), q_46 = alg_hold(f_hostsequence(NULL, (Value[]){alg_hold(alg_subscript_get(v_arguments, alg_int(2)))}, 1)), q_47 = alg_hold(alg_subscript_get(v_arguments, alg_int(3))), alg_foreign_call(q_44, q_45, q_46, q_47, alg_hold(f_hostsequence(NULL, (Value[]){alg_hold(alg_subscript_get(v_arguments, alg_int(4)))}, 1)))));
                                                                                                                alg_root_top = rt_base;
                                                                                                                return ret_56;
                                                                                                            } else {
                                                                                                                if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Succ"))))) {
                                                                                                                    Value ret_57 = alg_hold(alg_succ(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))));
                                                                                                                    alg_root_top = rt_base;
                                                                                                                    return ret_57;
                                                                                                                } else {
                                                                                                                    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Pred"))))) {
                                                                                                                        Value ret_58 = alg_hold(alg_pred(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))));
                                                                                                                        alg_root_top = rt_base;
                                                                                                                        return ret_58;
                                                                                                                    } else {
                                                                                                                        if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Ord"))))) {
                                                                                                                            {
                                                                                                                                int32_t rh_926 = alg_hold_top;
                                                                                                                                if (alg_truthy(alg_is_class(alg_hold(alg_subscript_get(v_arguments, alg_int(0))), k_objenum))) {
                                                                                                                                    Value ret_59 = alg_hold(alg_property(alg_hold(alg_subscript_get(v_arguments, alg_int(0))), "Ordinal"));
                                                                                                                                    alg_root_top = rt_base;
                                                                                                                                    return ret_59;
                                                                                                                                }
                                                                                                                                alg_hold_top = rh_926;
                                                                                                                                Value ret_60 = alg_hold(alg_ord(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))));
                                                                                                                                alg_root_top = rt_base;
                                                                                                                                return ret_60;
                                                                                                                                alg_hold_top = rh_926;
                                                                                                                            }
                                                                                                                        } else {
                                                                                                                            if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Val"))))) {
                                                                                                                                Value ret_61 = alg_hold(f_parsednumber(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))))}, 1));
                                                                                                                                alg_root_top = rt_base;
                                                                                                                                return ret_61;
                                                                                                                            } else {
                                                                                                                                if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Char"))))) {
                                                                                                                                    Value ret_62 = alg_hold(alg_char(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))));
                                                                                                                                    alg_root_top = rt_base;
                                                                                                                                    return ret_62;
                                                                                                                                } else {
                                                                                                                                    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("TextFile"))))) {
                                                                                                                                        Value ret_63 = alg_hold(alg_new(k_objfile, NULL, 0));
                                                                                                                                        alg_root_top = rt_base;
                                                                                                                                        return ret_63;
                                                                                                                                    } else {
                                                                                                                                        if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("FileExists"))))) {
                                                                                                                                            Value ret_64 = alg_hold(alg_file_exists(alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))))));
                                                                                                                                            alg_root_top = rt_base;
                                                                                                                                            return ret_64;
                                                                                                                                        } else {
                                                                                                                                            if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("MkDir"))))) {
                                                                                                                                                Value ret_65 = alg_hold(alg_mkdir(alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))))));
                                                                                                                                                alg_root_top = rt_base;
                                                                                                                                                return ret_65;
                                                                                                                                            } else {
                                                                                                                                                if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("RmDir"))))) {
                                                                                                                                                    Value ret_66 = alg_hold(alg_rmdir(alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))))));
                                                                                                                                                    alg_root_top = rt_base;
                                                                                                                                                    return ret_66;
                                                                                                                                                } else {
                                                                                                                                                    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("ChDir"))))) {
                                                                                                                                                        Value ret_67 = alg_hold(alg_chdir(alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))))));
                                                                                                                                                        alg_root_top = rt_base;
                                                                                                                                                        return ret_67;
                                                                                                                                                    } else {
                                                                                                                                                        if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("GetDir"))))) {
                                                                                                                                                            Value ret_68 = alg_hold(alg_getdir());
                                                                                                                                                            alg_root_top = rt_base;
                                                                                                                                                            return ret_68;
                                                                                                                                                        } else {
                                                                                                                                                            if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Entries"))))) {
                                                                                                                                                                {
                                                                                                                                                                    int32_t rt_927 = alg_root_top;
                                                                                                                                                                    int32_t rh_928 = alg_hold_top;
                                                                                                                                                                    Value v_listed = alg_hold(alg_new(k_objcollection, (Value[]){alg_literal("List")}, 1));
                                                                                                                                                                    (void)v_listed;
                                                                                                                                                                    alg_root(&v_listed, 1);
                                                                                                                                                                    alg_hold_top = rh_928;
                                                                                                                                                                    (void)(alg_hold((q_48 = alg_hold(v_listed), alg_set_property(q_48, "Items", alg_hold(alg_entries(alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))))))))));
                                                                                                                                                                    alg_hold_top = rh_928;
                                                                                                                                                                    Value ret_69 = v_listed;
                                                                                                                                                                    alg_root_top = rt_base;
                                                                                                                                                                    return ret_69;
                                                                                                                                                                    alg_hold_top = rh_928;
                                                                                                                                                                    alg_root_top = rt_927;
                                                                                                                                                                }
                                                                                                                                                            } else {
                                                                                                                                                                if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Buffer"))))) {
                                                                                                                                                                    {
                                                                                                                                                                        int32_t rh_929 = alg_hold_top;
                                                                                                                                                                        if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(v_arguments, "Length")), alg_int(1))))) {
                                                                                                                                                                            alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expected 0 or 1 arguments but got "), alg_hold(alg_str(alg_hold(alg_property(v_arguments, "Length")))))), alg_char_value(46))));
                                                                                                                                                                        }
                                                                                                                                                                        alg_hold_top = rh_929;
                                                                                                                                                                        if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(0))))) {
                                                                                                                                                                            Value ret_70 = alg_hold(alg_new(k_objbuffer, (Value[]){alg_int(0)}, 1));
                                                                                                                                                                            alg_root_top = rt_base;
                                                                                                                                                                            return ret_70;
                                                                                                                                                                        }
                                                                                                                                                                        alg_hold_top = rh_929;
                                                                                                                                                                        Value ret_71 = alg_hold(alg_new(k_objbuffer, (Value[]){alg_hold(alg_subscript_get(v_arguments, alg_int(0)))}, 1));
                                                                                                                                                                        alg_root_top = rt_base;
                                                                                                                                                                        return ret_71;
                                                                                                                                                                        alg_hold_top = rh_929;
                                                                                                                                                                    }
                                                                                                                                                                } else {
                                                                                                                                                                    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("ParamCount"))))) {
                                                                                                                                                                        Value ret_72 = alg_hold(alg_subtract(alg_hold(alg_property((alg_declared(d_programarguments, "ProgramArguments"), v_programarguments), "Length")), alg_int(1)));
                                                                                                                                                                        alg_root_top = rt_base;
                                                                                                                                                                        return ret_72;
                                                                                                                                                                    } else {
                                                                                                                                                                        if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("ParamStr"))))) {
                                                                                                                                                                            {
                                                                                                                                                                                int32_t rt_930 = alg_root_top;
                                                                                                                                                                                int32_t rh_931 = alg_hold_top;
                                                                                                                                                                                Value v_at = alg_hold(alg_cast_kind(alg_subscript_get(v_arguments, alg_int(0)), ALG_KIND_INTEGER, "Integer"));
                                                                                                                                                                                (void)v_at;
                                                                                                                                                                                alg_root(&v_at, 1);
                                                                                                                                                                                alg_hold_top = rh_931;
                                                                                                                                                                                if (alg_truthy(alg_hold((or_slots[7] = alg_hold(alg_less(v_at, alg_int(0))), alg_truthy(or_slots[7]) ? or_slots[7] : alg_hold((q_49 = alg_hold(v_at), alg_greater_equal(q_49, alg_hold(alg_property((alg_declared(d_programarguments, "ProgramArguments"), v_programarguments), "Length"))))))))) {
                                                                                                                                                                                    Value ret_73 = alg_literal("");
                                                                                                                                                                                    alg_root_top = rt_base;
                                                                                                                                                                                    return ret_73;
                                                                                                                                                                                }
                                                                                                                                                                                alg_hold_top = rh_931;
                                                                                                                                                                                Value ret_74 = alg_hold(alg_subscript_get((alg_declared(d_programarguments, "ProgramArguments"), v_programarguments), v_at));
                                                                                                                                                                                alg_root_top = rt_base;
                                                                                                                                                                                return ret_74;
                                                                                                                                                                                alg_hold_top = rh_931;
                                                                                                                                                                                alg_root_top = rt_930;
                                                                                                                                                                            }
                                                                                                                                                                        } else {
                                                                                                                                                                            if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("AssertTrue"))))) {
                                                                                                                                                                                {
                                                                                                                                                                                    int32_t rh_932 = alg_hold_top;
                                                                                                                                                                                    if (alg_truthy(alg_hold(alg_not(alg_hold((q_50 = alg_hold(v_theinterpreter), alg_invoke(q_50, "IsTruthy", (Value[]){alg_hold(alg_subscript_get(v_arguments, alg_int(0)))}, 1))))))) {
                                                                                                                                                                                        alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Assertion failed.  Expected true but got '"), alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(0))))))), alg_literal("'."))));
                                                                                                                                                                                    }
                                                                                                                                                                                    alg_hold_top = rh_932;
                                                                                                                                                                                    Value ret_75 = alg_nil();
                                                                                                                                                                                    alg_root_top = rt_base;
                                                                                                                                                                                    return ret_75;
                                                                                                                                                                                    alg_hold_top = rh_932;
                                                                                                                                                                                }
                                                                                                                                                                            } else {
                                                                                                                                                                                if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("AssertEqual"))))) {
                                                                                                                                                                                    {
                                                                                                                                                                                        int32_t rh_933 = alg_hold_top;
                                                                                                                                                                                        if (alg_truthy(alg_hold(alg_not(alg_hold((q_51 = alg_hold(v_theinterpreter), q_52 = alg_hold(alg_subscript_get(v_arguments, alg_int(0))), alg_invoke(q_51, "IsEqual", (Value[]){q_52, alg_hold(alg_subscript_get(v_arguments, alg_int(1)))}, 2))))))) {
                                                                                                                                                                                            {
                                                                                                                                                                                                int32_t rt_934 = alg_root_top;
                                                                                                                                                                                                int32_t rh_935 = alg_hold_top;
                                                                                                                                                                                                Value v_left = alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))));
                                                                                                                                                                                                (void)v_left;
                                                                                                                                                                                                alg_root(&v_left, 1);
                                                                                                                                                                                                alg_hold_top = rh_935;
                                                                                                                                                                                                Value v_right = alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(1)))));
                                                                                                                                                                                                (void)v_right;
                                                                                                                                                                                                alg_root(&v_right, 1);
                                                                                                                                                                                                alg_hold_top = rh_935;
                                                                                                                                                                                                if (alg_truthy(alg_hold(alg_equal(v_left, v_right)))) {
                                                                                                                                                                                                    alg_raise(alg_hold(alg_add(alg_hold((q_55 = alg_hold(alg_add(alg_hold((q_54 = alg_hold(alg_add(alg_hold((q_53 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Assertion failed.  Expected "), alg_hold(f_typenameof(NULL, (Value[]){alg_hold(alg_subscript_get(v_arguments, alg_int(0)))}, 1)))), alg_literal(" '"))), alg_add(q_53, v_left))), alg_literal("' but got "))), alg_add(q_54, alg_hold(f_typenameof(NULL, (Value[]){alg_hold(alg_subscript_get(v_arguments, alg_int(1)))}, 1))))), alg_literal(" '"))), alg_add(q_55, v_right))), alg_literal("'."))));
                                                                                                                                                                                                }
                                                                                                                                                                                                alg_hold_top = rh_935;
                                                                                                                                                                                                alg_raise(alg_hold(alg_add(alg_hold((q_56 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Assertion failed.  Expected '"), v_left)), alg_literal("' but got '"))), alg_add(q_56, v_right))), alg_literal("'."))));
                                                                                                                                                                                                alg_hold_top = rh_935;
                                                                                                                                                                                                alg_root_top = rt_934;
                                                                                                                                                                                            }
                                                                                                                                                                                        }
                                                                                                                                                                                        alg_hold_top = rh_933;
                                                                                                                                                                                        Value ret_76 = alg_nil();
                                                                                                                                                                                        alg_root_top = rt_base;
                                                                                                                                                                                        return ret_76;
                                                                                                                                                                                        alg_hold_top = rh_933;
                                                                                                                                                                                    }
                                                                                                                                                                                } else {
                                                                                                                                                                                    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Name"), alg_literal("Fail"))))) {
                                                                                                                                                                                        alg_raise(alg_hold(alg_add(alg_literal("Failed.  "), alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(0))))))));
                                                                                                                                                                                    }
                                                                                                                                                                                }
                                                                                                                                                                            }
                                                                                                                                                                        }
                                                                                                                                                                    }
                                                                                                                                                                }
                                                                                                                                                            }
                                                                                                                                                        }
                                                                                                                                                    }
                                                                                                                                                }
                                                                                                                                            }
                                                                                                                                        }
                                                                                                                                    }
                                                                                                                                }
                                                                                                                            }
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    alg_hold_top = rh_891;
    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined built-in '"), alg_property(v_this, "Name"))), alg_literal("'."))));
    alg_hold_top = rh_891;
    Value ret_77 = alg_nil();
    alg_root_top = rt_base;
    return ret_77;
}

Value f_parsednumber(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_text = alg_param_of(args[0], "String", "ParsedNumber");
    (void)v_text;
    alg_root(&v_text, 1);
    int32_t rh_936 = alg_hold_top;
    Value v_digits = alg_nil();
    (void)v_digits;
    alg_root(&v_digits, 1);
    alg_hold_top = rh_936;
    Value v_result = alg_nil();
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_936;
    Value v_sign = alg_nil();
    (void)v_sign;
    alg_root(&v_sign, 1);
    alg_hold_top = rh_936;
    Value v_asdouble = alg_hold(alg_val(v_text));
    (void)v_asdouble;
    alg_root(&v_asdouble, 1);
    alg_hold_top = rh_936;
    (void)((v_sign = alg_int(1)));
    alg_hold_top = rh_936;
    (void)((v_digits = v_text));
    alg_hold_top = rh_936;
    if (alg_truthy(alg_hold((or_slots[8] = alg_hold(alg_greater(alg_hold(alg_text_length(v_digits)), alg_int(0))), !alg_truthy(or_slots[8]) ? or_slots[8] : alg_hold(alg_equal(alg_hold(alg_subscript_get(v_digits, alg_int(0))), alg_char_value(45))))))) {
        {
            int32_t rh_937 = alg_hold_top;
            (void)((v_sign = alg_hold(alg_negate(alg_int(1)))));
            alg_hold_top = rh_937;
            (void)((v_digits = alg_hold((q_0 = alg_hold(v_digits), alg_copy(q_0, alg_int(1), alg_hold(alg_subtract(alg_hold(alg_text_length(v_digits)), alg_int(1))))))));
            alg_hold_top = rh_937;
        }
    }
    alg_hold_top = rh_936;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_text_length(v_digits)), alg_int(0))))) {
        Value ret_78 = v_asdouble;
        alg_root_top = rt_base;
        return ret_78;
    }
    alg_hold_top = rh_936;
    (void)((v_result = alg_int(0)));
    alg_hold_top = rh_936;
    {
        int32_t rt_938 = alg_root_top;
        int32_t rh_939 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_939;
        {
            int32_t rh_940 = alg_hold_top;
            for (; (alg_hold_top = rh_940, alg_truthy(alg_hold((q_1 = alg_hold(v_i), alg_less(q_1, alg_hold(alg_text_length(v_digits))))))); (alg_hold_top = rh_940, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_941 = alg_root_top;
                    int32_t rh_942 = alg_hold_top;
                    Value v_c = alg_hold(alg_subscript_get(v_digits, v_i));
                    (void)v_c;
                    alg_root(&v_c, 1);
                    alg_hold_top = rh_942;
                    if (alg_truthy(alg_hold((or_slots[9] = alg_hold(alg_less(v_c, alg_char_value(48))), alg_truthy(or_slots[9]) ? or_slots[9] : alg_hold(alg_greater(v_c, alg_char_value(57))))))) {
                        Value ret_79 = v_asdouble;
                        alg_root_top = rt_base;
                        return ret_79;
                    }
                    alg_hold_top = rh_942;
                    (void)((v_result = alg_hold((q_3 = alg_hold(alg_multiply(v_result, alg_int(10))), alg_add(q_3, (alg_hold((q_2 = alg_hold(alg_ord(v_c)), alg_subtract(q_2, alg_hold(alg_ord(alg_char_value(48))))))))))));
                    alg_hold_top = rh_942;
                    alg_root_top = rt_941;
                }
            }
        }
        alg_hold_top = rh_939;
        alg_root_top = rt_938;
    }
    alg_hold_top = rh_936;
    Value ret_80 = alg_hold(alg_multiply(v_sign, v_result));
    alg_root_top = rt_base;
    return ret_80;
    alg_hold_top = rh_936;
    Value ret_81 = alg_nil();
    alg_root_top = rt_base;
    return ret_81;
}

static Value i_chainstop(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root_top = rt_base;
    return alg_nil();
}

static Value i_interpreter(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Env", alg_nil());
    alg_set_property(v_this, "Builtins", alg_nil());
    alg_set_property(v_this, "Globals", alg_nil());
    alg_set_property(v_this, "Locals", alg_nil());
    alg_set_property(v_this, "Modules", alg_nil());
    alg_set_property(v_this, "HoistedClasses", alg_nil());
    alg_set_property(v_this, "RootFile", alg_nil());
    alg_set_property(v_this, "UnitsByName", alg_nil());
    alg_set_property(v_this, "MemberIsCallee", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "BareIsCallee", alg_widen(alg_bool(false), "Boolean"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_interpreter_init_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30, q_31, q_32, q_33, q_34, q_35, q_36, q_37, q_38, q_39, q_40, q_41, q_42, q_43, q_44, q_45, q_46, q_47, q_48;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_943 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(v_this), alg_set_property(q_0, "Builtins", alg_hold(alg_new(k_environment, NULL, 0))))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_1 = alg_hold(v_this), alg_set_property(q_1, "Globals", alg_hold(alg_new(k_environment, NULL, 0))))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Globals")), alg_set_property(q_2, "Enclosing", alg_property(v_this, "Builtins")))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_3 = alg_hold(v_this), alg_set_property(q_3, "Locals", alg_hold(alg_map())))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_4 = alg_hold(v_this), alg_set_property(q_4, "Modules", alg_hold(alg_map())))));
    alg_hold_top = rh_943;
    (void)(alg_hold(alg_set_property(v_this, "RootFile", alg_literal(""))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_5 = alg_hold(v_this), alg_set_property(q_5, "HoistedClasses", alg_hold(alg_set())))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_6 = alg_hold(v_this), alg_set_property(q_6, "UnitsByName", alg_hold(alg_map())))));
    alg_hold_top = rh_943;
    (void)(alg_hold(alg_set_property(v_this, "Env", alg_property(v_this, "Globals"))));
    alg_hold_top = rh_943;
    (void)(alg_hold(f_setinstanceshown(NULL, (Value[]){alg_hold(alg_property(v_this, "Shown"))}, 1)));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_7 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_7, "Define", (Value[]){alg_literal("clock"), alg_hold(alg_new(k_native, (Value[]){alg_literal("clock"), alg_int(0)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_8 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_8, "Define", (Value[]){alg_literal("Collect"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Collect"), alg_int(0)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_9 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_9, "Define", (Value[]){alg_literal("Handoff"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Handoff"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_10 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_10, "Define", (Value[]){alg_literal("Fields"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Fields"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_11 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_11, "Define", (Value[]){alg_literal("TypeOf"), alg_hold(alg_new(k_native, (Value[]){alg_literal("TypeOf"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_12 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_12, "Define", (Value[]){alg_literal("Member"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Member"), alg_int(2)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_13 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_13, "Define", (Value[]){alg_literal("Invoke"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Invoke"), alg_int(3)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_14 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_14, "Define", (Value[]){alg_literal("New"), alg_hold(alg_new(k_native, (Value[]){alg_literal("New"), alg_int(2)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_15 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_15, "Define", (Value[]){alg_literal("SetMember"), alg_hold(alg_new(k_native, (Value[]){alg_literal("SetMember"), alg_int(3)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_16 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_16, "Define", (Value[]){alg_literal("Length"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Length"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_17 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_17, "Define", (Value[]){alg_literal("Copy"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Copy"), alg_int(3)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_18 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_18, "Define", (Value[]){alg_literal("Pos"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Pos"), alg_hold(alg_negate(alg_int(1)))}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_19 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_19, "Define", (Value[]){alg_literal("ToUpper"), alg_hold(alg_new(k_native, (Value[]){alg_literal("ToUpper"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_20 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_20, "Define", (Value[]){alg_literal("ToLower"), alg_hold(alg_new(k_native, (Value[]){alg_literal("ToLower"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_21 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_21, "Define", (Value[]){alg_literal("Str"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Str"), alg_hold(alg_negate(alg_int(1)))}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_22 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_22, "Define", (Value[]){alg_literal("Array"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Array"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_23 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_23, "Define", (Value[]){alg_literal("List"), alg_hold(alg_new(k_native, (Value[]){alg_literal("List"), alg_int(0)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_24 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_24, "Define", (Value[]){alg_literal("Map"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Map"), alg_int(0)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_25 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_25, "Define", (Value[]){alg_literal("Set"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Set"), alg_hold(alg_negate(alg_int(1)))}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_26 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_26, "Define", (Value[]){alg_literal("Stack"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Stack"), alg_int(0)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_27 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_27, "Define", (Value[]){alg_literal("Coroutine"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Coroutine"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_28 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_28, "Define", (Value[]){alg_literal("Yield"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Yield"), alg_hold(alg_negate(alg_int(1)))}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_29 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_29, "Define", (Value[]){alg_literal("Halt"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Halt"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_30 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_30, "Define", (Value[]){alg_literal("Ord"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Ord"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_31 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_31, "Define", (Value[]){alg_literal("Succ"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Succ"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_32 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_32, "Define", (Value[]){alg_literal("Pred"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Pred"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_33 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_33, "Define", (Value[]){alg_literal("Foreign"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Foreign"), alg_int(5)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_34 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_34, "Define", (Value[]){alg_literal("Val"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Val"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_35 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_35, "Define", (Value[]){alg_literal("Char"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Char"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_36 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_36, "Define", (Value[]){alg_literal("Write"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Write"), alg_hold(alg_negate(alg_int(1)))}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_37 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_37, "Define", (Value[]){alg_literal("WriteLn"), alg_hold(alg_new(k_native, (Value[]){alg_literal("WriteLn"), alg_hold(alg_negate(alg_int(1)))}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_38 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_38, "Define", (Value[]){alg_literal("ErrorLn"), alg_hold(alg_new(k_native, (Value[]){alg_literal("ErrorLn"), alg_hold(alg_negate(alg_int(1)))}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_39 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_39, "Define", (Value[]){alg_literal("Buffer"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Buffer"), alg_hold(alg_negate(alg_int(1)))}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_40 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_40, "Define", (Value[]){alg_literal("TextFile"), alg_hold(alg_new(k_native, (Value[]){alg_literal("TextFile"), alg_int(0)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_41 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_41, "Define", (Value[]){alg_literal("FileExists"), alg_hold(alg_new(k_native, (Value[]){alg_literal("FileExists"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_42 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_42, "Define", (Value[]){alg_literal("MkDir"), alg_hold(alg_new(k_native, (Value[]){alg_literal("MkDir"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_43 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_43, "Define", (Value[]){alg_literal("RmDir"), alg_hold(alg_new(k_native, (Value[]){alg_literal("RmDir"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_44 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_44, "Define", (Value[]){alg_literal("ChDir"), alg_hold(alg_new(k_native, (Value[]){alg_literal("ChDir"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_45 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_45, "Define", (Value[]){alg_literal("GetDir"), alg_hold(alg_new(k_native, (Value[]){alg_literal("GetDir"), alg_int(0)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_46 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_46, "Define", (Value[]){alg_literal("Entries"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Entries"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_47 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_47, "Define", (Value[]){alg_literal("ParamCount"), alg_hold(alg_new(k_native, (Value[]){alg_literal("ParamCount"), alg_int(0)}, 2))}, 2))));
    alg_hold_top = rh_943;
    (void)(alg_hold((q_48 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_48, "Define", (Value[]){alg_literal("ParamStr"), alg_hold(alg_new(k_native, (Value[]){alg_literal("ParamStr"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_943;
    Value ret_82 = alg_nil();
    alg_root_top = rt_base;
    return ret_82;
}

static Value m_interpreter_hoist_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_944 = alg_hold_top;
    Value v_names = alg_hold(alg_set());
    (void)v_names;
    alg_root(&v_names, 1);
    alg_hold_top = rh_944;
    {
        int32_t rt_945 = alg_root_top;
        int32_t rh_946 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_946;
        {
            int32_t rh_947 = alg_hold_top;
            for (; (alg_hold_top = rh_947, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_statements, "Length"))))))); (alg_hold_top = rh_947, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_is_class(alg_hold(alg_subscript_get(v_statements, v_i)), k_classstmt))) {
                    (void)(alg_hold((q_1 = alg_hold(v_names), alg_invoke(q_1, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_subscript_get(v_statements, v_i)), "Name")), "Lexeme"))}, 1))}, 1))));
                }
            }
        }
        alg_hold_top = rh_946;
        alg_root_top = rt_945;
    }
    alg_hold_top = rh_944;
    {
        int32_t rt_948 = alg_root_top;
        int32_t rh_949 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_949;
        {
            int32_t rh_950 = alg_hold_top;
            for (; (alg_hold_top = rh_950, alg_truthy(alg_hold((q_2 = alg_hold(v_i), alg_less(q_2, alg_hold(alg_property(v_statements, "Length"))))))); (alg_hold_top = rh_950, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_is_class(alg_hold(alg_subscript_get(v_statements, v_i)), k_classstmt))) {
                    (void)(alg_hold((q_5 = alg_hold(alg_property(v_this, "Env")), q_6 = alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_subscript_get(v_statements, v_i)), "Name")), "Lexeme")), alg_invoke(q_5, "Define", (Value[]){q_6, alg_hold((q_3 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_subscript_get(v_statements, v_i)), "Name")), "Lexeme")))), q_4 = alg_hold(alg_map()), alg_new(k_objclass, (Value[]){q_3, alg_nil(), q_4, alg_hold(alg_list())}, 4)))}, 2))));
                }
            }
        }
        alg_hold_top = rh_949;
        alg_root_top = rt_948;
    }
    alg_hold_top = rh_944;
    {
        int32_t rt_951 = alg_root_top;
        int32_t rh_952 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_952;
        {
            int32_t rh_953 = alg_hold_top;
            for (; (alg_hold_top = rh_953, alg_truthy(alg_hold((q_7 = alg_hold(v_i), alg_less(q_7, alg_hold(alg_property(v_statements, "Length"))))))); (alg_hold_top = rh_953, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_is_class(alg_hold(alg_subscript_get(v_statements, v_i)), k_classstmt))) {
                    {
                        int32_t rt_954 = alg_root_top;
                        int32_t rh_955 = alg_hold_top;
                        Value v_parent = alg_hold(alg_property(alg_hold(alg_subscript_get(v_statements, v_i)), "Superclass"));
                        (void)v_parent;
                        alg_root(&v_parent, 1);
                        alg_hold_top = rh_955;
                        Value v_ready = alg_hold(alg_equal(v_parent, alg_nil()));
                        (void)v_ready;
                        alg_root(&v_ready, 1);
                        alg_hold_top = rh_955;
                        if (alg_truthy(alg_hold(alg_not(v_ready)))) {
                            (void)((v_ready = alg_hold((q_8 = alg_hold(v_names), alg_invoke(q_8, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_parent, "Name")), "Lexeme"))}, 1))}, 1)))));
                        }
                        alg_hold_top = rh_955;
                        if (alg_truthy(v_ready)) {
                            {
                                int32_t rh_956 = alg_hold_top;
                                (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_subscript_get(v_statements, v_i))}, 1)));
                                alg_hold_top = rh_956;
                                (void)(alg_hold((q_9 = alg_hold(alg_property(v_this, "HoistedClasses")), alg_invoke(q_9, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_subscript_get(v_statements, v_i)), "Name")), "Lexeme"))}, 1))}, 1))));
                                alg_hold_top = rh_956;
                            }
                        }
                        alg_hold_top = rh_955;
                        alg_root_top = rt_954;
                    }
                }
            }
        }
        alg_hold_top = rh_952;
        alg_root_top = rt_951;
    }
    alg_hold_top = rh_944;
    {
        int32_t rt_957 = alg_root_top;
        int32_t rh_958 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_958;
        {
            int32_t rh_959 = alg_hold_top;
            for (; (alg_hold_top = rh_959, alg_truthy(alg_hold((q_10 = alg_hold(v_i), alg_less(q_10, alg_hold(alg_property(v_statements, "Length"))))))); (alg_hold_top = rh_959, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_is_class(alg_hold(alg_subscript_get(v_statements, v_i)), k_functionstmt))) {
                    (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_subscript_get(v_statements, v_i))}, 1)));
                }
            }
        }
        alg_hold_top = rh_958;
        alg_root_top = rt_957;
    }
    alg_hold_top = rh_944;
    Value ret_83 = alg_nil();
    alg_root_top = rt_base;
    return ret_83;
}

static Value m_interpreter_hoistedclass_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_960 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Env"), "Values")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))))) {
        Value ret_84 = alg_nil();
        alg_root_top = rt_base;
        return ret_84;
    }
    alg_hold_top = rh_960;
    Value v_bound = alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Env"), "Values")), alg_invoke(q_1, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1)));
    (void)v_bound;
    alg_root(&v_bound, 1);
    alg_hold_top = rh_960;
    if (alg_truthy(alg_hold(alg_not((alg_is_class(v_bound, k_objclass)))))) {
        Value ret_85 = alg_nil();
        alg_root_top = rt_base;
        return ret_85;
    }
    alg_hold_top = rh_960;
    Value ret_86 = v_bound;
    alg_root_top = rt_base;
    return ret_86;
    alg_hold_top = rh_960;
    Value ret_87 = alg_nil();
    alg_root_top = rt_base;
    return ret_87;
}

static Value m_interpreter_registerroot_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_961 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "RootFile"), alg_literal(""))))) {
        Value ret_88 = alg_nil();
        alg_root_top = rt_base;
        return ret_88;
    }
    alg_hold_top = rh_961;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Modules"), "Put", (Value[]){alg_property(v_this, "RootFile"), alg_property(v_this, "Globals")}, 2)));
    alg_hold_top = rh_961;
    Value ret_89 = alg_nil();
    alg_root_top = rt_base;
    return ret_89;
}

static Value m_interpreter_interpret_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_962 = alg_hold_top;
    {
        AlgFrame frame_90;
        alg_push_frame(&frame_90);
        if (ALG_SETJMP(frame_90.jump) == 0) {
            {
                int32_t rt_963 = alg_root_top;
                int32_t rh_964 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_this, "RegisterRoot", NULL, 0)));
                alg_hold_top = rh_964;
                (void)(alg_hold(alg_invoke(v_this, "Hoist", (Value[]){v_statements}, 1)));
                alg_hold_top = rh_964;
                volatile Value v_i = alg_int(0);
                (void)v_i;
                alg_root(&v_i, 1);
                alg_hold_top = rh_964;
                {
                    int32_t rh_965 = alg_hold_top;
                    while ((alg_hold_top = rh_965, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_statements, "Length")))))))) {
                        alg_safe_point();
                        {
                            int32_t rt_966 = alg_root_top;
                            int32_t rh_967 = alg_hold_top;
                            volatile Value v_done = alg_is_class(alg_hold(alg_subscript_get(v_statements, v_i)), k_functionstmt);
                            (void)v_done;
                            alg_root(&v_done, 1);
                            alg_hold_top = rh_967;
                            if (alg_truthy(alg_is_class(alg_hold(alg_subscript_get(v_statements, v_i)), k_classstmt))) {
                                (void)((v_done = alg_hold((q_1 = alg_hold(alg_property(v_this, "HoistedClasses")), alg_invoke(q_1, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_subscript_get(v_statements, v_i)), "Name")), "Lexeme"))}, 1))}, 1)))));
                            }
                            alg_hold_top = rh_967;
                            {
                                AlgFrame frame_91;
                                alg_push_frame(&frame_91);
                                if (ALG_SETJMP(frame_91.jump) == 0) {
                                    {
                                        int32_t rh_968 = alg_hold_top;
                                        if (alg_truthy(alg_hold(alg_not(v_done)))) {
                                            (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_subscript_get(v_statements, v_i))}, 1)));
                                        }
                                        alg_hold_top = rh_968;
                                        (void)((v_i = alg_hold(alg_add(v_i, alg_int(1)))));
                                        alg_hold_top = rh_968;
                                    }
                                    alg_pop_frame();
                                }
                                else {
                                    if (alg_closing(frame_91.raised)) {
                                        alg_raise(frame_91.raised);
                                    }
                                    else {
                                        static const char *names_91[] = {"Jumped"};
                                        int32_t which_91 = alg_handler(frame_91.raised, names_91, 1);
                                        if (which_91 == 0) {
                                            {
                                                int32_t rt_969 = alg_root_top;
                                                volatile Value v_g = frame_91.raised;
                                                (void)v_g;
                                                alg_root(&v_g, 1);
                                                {
                                                    int32_t rt_970 = alg_root_top;
                                                    int32_t rh_971 = alg_hold_top;
                                                    volatile Value v_at = alg_hold((q_2 = alg_hold(v_statements), f_labelat(NULL, (Value[]){q_2, alg_hold(alg_property(v_g, "Label"))}, 2)));
                                                    (void)v_at;
                                                    alg_root(&v_at, 1);
                                                    alg_hold_top = rh_971;
                                                    if (alg_truthy(alg_hold(alg_less(v_at, alg_int(0))))) {
                                                        alg_raise(v_g);
                                                    }
                                                    alg_hold_top = rh_971;
                                                    (void)((v_i = v_at));
                                                    alg_hold_top = rh_971;
                                                    alg_root_top = rt_970;
                                                }
                                                alg_root_top = rt_969;
                                            }
                                        }
                                        else {
                                            alg_raise(frame_91.raised);
                                        }
                                    }
                                }
                            }
                            alg_hold_top = rh_967;
                            alg_root_top = rt_966;
                        }
                    }
                }
                alg_hold_top = rh_964;
                alg_root_top = rt_963;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_90.raised)) {
                alg_raise(frame_90.raised);
            }
            else {
                static const char *names_90[] = {"Raised"};
                int32_t which_90 = alg_handler(frame_90.raised, names_90, 1);
                if (which_90 == 0) {
                    {
                        int32_t rt_972 = alg_root_top;
                        volatile Value v_e = frame_90.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        alg_raise(alg_hold(f_uncaughttext(NULL, (Value[]){alg_hold(alg_property(v_e, "Value"))}, 1)));
                        alg_root_top = rt_972;
                    }
                }
                else {
                    alg_raise(frame_90.raised);
                }
            }
        }
    }
    alg_hold_top = rh_962;
    volatile Value ret_92 = alg_nil();
    alg_root_top = rt_base;
    return ret_92;
}

static Value m_interpreter_hoisttests_11_list_list_map_boolean_environment_map_string_list_map_set_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    Value v_tests = alg_widen(args[1], "List");
    (void)v_tests;
    alg_root(&v_tests, 1);
    Value v_byname = alg_widen(args[2], "Map");
    (void)v_byname;
    alg_root(&v_byname, 1);
    Value v_define = alg_widen(args[3], "Boolean");
    (void)v_define;
    alg_root(&v_define, 1);
    Value v_scope = alg_widen(args[4], "Environment");
    (void)v_scope;
    alg_root(&v_scope, 1);
    Value v_declaredin = alg_widen(args[5], "Map");
    (void)v_declaredin;
    alg_root(&v_declaredin, 1);
    Value v_file = alg_widen(args[6], "String");
    (void)v_file;
    alg_root(&v_file, 1);
    Value v_files = alg_widen(args[7], "List");
    (void)v_files;
    alg_root(&v_files, 1);
    Value v_byfile = alg_widen(args[8], "Map");
    (void)v_byfile;
    alg_root(&v_byfile, 1);
    Value v_hoisted = alg_widen(args[9], "Set");
    (void)v_hoisted;
    alg_root(&v_hoisted, 1);
    Value v_collect = alg_widen(args[10], "Boolean");
    (void)v_collect;
    alg_root(&v_collect, 1);
    int32_t rh_973 = alg_hold_top;
    {
        int32_t rt_974 = alg_root_top;
        Value loop_93 = alg_iterable(v_statements);
        (void)loop_93;
        alg_root(&loop_93, 1);
        for (int32_t at_93 = 0; alg_iterable_more(loop_93, at_93); at_93++) {
            alg_safe_point();
            int32_t rt_975 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_93, at_93);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_976 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_thestmt, k_modulestmt))) {
                    {
                        int32_t rh_977 = alg_hold_top;
                        if (alg_truthy(v_define)) {
                            (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){v_thestmt}, 1)));
                        }
                        alg_hold_top = rh_977;
                        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))) {
                            {
                                int32_t rt_978 = alg_root_top;
                                int32_t rh_979 = alg_hold_top;
                                Value v_mine = alg_hold(alg_not(alg_hold((q_0 = alg_hold(v_hoisted), alg_invoke(q_0, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "FileName"))))}, 1)))));
                                (void)v_mine;
                                alg_root(&v_mine, 1);
                                alg_hold_top = rh_979;
                                if (alg_truthy(v_mine)) {
                                    (void)(alg_hold((q_1 = alg_hold(v_hoisted), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "FileName"))))}, 1))));
                                }
                                alg_hold_top = rh_979;
                                (void)(alg_hold((q_3 = alg_hold(alg_property(v_thestmt, "Statements")), q_4 = alg_hold(v_tests), q_5 = alg_hold(v_byname), q_6 = alg_hold(alg_cast_class((q_2 = alg_hold(alg_property(v_this, "Modules")), alg_invoke(q_2, "Get", (Value[]){alg_hold(alg_property(v_thestmt, "FileName"))}, 1)), k_environment, "Environment")), q_7 = alg_hold(v_declaredin), q_8 = alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "FileName")))), q_9 = alg_hold(v_files), q_10 = alg_hold(v_byfile), q_11 = alg_hold(v_hoisted), alg_invoke(v_this, "HoistTests", (Value[]){q_3, q_4, q_5, alg_bool(false), q_6, q_7, q_8, q_9, q_10, q_11, v_mine}, 11))));
                                alg_hold_top = rh_979;
                                alg_root_top = rt_978;
                            }
                        }
                        alg_hold_top = rh_977;
                    }
                } else {
                    if (alg_truthy(alg_is_class(v_thestmt, k_functionstmt))) {
                        {
                            int32_t rh_980 = alg_hold_top;
                            if (alg_truthy(v_define)) {
                                (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){v_thestmt}, 1)));
                            }
                            alg_hold_top = rh_980;
                            if (alg_truthy(alg_hold((or_slots[10] = alg_hold(alg_not_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Literal")), alg_nil())), !alg_truthy(or_slots[10]) ? or_slots[10] : v_collect)))) {
                                {
                                    int32_t rh_981 = alg_hold_top;
                                    (void)(alg_hold((q_12 = alg_hold(v_tests), alg_invoke(q_12, "Add", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))));
                                    alg_hold_top = rh_981;
                                    (void)(alg_hold((q_13 = alg_hold(v_byname), q_14 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_13, "Put", (Value[]){q_14, v_thestmt}, 2))));
                                    alg_hold_top = rh_981;
                                    (void)(alg_hold((q_15 = alg_hold(v_declaredin), q_16 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_15, "Put", (Value[]){q_16, v_scope}, 2))));
                                    alg_hold_top = rh_981;
                                    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_files, "Contains", (Value[]){v_file}, 1)))))) {
                                        {
                                            int32_t rh_982 = alg_hold_top;
                                            (void)(alg_hold(alg_invoke(v_files, "Add", (Value[]){v_file}, 1)));
                                            alg_hold_top = rh_982;
                                            (void)(alg_hold((q_17 = alg_hold(v_byfile), q_18 = alg_hold(v_file), alg_invoke(q_17, "Put", (Value[]){q_18, alg_hold(alg_list())}, 2))));
                                            alg_hold_top = rh_982;
                                        }
                                    }
                                    alg_hold_top = rh_981;
                                    (void)(alg_hold((q_19 = alg_hold((alg_hold(alg_cast_kind(alg_invoke(v_byfile, "Get", (Value[]){v_file}, 1), ALG_KIND_LIST, "List")))), alg_invoke(q_19, "Add", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))));
                                    alg_hold_top = rh_981;
                                }
                            }
                            alg_hold_top = rh_980;
                        }
                    } else {
                        if (alg_truthy(alg_hold((or_slots[15] = v_define, !alg_truthy(or_slots[15]) ? or_slots[15] : (alg_hold((or_slots[14] = alg_hold((or_slots[13] = alg_hold((or_slots[12] = alg_hold((or_slots[11] = alg_is_class(v_thestmt, k_classstmt), alg_truthy(or_slots[11]) ? or_slots[11] : alg_is_class(v_thestmt, k_objectstmt))), alg_truthy(or_slots[12]) ? or_slots[12] : alg_is_class(v_thestmt, k_enumstmt))), alg_truthy(or_slots[13]) ? or_slots[13] : alg_is_class(v_thestmt, k_vargroupstmt))), alg_truthy(or_slots[14]) ? or_slots[14] : alg_is_class(v_thestmt, k_varstmt)))))))) {
                            (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){v_thestmt}, 1)));
                        }
                    }
                }
                alg_hold_top = rh_976;
            }
            alg_root_top = rt_975;
        }
        alg_root_top = rt_974;
    }
    alg_hold_top = rh_973;
    Value ret_94 = alg_nil();
    alg_root_top = rt_base;
    return ret_94;
}

static Value m_interpreter_runtests_2_list_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    volatile Value v_filename = alg_widen(args[1], "String");
    (void)v_filename;
    alg_root(&v_filename, 1);
    int32_t rh_983 = alg_hold_top;
    volatile Value v_tests = alg_nil();
    (void)v_tests;
    alg_root(&v_tests, 1);
    alg_hold_top = rh_983;
    volatile Value v_passed = alg_nil();
    (void)v_passed;
    alg_root(&v_passed, 1);
    alg_hold_top = rh_983;
    volatile Value v_failed = alg_nil();
    (void)v_failed;
    alg_root(&v_failed, 1);
    alg_hold_top = rh_983;
    (void)(alg_set_property(v_this, "RootFile", alg_hold(alg_str(v_filename))));
    alg_hold_top = rh_983;
    (void)(alg_hold(alg_invoke(v_this, "RegisterRoot", NULL, 0)));
    alg_hold_top = rh_983;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_0, "Define", (Value[]){alg_literal("AssertTrue"), alg_hold(alg_new(k_native, (Value[]){alg_literal("AssertTrue"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_983;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_1, "Define", (Value[]){alg_literal("AssertEqual"), alg_hold(alg_new(k_native, (Value[]){alg_literal("AssertEqual"), alg_int(2)}, 2))}, 2))));
    alg_hold_top = rh_983;
    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Builtins")), alg_invoke(q_2, "Define", (Value[]){alg_literal("Fail"), alg_hold(alg_new(k_native, (Value[]){alg_literal("Fail"), alg_int(1)}, 2))}, 2))));
    alg_hold_top = rh_983;
    (void)(alg_hold(f_suppressoutput(NULL, (Value[]){alg_bool(true)}, 1)));
    alg_hold_top = rh_983;
    (void)((v_tests = alg_hold(alg_list())));
    alg_hold_top = rh_983;
    volatile Value v_byname = alg_hold(alg_hold(alg_map()));
    (void)v_byname;
    alg_root(&v_byname, 1);
    alg_hold_top = rh_983;
    volatile Value v_declaredin = alg_hold(alg_hold(alg_map()));
    (void)v_declaredin;
    alg_root(&v_declaredin, 1);
    alg_hold_top = rh_983;
    volatile Value v_files = alg_hold(alg_list());
    (void)v_files;
    alg_root(&v_files, 1);
    alg_hold_top = rh_983;
    volatile Value v_byfile = alg_hold(alg_hold(alg_map()));
    (void)v_byfile;
    alg_root(&v_byfile, 1);
    alg_hold_top = rh_983;
    volatile Value v_hoisted = alg_hold(alg_set());
    (void)v_hoisted;
    alg_root(&v_hoisted, 1);
    alg_hold_top = rh_983;
    (void)(alg_hold(alg_invoke(v_hoisted, "Add", (Value[]){v_filename}, 1)));
    alg_hold_top = rh_983;
    (void)(alg_hold(alg_invoke(v_this, "HoistTests", (Value[]){v_statements, v_tests, v_byname, alg_bool(true), alg_property(v_this, "Globals"), v_declaredin, v_filename, v_files, v_byfile, v_hoisted, alg_bool(true)}, 11)));
    alg_hold_top = rh_983;
    (void)(alg_writeln(alg_hold(f_testopening(NULL, (Value[]){alg_hold(alg_property(v_tests, "Length"))}, 1))));
    alg_hold_top = rh_983;
    (void)((v_passed = alg_int(0)));
    alg_hold_top = rh_983;
    (void)((v_failed = alg_int(0)));
    alg_hold_top = rh_983;
    volatile Value v_ordered = alg_hold(alg_list());
    (void)v_ordered;
    alg_root(&v_ordered, 1);
    alg_hold_top = rh_983;
    {
        int32_t rt_984 = alg_root_top;
        volatile Value loop_95 = alg_iterable(v_files);
        (void)loop_95;
        alg_root(&loop_95, 1);
        for (volatile int32_t at_95 = 0; alg_iterable_more(loop_95, at_95); at_95++) {
            alg_safe_point();
            int32_t rt_985 = alg_root_top;
            volatile Value v_file = alg_iterable_at(loop_95, at_95);
            (void)v_file;
            alg_root(&v_file, 1);
            {
                int32_t rt_986 = alg_root_top;
                int32_t rh_987 = alg_hold_top;
                volatile Value v_group = alg_hold(alg_cast_kind(alg_invoke(v_byfile, "Get", (Value[]){v_file}, 1), ALG_KIND_LIST, "List"));
                (void)v_group;
                alg_root(&v_group, 1);
                alg_hold_top = rh_987;
                (void)(alg_hold(alg_invoke(v_group, "Sort", NULL, 0)));
                alg_hold_top = rh_987;
                (void)(alg_hold(alg_invoke(v_ordered, "Add", (Value[]){v_file}, 1)));
                alg_hold_top = rh_987;
                {
                    int32_t rt_988 = alg_root_top;
                    volatile Value loop_96 = alg_iterable(v_group);
                    (void)loop_96;
                    alg_root(&loop_96, 1);
                    for (volatile int32_t at_96 = 0; alg_iterable_more(loop_96, at_96); at_96++) {
                        alg_safe_point();
                        int32_t rt_989 = alg_root_top;
                        volatile Value v_each = alg_iterable_at(loop_96, at_96);
                        (void)v_each;
                        alg_root(&v_each, 1);
                        (void)(alg_hold(alg_invoke(v_ordered, "Add", (Value[]){v_each}, 1)));
                        alg_root_top = rt_989;
                    }
                    alg_root_top = rt_988;
                }
                alg_hold_top = rh_987;
                alg_root_top = rt_986;
            }
            alg_root_top = rt_985;
        }
        alg_root_top = rt_984;
    }
    alg_hold_top = rh_983;
    {
        int32_t rt_990 = alg_root_top;
        int32_t rh_991 = alg_hold_top;
        volatile Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_991;
        {
            int32_t rh_992 = alg_hold_top;
            for (; (alg_hold_top = rh_992, alg_truthy(alg_hold((q_3 = alg_hold(v_i), alg_less(q_3, alg_hold(alg_property(v_ordered, "Length"))))))); (alg_hold_top = rh_992, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_993 = alg_hold_top;
                    if (alg_truthy(alg_hold(alg_not(alg_hold((q_4 = alg_hold(v_byname), alg_invoke(q_4, "Contains", (Value[]){alg_hold(alg_subscript_get(v_ordered, v_i))}, 1))))))) {
                        {
                            int32_t rh_994 = alg_hold_top;
                            if (alg_truthy(alg_hold(alg_greater(v_i, alg_int(0))))) {
                                (void)(alg_writeln((alg_declared(d_infoVtag, "INFO_TAG"), v_infoVtag)));
                            }
                            alg_hold_top = rh_994;
                            (void)(alg_writeln(alg_hold(f_testbanner(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_ordered, v_i))))}, 1))));
                            alg_hold_top = rh_994;
                        }
                    } else {
                        {
                            int32_t rt_995 = alg_root_top;
                            int32_t rh_996 = alg_hold_top;
                            volatile Value v_thetest = alg_hold((q_5 = alg_hold(v_byname), alg_invoke(q_5, "Get", (Value[]){alg_hold(alg_subscript_get(v_ordered, v_i))}, 1)));
                            (void)v_thetest;
                            alg_root(&v_thetest, 1);
                            alg_hold_top = rh_996;
                            volatile Value v_name = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thetest, "Name")), "Literal"))));
                            (void)v_name;
                            alg_root(&v_name, 1);
                            alg_hold_top = rh_996;
                            {
                                AlgFrame frame_97;
                                alg_push_frame(&frame_97);
                                if (ALG_SETJMP(frame_97.jump) == 0) {
                                    {
                                        int32_t rt_997 = alg_root_top;
                                        int32_t rh_998 = alg_hold_top;
                                        volatile Value v_scope = alg_property(v_this, "Globals");
                                        (void)v_scope;
                                        alg_root(&v_scope, 1);
                                        alg_hold_top = rh_998;
                                        if (alg_truthy(alg_hold((q_6 = alg_hold(v_declaredin), alg_invoke(q_6, "Contains", (Value[]){alg_hold(alg_subscript_get(v_ordered, v_i))}, 1))))) {
                                            (void)((v_scope = alg_hold(alg_cast_class((q_7 = alg_hold(v_declaredin), alg_invoke(q_7, "Get", (Value[]){alg_hold(alg_subscript_get(v_ordered, v_i))}, 1)), k_environment, "Environment"))));
                                        }
                                        alg_hold_top = rh_998;
                                        volatile Value v_body = alg_hold((q_8 = alg_hold(v_scope), alg_invoke(q_8, "Get", (Value[]){alg_hold(alg_property(v_thetest, "Name"))}, 1)));
                                        (void)v_body;
                                        alg_root(&v_body, 1);
                                        alg_hold_top = rh_998;
                                        (void)(alg_hold((q_9 = alg_hold(v_body), q_10 = alg_hold(v_this), alg_invoke(q_9, "Call", (Value[]){q_10, alg_hold(alg_list())}, 2))));
                                        alg_hold_top = rh_998;
                                        (void)((v_passed = alg_hold(alg_add(v_passed, alg_int(1)))));
                                        alg_hold_top = rh_998;
                                        (void)(alg_writeln(alg_hold(f_testline(NULL, (Value[]){v_name, alg_literal("PASS")}, 2))));
                                        alg_hold_top = rh_998;
                                        alg_root_top = rt_997;
                                    }
                                    alg_pop_frame();
                                }
                                else {
                                    if (alg_closing(frame_97.raised)) {
                                        alg_raise(frame_97.raised);
                                    }
                                    else {
                                        static const char *names_97[] = {"String", "Raised"};
                                        int32_t which_97 = alg_handler(frame_97.raised, names_97, 2);
                                        if (which_97 == 0) {
                                            {
                                                int32_t rt_999 = alg_root_top;
                                                volatile Value v_e = frame_97.raised;
                                                (void)v_e;
                                                alg_root(&v_e, 1);
                                                {
                                                    int32_t rh_1000 = alg_hold_top;
                                                    (void)((v_failed = alg_hold(alg_add(v_failed, alg_int(1)))));
                                                    alg_hold_top = rh_1000;
                                                    (void)(alg_writeln(alg_hold(f_testline(NULL, (Value[]){v_name, alg_literal("FAIL")}, 2))));
                                                    alg_hold_top = rh_1000;
                                                    (void)(alg_writeln(alg_hold(f_testfailure(NULL, (Value[]){v_filename, v_e}, 2))));
                                                    alg_hold_top = rh_1000;
                                                }
                                                alg_root_top = rt_999;
                                            }
                                        }
                                        else if (which_97 == 1) {
                                            {
                                                int32_t rt_1001 = alg_root_top;
                                                volatile Value v_e = frame_97.raised;
                                                (void)v_e;
                                                alg_root(&v_e, 1);
                                                {
                                                    int32_t rh_1002 = alg_hold_top;
                                                    (void)((v_failed = alg_hold(alg_add(v_failed, alg_int(1)))));
                                                    alg_hold_top = rh_1002;
                                                    (void)(alg_writeln(alg_hold(f_testline(NULL, (Value[]){v_name, alg_literal("FAIL")}, 2))));
                                                    alg_hold_top = rh_1002;
                                                    (void)(alg_writeln(alg_hold((q_11 = alg_hold(v_filename), f_testfailure(NULL, (Value[]){q_11, alg_hold(f_uncaughttext(NULL, (Value[]){alg_hold(alg_property(v_e, "Value"))}, 1))}, 2)))));
                                                    alg_hold_top = rh_1002;
                                                }
                                                alg_root_top = rt_1001;
                                            }
                                        }
                                        else {
                                            alg_raise(frame_97.raised);
                                        }
                                    }
                                }
                            }
                            alg_hold_top = rh_996;
                            alg_root_top = rt_995;
                        }
                    }
                    alg_hold_top = rh_993;
                }
            }
        }
        alg_hold_top = rh_991;
        alg_root_top = rt_990;
    }
    alg_hold_top = rh_983;
    (void)(alg_writeln((alg_declared(d_infoVtag, "INFO_TAG"), v_infoVtag)));
    alg_hold_top = rh_983;
    (void)(alg_writeln(alg_hold(f_testtotals(NULL, (Value[]){v_passed, v_failed}, 2))));
    alg_hold_top = rh_983;
    volatile Value ret_98 = v_failed;
    alg_root_top = rt_base;
    return ret_98;
    alg_hold_top = rh_983;
    volatile Value ret_99 = alg_nil();
    alg_root_top = rt_base;
    return ret_99;
}

static Value m_interpreter_visitliteral_1_literalexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "LiteralExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1003 = alg_hold_top;
    Value ret_100 = alg_hold(alg_property(v_theexpr, "Value"));
    alg_root_top = rt_base;
    return ret_100;
    alg_hold_top = rh_1003;
    Value ret_101 = alg_nil();
    alg_root_top = rt_base;
    return ret_101;
}

static Value m_interpreter_visitlogical_1_logicalexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "LogicalExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1004 = alg_hold_top;
    Value v_left = alg_nil();
    (void)v_left;
    alg_root(&v_left, 1);
    alg_hold_top = rh_1004;
    (void)((v_left = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1))));
    alg_hold_top = rh_1004;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_0, e_tokentype_tokenVor))))) {
        {
            int32_t rh_1005 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_invoke(v_this, "IsTruthy", (Value[]){v_left}, 1)))) {
                Value ret_102 = v_left;
                alg_root_top = rt_base;
                return ret_102;
            }
            alg_hold_top = rh_1005;
        }
    } else {
        if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsTruthy", (Value[]){v_left}, 1)))))) {
            Value ret_103 = v_left;
            alg_root_top = rt_base;
            return ret_103;
        }
    }
    alg_hold_top = rh_1004;
    Value ret_104 = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1));
    alg_root_top = rt_base;
    return ret_104;
    alg_hold_top = rh_1004;
    Value ret_105 = alg_nil();
    alg_root_top = rt_base;
    return ret_105;
}

static Value m_interpreter_visitgrouping_1_groupingexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "GroupingExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1006 = alg_hold_top;
    Value ret_106 = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1));
    alg_root_top = rt_base;
    return ret_106;
    alg_hold_top = rh_1006;
    Value ret_107 = alg_nil();
    alg_root_top = rt_base;
    return ret_107;
}

static Value m_interpreter_visitguard_1_guardexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "GuardExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1007 = alg_hold_top;
    Value v_receiver = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1));
    (void)v_receiver;
    alg_root(&v_receiver, 1);
    alg_hold_top = rh_1007;
    if (alg_truthy(alg_hold(alg_equal(v_receiver, alg_nil())))) {
        Value ret_108 = (alg_declared(d_chainVstopped, "CHAIN_STOPPED"), v_chainVstopped);
        alg_root_top = rt_base;
        return ret_108;
    }
    alg_hold_top = rh_1007;
    Value ret_109 = v_receiver;
    alg_root_top = rt_base;
    return ret_109;
    alg_hold_top = rh_1007;
    Value ret_110 = alg_nil();
    alg_root_top = rt_base;
    return ret_110;
}

static Value m_interpreter_visitchain_1_chainexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "ChainExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1008 = alg_hold_top;
    Value v_answer = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1));
    (void)v_answer;
    alg_root(&v_answer, 1);
    alg_hold_top = rh_1008;
    if (alg_truthy(alg_is_class(v_answer, k_chainstop))) {
        Value ret_111 = alg_nil();
        alg_root_top = rt_base;
        return ret_111;
    }
    alg_hold_top = rh_1008;
    Value ret_112 = v_answer;
    alg_root_top = rt_base;
    return ret_112;
    alg_hold_top = rh_1008;
    Value ret_113 = alg_nil();
    alg_root_top = rt_base;
    return ret_113;
}

static Value m_interpreter_visitunary_1_unaryexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "UnaryExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1009 = alg_hold_top;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_1009;
    (void)((v_right = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))));
    alg_hold_top = rh_1009;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_0, e_tokentype_tokenVminus))))) {
        {
            int32_t rh_1010 = alg_hold_top;
            if (alg_truthy(alg_is_class(v_right, k_objinstance))) {
                {
                    int32_t rt_1011 = alg_root_top;
                    int32_t rh_1012 = alg_hold_top;
                    Value v_negate = alg_hold(alg_invoke(alg_hold(alg_property(v_right, "Klass")), "MethodOfArity", (Value[]){alg_char_value(45), alg_int(0)}, 2));
                    (void)v_negate;
                    alg_root(&v_negate, 1);
                    alg_hold_top = rh_1012;
                    if (alg_truthy(alg_hold(alg_not_equal(v_negate, alg_nil())))) {
                        Value ret_114 = alg_hold((q_1 = alg_hold(alg_invoke(v_negate, "Bind", (Value[]){v_right}, 1)), q_2 = alg_hold(v_this), alg_invoke(q_1, "Call", (Value[]){q_2, alg_hold(alg_list())}, 2)));
                        alg_root_top = rt_base;
                        return ret_114;
                    }
                    alg_hold_top = rh_1012;
                    alg_root_top = rt_1011;
                }
            }
            alg_hold_top = rh_1010;
            Value ret_115 = alg_hold(alg_negate(v_right));
            alg_root_top = rt_base;
            return ret_115;
            alg_hold_top = rh_1010;
        }
    } else {
        if (alg_truthy(alg_hold((q_3 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_3, e_tokentype_tokenVnot))))) {
            Value ret_116 = alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsTruthy", (Value[]){v_right}, 1))));
            alg_root_top = rt_base;
            return ret_116;
        } else {
            if (alg_truthy(alg_hold((q_4 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_4, e_tokentype_tokenVtilde))))) {
                {
                    int32_t rh_1013 = alg_hold_top;
                    if (alg_truthy(alg_is_class(v_right, k_objinstance))) {
                        {
                            int32_t rt_1014 = alg_root_top;
                            int32_t rh_1015 = alg_hold_top;
                            Value v_invert = alg_hold(alg_invoke(alg_hold(alg_property(v_right, "Klass")), "MethodOfArity", (Value[]){alg_char_value(126), alg_int(0)}, 2));
                            (void)v_invert;
                            alg_root(&v_invert, 1);
                            alg_hold_top = rh_1015;
                            if (alg_truthy(alg_hold(alg_not_equal(v_invert, alg_nil())))) {
                                Value ret_117 = alg_hold((q_5 = alg_hold(alg_invoke(v_invert, "Bind", (Value[]){v_right}, 1)), q_6 = alg_hold(v_this), alg_invoke(q_5, "Call", (Value[]){q_6, alg_hold(alg_list())}, 2)));
                                alg_root_top = rt_base;
                                return ret_117;
                            }
                            alg_hold_top = rh_1015;
                            alg_root_top = rt_1014;
                        }
                    }
                    alg_hold_top = rh_1013;
                    Value ret_118 = alg_hold(alg_bit_not(v_right));
                    alg_root_top = rt_base;
                    return ret_118;
                    alg_hold_top = rh_1013;
                }
            }
        }
    }
    alg_hold_top = rh_1009;
    Value ret_119 = alg_nil();
    alg_root_top = rt_base;
    return ret_119;
}

static Value m_interpreter_visitcollectionexpr_1_collectionexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "CollectionExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1016 = alg_hold_top;
    Value v_result = alg_nil();
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_1016;
    if (alg_truthy(alg_hold(alg_property(v_theexpr, "IsMap")))) {
        {
            int32_t rh_1017 = alg_hold_top;
            (void)((v_result = alg_hold(alg_new(k_objcollection, (Value[]){alg_literal("Map")}, 1))));
            alg_hold_top = rh_1017;
            {
                int32_t rt_1018 = alg_root_top;
                int32_t rh_1019 = alg_hold_top;
                Value v_i = alg_int(0);
                (void)v_i;
                alg_root(&v_i, 1);
                alg_hold_top = rh_1019;
                {
                    int32_t rh_1020 = alg_hold_top;
                    for (; (alg_hold_top = rh_1020, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Keys")), "Length"))))))); (alg_hold_top = rh_1020, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                        alg_safe_point();
                        (void)(alg_hold((q_3 = alg_hold(alg_property(v_result, "Pairs")), q_4 = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold((q_1 = alg_hold(alg_property(v_theexpr, "Keys")), alg_subscript_get(q_1, v_i)))}, 1)), alg_invoke(q_3, "Put", (Value[]){q_4, alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold((q_2 = alg_hold(alg_property(v_theexpr, "Values")), alg_subscript_get(q_2, v_i)))}, 1))}, 2))));
                    }
                }
                alg_hold_top = rh_1019;
                alg_root_top = rt_1018;
            }
            alg_hold_top = rh_1017;
            Value ret_120 = v_result;
            alg_root_top = rt_base;
            return ret_120;
            alg_hold_top = rh_1017;
        }
    }
    alg_hold_top = rh_1016;
    (void)((v_result = alg_hold(alg_new(k_objcollection, (Value[]){alg_literal("List")}, 1))));
    alg_hold_top = rh_1016;
    {
        int32_t rt_1021 = alg_root_top;
        Value loop_121 = alg_iterable(alg_hold(alg_property(v_theexpr, "Values")));
        (void)loop_121;
        alg_root(&loop_121, 1);
        for (int32_t at_121 = 0; alg_iterable_more(loop_121, at_121); at_121++) {
            alg_safe_point();
            int32_t rt_1022 = alg_root_top;
            Value v_value = alg_iterable_at(loop_121, at_121);
            (void)v_value;
            alg_root(&v_value, 1);
            (void)(alg_hold((q_5 = alg_hold(alg_property(v_result, "Items")), alg_invoke(q_5, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){v_value}, 1))}, 1))));
            alg_root_top = rt_1022;
        }
        alg_root_top = rt_1021;
    }
    alg_hold_top = rh_1016;
    Value ret_122 = v_result;
    alg_root_top = rt_base;
    return ret_122;
    alg_hold_top = rh_1016;
    Value ret_123 = alg_nil();
    alg_root_top = rt_base;
    return ret_123;
}

static Value m_interpreter_visitsubscriptexpr_1_subscriptexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "SubscriptExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1023 = alg_hold_top;
    Value v_target = alg_nil();
    (void)v_target;
    alg_root(&v_target, 1);
    alg_hold_top = rh_1023;
    Value v_index = alg_nil();
    (void)v_index;
    alg_root(&v_index, 1);
    alg_hold_top = rh_1023;
    (void)((v_target = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1))));
    alg_hold_top = rh_1023;
    if (alg_truthy(alg_is_class(v_target, k_chainstop))) {
        Value ret_124 = v_target;
        alg_root_top = rt_base;
        return ret_124;
    }
    alg_hold_top = rh_1023;
    (void)((v_index = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1))));
    alg_hold_top = rh_1023;
    if (alg_truthy(alg_is_class(v_target, k_objcollection))) {
        Value ret_125 = alg_hold(alg_invoke(v_target, "At", (Value[]){v_index}, 1));
        alg_root_top = rt_base;
        return ret_125;
    }
    alg_hold_top = rh_1023;
    if (alg_truthy(alg_is_class(v_target, k_objbuffer))) {
        Value ret_126 = alg_hold(alg_invoke(v_target, "At", (Value[]){v_index}, 1));
        alg_root_top = rt_base;
        return ret_126;
    }
    alg_hold_top = rh_1023;
    if (alg_truthy(alg_is_class(v_target, k_objinstance))) {
        {
            int32_t rt_1024 = alg_root_top;
            int32_t rh_1025 = alg_hold_top;
            Value v_reader = alg_hold(alg_invoke(alg_hold(alg_property(v_target, "Klass")), "MethodOfArity", (Value[]){alg_literal("get"), alg_int(1)}, 2));
            (void)v_reader;
            alg_root(&v_reader, 1);
            alg_hold_top = rh_1025;
            if (alg_truthy(alg_hold(alg_not_equal(v_reader, alg_nil())))) {
                Value ret_127 = alg_hold((q_0 = alg_hold(alg_invoke(v_reader, "Bind", (Value[]){v_target}, 1)), q_1 = alg_hold(v_this), alg_invoke(q_0, "Call", (Value[]){q_1, alg_hold(alg_list_keep(alg_hold(alg_list()), v_index))}, 2)));
                alg_root_top = rt_base;
                return ret_127;
            }
            alg_hold_top = rh_1025;
            alg_root_top = rt_1024;
        }
    }
    alg_hold_top = rh_1023;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsText", (Value[]){v_target}, 1)))) {
        Value ret_128 = alg_hold((q_2 = alg_hold(alg_str(v_target)), alg_subscript_get(q_2, v_index)));
        alg_root_top = rt_base;
        return ret_128;
    }
    alg_hold_top = rh_1023;
    alg_raise(alg_literal("Subscript target should be an ordinal."));
    alg_hold_top = rh_1023;
    Value ret_129 = alg_nil();
    alg_root_top = rt_base;
    return ret_129;
}

static Value m_interpreter_visitsetsubscriptexpr_1_setsubscriptexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "SetSubscriptExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1026 = alg_hold_top;
    Value v_target = alg_nil();
    (void)v_target;
    alg_root(&v_target, 1);
    alg_hold_top = rh_1026;
    Value v_index = alg_nil();
    (void)v_index;
    alg_root(&v_index, 1);
    alg_hold_top = rh_1026;
    Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_1026;
    (void)((v_target = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1))));
    alg_hold_top = rh_1026;
    (void)((v_index = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1))));
    alg_hold_top = rh_1026;
    (void)((v_value = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1))));
    alg_hold_top = rh_1026;
    if (alg_truthy(alg_is_class(v_target, k_objcollection))) {
        Value ret_130 = alg_hold(alg_invoke(v_target, "PutAt", (Value[]){v_index, v_value}, 2));
        alg_root_top = rt_base;
        return ret_130;
    }
    alg_hold_top = rh_1026;
    if (alg_truthy(alg_is_class(v_target, k_objbuffer))) {
        Value ret_131 = alg_hold(alg_invoke(v_target, "PutAt", (Value[]){v_index, v_value}, 2));
        alg_root_top = rt_base;
        return ret_131;
    }
    alg_hold_top = rh_1026;
    if (alg_truthy(alg_is_class(v_target, k_objinstance))) {
        {
            int32_t rt_1027 = alg_root_top;
            int32_t rh_1028 = alg_hold_top;
            Value v_writer = alg_hold(alg_invoke(alg_hold(alg_property(v_target, "Klass")), "MethodOfArity", (Value[]){alg_literal("put"), alg_int(2)}, 2));
            (void)v_writer;
            alg_root(&v_writer, 1);
            alg_hold_top = rh_1028;
            if (alg_truthy(alg_hold(alg_not_equal(v_writer, alg_nil())))) {
                Value ret_132 = alg_hold((q_0 = alg_hold(alg_invoke(v_writer, "Bind", (Value[]){v_target}, 1)), q_1 = alg_hold(v_this), alg_invoke(q_0, "Call", (Value[]){q_1, alg_hold(alg_list_keep(alg_list_keep(alg_hold(alg_list()), v_index), v_value))}, 2)));
                alg_root_top = rt_base;
                return ret_132;
            }
            alg_hold_top = rh_1028;
            alg_root_top = rt_1027;
        }
    }
    alg_hold_top = rh_1026;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsText", (Value[]){v_target}, 1)))) {
        alg_raise(alg_literal("Strings are immutable."));
    }
    alg_hold_top = rh_1026;
    alg_raise(alg_literal("Subscript target should be an ordinal."));
    alg_hold_top = rh_1026;
    Value ret_133 = alg_nil();
    alg_root_top = rt_base;
    return ret_133;
}

static Value m_interpreter_istext_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_obj = args[0];
    (void)v_obj;
    alg_root(&v_obj, 1);
    int32_t rh_1029 = alg_hold_top;
    Value ret_134 = alg_hold((or_slots[16] = alg_is_kind(v_obj, ALG_KIND_STRING), alg_truthy(or_slots[16]) ? or_slots[16] : alg_is_kind(v_obj, ALG_KIND_CHAR)));
    alg_root_top = rt_base;
    return ret_134;
    alg_hold_top = rh_1029;
    Value ret_135 = alg_nil();
    alg_root_top = rt_base;
    return ret_135;
}

static Value m_interpreter_insubrange_2_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    Value v_thename = alg_widen(args[1], "String");
    (void)v_thename;
    alg_root(&v_thename, 1);
    int32_t rh_1030 = alg_hold_top;
    Value v_at = alg_nil();
    (void)v_at;
    alg_root(&v_at, 1);
    alg_hold_top = rh_1030;
    if (alg_truthy(alg_hold(alg_not((alg_is_kind(v_value, ALG_KIND_INTEGER)))))) {
        Value ret_136 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_136;
    }
    alg_hold_top = rh_1030;
    (void)((v_at = alg_hold(f_subrangeindex(NULL, (Value[]){v_thename}, 1))));
    alg_hold_top = rh_1030;
    Value ret_137 = alg_hold((or_slots[17] = alg_hold((q_0 = alg_hold(v_value), alg_greater_equal(q_0, alg_hold(alg_subscript_get((alg_declared(d_subrangeVlows, "SUBRANGE_LOWS"), v_subrangeVlows), v_at))))), !alg_truthy(or_slots[17]) ? or_slots[17] : alg_hold((q_1 = alg_hold(v_value), alg_less_equal(q_1, alg_hold(alg_subscript_get((alg_declared(d_subrangeVhighs, "SUBRANGE_HIGHS"), v_subrangeVhighs), v_at)))))));
    alg_root_top = rt_base;
    return ret_137;
    alg_hold_top = rh_1030;
    Value ret_138 = alg_nil();
    alg_root_top = rt_base;
    return ret_138;
}

static Value m_interpreter_satisfiestype_2_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    Value v_thename = alg_widen(args[1], "String");
    (void)v_thename;
    alg_root(&v_thename, 1);
    int32_t rh_1031 = alg_hold_top;
    if (alg_truthy(alg_hold(f_issubrange(NULL, (Value[]){v_thename}, 1)))) {
        Value ret_139 = alg_hold(alg_invoke(v_this, "InSubrange", (Value[]){v_value, v_thename}, 2));
        alg_root_top = rt_base;
        return ret_139;
    }
    alg_hold_top = rh_1031;
    Value v_wanted = alg_hold(f_canonicaltype(NULL, (Value[]){v_thename}, 1));
    (void)v_wanted;
    alg_root(&v_wanted, 1);
    alg_hold_top = rh_1031;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_to_lower(alg_hold(f_typenameof(NULL, (Value[]){v_value}, 1)))), alg_equal(q_0, alg_hold(alg_to_lower(v_wanted))))))) {
        Value ret_140 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_140;
    }
    alg_hold_top = rh_1031;
    Value ret_141 = alg_hold(f_inheritsfrom(NULL, (Value[]){v_value, v_wanted}, 2));
    alg_root_top = rt_base;
    return ret_141;
    alg_hold_top = rh_1031;
    Value ret_142 = alg_nil();
    alg_root_top = rt_base;
    return ret_142;
}

static Value m_interpreter_visitisexpr_1_isexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "IsExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1032 = alg_hold_top;
    Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_1032;
    (void)((v_value = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1))));
    alg_hold_top = rh_1032;
    if (alg_truthy(alg_hold(alg_equal(v_value, alg_nil())))) {
        Value ret_143 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_143;
    }
    alg_hold_top = rh_1032;
    Value ret_144 = alg_hold((q_0 = alg_hold(v_value), alg_invoke(v_this, "SatisfiesType", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "TypeName")), "Lexeme"))))}, 2)));
    alg_root_top = rt_base;
    return ret_144;
    alg_hold_top = rh_1032;
    Value ret_145 = alg_nil();
    alg_root_top = rt_base;
    return ret_145;
}

static Value m_interpreter_visitvariableexpr_1_variableexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_theexpr = alg_widen(args[0], "VariableExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1033 = alg_hold_top;
    volatile Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1033;
    volatile Value v_called = alg_nil();
    (void)v_called;
    alg_root(&v_called, 1);
    alg_hold_top = rh_1033;
    (void)((v_called = alg_property(v_this, "BareIsCallee")));
    alg_hold_top = rh_1033;
    (void)(alg_set_property(v_this, "BareIsCallee", alg_bool(false)));
    alg_hold_top = rh_1033;
    {
        AlgFrame frame_146;
        alg_push_frame(&frame_146);
        if (ALG_SETJMP(frame_146.jump) == 0) {
            {
                int32_t rh_1034 = alg_hold_top;
                (void)((v_found = alg_hold((q_0 = alg_hold(alg_property(v_theexpr, "Name")), alg_invoke(v_this, "LookupVariable", (Value[]){q_0, v_theexpr}, 2)))));
                alg_hold_top = rh_1034;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_146.raised)) {
                alg_raise(frame_146.raised);
            }
            else {
                static const char *names_146[] = {"String"};
                int32_t which_146 = alg_handler(frame_146.raised, names_146, 1);
                if (which_146 == 0) {
                    {
                        int32_t rt_1035 = alg_root_top;
                        volatile Value v_e = frame_146.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        volatile Value ret_147 = alg_hold((q_1 = alg_hold(alg_property(v_theexpr, "Name")), alg_invoke(v_this, "ThisField", (Value[]){q_1, v_e}, 2)));
                        alg_root_top = rt_base;
                        return ret_147;
                        alg_root_top = rt_1035;
                    }
                }
                else {
                    alg_raise(frame_146.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1033;
    if (alg_truthy(alg_hold((or_slots[18] = alg_is_class(v_found, k_native), !alg_truthy(or_slots[18]) ? or_slots[18] : v_called)))) {
        {
            AlgFrame frame_148;
            alg_push_frame(&frame_148);
            if (ALG_SETJMP(frame_148.jump) == 0) {
                {
                    int32_t rh_1036 = alg_hold_top;
                    volatile Value ret_149 = alg_hold(alg_invoke(v_this, "ReceiverMember", (Value[]){alg_hold(alg_property(v_theexpr, "Name"))}, 1));
                    alg_pop_frame();
                    alg_root_top = rt_base;
                    return ret_149;
                    alg_hold_top = rh_1036;
                }
                alg_pop_frame();
            }
            else {
                if (alg_closing(frame_148.raised)) {
                    alg_raise(frame_148.raised);
                }
                else {
                    static const char *names_148[] = {"String"};
                    int32_t which_148 = alg_handler(frame_148.raised, names_148, 1);
                    if (which_148 == 0) {
                        {
                            int32_t rt_1037 = alg_root_top;
                            volatile Value v_e = frame_148.raised;
                            (void)v_e;
                            alg_root(&v_e, 1);
                            volatile Value ret_150 = v_found;
                            alg_root_top = rt_base;
                            return ret_150;
                            alg_root_top = rt_1037;
                        }
                    }
                    else {
                        alg_raise(frame_148.raised);
                    }
                }
            }
        }
    }
    alg_hold_top = rh_1033;
    if (alg_truthy(alg_hold((or_slots[19] = alg_is_class(v_found, k_native), alg_truthy(or_slots[19]) ? or_slots[19] : alg_hold(alg_property(v_theexpr, "FieldFirst")))))) {
        {
            AlgFrame frame_151;
            alg_push_frame(&frame_151);
            if (ALG_SETJMP(frame_151.jump) == 0) {
                {
                    int32_t rh_1038 = alg_hold_top;
                    volatile Value ret_152 = alg_hold(alg_invoke(v_this, "ReceiverField", (Value[]){alg_hold(alg_property(v_theexpr, "Name"))}, 1));
                    alg_pop_frame();
                    alg_root_top = rt_base;
                    return ret_152;
                    alg_hold_top = rh_1038;
                }
                alg_pop_frame();
            }
            else {
                if (alg_closing(frame_151.raised)) {
                    alg_raise(frame_151.raised);
                }
                else {
                    static const char *names_151[] = {"String"};
                    int32_t which_151 = alg_handler(frame_151.raised, names_151, 1);
                    if (which_151 == 0) {
                        {
                            int32_t rt_1039 = alg_root_top;
                            volatile Value v_e = frame_151.raised;
                            (void)v_e;
                            alg_root(&v_e, 1);
                            volatile Value ret_153 = v_found;
                            alg_root_top = rt_base;
                            return ret_153;
                            alg_root_top = rt_1039;
                        }
                    }
                    else {
                        alg_raise(frame_151.raised);
                    }
                }
            }
        }
    }
    alg_hold_top = rh_1033;
    volatile Value ret_154 = v_found;
    alg_root_top = rt_base;
    return ret_154;
    alg_hold_top = rh_1033;
    volatile Value ret_155 = alg_nil();
    alg_root_top = rt_base;
    return ret_155;
}

static Value m_interpreter_receiverfield_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1040 = alg_hold_top;
    Value v_obj = alg_nil();
    (void)v_obj;
    alg_root(&v_obj, 1);
    alg_hold_top = rh_1040;
    (void)((v_obj = alg_hold((q_1 = alg_hold(alg_property(v_this, "Env")), alg_invoke(q_1, "Get", (Value[]){alg_hold((q_0 = alg_hold(e_tokentype_tokenVthis), alg_new(k_token, (Value[]){q_0, alg_literal("this"), alg_nil(), alg_hold(alg_property(v_name, "LineNumber"))}, 4)))}, 1)))));
    alg_hold_top = rh_1040;
    Value ret_156 = alg_hold(alg_invoke(v_obj, "GetField", (Value[]){v_name}, 1));
    alg_root_top = rt_base;
    return ret_156;
    alg_hold_top = rh_1040;
    Value ret_157 = alg_nil();
    alg_root_top = rt_base;
    return ret_157;
}

static Value m_interpreter_receivermember_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1041 = alg_hold_top;
    Value v_obj = alg_nil();
    (void)v_obj;
    alg_root(&v_obj, 1);
    alg_hold_top = rh_1041;
    (void)((v_obj = alg_hold((q_1 = alg_hold(alg_property(v_this, "Env")), alg_invoke(q_1, "Get", (Value[]){alg_hold((q_0 = alg_hold(e_tokentype_tokenVthis), alg_new(k_token, (Value[]){q_0, alg_literal("this"), alg_nil(), alg_hold(alg_property(v_name, "LineNumber"))}, 4)))}, 1)))));
    alg_hold_top = rh_1041;
    Value ret_158 = alg_hold(alg_invoke(v_obj, "Get", (Value[]){v_name}, 1));
    alg_root_top = rt_base;
    return ret_158;
    alg_hold_top = rh_1041;
    Value ret_159 = alg_nil();
    alg_root_top = rt_base;
    return ret_159;
}

static Value m_interpreter_thisfield_2_token_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    volatile Value v_original = alg_widen(args[1], "String");
    (void)v_original;
    alg_root(&v_original, 1);
    int32_t rh_1042 = alg_hold_top;
    volatile Value v_obj = alg_nil();
    (void)v_obj;
    alg_root(&v_obj, 1);
    alg_hold_top = rh_1042;
    {
        AlgFrame frame_160;
        alg_push_frame(&frame_160);
        if (ALG_SETJMP(frame_160.jump) == 0) {
            {
                int32_t rh_1043 = alg_hold_top;
                (void)((v_obj = alg_hold((q_1 = alg_hold(alg_property(v_this, "Env")), alg_invoke(q_1, "Get", (Value[]){alg_hold((q_0 = alg_hold(e_tokentype_tokenVthis), alg_new(k_token, (Value[]){q_0, alg_literal("this"), alg_nil(), alg_hold(alg_property(v_name, "LineNumber"))}, 4)))}, 1)))));
                alg_hold_top = rh_1043;
                volatile Value ret_161 = alg_hold(alg_invoke(v_obj, "Get", (Value[]){v_name}, 1));
                alg_pop_frame();
                alg_root_top = rt_base;
                return ret_161;
                alg_hold_top = rh_1043;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_160.raised)) {
                alg_raise(frame_160.raised);
            }
            else {
                static const char *names_160[] = {"String"};
                int32_t which_160 = alg_handler(frame_160.raised, names_160, 1);
                if (which_160 == 0) {
                    {
                        int32_t rt_1044 = alg_root_top;
                        volatile Value v_e = frame_160.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        alg_raise(v_original);
                        alg_root_top = rt_1044;
                    }
                }
                else {
                    alg_raise(frame_160.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1042;
    volatile Value ret_162 = alg_nil();
    alg_root_top = rt_base;
    return ret_162;
}

static Value m_interpreter_setthisfield_3_token_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    volatile Value v_value = args[1];
    (void)v_value;
    alg_root(&v_value, 1);
    volatile Value v_original = alg_widen(args[2], "String");
    (void)v_original;
    alg_root(&v_original, 1);
    int32_t rh_1045 = alg_hold_top;
    volatile Value v_obj = alg_nil();
    (void)v_obj;
    alg_root(&v_obj, 1);
    alg_hold_top = rh_1045;
    {
        AlgFrame frame_163;
        alg_push_frame(&frame_163);
        if (ALG_SETJMP(frame_163.jump) == 0) {
            {
                int32_t rh_1046 = alg_hold_top;
                (void)((v_obj = alg_hold((q_1 = alg_hold(alg_property(v_this, "Env")), alg_invoke(q_1, "Get", (Value[]){alg_hold((q_0 = alg_hold(e_tokentype_tokenVthis), alg_new(k_token, (Value[]){q_0, alg_literal("this"), alg_nil(), alg_hold(alg_property(v_name, "LineNumber"))}, 4)))}, 1)))));
                alg_hold_top = rh_1046;
                (void)(alg_hold(alg_invoke(v_obj, "Set", (Value[]){v_name, v_value}, 2)));
                alg_hold_top = rh_1046;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_163.raised)) {
                alg_raise(frame_163.raised);
            }
            else {
                static const char *names_163[] = {"String"};
                int32_t which_163 = alg_handler(frame_163.raised, names_163, 1);
                if (which_163 == 0) {
                    {
                        int32_t rt_1047 = alg_root_top;
                        volatile Value v_e = frame_163.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        alg_raise(v_original);
                        alg_root_top = rt_1047;
                    }
                }
                else {
                    alg_raise(frame_163.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1045;
    volatile Value ret_164 = alg_nil();
    alg_root_top = rt_base;
    return ret_164;
}

static Value m_interpreter_setreceiverfield_2_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    volatile Value v_value = args[1];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_1048 = alg_hold_top;
    volatile Value v_obj = alg_nil();
    (void)v_obj;
    alg_root(&v_obj, 1);
    alg_hold_top = rh_1048;
    {
        AlgFrame frame_165;
        alg_push_frame(&frame_165);
        if (ALG_SETJMP(frame_165.jump) == 0) {
            {
                int32_t rh_1049 = alg_hold_top;
                (void)((v_obj = alg_hold((q_1 = alg_hold(alg_property(v_this, "Env")), alg_invoke(q_1, "Get", (Value[]){alg_hold((q_0 = alg_hold(e_tokentype_tokenVthis), alg_new(k_token, (Value[]){q_0, alg_literal("this"), alg_nil(), alg_hold(alg_property(v_name, "LineNumber"))}, 4)))}, 1)))));
                alg_hold_top = rh_1049;
                (void)(alg_hold(alg_invoke(v_obj, "Set", (Value[]){v_name, v_value}, 2)));
                alg_hold_top = rh_1049;
                volatile Value ret_166 = alg_bool(true);
                alg_pop_frame();
                alg_root_top = rt_base;
                return ret_166;
                alg_hold_top = rh_1049;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_165.raised)) {
                alg_raise(frame_165.raised);
            }
            else {
                static const char *names_165[] = {"String"};
                int32_t which_165 = alg_handler(frame_165.raised, names_165, 1);
                if (which_165 == 0) {
                    {
                        int32_t rt_1050 = alg_root_top;
                        volatile Value v_e = frame_165.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        volatile Value ret_167 = alg_bool(false);
                        alg_root_top = rt_base;
                        return ret_167;
                        alg_root_top = rt_1050;
                    }
                }
                else {
                    alg_raise(frame_165.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1048;
    volatile Value ret_168 = alg_nil();
    alg_root_top = rt_base;
    return ret_168;
}

static Value m_interpreter_lookupvariable_2_token_expr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    volatile Value v_theexpr = alg_widen(args[1], "Expr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1051 = alg_hold_top;
    volatile Value v_distance = alg_nil();
    (void)v_distance;
    alg_root(&v_distance, 1);
    alg_hold_top = rh_1051;
    (void)((v_distance = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Locals"), "Get", (Value[]){v_theexpr}, 1), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1051;
    if (alg_truthy(alg_hold(alg_not_equal(v_distance, alg_nil())))) {
        volatile Value ret_169 = alg_hold((q_0 = alg_hold(alg_property(v_this, "Env")), q_1 = alg_hold(v_distance), alg_invoke(q_0, "GetAt", (Value[]){q_1, alg_hold(alg_property(v_name, "Lexeme"))}, 2)));
        alg_root_top = rt_base;
        return ret_169;
    }
    alg_hold_top = rh_1051;
    {
        AlgFrame frame_170;
        alg_push_frame(&frame_170);
        if (ALG_SETJMP(frame_170.jump) == 0) {
            {
                int32_t rh_1052 = alg_hold_top;
                volatile Value ret_171 = alg_hold(alg_invoke(alg_property(v_this, "Env"), "Get", (Value[]){v_name}, 1));
                alg_pop_frame();
                alg_root_top = rt_base;
                return ret_171;
                alg_hold_top = rh_1052;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_170.raised)) {
                alg_raise(frame_170.raised);
            }
            else {
                static const char *names_170[] = {"String"};
                int32_t which_170 = alg_handler(frame_170.raised, names_170, 1);
                if (which_170 == 0) {
                    {
                        int32_t rt_1053 = alg_root_top;
                        volatile Value v_e = frame_170.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        alg_raise(alg_hold(alg_invoke(v_this, "SuggestUnit", (Value[]){v_name, v_e}, 2)));
                        alg_root_top = rt_1053;
                    }
                }
                else {
                    alg_raise(frame_170.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1051;
    volatile Value ret_172 = alg_nil();
    alg_root_top = rt_base;
    return ret_172;
}

static Value m_interpreter_shown_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_1054 = alg_hold_top;
    Value v_method = alg_hold(alg_invoke(alg_hold(alg_property(v_value, "Klass")), "MethodOfArity", (Value[]){alg_literal("tostring"), alg_int(0)}, 2));
    (void)v_method;
    alg_root(&v_method, 1);
    alg_hold_top = rh_1054;
    if (alg_truthy(alg_hold(alg_not_equal(v_method, alg_nil())))) {
        Value ret_173 = alg_hold((q_2 = alg_hold(v_this), f_stringify(NULL, (Value[]){q_2, alg_hold((q_0 = alg_hold(alg_invoke(v_method, "Bind", (Value[]){v_value}, 1)), q_1 = alg_hold(v_this), alg_invoke(q_0, "Call", (Value[]){q_1, alg_hold(alg_list())}, 2)))}, 2)));
        alg_root_top = rt_base;
        return ret_173;
    }
    alg_hold_top = rh_1054;
    Value ret_174 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_value, "Klass")), "Name")))), alg_literal(" instance")));
    alg_root_top = rt_base;
    return ret_174;
    alg_hold_top = rh_1054;
    Value ret_175 = alg_nil();
    alg_root_top = rt_base;
    return ret_175;
}

static Value m_interpreter_suggestunit_2_token_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_message = alg_widen(args[1], "String");
    (void)v_message;
    alg_root(&v_message, 1);
    int32_t rh_1055 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_copy(v_message, alg_int(0), alg_int(19))), alg_literal("Undefined variable "))))) {
        Value ret_176 = alg_hold(alg_str(v_message));
        alg_root_top = rt_base;
        return ret_176;
    }
    alg_hold_top = rh_1055;
    Value v_units = alg_hold(alg_invoke(alg_property(v_this, "UnitsByName"), "Keys", NULL, 0));
    (void)v_units;
    alg_root(&v_units, 1);
    alg_hold_top = rh_1055;
    {
        int32_t rt_1056 = alg_root_top;
        Value loop_177 = alg_iterable(v_units);
        (void)loop_177;
        alg_root(&loop_177, 1);
        for (int32_t at_177 = 0; alg_iterable_more(loop_177, at_177); at_177++) {
            alg_safe_point();
            int32_t rt_1057 = alg_root_top;
            Value v_theunit = alg_iterable_at(loop_177, at_177);
            (void)v_theunit;
            alg_root(&v_theunit, 1);
            {
                int32_t rt_1058 = alg_root_top;
                int32_t rh_1059 = alg_hold_top;
                Value v_moduleenv = alg_hold(alg_cast_class(alg_invoke(alg_property(v_this, "UnitsByName"), "Get", (Value[]){v_theunit}, 1), k_environment, "Environment"));
                (void)v_moduleenv;
                alg_root(&v_moduleenv, 1);
                alg_hold_top = rh_1059;
                if (alg_truthy(alg_hold((or_slots[20] = alg_hold(alg_not_equal(alg_hold(alg_property(v_moduleenv, "Exports")), alg_nil())), !alg_truthy(or_slots[20]) ? or_slots[20] : alg_hold((q_0 = alg_hold(alg_property(v_moduleenv, "Exports")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))))) {
                    Value ret_178 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_str(v_message)), alg_literal(" Unit '"))), alg_add(q_1, alg_hold(alg_str(alg_hold(alg_property(v_moduleenv, "UnitName"))))))), alg_literal("' exports it; this file has no 'uses' for it.")));
                    alg_root_top = rt_base;
                    return ret_178;
                }
                alg_hold_top = rh_1059;
                alg_root_top = rt_1058;
            }
            alg_root_top = rt_1057;
        }
        alg_root_top = rt_1056;
    }
    alg_hold_top = rh_1055;
    if (alg_truthy(alg_hold((or_slots[21] = alg_hold(alg_not_equal(alg_property(v_this, "Env"), alg_property(v_this, "Globals"))), !alg_truthy(or_slots[21]) ? or_slots[21] : alg_hold((q_2 = alg_hold(alg_property(alg_property(v_this, "Globals"), "Values")), alg_invoke(q_2, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))))) {
        Value ret_179 = alg_hold(alg_add(alg_hold(alg_str(v_message)), alg_literal(" The file the program started from declares it, and no file can 'uses' that.")));
        alg_root_top = rt_base;
        return ret_179;
    }
    alg_hold_top = rh_1055;
    Value ret_180 = alg_hold(alg_str(v_message));
    alg_root_top = rt_base;
    return ret_180;
    alg_hold_top = rh_1055;
    Value ret_181 = alg_nil();
    alg_root_top = rt_base;
    return ret_181;
}

static Value m_interpreter_integerdivide_2(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_left = args[0];
    (void)v_left;
    alg_root(&v_left, 1);
    Value v_right = args[1];
    (void)v_right;
    alg_root(&v_right, 1);
    int32_t rh_1060 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[22] = alg_hold(alg_not((alg_is_kind(v_left, ALG_KIND_INTEGER)))), alg_truthy(or_slots[22]) ? or_slots[22] : alg_hold(alg_not((alg_is_kind(v_right, ALG_KIND_INTEGER)))))))) {
        alg_raise(alg_literal("div expects Integers."));
    }
    alg_hold_top = rh_1060;
    if (alg_truthy(alg_hold(alg_equal(v_right, alg_int(0))))) {
        alg_raise(alg_literal("Division by zero."));
    }
    alg_hold_top = rh_1060;
    Value ret_182 = alg_cast_kind((alg_hold(alg_div_int(v_left, v_right))), ALG_KIND_INTEGER, "Integer");
    alg_root_top = rt_base;
    return ret_182;
    alg_hold_top = rh_1060;
    Value ret_183 = alg_nil();
    alg_root_top = rt_base;
    return ret_183;
}

static Value m_interpreter_remainder_2(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_left = args[0];
    (void)v_left;
    alg_root(&v_left, 1);
    Value v_right = args[1];
    (void)v_right;
    alg_root(&v_right, 1);
    int32_t rh_1061 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[23] = alg_hold(alg_not((alg_is_kind(v_left, ALG_KIND_INTEGER)))), alg_truthy(or_slots[23]) ? or_slots[23] : alg_hold(alg_not((alg_is_kind(v_right, ALG_KIND_INTEGER)))))))) {
        alg_raise(alg_literal("mod expects Integers."));
    }
    alg_hold_top = rh_1061;
    if (alg_truthy(alg_hold(alg_equal(v_right, alg_int(0))))) {
        alg_raise(alg_literal("Division by zero."));
    }
    alg_hold_top = rh_1061;
    Value ret_184 = alg_cast_kind((alg_hold(alg_mod(v_left, v_right))), ALG_KIND_INTEGER, "Integer");
    alg_root_top = rt_base;
    return ret_184;
    alg_hold_top = rh_1061;
    Value ret_185 = alg_nil();
    alg_root_top = rt_base;
    return ret_185;
}

static Value m_interpreter_bitwise_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_op = args[0];
    (void)v_op;
    alg_root(&v_op, 1);
    int32_t rh_1062 = alg_hold_top;
    Value ret_186 = alg_hold((or_slots[27] = alg_hold((or_slots[26] = alg_hold((or_slots[25] = alg_hold((or_slots[24] = alg_hold(alg_equal(v_op, e_tokentype_tokenVampersand)), alg_truthy(or_slots[24]) ? or_slots[24] : alg_hold(alg_equal(v_op, e_tokentype_tokenVpipe)))), alg_truthy(or_slots[25]) ? or_slots[25] : alg_hold(alg_equal(v_op, e_tokentype_tokenVcaret)))), alg_truthy(or_slots[26]) ? or_slots[26] : alg_hold(alg_equal(v_op, e_tokentype_tokenVshiftVleft)))), alg_truthy(or_slots[27]) ? or_slots[27] : alg_hold(alg_equal(v_op, e_tokentype_tokenVshiftVright))));
    alg_root_top = rt_base;
    return ret_186;
    alg_hold_top = rh_1062;
    Value ret_187 = alg_nil();
    alg_root_top = rt_base;
    return ret_187;
}

static Value m_interpreter_arithmetic_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_op = args[0];
    (void)v_op;
    alg_root(&v_op, 1);
    int32_t rh_1063 = alg_hold_top;
    Value ret_188 = alg_hold((or_slots[32] = alg_hold((or_slots[31] = alg_hold((or_slots[30] = alg_hold((or_slots[29] = alg_hold((or_slots[28] = alg_hold(alg_equal(v_op, e_tokentype_tokenVplus)), alg_truthy(or_slots[28]) ? or_slots[28] : alg_hold(alg_equal(v_op, e_tokentype_tokenVminus)))), alg_truthy(or_slots[29]) ? or_slots[29] : alg_hold(alg_equal(v_op, e_tokentype_tokenVstar)))), alg_truthy(or_slots[30]) ? or_slots[30] : alg_hold(alg_equal(v_op, e_tokentype_tokenVslash)))), alg_truthy(or_slots[31]) ? or_slots[31] : alg_hold(alg_equal(v_op, e_tokentype_tokenVdiv)))), alg_truthy(or_slots[32]) ? or_slots[32] : alg_hold(alg_equal(v_op, e_tokentype_tokenVmod))));
    alg_root_top = rt_base;
    return ret_188;
    alg_hold_top = rh_1063;
    Value ret_189 = alg_nil();
    alg_root_top = rt_base;
    return ret_189;
}

static Value m_interpreter_orders_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_op = args[0];
    (void)v_op;
    alg_root(&v_op, 1);
    int32_t rh_1064 = alg_hold_top;
    Value ret_190 = alg_hold((or_slots[35] = alg_hold((or_slots[34] = alg_hold((or_slots[33] = alg_hold(alg_equal(v_op, e_tokentype_tokenVless)), alg_truthy(or_slots[33]) ? or_slots[33] : alg_hold(alg_equal(v_op, e_tokentype_tokenVlessVequal)))), alg_truthy(or_slots[34]) ? or_slots[34] : alg_hold(alg_equal(v_op, e_tokentype_tokenVgreater)))), alg_truthy(or_slots[35]) ? or_slots[35] : alg_hold(alg_equal(v_op, e_tokentype_tokenVgreaterVequal))));
    alg_root_top = rt_base;
    return ret_190;
    alg_hold_top = rh_1064;
    Value ret_191 = alg_nil();
    alg_root_top = rt_base;
    return ret_191;
}

static Value m_interpreter_visitbinary_1_binaryexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "BinaryExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1065 = alg_hold_top;
    Value v_left = alg_nil();
    (void)v_left;
    alg_root(&v_left, 1);
    alg_hold_top = rh_1065;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_1065;
    (void)((v_left = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1))));
    alg_hold_top = rh_1065;
    (void)((v_right = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))));
    alg_hold_top = rh_1065;
    if (alg_truthy(alg_hold((or_slots[37] = alg_is_class(v_left, k_objinstance), !alg_truthy(or_slots[37]) ? or_slots[37] : (alg_hold((or_slots[36] = alg_hold(alg_invoke(v_this, "Arithmetic", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken"))}, 1)), alg_truthy(or_slots[36]) ? or_slots[36] : alg_hold(alg_invoke(v_this, "Bitwise", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken"))}, 1))))))))) {
        {
            int32_t rt_1066 = alg_root_top;
            int32_t rh_1067 = alg_hold_top;
            Value v_defined = alg_hold((q_0 = alg_hold(alg_property(v_left, "Klass")), alg_invoke(q_0, "MethodOfArity", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "Lexeme")))), alg_int(1)}, 2)));
            (void)v_defined;
            alg_root(&v_defined, 1);
            alg_hold_top = rh_1067;
            if (alg_truthy(alg_hold(alg_not_equal(v_defined, alg_nil())))) {
                Value ret_192 = alg_hold((q_1 = alg_hold(alg_invoke(v_defined, "Bind", (Value[]){v_left}, 1)), q_2 = alg_hold(v_this), alg_invoke(q_1, "Call", (Value[]){q_2, alg_hold(alg_list_keep(alg_hold(alg_list()), v_right))}, 2)));
                alg_root_top = rt_base;
                return ret_192;
            }
            alg_hold_top = rh_1067;
            alg_root_top = rt_1066;
        }
    }
    alg_hold_top = rh_1065;
    if (alg_truthy(alg_hold((or_slots[38] = alg_is_class(v_left, k_objinstance), !alg_truthy(or_slots[38]) ? or_slots[38] : alg_hold(alg_invoke(v_this, "Orders", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken"))}, 1)))))) {
        {
            int32_t rt_1068 = alg_root_top;
            int32_t rh_1069 = alg_hold_top;
            Value v_ordering = alg_hold(alg_invoke(alg_hold(alg_property(v_left, "Klass")), "MethodOfArity", (Value[]){alg_literal("compare"), alg_int(1)}, 2));
            (void)v_ordering;
            alg_root(&v_ordering, 1);
            alg_hold_top = rh_1069;
            if (alg_truthy(alg_hold(alg_not_equal(v_ordering, alg_nil())))) {
                {
                    int32_t rh_1070 = alg_hold_top;
                    (void)((v_left = alg_hold((q_3 = alg_hold(alg_invoke(v_ordering, "Bind", (Value[]){v_left}, 1)), q_4 = alg_hold(v_this), alg_invoke(q_3, "Call", (Value[]){q_4, alg_hold(alg_list_keep(alg_hold(alg_list()), v_right))}, 2)))));
                    alg_hold_top = rh_1070;
                    (void)((v_right = alg_int(0)));
                    alg_hold_top = rh_1070;
                    if (alg_truthy(alg_hold(alg_not((alg_is_kind(v_left, ALG_KIND_INTEGER)))))) {
                        alg_raise(alg_literal("Compare must answer an Integer."));
                    }
                    alg_hold_top = rh_1070;
                }
            }
            alg_hold_top = rh_1069;
            alg_root_top = rt_1068;
        }
    }
    alg_hold_top = rh_1065;
    if (alg_truthy(alg_hold((q_5 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_5, e_tokentype_tokenVgreater))))) {
        Value ret_193 = alg_hold(alg_greater(v_left, v_right));
        alg_root_top = rt_base;
        return ret_193;
    } else {
        if (alg_truthy(alg_hold((q_6 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_6, e_tokentype_tokenVgreaterVequal))))) {
            Value ret_194 = alg_hold(alg_greater_equal(v_left, v_right));
            alg_root_top = rt_base;
            return ret_194;
        } else {
            if (alg_truthy(alg_hold((q_7 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_7, e_tokentype_tokenVless))))) {
                Value ret_195 = alg_hold(alg_less(v_left, v_right));
                alg_root_top = rt_base;
                return ret_195;
            } else {
                if (alg_truthy(alg_hold((q_8 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_8, e_tokentype_tokenVlessVequal))))) {
                    Value ret_196 = alg_hold(alg_less_equal(v_left, v_right));
                    alg_root_top = rt_base;
                    return ret_196;
                } else {
                    if (alg_truthy(alg_hold((q_9 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_9, e_tokentype_tokenVnotVequal))))) {
                        Value ret_197 = alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsEqual", (Value[]){v_left, v_right}, 2))));
                        alg_root_top = rt_base;
                        return ret_197;
                    } else {
                        if (alg_truthy(alg_hold((q_10 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_10, e_tokentype_tokenVequal))))) {
                            Value ret_198 = alg_hold(alg_invoke(v_this, "IsEqual", (Value[]){v_left, v_right}, 2));
                            alg_root_top = rt_base;
                            return ret_198;
                        } else {
                            if (alg_truthy(alg_hold((q_11 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_11, e_tokentype_tokenVin))))) {
                                Value ret_199 = alg_hold(alg_invoke(v_this, "Contains", (Value[]){v_right, v_left}, 2));
                                alg_root_top = rt_base;
                                return ret_199;
                            } else {
                                if (alg_truthy(alg_hold((q_12 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_12, e_tokentype_tokenVplus))))) {
                                    Value ret_200 = alg_hold(alg_add(v_left, v_right));
                                    alg_root_top = rt_base;
                                    return ret_200;
                                } else {
                                    if (alg_truthy(alg_hold((q_13 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_13, e_tokentype_tokenVminus))))) {
                                        Value ret_201 = alg_hold(alg_subtract(v_left, v_right));
                                        alg_root_top = rt_base;
                                        return ret_201;
                                    } else {
                                        if (alg_truthy(alg_hold((q_14 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_14, e_tokentype_tokenVslash))))) {
                                            Value ret_202 = alg_hold(alg_divide(v_left, v_right));
                                            alg_root_top = rt_base;
                                            return ret_202;
                                        } else {
                                            if (alg_truthy(alg_hold((q_15 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_15, e_tokentype_tokenVdiv))))) {
                                                Value ret_203 = alg_hold(alg_invoke(v_this, "IntegerDivide", (Value[]){v_left, v_right}, 2));
                                                alg_root_top = rt_base;
                                                return ret_203;
                                            } else {
                                                if (alg_truthy(alg_hold((q_16 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_16, e_tokentype_tokenVmod))))) {
                                                    Value ret_204 = alg_hold(alg_invoke(v_this, "Remainder", (Value[]){v_left, v_right}, 2));
                                                    alg_root_top = rt_base;
                                                    return ret_204;
                                                } else {
                                                    if (alg_truthy(alg_hold((q_17 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_17, e_tokentype_tokenVstar))))) {
                                                        Value ret_205 = alg_hold(alg_multiply(v_left, v_right));
                                                        alg_root_top = rt_base;
                                                        return ret_205;
                                                    } else {
                                                        if (alg_truthy(alg_hold((q_18 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_18, e_tokentype_tokenVampersand))))) {
                                                            Value ret_206 = alg_hold(alg_bit_and(v_left, v_right));
                                                            alg_root_top = rt_base;
                                                            return ret_206;
                                                        } else {
                                                            if (alg_truthy(alg_hold((q_19 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_19, e_tokentype_tokenVpipe))))) {
                                                                Value ret_207 = alg_hold(alg_bit_or(v_left, v_right));
                                                                alg_root_top = rt_base;
                                                                return ret_207;
                                                            } else {
                                                                if (alg_truthy(alg_hold((q_20 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_20, e_tokentype_tokenVcaret))))) {
                                                                    Value ret_208 = alg_hold(alg_bit_xor(v_left, v_right));
                                                                    alg_root_top = rt_base;
                                                                    return ret_208;
                                                                } else {
                                                                    if (alg_truthy(alg_hold((q_21 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_21, e_tokentype_tokenVshiftVleft))))) {
                                                                        Value ret_209 = alg_hold(alg_shift_left(v_left, v_right));
                                                                        alg_root_top = rt_base;
                                                                        return ret_209;
                                                                    } else {
                                                                        if (alg_truthy(alg_hold((q_22 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_22, e_tokentype_tokenVshiftVright))))) {
                                                                            Value ret_210 = alg_hold(alg_shift_right(v_left, v_right));
                                                                            alg_root_top = rt_base;
                                                                            return ret_210;
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    alg_hold_top = rh_1065;
    Value ret_211 = alg_nil();
    alg_root_top = rt_base;
    return ret_211;
}

static Value m_interpreter_arranged_3_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_callee = args[0];
    (void)v_callee;
    alg_root(&v_callee, 1);
    Value v_arguments = alg_widen(args[1], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    Value v_names = alg_widen(args[2], "List");
    (void)v_names;
    alg_root(&v_names, 1);
    int32_t rh_1071 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(f_anynamed(NULL, (Value[]){v_names}, 1)))))) {
        Value ret_212 = v_arguments;
        alg_root_top = rt_base;
        return ret_212;
    }
    alg_hold_top = rh_1071;
    if (alg_truthy(alg_is_class(v_callee, k_objfunction))) {
        {
            int32_t rt_1072 = alg_root_top;
            int32_t rh_1073 = alg_hold_top;
            Value v_fitted = alg_hold(alg_invoke(v_callee, "Arrange", (Value[]){v_arguments, v_names}, 2));
            (void)v_fitted;
            alg_root(&v_fitted, 1);
            alg_hold_top = rh_1073;
            if (alg_truthy(alg_hold(alg_equal(v_fitted, alg_nil())))) {
                alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("No matching signature for "), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_callee, "Declaration")), "Name")), "Lexeme")))))), alg_char_value(46))));
            }
            alg_hold_top = rh_1073;
            Value ret_213 = alg_cast_kind(v_fitted, ALG_KIND_LIST, "List");
            alg_root_top = rt_base;
            return ret_213;
            alg_hold_top = rh_1073;
            alg_root_top = rt_1072;
        }
    }
    alg_hold_top = rh_1071;
    if (alg_truthy(alg_is_class(v_callee, k_objoverloads))) {
        {
            int32_t rh_1074 = alg_hold_top;
            {
                int32_t rt_1075 = alg_root_top;
                Value loop_214 = alg_iterable(alg_hold(alg_property(v_callee, "Candidates")));
                (void)loop_214;
                alg_root(&loop_214, 1);
                for (int32_t at_214 = 0; alg_iterable_more(loop_214, at_214); at_214++) {
                    alg_safe_point();
                    int32_t rt_1076 = alg_root_top;
                    Value v_candidate = alg_iterable_at(loop_214, at_214);
                    (void)v_candidate;
                    alg_root(&v_candidate, 1);
                    {
                        int32_t rt_1077 = alg_root_top;
                        int32_t rh_1078 = alg_hold_top;
                        Value v_fitted = alg_hold(alg_invoke(v_candidate, "Arrange", (Value[]){v_arguments, v_names}, 2));
                        (void)v_fitted;
                        alg_root(&v_fitted, 1);
                        alg_hold_top = rh_1078;
                        if (alg_truthy(alg_hold(alg_not_equal(v_fitted, alg_nil())))) {
                            Value ret_215 = alg_cast_kind(v_fitted, ALG_KIND_LIST, "List");
                            alg_root_top = rt_base;
                            return ret_215;
                        }
                        alg_hold_top = rh_1078;
                        alg_root_top = rt_1077;
                    }
                    alg_root_top = rt_1076;
                }
                alg_root_top = rt_1075;
            }
            alg_hold_top = rh_1074;
            alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("No matching signature for "), alg_hold(alg_str(alg_hold(alg_property(v_callee, "Name")))))), alg_char_value(46))));
            alg_hold_top = rh_1074;
        }
    }
    alg_hold_top = rh_1071;
    if (alg_truthy(alg_is_class(v_callee, k_objclass))) {
        {
            int32_t rt_1079 = alg_root_top;
            int32_t rh_1080 = alg_hold_top;
            Value v_init = alg_hold(alg_invoke(v_callee, "FindMethod", (Value[]){alg_literal("init")}, 1));
            (void)v_init;
            alg_root(&v_init, 1);
            alg_hold_top = rh_1080;
            if (alg_truthy(alg_hold(alg_not_equal(v_init, alg_nil())))) {
                {
                    int32_t rt_1081 = alg_root_top;
                    int32_t rh_1082 = alg_hold_top;
                    Value v_fitted = alg_hold(alg_invoke(v_init, "Arrange", (Value[]){v_arguments, v_names}, 2));
                    (void)v_fitted;
                    alg_root(&v_fitted, 1);
                    alg_hold_top = rh_1082;
                    if (alg_truthy(alg_hold(alg_not_equal(v_fitted, alg_nil())))) {
                        Value ret_216 = alg_cast_kind(v_fitted, ALG_KIND_LIST, "List");
                        alg_root_top = rt_base;
                        return ret_216;
                    }
                    alg_hold_top = rh_1082;
                    alg_root_top = rt_1081;
                }
            }
            alg_hold_top = rh_1080;
            alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("No matching signature for "), alg_hold(alg_str(alg_hold(alg_property(v_callee, "Name")))))), alg_char_value(46))));
            alg_hold_top = rh_1080;
            alg_root_top = rt_1079;
        }
    }
    alg_hold_top = rh_1071;
    alg_raise(alg_literal("A built-in has no named parameters."));
    alg_hold_top = rh_1071;
    Value ret_217 = alg_nil();
    alg_root_top = rt_base;
    return ret_217;
}

static Value m_interpreter_visitcall_1_callexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "CallExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1083 = alg_hold_top;
    Value v_callee = alg_nil();
    (void)v_callee;
    alg_root(&v_callee, 1);
    alg_hold_top = rh_1083;
    Value v_arguments = alg_nil();
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    alg_hold_top = rh_1083;
    (void)(alg_set_property(v_this, "MemberIsCallee", alg_is_class(alg_hold(alg_property(v_theexpr, "Callee")), k_getexpr)));
    alg_hold_top = rh_1083;
    (void)(alg_set_property(v_this, "BareIsCallee", alg_is_class(alg_hold(alg_property(v_theexpr, "Callee")), k_variableexpr)));
    alg_hold_top = rh_1083;
    (void)((v_callee = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1))));
    alg_hold_top = rh_1083;
    (void)(alg_set_property(v_this, "MemberIsCallee", alg_bool(false)));
    alg_hold_top = rh_1083;
    (void)(alg_set_property(v_this, "BareIsCallee", alg_bool(false)));
    alg_hold_top = rh_1083;
    if (alg_truthy(alg_is_class(v_callee, k_chainstop))) {
        Value ret_218 = v_callee;
        alg_root_top = rt_base;
        return ret_218;
    }
    alg_hold_top = rh_1083;
    (void)((v_arguments = alg_hold(alg_list())));
    alg_hold_top = rh_1083;
    {
        int32_t rt_1084 = alg_root_top;
        Value loop_219 = alg_iterable(alg_hold(alg_property(v_theexpr, "Arguments")));
        (void)loop_219;
        alg_root(&loop_219, 1);
        for (int32_t at_219 = 0; alg_iterable_more(loop_219, at_219); at_219++) {
            alg_safe_point();
            int32_t rt_1085 = alg_root_top;
            Value v_argument = alg_iterable_at(loop_219, at_219);
            (void)v_argument;
            alg_root(&v_argument, 1);
            {
                int32_t rh_1086 = alg_hold_top;
                (void)(alg_hold((q_0 = alg_hold(v_arguments), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){v_argument}, 1))}, 1))));
                alg_hold_top = rh_1086;
            }
            alg_root_top = rt_1085;
        }
        alg_root_top = rt_1084;
    }
    alg_hold_top = rh_1083;
    Value v_names = alg_hold(alg_property(v_theexpr, "ArgumentNames"));
    (void)v_names;
    alg_root(&v_names, 1);
    alg_hold_top = rh_1083;
    if (alg_truthy(alg_is_class(v_callee, k_objextension))) {
        {
            int32_t rt_1087 = alg_root_top;
            int32_t rh_1088 = alg_hold_top;
            (void)(alg_hold((q_1 = alg_hold(v_arguments), alg_invoke(q_1, "Insert", (Value[]){alg_int(0), alg_hold(alg_property(v_callee, "Receiver"))}, 2))));
            alg_hold_top = rh_1088;
            Value v_padded = alg_hold(alg_list());
            (void)v_padded;
            alg_root(&v_padded, 1);
            alg_hold_top = rh_1088;
            (void)(alg_hold(alg_invoke(v_padded, "Add", (Value[]){alg_literal("")}, 1)));
            alg_hold_top = rh_1088;
            {
                int32_t rt_1089 = alg_root_top;
                Value loop_220 = alg_iterable(v_names);
                (void)loop_220;
                alg_root(&loop_220, 1);
                for (int32_t at_220 = 0; alg_iterable_more(loop_220, at_220); at_220++) {
                    alg_safe_point();
                    int32_t rt_1090 = alg_root_top;
                    Value v_each = alg_iterable_at(loop_220, at_220);
                    (void)v_each;
                    alg_root(&v_each, 1);
                    (void)(alg_hold(alg_invoke(v_padded, "Add", (Value[]){v_each}, 1)));
                    alg_root_top = rt_1090;
                }
                alg_root_top = rt_1089;
            }
            alg_hold_top = rh_1088;
            (void)((v_names = v_padded));
            alg_hold_top = rh_1088;
            (void)((v_callee = alg_hold(alg_property(v_callee, "Target"))));
            alg_hold_top = rh_1088;
            alg_root_top = rt_1087;
        }
    }
    alg_hold_top = rh_1083;
    (void)((v_arguments = alg_hold(alg_invoke(v_this, "Arranged", (Value[]){v_callee, v_arguments, v_names}, 3))));
    alg_hold_top = rh_1083;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsCallable", (Value[]){v_callee}, 1)))))) {
        {
            int32_t rh_1091 = alg_hold_top;
            alg_raise(alg_literal("Can only call functions and classes."));
            alg_hold_top = rh_1091;
        }
    }
    alg_hold_top = rh_1083;
    if (alg_truthy(alg_is_class(v_callee, k_objfunction))) {
        {
            int32_t rh_1092 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_callee, "Owner")), alg_nil())))) {
                {
                    int32_t rt_1093 = alg_root_top;
                    int32_t rh_1094 = alg_hold_top;
                    Value v_member = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_callee, "Declaration")), "Name")), "Lexeme"))}, 1));
                    (void)v_member;
                    alg_root(&v_member, 1);
                    alg_hold_top = rh_1094;
                    Value v_better = alg_hold((q_2 = alg_hold(alg_property(v_callee, "Owner")), q_3 = alg_hold(v_member), alg_invoke(q_2, "FindOverload", (Value[]){q_3, v_arguments}, 2)));
                    (void)v_better;
                    alg_root(&v_better, 1);
                    alg_hold_top = rh_1094;
                    if (alg_truthy(alg_hold(alg_equal(v_better, alg_nil())))) {
                        alg_raise(alg_hold((q_5 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_callee, "Owner")), "Name")))), q_6 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_callee, "Declaration")), "Name")), "Lexeme")))), q_7 = alg_hold((q_4 = alg_hold(alg_property(v_callee, "Owner")), alg_invoke(q_4, "CandidatesOf", (Value[]){v_member}, 1))), f_nomatch(NULL, (Value[]){q_5, q_6, q_7, alg_hold(alg_property(v_arguments, "Length"))}, 4))));
                    }
                    alg_hold_top = rh_1094;
                    (void)((v_callee = alg_hold((q_8 = alg_hold(v_better), alg_invoke(q_8, "Bind", (Value[]){alg_hold(alg_property(v_callee, "Bound"))}, 1)))));
                    alg_hold_top = rh_1094;
                    alg_root_top = rt_1093;
                }
            } else {
                if (alg_truthy(alg_hold((or_slots[39] = alg_hold(alg_not(alg_hold(alg_invoke(v_callee, "Fits", (Value[]){v_arguments, alg_bool(true)}, 2)))), !alg_truthy(or_slots[39]) ? or_slots[39] : alg_hold(alg_not(alg_hold(alg_invoke(v_callee, "Absorbs", (Value[]){v_arguments}, 1)))))))) {
                    {
                        int32_t rh_1095 = alg_hold_top;
                        if (alg_truthy(alg_hold((or_slots[40] = alg_hold(alg_not(alg_hold(alg_invoke(v_callee, "Variadic", NULL, 0)))), !alg_truthy(or_slots[40]) ? or_slots[40] : alg_hold((q_9 = alg_hold(alg_property(v_arguments, "Length")), alg_not_equal(q_9, alg_hold(alg_invoke(v_callee, "Arity", NULL, 0))))))))) {
                            alg_raise(alg_hold(alg_add(alg_hold((q_10 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expected "), alg_hold(alg_invoke(v_callee, "Arity", NULL, 0)))), alg_literal(" arguments but got "))), alg_add(q_10, alg_hold(alg_property(v_arguments, "Length"))))), alg_char_value(46))));
                        }
                        alg_hold_top = rh_1095;
                        alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("No matching signature for "), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_callee, "Declaration")), "Name")), "Lexeme")))))), alg_char_value(46))));
                        alg_hold_top = rh_1095;
                    }
                }
            }
            alg_hold_top = rh_1092;
        }
    }
    alg_hold_top = rh_1083;
    Value v_gathering = alg_bool(false);
    (void)v_gathering;
    alg_root(&v_gathering, 1);
    alg_hold_top = rh_1083;
    if (alg_truthy(alg_hold((or_slots[41] = alg_is_class(v_callee, k_objfunction), alg_truthy(or_slots[41]) ? or_slots[41] : alg_is_class(v_callee, k_objclass))))) {
        (void)((v_gathering = alg_hold(alg_invoke(v_callee, "Absorbs", (Value[]){v_arguments}, 1))));
    }
    alg_hold_top = rh_1083;
    Value v_absorbing = alg_bool(false);
    (void)v_absorbing;
    alg_root(&v_absorbing, 1);
    alg_hold_top = rh_1083;
    if (alg_truthy(alg_hold((or_slots[42] = alg_is_class(v_callee, k_objfunction), alg_truthy(or_slots[42]) ? or_slots[42] : alg_is_class(v_callee, k_objclass))))) {
        (void)((v_absorbing = alg_hold(alg_invoke(v_callee, "Variadic", NULL, 0))));
    }
    alg_hold_top = rh_1083;
    if (alg_truthy(alg_hold((or_slots[46] = alg_hold((or_slots[45] = alg_hold((or_slots[44] = alg_hold((or_slots[43] = alg_hold(alg_not(v_gathering)), !alg_truthy(or_slots[43]) ? or_slots[43] : alg_hold(alg_not(v_absorbing)))), !alg_truthy(or_slots[44]) ? or_slots[44] : alg_hold(alg_not((alg_is_class(v_callee, k_objclass)))))), !alg_truthy(or_slots[45]) ? or_slots[45] : alg_hold(alg_greater_equal(alg_hold(alg_invoke(v_callee, "Arity", NULL, 0)), alg_int(0))))), !alg_truthy(or_slots[46]) ? or_slots[46] : alg_hold((q_11 = alg_hold(alg_property(v_arguments, "Length")), alg_not_equal(q_11, alg_hold(alg_invoke(v_callee, "Arity", NULL, 0))))))))) {
        {
            int32_t rh_1096 = alg_hold_top;
            alg_raise(alg_hold(alg_add(alg_hold((q_12 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expected "), alg_hold(alg_invoke(v_callee, "Arity", NULL, 0)))), alg_literal(" arguments but got "))), alg_add(q_12, alg_hold(alg_property(v_arguments, "Length"))))), alg_char_value(46))));
            alg_hold_top = rh_1096;
        }
    }
    alg_hold_top = rh_1083;
    Value ret_221 = alg_hold(alg_invoke(v_callee, "Call", (Value[]){v_this, v_arguments}, 2));
    alg_root_top = rt_base;
    return ret_221;
    alg_hold_top = rh_1083;
    Value ret_222 = alg_nil();
    alg_root_top = rt_base;
    return ret_222;
}

static Value m_interpreter_assignqualified_3_string_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_unit = alg_widen(args[0], "String");
    (void)v_unit;
    alg_root(&v_unit, 1);
    Value v_name = alg_widen(args[1], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_value = args[2];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_1097 = alg_hold_top;
    Value v_moduleenv = alg_nil();
    (void)v_moduleenv;
    alg_root(&v_moduleenv, 1);
    alg_hold_top = rh_1097;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(f_foldcase(NULL, (Value[]){v_unit}, 1)), alg_literal("system"))))) {
        alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Can't assign to '"), alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme")))))), alg_literal("' in unit 'System'."))));
    }
    alg_hold_top = rh_1097;
    if (alg_truthy(alg_hold(alg_not(alg_hold((q_0 = alg_hold(alg_property(v_this, "UnitsByName")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_unit}, 1))}, 1))))))) {
        alg_raise(alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined name '"), alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme")))))), alg_literal("' in unit '"))), alg_add(q_1, v_unit))), alg_literal("'."))));
    }
    alg_hold_top = rh_1097;
    (void)((v_moduleenv = alg_hold(alg_cast_class((q_2 = alg_hold(alg_property(v_this, "UnitsByName")), alg_invoke(q_2, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_unit}, 1))}, 1)), k_environment, "Environment"))));
    alg_hold_top = rh_1097;
    if (alg_truthy(alg_hold((or_slots[47] = alg_hold(alg_equal(alg_hold(alg_property(v_moduleenv, "Exports")), alg_nil())), alg_truthy(or_slots[47]) ? or_slots[47] : alg_hold(alg_not(alg_hold((q_3 = alg_hold(alg_property(v_moduleenv, "Exports")), alg_invoke(q_3, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))))))) {
        alg_raise(alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined name '"), alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme")))))), alg_literal("' in unit '"))), alg_add(q_4, v_unit))), alg_literal("'."))));
    }
    alg_hold_top = rh_1097;
    (void)(alg_hold((q_5 = alg_hold(alg_property(v_moduleenv, "Values")), q_6 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1)), alg_invoke(q_5, "Put", (Value[]){q_6, v_value}, 2))));
    alg_hold_top = rh_1097;
    Value ret_223 = alg_nil();
    alg_root_top = rt_base;
    return ret_223;
}

static Value m_interpreter_qualified_2_string_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_unit = alg_widen(args[0], "String");
    (void)v_unit;
    alg_root(&v_unit, 1);
    Value v_name = alg_widen(args[1], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1098 = alg_hold_top;
    Value v_moduleenv = alg_nil();
    (void)v_moduleenv;
    alg_root(&v_moduleenv, 1);
    alg_hold_top = rh_1098;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(f_foldcase(NULL, (Value[]){v_unit}, 1)), alg_literal("system"))))) {
        {
            int32_t rh_1099 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not(alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Builtins"), "Values")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))))) {
                alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined name '"), alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme")))))), alg_literal("' in unit 'System'."))));
            }
            alg_hold_top = rh_1099;
            Value ret_224 = alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Builtins"), "Values")), alg_invoke(q_1, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1)));
            alg_root_top = rt_base;
            return ret_224;
            alg_hold_top = rh_1099;
        }
    }
    alg_hold_top = rh_1098;
    if (alg_truthy(alg_hold(alg_not(alg_hold((q_2 = alg_hold(alg_property(v_this, "UnitsByName")), alg_invoke(q_2, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_unit}, 1))}, 1))))))) {
        alg_raise(alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined name '"), alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme")))))), alg_literal("' in unit '"))), alg_add(q_3, v_unit))), alg_literal("'."))));
    }
    alg_hold_top = rh_1098;
    (void)((v_moduleenv = alg_hold(alg_cast_class((q_4 = alg_hold(alg_property(v_this, "UnitsByName")), alg_invoke(q_4, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_unit}, 1))}, 1)), k_environment, "Environment"))));
    alg_hold_top = rh_1098;
    if (alg_truthy(alg_hold((or_slots[48] = alg_hold(alg_equal(alg_hold(alg_property(v_moduleenv, "Exports")), alg_nil())), alg_truthy(or_slots[48]) ? or_slots[48] : alg_hold(alg_not(alg_hold((q_5 = alg_hold(alg_property(v_moduleenv, "Exports")), alg_invoke(q_5, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))))))) {
        alg_raise(alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined name '"), alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme")))))), alg_literal("' in unit '"))), alg_add(q_6, v_unit))), alg_literal("'."))));
    }
    alg_hold_top = rh_1098;
    Value ret_225 = alg_hold((q_7 = alg_hold(alg_property(v_moduleenv, "Values")), alg_invoke(q_7, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1)));
    alg_root_top = rt_base;
    return ret_225;
    alg_hold_top = rh_1098;
    Value ret_226 = alg_nil();
    alg_root_top = rt_base;
    return ret_226;
}

static Value m_interpreter_responds_2_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_obj = args[0];
    (void)v_obj;
    alg_root(&v_obj, 1);
    volatile Value v_name = alg_widen(args[1], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1100 = alg_hold_top;
    volatile Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_1100;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))));
    alg_hold_top = rh_1100;
    if (alg_truthy(alg_is_kind(v_obj, ALG_KIND_STRING))) {
        volatile Value ret_227 = alg_hold(alg_equal(v_folded, alg_literal("length")));
        alg_root_top = rt_base;
        return ret_227;
    }
    alg_hold_top = rh_1100;
    if (alg_truthy(alg_hold((or_slots[49] = alg_is_kind(v_obj, ALG_KIND_INTEGER), alg_truthy(or_slots[49]) ? or_slots[49] : alg_is_kind(v_obj, ALG_KIND_DOUBLE))))) {
        volatile Value ret_228 = alg_hold(alg_equal(v_folded, alg_literal("tostring")));
        alg_root_top = rt_base;
        return ret_228;
    }
    alg_hold_top = rh_1100;
    if (alg_truthy(alg_is_class(v_obj, k_objinstance))) {
        volatile Value ret_229 = alg_hold((or_slots[51] = alg_hold((or_slots[50] = alg_hold(alg_equal(v_folded, alg_literal("classname"))), alg_truthy(or_slots[50]) ? or_slots[50] : alg_hold((q_0 = alg_hold(alg_property(v_obj, "Klass")), alg_invoke(q_0, "DeclaresField", (Value[]){v_folded}, 1))))), alg_truthy(or_slots[51]) ? or_slots[51] : alg_hold(alg_not_equal(alg_hold((q_1 = alg_hold(alg_property(v_obj, "Klass")), alg_invoke(q_1, "FindMethod", (Value[]){v_folded}, 1))), alg_nil()))));
        alg_root_top = rt_base;
        return ret_229;
    }
    alg_hold_top = rh_1100;
    if (alg_truthy(alg_is_class(v_obj, k_objclass))) {
        volatile Value ret_230 = alg_hold((or_slots[56] = alg_hold((or_slots[55] = alg_hold((or_slots[54] = alg_hold((or_slots[53] = alg_hold((or_slots[52] = alg_hold(alg_equal(v_folded, alg_literal("name"))), alg_truthy(or_slots[52]) ? or_slots[52] : alg_hold(alg_equal(v_folded, alg_literal("parent"))))), alg_truthy(or_slots[53]) ? or_slots[53] : alg_hold(alg_equal(v_folded, alg_literal("fields"))))), alg_truthy(or_slots[54]) ? or_slots[54] : alg_hold(alg_equal(v_folded, alg_literal("methods"))))), alg_truthy(or_slots[55]) ? or_slots[55] : alg_hold(alg_equal(v_folded, alg_literal("properties"))))), alg_truthy(or_slots[56]) ? or_slots[56] : alg_hold(alg_equal(v_folded, alg_literal("accepts")))));
        alg_root_top = rt_base;
        return ret_230;
    }
    alg_hold_top = rh_1100;
    if (alg_truthy(alg_hold(alg_not((alg_hold((or_slots[61] = alg_hold((or_slots[60] = alg_hold((or_slots[59] = alg_hold((or_slots[58] = alg_hold((or_slots[57] = alg_is_class(v_obj, k_objenumtype), alg_truthy(or_slots[57]) ? or_slots[57] : alg_is_class(v_obj, k_objenum))), alg_truthy(or_slots[58]) ? or_slots[58] : alg_is_class(v_obj, k_objcollection))), alg_truthy(or_slots[59]) ? or_slots[59] : alg_is_class(v_obj, k_objfile))), alg_truthy(or_slots[60]) ? or_slots[60] : alg_is_class(v_obj, k_objbuffer))), alg_truthy(or_slots[61]) ? or_slots[61] : alg_is_class(v_obj, k_objcoroutine)))))))) {
        volatile Value ret_231 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_231;
    }
    alg_hold_top = rh_1100;
    {
        AlgFrame frame_232;
        alg_push_frame(&frame_232);
        if (ALG_SETJMP(frame_232.jump) == 0) {
            {
                int32_t rh_1101 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_obj, "Get", (Value[]){v_name}, 1)));
                alg_hold_top = rh_1101;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_232.raised)) {
                alg_raise(frame_232.raised);
            }
            else {
                static const char *names_232[] = {"String"};
                int32_t which_232 = alg_handler(frame_232.raised, names_232, 1);
                if (which_232 == 0) {
                    {
                        int32_t rt_1102 = alg_root_top;
                        volatile Value v_e = frame_232.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        volatile Value ret_233 = alg_bool(false);
                        alg_root_top = rt_base;
                        return ret_233;
                        alg_root_top = rt_1102;
                    }
                }
                else {
                    alg_raise(frame_232.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1100;
    volatile Value ret_234 = alg_bool(true);
    alg_root_top = rt_base;
    return ret_234;
    alg_hold_top = rh_1100;
    volatile Value ret_235 = alg_nil();
    alg_root_top = rt_base;
    return ret_235;
}

static Value m_interpreter_extensionnamed_1_getexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "GetExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1103 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "ExtensionUnit")), alg_literal(""))))) {
        Value ret_236 = alg_hold((q_0 = alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "ExtensionUnit")))), alg_invoke(v_this, "Qualified", (Value[]){q_0, alg_hold(alg_property(v_theexpr, "Name"))}, 2)));
        alg_root_top = rt_base;
        return ret_236;
    }
    alg_hold_top = rh_1103;
    Value ret_237 = alg_hold((q_1 = alg_hold(alg_property(v_this, "Env")), alg_invoke(q_1, "Get", (Value[]){alg_hold(alg_property(v_theexpr, "Name"))}, 1)));
    alg_root_top = rt_base;
    return ret_237;
    alg_hold_top = rh_1103;
    Value ret_238 = alg_nil();
    alg_root_top = rt_base;
    return ret_238;
}

static Value m_interpreter_visitgetexpr_1_getexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "GetExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1104 = alg_hold_top;
    Value v_obj = alg_nil();
    (void)v_obj;
    alg_root(&v_obj, 1);
    alg_hold_top = rh_1104;
    Value v_ascallee = alg_property(v_this, "MemberIsCallee");
    (void)v_ascallee;
    alg_root(&v_ascallee, 1);
    alg_hold_top = rh_1104;
    (void)(alg_set_property(v_this, "MemberIsCallee", alg_bool(false)));
    alg_hold_top = rh_1104;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal(""))))) {
        Value ret_239 = alg_hold((q_0 = alg_hold(alg_property(v_theexpr, "Unit")), alg_invoke(v_this, "Qualified", (Value[]){q_0, alg_hold(alg_property(v_theexpr, "Name"))}, 2)));
        alg_root_top = rt_base;
        return ret_239;
    }
    alg_hold_top = rh_1104;
    (void)((v_obj = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1))));
    alg_hold_top = rh_1104;
    if (alg_truthy(alg_is_class(v_obj, k_chainstop))) {
        Value ret_240 = v_obj;
        alg_root_top = rt_base;
        return ret_240;
    }
    alg_hold_top = rh_1104;
    if (alg_truthy(alg_hold((or_slots[62] = alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Extension")), alg_literal(""))), !alg_truthy(or_slots[62]) ? or_slots[62] : alg_hold(alg_not(alg_hold((q_1 = alg_hold(v_obj), alg_invoke(v_this, "Responds", (Value[]){q_1, alg_hold(alg_property(v_theexpr, "Name"))}, 2))))))))) {
        Value ret_241 = alg_hold((q_2 = alg_hold(v_obj), alg_new(k_objextension, (Value[]){q_2, alg_hold(alg_invoke(v_this, "ExtensionNamed", (Value[]){v_theexpr}, 1))}, 2)));
        alg_root_top = rt_base;
        return ret_241;
    }
    alg_hold_top = rh_1104;
    if (alg_truthy(alg_is_kind(v_obj, ALG_KIND_STRING))) {
        {
            int32_t rh_1105 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1)), alg_literal("length"))))) {
                Value ret_242 = alg_hold(alg_text_length(v_obj));
                alg_root_top = rt_base;
                return ret_242;
            }
            alg_hold_top = rh_1105;
            alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined property '"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))), alg_literal("'."))));
            alg_hold_top = rh_1105;
        }
    }
    alg_hold_top = rh_1104;
    if (alg_truthy(alg_hold((or_slots[63] = alg_is_kind(v_obj, ALG_KIND_INTEGER), alg_truthy(or_slots[63]) ? or_slots[63] : alg_is_kind(v_obj, ALG_KIND_DOUBLE))))) {
        {
            int32_t rh_1106 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1)), alg_literal("tostring"))))) {
                Value ret_243 = alg_hold((q_3 = alg_hold(v_obj), alg_new(k_numbermethod, (Value[]){q_3, alg_hold(alg_property(v_theexpr, "Name"))}, 2)));
                alg_root_top = rt_base;
                return ret_243;
            }
            alg_hold_top = rh_1106;
            alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined property '"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))), alg_literal("'."))));
            alg_hold_top = rh_1106;
        }
    }
    alg_hold_top = rh_1104;
    if (alg_truthy(alg_hold(alg_not((alg_hold((or_slots[70] = alg_hold((or_slots[69] = alg_hold((or_slots[68] = alg_hold((or_slots[67] = alg_hold((or_slots[66] = alg_hold((or_slots[65] = alg_hold((or_slots[64] = alg_is_class(v_obj, k_objinstance), alg_truthy(or_slots[64]) ? or_slots[64] : alg_is_class(v_obj, k_objenumtype))), alg_truthy(or_slots[65]) ? or_slots[65] : alg_is_class(v_obj, k_objenum))), alg_truthy(or_slots[66]) ? or_slots[66] : alg_is_class(v_obj, k_objcollection))), alg_truthy(or_slots[67]) ? or_slots[67] : alg_is_class(v_obj, k_objfile))), alg_truthy(or_slots[68]) ? or_slots[68] : alg_is_class(v_obj, k_objbuffer))), alg_truthy(or_slots[69]) ? or_slots[69] : alg_is_class(v_obj, k_objclass))), alg_truthy(or_slots[70]) ? or_slots[70] : alg_is_class(v_obj, k_objcoroutine)))))))) {
        {
            int32_t rh_1107 = alg_hold_top;
            alg_raise(alg_literal("Only instances have properties."));
            alg_hold_top = rh_1107;
        }
    }
    alg_hold_top = rh_1104;
    if (alg_truthy(alg_is_class(v_obj, k_objclass))) {
        {
            int32_t rt_1108 = alg_root_top;
            int32_t rh_1109 = alg_hold_top;
            Value v_asked = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1));
            (void)v_asked;
            alg_root(&v_asked, 1);
            alg_hold_top = rh_1109;
            if (alg_truthy(alg_hold((q_4 = alg_hold(v_asked), alg_equal(q_4, alg_hold(f_foldcase(NULL, (Value[]){alg_literal("Name")}, 1))))))) {
                Value ret_244 = alg_hold(alg_str(alg_hold(alg_property((alg_cast_class(v_obj, k_objclass, "ObjClass")), "Name"))));
                alg_root_top = rt_base;
                return ret_244;
            }
            alg_hold_top = rh_1109;
            if (alg_truthy(alg_hold((q_5 = alg_hold(v_asked), alg_equal(q_5, alg_hold(f_foldcase(NULL, (Value[]){alg_literal("Parent")}, 1))))))) {
                Value ret_245 = alg_hold(alg_property((alg_cast_class(v_obj, k_objclass, "ObjClass")), "Superclass"));
                alg_root_top = rt_base;
                return ret_245;
            }
            alg_hold_top = rh_1109;
            if (alg_truthy(alg_hold((q_6 = alg_hold(v_asked), alg_equal(q_6, alg_hold(f_foldcase(NULL, (Value[]){alg_literal("Accepts")}, 1))))))) {
                Value ret_246 = alg_hold((q_7 = alg_hold(alg_cast_class(v_obj, k_objclass, "ObjClass")), alg_new(k_classmethod, (Value[]){q_7, alg_hold(alg_property(v_theexpr, "Name"))}, 2)));
                alg_root_top = rt_base;
                return ret_246;
            }
            alg_hold_top = rh_1109;
            if (alg_truthy(alg_hold((q_8 = alg_hold(v_asked), alg_equal(q_8, alg_hold(f_foldcase(NULL, (Value[]){alg_literal("Fields")}, 1))))))) {
                {
                    int32_t rt_1110 = alg_root_top;
                    int32_t rh_1111 = alg_hold_top;
                    Value v_shaped = alg_hold(alg_new(k_objcollection, (Value[]){alg_literal("Map")}, 1));
                    (void)v_shaped;
                    alg_root(&v_shaped, 1);
                    alg_hold_top = rh_1111;
                    (void)(alg_hold((q_9 = alg_hold((alg_cast_class(v_obj, k_objclass, "ObjClass"))), alg_invoke(q_9, "FieldsInto", (Value[]){alg_hold(alg_property(v_shaped, "Pairs"))}, 1))));
                    alg_hold_top = rh_1111;
                    Value ret_247 = v_shaped;
                    alg_root_top = rt_base;
                    return ret_247;
                    alg_hold_top = rh_1111;
                    alg_root_top = rt_1110;
                }
            }
            alg_hold_top = rh_1109;
            if (alg_truthy(alg_hold((or_slots[71] = alg_hold((q_10 = alg_hold(v_asked), alg_equal(q_10, alg_hold(f_foldcase(NULL, (Value[]){alg_literal("Methods")}, 1))))), alg_truthy(or_slots[71]) ? or_slots[71] : alg_hold((q_11 = alg_hold(v_asked), alg_equal(q_11, alg_hold(f_foldcase(NULL, (Value[]){alg_literal("Properties")}, 1))))))))) {
                {
                    int32_t rt_1112 = alg_root_top;
                    int32_t rh_1113 = alg_hold_top;
                    Value v_wantproperties = alg_hold((q_12 = alg_hold(v_asked), alg_equal(q_12, alg_hold(f_foldcase(NULL, (Value[]){alg_literal("Properties")}, 1)))));
                    (void)v_wantproperties;
                    alg_root(&v_wantproperties, 1);
                    alg_hold_top = rh_1113;
                    Value v_listed = alg_hold(alg_new(k_objcollection, (Value[]){alg_literal("Map")}, 1));
                    (void)v_listed;
                    alg_root(&v_listed, 1);
                    alg_hold_top = rh_1113;
                    Value v_declared = alg_hold(alg_property((alg_cast_class(v_obj, k_objclass, "ObjClass")), "Methods"));
                    (void)v_declared;
                    alg_root(&v_declared, 1);
                    alg_hold_top = rh_1113;
                    {
                        int32_t rt_1114 = alg_root_top;
                        Value loop_248 = alg_iterable(v_declared);
                        (void)loop_248;
                        alg_root(&loop_248, 1);
                        for (int32_t at_248 = 0; alg_iterable_more(loop_248, at_248); at_248++) {
                            alg_safe_point();
                            int32_t rt_1115 = alg_root_top;
                            Value v_key = alg_iterable_at(loop_248, at_248);
                            (void)v_key;
                            alg_root(&v_key, 1);
                            {
                                int32_t rt_1116 = alg_root_top;
                                int32_t rh_1117 = alg_hold_top;
                                Value v_found = alg_hold(alg_invoke(v_declared, "Get", (Value[]){v_key}, 1));
                                (void)v_found;
                                alg_root(&v_found, 1);
                                alg_hold_top = rh_1117;
                                {
                                    int32_t rt_1118 = alg_root_top;
                                    int32_t rh_1119 = alg_hold_top;
                                    Value v_i = alg_int(0);
                                    (void)v_i;
                                    alg_root(&v_i, 1);
                                    alg_hold_top = rh_1119;
                                    {
                                        int32_t rh_1120 = alg_hold_top;
                                        for (; (alg_hold_top = rh_1120, alg_truthy(alg_hold((q_13 = alg_hold(v_i), alg_less(q_13, alg_hold(alg_property(v_found, "Length"))))))); (alg_hold_top = rh_1120, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                                            alg_safe_point();
                                            {
                                                int32_t rt_1121 = alg_root_top;
                                                int32_t rh_1122 = alg_hold_top;
                                                Value v_each = alg_hold(alg_cast_class(alg_subscript_get(v_found, v_i), k_objfunction, "ObjFunction"));
                                                (void)v_each;
                                                alg_root(&v_each, 1);
                                                alg_hold_top = rh_1122;
                                                if (alg_truthy(alg_hold((q_14 = alg_hold(alg_property(alg_hold(alg_property(v_each, "Declaration")), "IsProperty")), alg_not_equal(q_14, v_wantproperties))))) {
                                                    continue;
                                                }
                                                alg_hold_top = rh_1122;
                                                Value v_written = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_each, "Declaration")), "Name")), "Lexeme"))));
                                                (void)v_written;
                                                alg_root(&v_written, 1);
                                                alg_hold_top = rh_1122;
                                                if (alg_truthy(alg_hold(alg_not(alg_hold((q_15 = alg_hold(alg_property(v_listed, "Pairs")), alg_invoke(q_15, "Contains", (Value[]){v_written}, 1))))))) {
                                                    (void)(alg_hold((q_16 = alg_hold(alg_property(v_listed, "Pairs")), q_17 = alg_hold(v_written), alg_invoke(q_16, "Put", (Value[]){q_17, alg_hold(alg_new(k_objcollection, (Value[]){alg_literal("List")}, 1))}, 2))));
                                                }
                                                alg_hold_top = rh_1122;
                                                Value v_shape = alg_hold(alg_new(k_objcollection, (Value[]){alg_literal("List")}, 1));
                                                (void)v_shape;
                                                alg_root(&v_shape, 1);
                                                alg_hold_top = rh_1122;
                                                {
                                                    int32_t rt_1123 = alg_root_top;
                                                    Value loop_249 = alg_iterable(alg_hold(alg_property(alg_hold(alg_property(v_each, "Declaration")), "ParamTypes")));
                                                    (void)loop_249;
                                                    alg_root(&loop_249, 1);
                                                    for (int32_t at_249 = 0; alg_iterable_more(loop_249, at_249); at_249++) {
                                                        alg_safe_point();
                                                        int32_t rt_1124 = alg_root_top;
                                                        Value v_t = alg_iterable_at(loop_249, at_249);
                                                        (void)v_t;
                                                        alg_root(&v_t, 1);
                                                        (void)(alg_hold((q_18 = alg_hold(alg_property(v_shape, "Items")), alg_invoke(q_18, "Add", (Value[]){alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold(alg_str(v_t))}, 1))}, 1))));
                                                        alg_root_top = rt_1124;
                                                    }
                                                    alg_root_top = rt_1123;
                                                }
                                                alg_hold_top = rh_1122;
                                                (void)(alg_hold((q_20 = alg_hold(alg_property((alg_hold(alg_cast_class((q_19 = alg_hold(alg_property(v_listed, "Pairs")), alg_invoke(q_19, "Get", (Value[]){v_written}, 1)), k_objcollection, "ObjCollection"))), "Items")), alg_invoke(q_20, "Add", (Value[]){v_shape}, 1))));
                                                alg_hold_top = rh_1122;
                                                alg_root_top = rt_1121;
                                            }
                                        }
                                    }
                                    alg_hold_top = rh_1119;
                                    alg_root_top = rt_1118;
                                }
                                alg_hold_top = rh_1117;
                                alg_root_top = rt_1116;
                            }
                            alg_root_top = rt_1115;
                        }
                        alg_root_top = rt_1114;
                    }
                    alg_hold_top = rh_1113;
                    Value ret_250 = v_listed;
                    alg_root_top = rt_base;
                    return ret_250;
                    alg_hold_top = rh_1113;
                    alg_root_top = rt_1112;
                }
            }
            alg_hold_top = rh_1109;
            alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined property '"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))))), alg_literal("'."))));
            alg_hold_top = rh_1109;
            alg_root_top = rt_1108;
        }
    }
    alg_hold_top = rh_1104;
    if (alg_truthy(alg_is_class(v_obj, k_objinstance))) {
        {
            int32_t rt_1125 = alg_root_top;
            int32_t rh_1126 = alg_hold_top;
            if (alg_truthy(v_ascallee)) {
                {
                    int32_t rt_1127 = alg_root_top;
                    int32_t rh_1128 = alg_hold_top;
                    Value v_called = alg_hold((q_21 = alg_hold(alg_property(v_obj, "Klass")), alg_invoke(q_21, "FindMethod", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1))}, 1)));
                    (void)v_called;
                    alg_root(&v_called, 1);
                    alg_hold_top = rh_1128;
                    if (alg_truthy(alg_hold(alg_not_equal(v_called, alg_nil())))) {
                        Value ret_251 = alg_hold(alg_invoke(v_called, "Bind", (Value[]){v_obj}, 1));
                        alg_root_top = rt_base;
                        return ret_251;
                    }
                    alg_hold_top = rh_1128;
                    alg_root_top = rt_1127;
                }
            }
            alg_hold_top = rh_1126;
            Value v_member = alg_hold((q_22 = alg_hold(alg_property(v_obj, "Klass")), alg_invoke(q_22, "MethodOfArity", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1)), alg_int(0)}, 2)));
            (void)v_member;
            alg_root(&v_member, 1);
            alg_hold_top = rh_1126;
            if (alg_truthy(alg_hold((or_slots[73] = alg_hold((or_slots[72] = alg_hold(alg_not_equal(v_member, alg_nil())), !alg_truthy(or_slots[72]) ? or_slots[72] : alg_hold(alg_property(alg_hold(alg_property(v_member, "Declaration")), "IsProperty")))), !alg_truthy(or_slots[73]) ? or_slots[73] : alg_hold(alg_not(alg_hold((q_23 = alg_hold(alg_property(v_obj, "Fields")), alg_invoke(q_23, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))}, 1))}, 1))))))))) {
                Value ret_252 = alg_hold((q_24 = alg_hold(alg_invoke(v_member, "Bind", (Value[]){v_obj}, 1)), q_25 = alg_hold(v_this), alg_invoke(q_24, "Call", (Value[]){q_25, alg_hold(alg_list())}, 2)));
                alg_root_top = rt_base;
                return ret_252;
            }
            alg_hold_top = rh_1126;
            alg_root_top = rt_1125;
        }
    }
    alg_hold_top = rh_1104;
    Value ret_253 = alg_hold((q_26 = alg_hold(v_obj), alg_invoke(q_26, "Get", (Value[]){alg_hold(alg_property(v_theexpr, "Name"))}, 1)));
    alg_root_top = rt_base;
    return ret_253;
    alg_hold_top = rh_1104;
    Value ret_254 = alg_nil();
    alg_root_top = rt_base;
    return ret_254;
}

static Value m_interpreter_visitsetexpr_1_setexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "SetExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1129 = alg_hold_top;
    Value v_obj = alg_nil();
    (void)v_obj;
    alg_root(&v_obj, 1);
    alg_hold_top = rh_1129;
    Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_1129;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal(""))))) {
        {
            int32_t rh_1130 = alg_hold_top;
            (void)((v_value = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1))));
            alg_hold_top = rh_1130;
            (void)(alg_hold((q_0 = alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Unit")))), q_1 = alg_hold(alg_property(v_theexpr, "Name")), alg_invoke(v_this, "AssignQualified", (Value[]){q_0, q_1, v_value}, 3))));
            alg_hold_top = rh_1130;
            Value ret_255 = v_value;
            alg_root_top = rt_base;
            return ret_255;
            alg_hold_top = rh_1130;
        }
    }
    alg_hold_top = rh_1129;
    (void)((v_obj = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1))));
    alg_hold_top = rh_1129;
    if (alg_truthy(alg_hold(alg_not((alg_is_class(v_obj, k_objinstance)))))) {
        {
            int32_t rh_1131 = alg_hold_top;
            alg_raise(alg_literal("Only instances have fields."));
            alg_hold_top = rh_1131;
        }
    }
    alg_hold_top = rh_1129;
    (void)((v_value = alg_hold((q_2 = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1)), alg_invoke(v_this, "Widen", (Value[]){q_2, alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Declared"))))}, 2)))));
    alg_hold_top = rh_1129;
    (void)(alg_hold((q_3 = alg_hold(v_obj), q_4 = alg_hold(alg_property(v_theexpr, "Name")), alg_invoke(q_3, "Set", (Value[]){q_4, v_value}, 2))));
    alg_hold_top = rh_1129;
    Value ret_256 = v_value;
    alg_root_top = rt_base;
    return ret_256;
    alg_hold_top = rh_1129;
    Value ret_257 = alg_nil();
    alg_root_top = rt_base;
    return ret_257;
}

static Value m_interpreter_visitsuperexpr_1_superexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "SuperExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1132 = alg_hold_top;
    Value v_distance = alg_nil();
    (void)v_distance;
    alg_root(&v_distance, 1);
    alg_hold_top = rh_1132;
    Value v_superclass = alg_nil();
    (void)v_superclass;
    alg_root(&v_superclass, 1);
    alg_hold_top = rh_1132;
    Value v_obj = alg_nil();
    (void)v_obj;
    alg_root(&v_obj, 1);
    alg_hold_top = rh_1132;
    Value v_method = alg_nil();
    (void)v_method;
    alg_root(&v_method, 1);
    alg_hold_top = rh_1132;
    (void)((v_distance = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Locals"), "Get", (Value[]){v_theexpr}, 1), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1132;
    (void)((v_superclass = alg_hold(alg_cast_class(alg_invoke(alg_property(v_this, "Env"), "GetAt", (Value[]){v_distance, alg_literal("super")}, 2), k_objclass, "ObjClass"))));
    alg_hold_top = rh_1132;
    (void)((v_obj = alg_hold(alg_cast_class((q_0 = alg_hold(alg_property(v_this, "Env")), alg_invoke(q_0, "GetAt", (Value[]){alg_hold(alg_subtract(v_distance, alg_int(1))), alg_literal("this")}, 2)), k_objinstance, "ObjInstance"))));
    alg_hold_top = rh_1132;
    (void)((v_method = alg_hold((q_1 = alg_hold(v_superclass), alg_invoke(q_1, "FindMethod", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Method")), "Lexeme"))}, 1))}, 1)))));
    alg_hold_top = rh_1132;
    if (alg_truthy(alg_hold(alg_equal(v_method, alg_nil())))) {
        alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined property '"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Method")), "Lexeme")))))), alg_literal("'."))));
    }
    alg_hold_top = rh_1132;
    Value ret_258 = alg_hold(alg_invoke(v_method, "Bind", (Value[]){v_obj}, 1));
    alg_root_top = rt_base;
    return ret_258;
    alg_hold_top = rh_1132;
    Value ret_259 = alg_nil();
    alg_root_top = rt_base;
    return ret_259;
}

static Value m_interpreter_visitthisexpr_1_thisexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "ThisExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1133 = alg_hold_top;
    Value ret_260 = alg_hold((q_0 = alg_hold(alg_property(v_theexpr, "Keyword")), alg_invoke(v_this, "LookupVariable", (Value[]){q_0, v_theexpr}, 2)));
    alg_root_top = rt_base;
    return ret_260;
    alg_hold_top = rh_1133;
    Value ret_261 = alg_nil();
    alg_root_top = rt_base;
    return ret_261;
}

static Value m_interpreter_classnameof_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_obj = args[0];
    (void)v_obj;
    alg_root(&v_obj, 1);
    int32_t rh_1134 = alg_hold_top;
    {
        AlgFrame frame_262;
        alg_push_frame(&frame_262);
        if (ALG_SETJMP(frame_262.jump) == 0) {
            {
                int32_t rh_1135 = alg_hold_top;
                volatile Value ret_263 = alg_hold(alg_cast_kind(alg_property(v_obj, "ClassName"), ALG_KIND_STRING, "String"));
                alg_pop_frame();
                alg_root_top = rt_base;
                return ret_263;
                alg_hold_top = rh_1135;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_262.raised)) {
                alg_raise(frame_262.raised);
            }
            else {
                static const char *names_262[] = {"String"};
                int32_t which_262 = alg_handler(frame_262.raised, names_262, 1);
                if (which_262 == 0) {
                    {
                        int32_t rt_1136 = alg_root_top;
                        volatile Value v_e = frame_262.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        volatile Value ret_264 = alg_literal("");
                        alg_root_top = rt_base;
                        return ret_264;
                        alg_root_top = rt_1136;
                    }
                }
                else {
                    alg_raise(frame_262.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1134;
    volatile Value ret_265 = alg_nil();
    alg_root_top = rt_base;
    return ret_265;
}

static Value m_interpreter_istruthy_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_obj = args[0];
    (void)v_obj;
    alg_root(&v_obj, 1);
    int32_t rh_1137 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[74] = alg_hold(alg_equal(v_obj, alg_nil())), alg_truthy(or_slots[74]) ? or_slots[74] : alg_hold(alg_equal(v_obj, alg_bool(false))))))) {
        Value ret_266 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_266;
    }
    alg_hold_top = rh_1137;
    if (alg_truthy(alg_is_kind(v_obj, ALG_KIND_INTEGER))) {
        Value ret_267 = alg_hold(alg_not_equal(v_obj, alg_int(0)));
        alg_root_top = rt_base;
        return ret_267;
    }
    alg_hold_top = rh_1137;
    if (alg_truthy(alg_is_class(v_obj, k_objenum))) {
        Value ret_268 = alg_hold(alg_not_equal(alg_hold(alg_property(v_obj, "Ordinal")), alg_int(0)));
        alg_root_top = rt_base;
        return ret_268;
    }
    alg_hold_top = rh_1137;
    Value ret_269 = alg_bool(true);
    alg_root_top = rt_base;
    return ret_269;
    alg_hold_top = rh_1137;
    Value ret_270 = alg_nil();
    alg_root_top = rt_base;
    return ret_270;
}

static Value m_interpreter_isequal_2(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_a = args[0];
    (void)v_a;
    alg_root(&v_a, 1);
    Value v_b = args[1];
    (void)v_b;
    alg_root(&v_b, 1);
    int32_t rh_1138 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[75] = alg_hold(alg_equal(v_a, alg_nil())), !alg_truthy(or_slots[75]) ? or_slots[75] : alg_hold(alg_equal(v_b, alg_nil())))))) {
        Value ret_271 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_271;
    }
    alg_hold_top = rh_1138;
    if (alg_truthy(alg_hold(alg_equal(v_a, alg_nil())))) {
        Value ret_272 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_272;
    }
    alg_hold_top = rh_1138;
    Value ret_273 = alg_hold(alg_equal(v_a, v_b));
    alg_root_top = rt_base;
    return ret_273;
    alg_hold_top = rh_1138;
    Value ret_274 = alg_nil();
    alg_root_top = rt_base;
    return ret_274;
}

static Value m_interpreter_widen_2_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    Value v_declared = alg_widen(args[1], "String");
    (void)v_declared;
    alg_root(&v_declared, 1);
    int32_t rh_1139 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[76] = alg_hold(alg_equal(v_declared, alg_literal(""))), alg_truthy(or_slots[76]) ? or_slots[76] : alg_hold(alg_equal(v_value, alg_nil())))))) {
        Value ret_275 = v_value;
        alg_root_top = rt_base;
        return ret_275;
    }
    alg_hold_top = rh_1139;
    if (alg_truthy(alg_hold(f_issubrange(NULL, (Value[]){v_declared}, 1)))) {
        {
            int32_t rh_1140 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "InSubrange", (Value[]){v_value, v_declared}, 2)))))) {
                alg_raise(alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_str(v_value)), alg_literal(" is not in "))), alg_add(q_0, v_declared))), alg_char_value(46))));
            }
            alg_hold_top = rh_1140;
            Value ret_276 = v_value;
            alg_root_top = rt_base;
            return ret_276;
            alg_hold_top = rh_1140;
        }
    }
    alg_hold_top = rh_1139;
    if (alg_truthy(alg_hold((or_slots[77] = alg_hold(alg_equal(v_declared, alg_literal("Double"))), !alg_truthy(or_slots[77]) ? or_slots[77] : alg_is_kind(v_value, ALG_KIND_INTEGER))))) {
        Value ret_277 = alg_hold(alg_multiply(v_value, alg_double(1.0)));
        alg_root_top = rt_base;
        return ret_277;
    }
    alg_hold_top = rh_1139;
    if (alg_truthy(alg_hold((or_slots[78] = alg_hold(alg_equal(v_declared, alg_literal("String"))), !alg_truthy(or_slots[78]) ? or_slots[78] : alg_is_kind(v_value, ALG_KIND_CHAR))))) {
        Value ret_278 = alg_hold(alg_str(v_value));
        alg_root_top = rt_base;
        return ret_278;
    }
    alg_hold_top = rh_1139;
    Value ret_279 = v_value;
    alg_root_top = rt_base;
    return ret_279;
    alg_hold_top = rh_1139;
    Value ret_280 = alg_nil();
    alg_root_top = rt_base;
    return ret_280;
}

static Value m_interpreter_evaluate_1_expr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "Expr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1141 = alg_hold_top;
    Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_1141;
    (void)((v_value = alg_hold(alg_invoke(v_theexpr, "Accept", (Value[]){v_this}, 1))));
    alg_hold_top = rh_1141;
    if (alg_truthy(alg_hold((or_slots[79] = alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Cast")), alg_literal(""))), !alg_truthy(or_slots[79]) ? or_slots[79] : alg_hold(alg_not_equal(v_value, alg_nil())))))) {
        {
            int32_t rh_1142 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not(alg_hold((q_0 = alg_hold(v_value), alg_invoke(v_this, "SatisfiesType", (Value[]){q_0, alg_hold(alg_property(v_theexpr, "Cast"))}, 2))))))) {
                alg_raise(alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Cannot cast "), alg_hold(f_typenameof(NULL, (Value[]){v_value}, 1)))), alg_literal(" to "))), alg_add(q_1, alg_hold(alg_property(v_theexpr, "Cast"))))), alg_char_value(46))));
            }
            alg_hold_top = rh_1142;
        }
    }
    alg_hold_top = rh_1141;
    Value ret_281 = v_value;
    alg_root_top = rt_base;
    return ret_281;
    alg_hold_top = rh_1141;
    Value ret_282 = alg_nil();
    alg_root_top = rt_base;
    return ret_282;
}

static Value m_interpreter_execute_1_stmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "Stmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1143 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(v_thestmt, "Line")), alg_int(0))))) {
        {
            int32_t rh_1144 = alg_hold_top;
            (void)((alg_declared(d_interpVsiteVfile, "INTERP_SITE_FILE"), (v_interpVsiteVfile = alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "File")))))));
            alg_hold_top = rh_1144;
            (void)((alg_declared(d_interpVsiteVline, "INTERP_SITE_LINE"), (v_interpVsiteVline = alg_hold(alg_property(v_thestmt, "Line")))));
            alg_hold_top = rh_1144;
        }
    }
    alg_hold_top = rh_1143;
    (void)(alg_hold(alg_invoke(v_thestmt, "Accept", (Value[]){v_this}, 1)));
    alg_hold_top = rh_1143;
    Value ret_283 = alg_nil();
    alg_root_top = rt_base;
    return ret_283;
}

static Value m_interpreter_resolve_2_expr_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "Expr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    Value v_depth = alg_widen(args[1], "Integer");
    (void)v_depth;
    alg_root(&v_depth, 1);
    int32_t rh_1145 = alg_hold_top;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Put", (Value[]){v_theexpr, v_depth}, 2)));
    alg_hold_top = rh_1145;
    Value ret_284 = alg_nil();
    alg_root_top = rt_base;
    return ret_284;
}

static Value m_interpreter_executeblock_2_list_environment(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    volatile Value v_newenv = alg_widen(args[1], "Environment");
    (void)v_newenv;
    alg_root(&v_newenv, 1);
    int32_t rh_1146 = alg_hold_top;
    volatile Value v_previousenv = alg_nil();
    (void)v_previousenv;
    alg_root(&v_previousenv, 1);
    alg_hold_top = rh_1146;
    (void)((v_previousenv = alg_hold(alg_cast_class(alg_property(v_this, "Env"), k_environment, "Environment"))));
    alg_hold_top = rh_1146;
    {
        AlgFrame frame_285;
        int32_t reraise_285 = 0;
        alg_push_frame(&frame_285);
        if (ALG_SETJMP(frame_285.jump) == 0) {
            {
                int32_t rt_1147 = alg_root_top;
                int32_t rh_1148 = alg_hold_top;
                (void)(alg_hold(alg_set_property(v_this, "Env", v_newenv)));
                alg_hold_top = rh_1148;
                volatile Value v_i = alg_int(0);
                (void)v_i;
                alg_root(&v_i, 1);
                alg_hold_top = rh_1148;
                {
                    int32_t rh_1149 = alg_hold_top;
                    while ((alg_hold_top = rh_1149, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_statements, "Length")))))))) {
                        alg_safe_point();
                        {
                            int32_t rh_1150 = alg_hold_top;
                            {
                                AlgFrame frame_286;
                                alg_push_frame(&frame_286);
                                if (ALG_SETJMP(frame_286.jump) == 0) {
                                    {
                                        int32_t rh_1151 = alg_hold_top;
                                        (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_subscript_get(v_statements, v_i))}, 1)));
                                        alg_hold_top = rh_1151;
                                        (void)((v_i = alg_hold(alg_add(v_i, alg_int(1)))));
                                        alg_hold_top = rh_1151;
                                    }
                                    alg_pop_frame();
                                }
                                else {
                                    if (alg_closing(frame_286.raised)) {
                                        alg_raise(frame_286.raised);
                                    }
                                    else {
                                        static const char *names_286[] = {"Jumped"};
                                        int32_t which_286 = alg_handler(frame_286.raised, names_286, 1);
                                        if (which_286 == 0) {
                                            {
                                                int32_t rt_1152 = alg_root_top;
                                                volatile Value v_g = frame_286.raised;
                                                (void)v_g;
                                                alg_root(&v_g, 1);
                                                {
                                                    int32_t rt_1153 = alg_root_top;
                                                    int32_t rh_1154 = alg_hold_top;
                                                    volatile Value v_at = alg_hold((q_1 = alg_hold(v_statements), f_labelat(NULL, (Value[]){q_1, alg_hold(alg_property(v_g, "Label"))}, 2)));
                                                    (void)v_at;
                                                    alg_root(&v_at, 1);
                                                    alg_hold_top = rh_1154;
                                                    if (alg_truthy(alg_hold(alg_less(v_at, alg_int(0))))) {
                                                        alg_raise(v_g);
                                                    }
                                                    alg_hold_top = rh_1154;
                                                    (void)((v_i = v_at));
                                                    alg_hold_top = rh_1154;
                                                    alg_root_top = rt_1153;
                                                }
                                                alg_root_top = rt_1152;
                                            }
                                        }
                                        else {
                                            alg_raise(frame_286.raised);
                                        }
                                    }
                                }
                            }
                            alg_hold_top = rh_1150;
                        }
                    }
                }
                alg_hold_top = rh_1148;
                alg_root_top = rt_1147;
            }
            alg_pop_frame();
        }
        else {
            reraise_285 = 1;
        }
        {
            int32_t rh_1155 = alg_hold_top;
            (void)(alg_hold(alg_set_property(v_this, "Env", v_previousenv)));
            alg_hold_top = rh_1155;
        }
        if (reraise_285) alg_raise(frame_285.raised);
    }
    alg_hold_top = rh_1146;
    volatile Value ret_287 = alg_nil();
    alg_root_top = rt_base;
    return ret_287;
}

static Value m_interpreter_visitblockstmt_1_blockstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "BlockStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1156 = alg_hold_top;
    Value v_newenv = alg_hold(alg_new(k_environment, NULL, 0));
    (void)v_newenv;
    alg_root(&v_newenv, 1);
    alg_hold_top = rh_1156;
    (void)(alg_hold(alg_set_property(v_newenv, "Enclosing", alg_property(v_this, "Env"))));
    alg_hold_top = rh_1156;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_thestmt, "Statements")), alg_invoke(v_this, "ExecuteBlock", (Value[]){q_0, v_newenv}, 2))));
    alg_hold_top = rh_1156;
    Value ret_288 = alg_nil();
    alg_root_top = rt_base;
    return ret_288;
}

static Value m_interpreter_visitclassstmt_1_classstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "ClassStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1157 = alg_hold_top;
    Value v_klass = alg_nil();
    (void)v_klass;
    alg_root(&v_klass, 1);
    alg_hold_top = rh_1157;
    Value v_superclass = alg_nil();
    (void)v_superclass;
    alg_root(&v_superclass, 1);
    alg_hold_top = rh_1157;
    Value v_methods = alg_nil();
    (void)v_methods;
    alg_root(&v_methods, 1);
    alg_hold_top = rh_1157;
    Value v_thefunction = alg_nil();
    (void)v_thefunction;
    alg_root(&v_thefunction, 1);
    alg_hold_top = rh_1157;
    (void)((v_superclass = alg_nil()));
    alg_hold_top = rh_1157;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Superclass")), alg_nil())))) {
        {
            int32_t rh_1158 = alg_hold_top;
            (void)((v_superclass = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_thestmt, "Superclass"))}, 1))));
            alg_hold_top = rh_1158;
            if (alg_truthy(alg_hold(alg_not((alg_is_class(v_superclass, k_objclass)))))) {
                {
                    int32_t rh_1159 = alg_hold_top;
                    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Superclass")), "Name")), "Lexeme")))))), alg_literal("' is not a class."))));
                    alg_hold_top = rh_1159;
                }
            }
            alg_hold_top = rh_1158;
        }
    }
    alg_hold_top = rh_1157;
    Value v_shell = alg_hold(alg_invoke(v_this, "HoistedClass", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1));
    (void)v_shell;
    alg_root(&v_shell, 1);
    alg_hold_top = rh_1157;
    if (alg_truthy(alg_hold(alg_equal(v_shell, alg_nil())))) {
        (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Env")), alg_invoke(q_0, "Define", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_nil()}, 2))));
    }
    alg_hold_top = rh_1157;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Superclass")), alg_nil())))) {
        {
            int32_t rt_1160 = alg_root_top;
            int32_t rh_1161 = alg_hold_top;
            Value v_previous = alg_property(v_this, "Env");
            (void)v_previous;
            alg_root(&v_previous, 1);
            alg_hold_top = rh_1161;
            (void)(alg_set_property(v_this, "Env", alg_hold(alg_new(k_environment, NULL, 0))));
            alg_hold_top = rh_1161;
            (void)(alg_hold(alg_set_property(alg_property(v_this, "Env"), "Enclosing", v_previous)));
            alg_hold_top = rh_1161;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Env"), "Define", (Value[]){alg_literal("super"), v_superclass}, 2)));
            alg_hold_top = rh_1161;
            alg_root_top = rt_1160;
        }
    }
    alg_hold_top = rh_1157;
    (void)((v_methods = alg_hold(alg_map())));
    alg_hold_top = rh_1157;
    {
        int32_t rt_1162 = alg_root_top;
        Value loop_289 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
        (void)loop_289;
        alg_root(&loop_289, 1);
        for (int32_t at_289 = 0; alg_iterable_more(loop_289, at_289); at_289++) {
            alg_safe_point();
            int32_t rt_1163 = alg_root_top;
            Value v_method = alg_iterable_at(loop_289, at_289);
            (void)v_method;
            alg_root(&v_method, 1);
            {
                int32_t rt_1164 = alg_root_top;
                int32_t rh_1165 = alg_hold_top;
                (void)((v_thefunction = alg_hold((q_1 = alg_hold(v_method), q_2 = alg_hold(alg_property(v_this, "Env")), alg_new(k_objfunction, (Value[]){q_1, q_2, alg_hold(alg_equal(alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))}, 1)), alg_literal("init")))}, 3)))));
                alg_hold_top = rh_1165;
                Value v_methodkey = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))}, 1));
                (void)v_methodkey;
                alg_root(&v_methodkey, 1);
                alg_hold_top = rh_1165;
                if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_methods, "Contains", (Value[]){v_methodkey}, 1)))))) {
                    (void)(alg_hold((q_3 = alg_hold(v_methods), q_4 = alg_hold(v_methodkey), alg_invoke(q_3, "Put", (Value[]){q_4, alg_hold(alg_list())}, 2))));
                }
                alg_hold_top = rh_1165;
                (void)(alg_hold((q_5 = alg_hold(alg_invoke(v_methods, "Get", (Value[]){v_methodkey}, 1)), alg_invoke(q_5, "Add", (Value[]){v_thefunction}, 1))));
                alg_hold_top = rh_1165;
                alg_root_top = rt_1164;
            }
            alg_root_top = rt_1163;
        }
        alg_root_top = rt_1162;
    }
    alg_hold_top = rh_1157;
    if (alg_truthy(alg_hold(alg_not_equal(v_shell, alg_nil())))) {
        {
            int32_t rh_1166 = alg_hold_top;
            (void)((v_klass = alg_cast_class(v_shell, k_objclass, "ObjClass")));
            alg_hold_top = rh_1166;
            (void)(alg_hold((q_6 = alg_hold(v_klass), alg_set_property(q_6, "Superclass", alg_cast_class(v_superclass, k_objclass, "ObjClass")))));
            alg_hold_top = rh_1166;
            (void)(alg_hold(alg_set_property(v_klass, "Methods", v_methods)));
            alg_hold_top = rh_1166;
            (void)(alg_hold((q_7 = alg_hold(v_klass), alg_set_property(q_7, "Fields", alg_hold(alg_property(v_thestmt, "Fields"))))));
            alg_hold_top = rh_1166;
        }
    } else {
        (void)((v_klass = alg_hold((q_8 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), q_9 = alg_hold(v_superclass), q_10 = alg_hold(v_methods), alg_new(k_objclass, (Value[]){q_8, q_9, q_10, alg_hold(alg_property(v_thestmt, "Fields"))}, 4)))));
    }
    alg_hold_top = rh_1157;
    {
        int32_t rt_1167 = alg_root_top;
        Value loop_290 = alg_iterable(alg_hold(alg_invoke(v_methods, "Keys", NULL, 0)));
        (void)loop_290;
        alg_root(&loop_290, 1);
        for (int32_t at_290 = 0; alg_iterable_more(loop_290, at_290); at_290++) {
            alg_safe_point();
            int32_t rt_1168 = alg_root_top;
            Value v_name = alg_iterable_at(loop_290, at_290);
            (void)v_name;
            alg_root(&v_name, 1);
            {
                int32_t rt_1169 = alg_root_top;
                Value loop_291 = alg_iterable(alg_hold(alg_invoke(v_methods, "Get", (Value[]){v_name}, 1)));
                (void)loop_291;
                alg_root(&loop_291, 1);
                for (int32_t at_291 = 0; alg_iterable_more(loop_291, at_291); at_291++) {
                    alg_safe_point();
                    int32_t rt_1170 = alg_root_top;
                    Value v_each = alg_iterable_at(loop_291, at_291);
                    (void)v_each;
                    alg_root(&v_each, 1);
                    (void)(alg_hold(alg_set_property(v_each, "Owner", v_klass)));
                    alg_root_top = rt_1170;
                }
                alg_root_top = rt_1169;
            }
            alg_root_top = rt_1168;
        }
        alg_root_top = rt_1167;
    }
    alg_hold_top = rh_1157;
    if (alg_truthy(alg_hold(alg_not_equal(v_superclass, alg_nil())))) {
        {
            int32_t rh_1171 = alg_hold_top;
            (void)(alg_set_property(v_this, "Env", alg_hold(alg_property(alg_property(v_this, "Env"), "Enclosing"))));
            alg_hold_top = rh_1171;
        }
    }
    alg_hold_top = rh_1157;
    (void)(alg_hold((q_11 = alg_hold(alg_property(v_this, "Env")), q_12 = alg_hold(alg_property(v_thestmt, "Name")), alg_invoke(q_11, "Assign", (Value[]){q_12, v_klass}, 2))));
    alg_hold_top = rh_1157;
    Value ret_292 = alg_nil();
    alg_root_top = rt_base;
    return ret_292;
}

static Value m_interpreter_visitobjectstmt_1_objectstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "ObjectStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1172 = alg_hold_top;
    Value v_klass = alg_nil();
    (void)v_klass;
    alg_root(&v_klass, 1);
    alg_hold_top = rh_1172;
    Value v_hasid = alg_bool(false);
    (void)v_hasid;
    alg_root(&v_hasid, 1);
    alg_hold_top = rh_1172;
    {
        int32_t rt_1173 = alg_root_top;
        Value loop_293 = alg_iterable(alg_hold(alg_property(v_thestmt, "Fields")));
        (void)loop_293;
        alg_root(&loop_293, 1);
        for (int32_t at_293 = 0; alg_iterable_more(loop_293, at_293); at_293++) {
            alg_safe_point();
            int32_t rt_1174 = alg_root_top;
            Value v_field = alg_iterable_at(loop_293, at_293);
            (void)v_field;
            alg_root(&v_field, 1);
            if (alg_truthy(alg_hold(alg_equal(alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme"))}, 1)), alg_literal("id"))))) {
                (void)((v_hasid = alg_bool(true)));
            }
            alg_root_top = rt_1174;
        }
        alg_root_top = rt_1173;
    }
    alg_hold_top = rh_1172;
    if (alg_truthy(alg_hold(alg_not(v_hasid)))) {
        {
            int32_t rt_1175 = alg_root_top;
            int32_t rh_1176 = alg_hold_top;
            Value v_idname = alg_hold((q_0 = alg_hold(e_tokentype_tokenVidentifier), alg_new(k_token, (Value[]){q_0, alg_literal("Id"), alg_nil(), alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "LineNumber"))}, 4)));
            (void)v_idname;
            alg_root(&v_idname, 1);
            alg_hold_top = rh_1176;
            (void)(alg_hold((q_2 = alg_hold(alg_property(v_thestmt, "Fields")), alg_invoke(q_2, "Add", (Value[]){alg_hold((q_1 = alg_hold(v_idname), alg_new(k_varstmt, (Value[]){q_1, alg_hold(alg_new(k_literalexpr, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))}, 2)))}, 1))));
            alg_hold_top = rh_1176;
            alg_root_top = rt_1175;
        }
    }
    alg_hold_top = rh_1172;
    (void)(alg_hold(alg_invoke(v_this, "VisitClassStmt", (Value[]){alg_hold((q_3 = alg_hold(alg_property(v_thestmt, "Name")), q_4 = alg_hold(alg_property(v_thestmt, "Superclass")), q_5 = alg_hold(alg_property(v_thestmt, "Methods")), alg_new(k_classstmt, (Value[]){q_3, q_4, q_5, alg_hold(alg_property(v_thestmt, "Fields"))}, 4)))}, 1)));
    alg_hold_top = rh_1172;
    (void)((v_klass = alg_hold(alg_cast_class((q_6 = alg_hold(alg_property(v_this, "Env")), alg_invoke(q_6, "Get", (Value[]){alg_hold(alg_property(v_thestmt, "Name"))}, 1)), k_objclass, "ObjClass"))));
    alg_hold_top = rh_1172;
    (void)(alg_hold((q_7 = alg_hold(alg_property(v_this, "Env")), q_8 = alg_hold(alg_property(v_thestmt, "Name")), alg_invoke(q_7, "Assign", (Value[]){q_8, alg_hold(alg_new(k_objsingleton, (Value[]){v_klass, v_this}, 2))}, 2))));
    alg_hold_top = rh_1172;
    Value ret_294 = alg_nil();
    alg_root_top = rt_base;
    return ret_294;
}

static Value m_interpreter_visitsubrangestmt_1_subrangestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "SubrangeStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1177 = alg_hold_top;
    Value ret_295 = alg_nil();
    alg_root_top = rt_base;
    return ret_295;
}

static Value m_interpreter_visitenumstmt_1_enumstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "EnumStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1178 = alg_hold_top;
    Value v_thetype = alg_nil();
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    alg_hold_top = rh_1178;
    (void)((v_thetype = alg_hold(alg_new(k_objenumtype, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))));
    alg_hold_top = rh_1178;
    {
        int32_t rt_1179 = alg_root_top;
        Value loop_296 = alg_iterable(alg_hold(alg_property(v_thestmt, "Members")));
        (void)loop_296;
        alg_root(&loop_296, 1);
        for (int32_t at_296 = 0; alg_iterable_more(loop_296, at_296); at_296++) {
            alg_safe_point();
            int32_t rt_1180 = alg_root_top;
            Value v_themember = alg_iterable_at(loop_296, at_296);
            (void)v_themember;
            alg_root(&v_themember, 1);
            {
                int32_t rt_1181 = alg_root_top;
                int32_t rh_1182 = alg_hold_top;
                Value v_membername = alg_hold(alg_str(alg_hold(alg_property(v_themember, "Lexeme"))));
                (void)v_membername;
                alg_root(&v_membername, 1);
                alg_hold_top = rh_1182;
                Value v_member = alg_hold(alg_invoke(v_thetype, "Add", (Value[]){v_membername}, 1));
                (void)v_member;
                alg_root(&v_member, 1);
                alg_hold_top = rh_1182;
                Value v_clash = alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Env"), "Values")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_membername}, 1))}, 1)));
                (void)v_clash;
                alg_root(&v_clash, 1);
                alg_hold_top = rh_1182;
                if (alg_truthy(v_clash)) {
                    (void)((v_clash = alg_is_class(alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Env"), "Values")), alg_invoke(q_1, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_membername}, 1))}, 1))), k_objenum)));
                }
                alg_hold_top = rh_1182;
                if (alg_truthy(v_clash)) {
                    (void)((v_clash = alg_hold((q_3 = alg_hold(alg_property((alg_hold(alg_cast_class((q_2 = alg_hold(alg_property(alg_property(v_this, "Env"), "Values")), alg_invoke(q_2, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_membername}, 1))}, 1)), k_objenum, "ObjEnum"))), "TypeName")), alg_not_equal(q_3, alg_hold(alg_property(v_thetype, "Name")))))));
                }
                alg_hold_top = rh_1182;
                if (alg_truthy(v_clash)) {
                    (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Env")), q_7 = alg_hold(v_membername), alg_invoke(q_6, "MarkAmbiguous", (Value[]){q_7, alg_hold((q_5 = alg_hold(alg_add(alg_hold(alg_property((alg_hold(alg_cast_class((q_4 = alg_hold(alg_property(alg_property(v_this, "Env"), "Values")), alg_invoke(q_4, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_membername}, 1))}, 1)), k_objenum, "ObjEnum"))), "TypeName")), alg_literal(" or "))), alg_add(q_5, alg_hold(alg_property(v_thetype, "Name")))))}, 2))));
                } else {
                    (void)(alg_hold(alg_invoke(alg_property(v_this, "Env"), "Define", (Value[]){v_membername, v_member}, 2)));
                }
                alg_hold_top = rh_1182;
                alg_root_top = rt_1181;
            }
            alg_root_top = rt_1180;
        }
        alg_root_top = rt_1179;
    }
    alg_hold_top = rh_1178;
    (void)(alg_hold((q_8 = alg_hold(alg_property(v_this, "Env")), q_9 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_8, "Define", (Value[]){q_9, v_thetype}, 2))));
    alg_hold_top = rh_1178;
    Value ret_297 = alg_nil();
    alg_root_top = rt_base;
    return ret_297;
}

static Value m_interpreter_visitexpressionstmt_1_expressionstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "ExpressionStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_1183 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_stmt, "Expression"))}, 1)));
    alg_hold_top = rh_1183;
    Value ret_298 = alg_nil();
    alg_root_top = rt_base;
    return ret_298;
}

static Value m_interpreter_visitfunctionstmt_1_functionstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "FunctionStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1184 = alg_hold_top;
    Value v_thefunction = alg_nil();
    (void)v_thefunction;
    alg_root(&v_thefunction, 1);
    alg_hold_top = rh_1184;
    (void)((v_thefunction = alg_hold(alg_new(k_objfunction, (Value[]){v_thestmt, alg_property(v_this, "Env"), alg_bool(false)}, 3))));
    alg_hold_top = rh_1184;
    Value v_key = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1));
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_1184;
    if (alg_truthy(alg_hold((or_slots[80] = alg_hold(alg_not(alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Env"), "Values")), alg_invoke(q_0, "Contains", (Value[]){v_key}, 1))))), !alg_truthy(or_slots[80]) ? or_slots[80] : alg_hold((q_1 = alg_hold(alg_property(alg_property(v_this, "Builtins"), "Values")), alg_invoke(q_1, "Contains", (Value[]){v_key}, 1))))))) {
        {
            int32_t rt_1185 = alg_root_top;
            int32_t rh_1186 = alg_hold_top;
            Value v_shadowing = alg_hold(alg_new(k_objoverloads, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1));
            (void)v_shadowing;
            alg_root(&v_shadowing, 1);
            alg_hold_top = rh_1186;
            (void)(alg_hold(alg_invoke(v_shadowing, "Add", (Value[]){v_thefunction}, 1)));
            alg_hold_top = rh_1186;
            (void)(alg_hold((q_3 = alg_hold(v_shadowing), alg_set_property(q_3, "Fallback", alg_hold((q_2 = alg_hold(alg_property(alg_property(v_this, "Builtins"), "Values")), alg_invoke(q_2, "Get", (Value[]){v_key}, 1)))))));
            alg_hold_top = rh_1186;
            (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "Env")), q_5 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_4, "Define", (Value[]){q_5, v_shadowing}, 2))));
            alg_hold_top = rh_1186;
            Value ret_299 = alg_nil();
            alg_root_top = rt_base;
            return ret_299;
            alg_hold_top = rh_1186;
            alg_root_top = rt_1185;
        }
    }
    alg_hold_top = rh_1184;
    if (alg_truthy(alg_hold((q_6 = alg_hold(alg_property(alg_property(v_this, "Env"), "Values")), alg_invoke(q_6, "Contains", (Value[]){v_key}, 1))))) {
        {
            int32_t rt_1187 = alg_root_top;
            int32_t rh_1188 = alg_hold_top;
            Value v_existing = alg_hold((q_7 = alg_hold(alg_property(alg_property(v_this, "Env"), "Values")), alg_invoke(q_7, "Get", (Value[]){v_key}, 1)));
            (void)v_existing;
            alg_root(&v_existing, 1);
            alg_hold_top = rh_1188;
            if (alg_truthy(alg_hold((or_slots[81] = alg_hold(alg_not((alg_is_class(v_existing, k_objfunction)))), !alg_truthy(or_slots[81]) ? or_slots[81] : alg_hold(alg_not((alg_is_class(v_existing, k_objoverloads)))))))) {
                alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))))), alg_literal("' is already defined."))));
            }
            alg_hold_top = rh_1188;
            Value v_overloads = v_existing;
            (void)v_overloads;
            alg_root(&v_overloads, 1);
            alg_hold_top = rh_1188;
            if (alg_truthy(alg_is_class(v_existing, k_objfunction))) {
                {
                    int32_t rh_1189 = alg_hold_top;
                    (void)((v_overloads = alg_hold(alg_new(k_objoverloads, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                    alg_hold_top = rh_1189;
                    (void)(alg_hold(alg_invoke(v_overloads, "Add", (Value[]){v_existing}, 1)));
                    alg_hold_top = rh_1189;
                }
            }
            alg_hold_top = rh_1188;
            {
                int32_t rt_1190 = alg_root_top;
                Value loop_300 = alg_iterable(alg_hold(alg_property(v_overloads, "Candidates")));
                (void)loop_300;
                alg_root(&loop_300, 1);
                for (int32_t at_300 = 0; alg_iterable_more(loop_300, at_300); at_300++) {
                    alg_safe_point();
                    int32_t rt_1191 = alg_root_top;
                    Value v_candidate = alg_iterable_at(loop_300, at_300);
                    (void)v_candidate;
                    alg_root(&v_candidate, 1);
                    if (alg_truthy(alg_hold((q_8 = alg_hold(alg_property(v_candidate, "Declaration")), f_samesignature(NULL, (Value[]){q_8, v_thestmt}, 2))))) {
                        alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))))), alg_literal("' is already defined."))));
                    }
                    alg_root_top = rt_1191;
                }
                alg_root_top = rt_1190;
            }
            alg_hold_top = rh_1188;
            (void)(alg_hold(alg_invoke(v_overloads, "Add", (Value[]){v_thefunction}, 1)));
            alg_hold_top = rh_1188;
            (void)(alg_hold((q_9 = alg_hold(alg_property(v_this, "Env")), q_10 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_9, "Define", (Value[]){q_10, v_overloads}, 2))));
            alg_hold_top = rh_1188;
            Value ret_301 = alg_nil();
            alg_root_top = rt_base;
            return ret_301;
            alg_hold_top = rh_1188;
            alg_root_top = rt_1187;
        }
    }
    alg_hold_top = rh_1184;
    (void)(alg_hold((q_11 = alg_hold(alg_property(v_this, "Env")), q_12 = alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")), alg_invoke(q_11, "Define", (Value[]){q_12, v_thefunction}, 2))));
    alg_hold_top = rh_1184;
    Value ret_302 = alg_nil();
    alg_root_top = rt_base;
    return ret_302;
}

static Value m_interpreter_visitifstmt_1_ifstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "IfStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_1192 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsTruthy", (Value[]){alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_stmt, "Condition"))}, 1))}, 1)))) {
        (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_stmt, "ThenBranch"))}, 1)));
    } else {
        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "ElseBranch")), alg_nil())))) {
            (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_stmt, "ElseBranch"))}, 1)));
        }
    }
    alg_hold_top = rh_1192;
    Value ret_303 = alg_nil();
    alg_root_top = rt_base;
    return ret_303;
}

static Value m_interpreter_visitwhilestmt_1_whilestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_stmt = alg_widen(args[0], "WhileStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_1193 = alg_hold_top;
    {
        AlgFrame frame_304;
        alg_push_frame(&frame_304);
        if (ALG_SETJMP(frame_304.jump) == 0) {
            {
                int32_t rh_1194 = alg_hold_top;
                {
                    int32_t rh_1195 = alg_hold_top;
                    while ((alg_hold_top = rh_1195, alg_truthy(alg_hold(alg_invoke(v_this, "IsTruthy", (Value[]){alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_stmt, "Condition"))}, 1))}, 1))))) {
                        alg_safe_point();
                        {
                            int32_t rh_1196 = alg_hold_top;
                            {
                                AlgFrame frame_305;
                                alg_push_frame(&frame_305);
                                if (ALG_SETJMP(frame_305.jump) == 0) {
                                    {
                                        int32_t rh_1197 = alg_hold_top;
                                        (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_stmt, "Body"))}, 1)));
                                        alg_hold_top = rh_1197;
                                    }
                                    alg_pop_frame();
                                }
                                else {
                                    if (alg_closing(frame_305.raised)) {
                                        alg_raise(frame_305.raised);
                                    }
                                    else {
                                        static const char *names_305[] = {"Continued"};
                                        int32_t which_305 = alg_handler(frame_305.raised, names_305, 1);
                                        if (which_305 == 0) {
                                            {
                                                int32_t rt_1198 = alg_root_top;
                                                volatile Value v_c = frame_305.raised;
                                                (void)v_c;
                                                alg_root(&v_c, 1);
                                                if (alg_truthy(alg_hold(alg_not(alg_hold((q_0 = alg_hold(alg_property(v_c, "Label")), f_names(NULL, (Value[]){q_0, alg_hold(alg_property(v_stmt, "Label"))}, 2))))))) {
                                                    alg_raise(v_c);
                                                }
                                                alg_root_top = rt_1198;
                                            }
                                        }
                                        else {
                                            alg_raise(frame_305.raised);
                                        }
                                    }
                                }
                            }
                            alg_hold_top = rh_1196;
                            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Increment")), alg_nil())))) {
                                (void)(alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_stmt, "Increment"))}, 1)));
                            }
                            alg_hold_top = rh_1196;
                        }
                    }
                }
                alg_hold_top = rh_1194;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_304.raised)) {
                alg_raise(frame_304.raised);
            }
            else {
                static const char *names_304[] = {"Broke"};
                int32_t which_304 = alg_handler(frame_304.raised, names_304, 1);
                if (which_304 == 0) {
                    {
                        int32_t rt_1199 = alg_root_top;
                        volatile Value v_e = frame_304.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        if (alg_truthy(alg_hold(alg_not(alg_hold((q_1 = alg_hold(alg_property(v_e, "Label")), f_names(NULL, (Value[]){q_1, alg_hold(alg_property(v_stmt, "Label"))}, 2))))))) {
                            alg_raise(v_e);
                        }
                        alg_root_top = rt_1199;
                    }
                }
                else {
                    alg_raise(frame_304.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1193;
    volatile Value ret_306 = alg_nil();
    alg_root_top = rt_base;
    return ret_306;
}

static Value m_interpreter_contains_2(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_collection = args[0];
    (void)v_collection;
    alg_root(&v_collection, 1);
    Value v_value = args[1];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_1200 = alg_hold_top;
    if (alg_truthy(alg_is_class(v_collection, k_objcollection))) {
        Value ret_307 = alg_hold(alg_cast_kind((q_0 = alg_hold(v_collection), alg_invoke(q_0, "Invoke", (Value[]){alg_literal("contains"), alg_hold(alg_list_keep(alg_hold(alg_list()), v_value))}, 2)), ALG_KIND_BOOLEAN, "Boolean"));
        alg_root_top = rt_base;
        return ret_307;
    }
    alg_hold_top = rh_1200;
    if (alg_truthy(alg_is_class(v_collection, k_objenumtype))) {
        Value ret_308 = alg_hold(alg_cast_kind((q_1 = alg_hold(alg_invoke(alg_hold(alg_property(v_collection, "Members")), "Values", NULL, 0)), alg_invoke(q_1, "Contains", (Value[]){v_value}, 1)), ALG_KIND_BOOLEAN, "Boolean"));
        alg_root_top = rt_base;
        return ret_308;
    }
    alg_hold_top = rh_1200;
    if (alg_truthy(alg_is_class(v_collection, k_objinstance))) {
        {
            int32_t rt_1201 = alg_root_top;
            int32_t rh_1202 = alg_hold_top;
            Value v_method = alg_hold(alg_invoke(alg_hold(alg_property(v_collection, "Klass")), "MethodOfArity", (Value[]){alg_literal("contains"), alg_int(1)}, 2));
            (void)v_method;
            alg_root(&v_method, 1);
            alg_hold_top = rh_1202;
            if (alg_truthy(alg_hold(alg_not_equal(v_method, alg_nil())))) {
                Value ret_309 = alg_hold(alg_invoke(v_this, "IsTruthy", (Value[]){alg_hold((q_2 = alg_hold(alg_invoke(v_method, "Bind", (Value[]){v_collection}, 1)), q_3 = alg_hold(v_this), alg_invoke(q_2, "Call", (Value[]){q_3, alg_hold(alg_list_keep(alg_hold(alg_list()), v_value))}, 2)))}, 1));
                alg_root_top = rt_base;
                return ret_309;
            }
            alg_hold_top = rh_1202;
            alg_root_top = rt_1201;
        }
    }
    alg_hold_top = rh_1200;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsText", (Value[]){v_collection}, 1)))) {
        {
            int32_t rh_1203 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(v_value, alg_nil())))) {
                Value ret_310 = alg_bool(false);
                alg_root_top = rt_base;
                return ret_310;
            }
            alg_hold_top = rh_1203;
            Value ret_311 = alg_hold(alg_greater_equal(alg_hold((q_4 = alg_hold(alg_str(v_collection)), alg_pos(q_4, alg_hold(alg_str(v_value))))), alg_int(0)));
            alg_root_top = rt_base;
            return ret_311;
            alg_hold_top = rh_1203;
        }
    }
    alg_hold_top = rh_1200;
    alg_raise(alg_literal("Right operand of 'in' must be a collection or a String."));
    alg_hold_top = rh_1200;
    Value ret_312 = alg_nil();
    alg_root_top = rt_base;
    return ret_312;
}

static Value m_interpreter_iscallable_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_1204 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_value, alg_nil())))) {
        volatile Value ret_313 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_313;
    }
    alg_hold_top = rh_1204;
    {
        AlgFrame frame_314;
        alg_push_frame(&frame_314);
        if (ALG_SETJMP(frame_314.jump) == 0) {
            {
                int32_t rt_1205 = alg_root_top;
                int32_t rh_1206 = alg_hold_top;
                volatile Value v_thearity = alg_hold(alg_property(v_value, "Arity"));
                (void)v_thearity;
                alg_root(&v_thearity, 1);
                alg_hold_top = rh_1206;
                volatile Value ret_315 = alg_bool(true);
                alg_pop_frame();
                alg_root_top = rt_base;
                return ret_315;
                alg_hold_top = rh_1206;
                alg_root_top = rt_1205;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_314.raised)) {
                alg_raise(frame_314.raised);
            }
            else {
                static const char *names_314[] = {"String"};
                int32_t which_314 = alg_handler(frame_314.raised, names_314, 1);
                if (which_314 == 0) {
                    {
                        int32_t rt_1207 = alg_root_top;
                        volatile Value v_e = frame_314.raised;
                        (void)v_e;
                        alg_root(&v_e, 1);
                        volatile Value ret_316 = alg_bool(false);
                        alg_root_top = rt_base;
                        return ret_316;
                        alg_root_top = rt_1207;
                    }
                }
                else {
                    alg_raise(frame_314.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1204;
    volatile Value ret_317 = alg_nil();
    alg_root_top = rt_base;
    return ret_317;
}

static Value m_interpreter_switching_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1208 = alg_hold_top;
    Value ret_318 = alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_property(v_this, "Env")), alg_property(v_this, "MemberIsCallee")), alg_property(v_this, "BareIsCallee")));
    alg_root_top = rt_base;
    return ret_318;
    alg_hold_top = rh_1208;
    Value ret_319 = alg_nil();
    alg_root_top = rt_base;
    return ret_319;
}

static Value m_interpreter_switched_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_saved = alg_widen(args[0], "List");
    (void)v_saved;
    alg_root(&v_saved, 1);
    int32_t rh_1209 = alg_hold_top;
    (void)(alg_set_property(v_this, "Env", alg_hold(alg_cast_class(alg_subscript_get(v_saved, alg_int(0)), k_environment, "Environment"))));
    alg_hold_top = rh_1209;
    (void)(alg_set_property(v_this, "MemberIsCallee", alg_hold(alg_cast_kind(alg_subscript_get(v_saved, alg_int(1)), ALG_KIND_BOOLEAN, "Boolean"))));
    alg_hold_top = rh_1209;
    (void)(alg_set_property(v_this, "BareIsCallee", alg_hold(alg_cast_kind(alg_subscript_get(v_saved, alg_int(2)), ALG_KIND_BOOLEAN, "Boolean"))));
    alg_hold_top = rh_1209;
    Value ret_320 = alg_nil();
    alg_root_top = rt_base;
    return ret_320;
}

static Value m_interpreter_gives_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_arguments = alg_widen(args[0], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_1210 = alg_hold_top;
    volatile Value v_got = alg_nil();
    (void)v_got;
    alg_root(&v_got, 1);
    alg_hold_top = rh_1210;
    volatile Value v_saved = alg_hold(alg_invoke(v_this, "Switching", NULL, 0));
    (void)v_saved;
    alg_root(&v_saved, 1);
    alg_hold_top = rh_1210;
    {
        AlgFrame frame_321;
        int32_t reraise_321 = 0;
        alg_push_frame(&frame_321);
        if (ALG_SETJMP(frame_321.jump) == 0) {
            {
                int32_t rh_1211 = alg_hold_top;
                if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(0))))) {
                    (void)((v_got = alg_hold(alg_yielded())));
                } else {
                    (void)((v_got = alg_hold(alg_yield(alg_hold(alg_subscript_get(v_arguments, alg_int(0)))))));
                }
                alg_hold_top = rh_1211;
            }
            alg_pop_frame();
        }
        else {
            reraise_321 = 1;
        }
        {
            int32_t rh_1212 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Switched", (Value[]){v_saved}, 1)));
            alg_hold_top = rh_1212;
        }
        if (reraise_321) alg_raise(frame_321.raised);
    }
    alg_hold_top = rh_1210;
    volatile Value ret_322 = v_got;
    alg_root_top = rt_base;
    return ret_322;
    alg_hold_top = rh_1210;
    volatile Value ret_323 = alg_nil();
    alg_root_top = rt_base;
    return ret_323;
}

static Value m_interpreter_across_2_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_handle = args[0];
    (void)v_handle;
    alg_root(&v_handle, 1);
    volatile Value v_named = alg_widen(args[1], "String");
    (void)v_named;
    alg_root(&v_named, 1);
    int32_t rh_1213 = alg_hold_top;
    volatile Value v_got = alg_nil();
    (void)v_got;
    alg_root(&v_got, 1);
    alg_hold_top = rh_1213;
    volatile Value v_saved = alg_hold(alg_invoke(v_this, "Switching", NULL, 0));
    (void)v_saved;
    alg_root(&v_saved, 1);
    alg_hold_top = rh_1213;
    {
        AlgFrame frame_324;
        int32_t reraise_324 = 0;
        alg_push_frame(&frame_324);
        if (ALG_SETJMP(frame_324.jump) == 0) {
            {
                int32_t rh_1214 = alg_hold_top;
                if (alg_truthy(alg_hold(alg_equal(v_named, alg_literal("close"))))) {
                    (void)((v_got = alg_hold(alg_invoke(v_handle, "Close", NULL, 0))));
                } else {
                    (void)((v_got = alg_hold(alg_invoke(v_handle, "Resume", NULL, 0))));
                }
                alg_hold_top = rh_1214;
            }
            alg_pop_frame();
        }
        else {
            reraise_324 = 1;
        }
        {
            int32_t rh_1215 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Switched", (Value[]){v_saved}, 1)));
            alg_hold_top = rh_1215;
        }
        if (reraise_324) alg_raise(frame_324.raised);
    }
    alg_hold_top = rh_1213;
    volatile Value ret_325 = v_got;
    alg_root_top = rt_base;
    return ret_325;
    alg_hold_top = rh_1213;
    volatile Value ret_326 = alg_nil();
    alg_root_top = rt_base;
    return ret_326;
}

static Value m_interpreter_elementsof_2_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_where = alg_widen(args[0], "Token");
    (void)v_where;
    alg_root(&v_where, 1);
    Value v_target = args[1];
    (void)v_target;
    alg_root(&v_target, 1);
    int32_t rh_1216 = alg_hold_top;
    Value v_result = alg_nil();
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_1216;
    (void)((v_result = alg_hold(alg_list())));
    alg_hold_top = rh_1216;
    if (alg_truthy(alg_is_class(v_target, k_objcollection))) {
        {
            int32_t rh_1217 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_target, "Kind")), alg_literal("Map"))))) {
                Value ret_327 = alg_hold(alg_cast_kind(alg_invoke(alg_hold(alg_property(v_target, "Pairs")), "Keys", NULL, 0), ALG_KIND_LIST, "List"));
                alg_root_top = rt_base;
                return ret_327;
            }
            alg_hold_top = rh_1217;
            {
                int32_t rt_1218 = alg_root_top;
                Value loop_328 = alg_iterable(alg_hold(alg_property(v_target, "Items")));
                (void)loop_328;
                alg_root(&loop_328, 1);
                for (int32_t at_328 = 0; alg_iterable_more(loop_328, at_328); at_328++) {
                    alg_safe_point();
                    int32_t rt_1219 = alg_root_top;
                    Value v_item = alg_iterable_at(loop_328, at_328);
                    (void)v_item;
                    alg_root(&v_item, 1);
                    (void)(alg_hold(alg_invoke(v_result, "Add", (Value[]){v_item}, 1)));
                    alg_root_top = rt_1219;
                }
                alg_root_top = rt_1218;
            }
            alg_hold_top = rh_1217;
            Value ret_329 = v_result;
            alg_root_top = rt_base;
            return ret_329;
            alg_hold_top = rh_1217;
        }
    }
    alg_hold_top = rh_1216;
    if (alg_truthy(alg_is_class(v_target, k_objenumtype))) {
        Value ret_330 = alg_hold(alg_cast_kind(alg_invoke(alg_hold(alg_property(v_target, "Members")), "Values", NULL, 0), ALG_KIND_LIST, "List"));
        alg_root_top = rt_base;
        return ret_330;
    }
    alg_hold_top = rh_1216;
    if (alg_truthy(alg_is_class(v_target, k_objinstance))) {
        {
            int32_t rt_1220 = alg_root_top;
            int32_t rh_1221 = alg_hold_top;
            Value v_elements = alg_hold(alg_invoke(alg_hold(alg_property(v_target, "Klass")), "MethodOfArity", (Value[]){alg_literal("elements"), alg_int(0)}, 2));
            (void)v_elements;
            alg_root(&v_elements, 1);
            alg_hold_top = rh_1221;
            if (alg_truthy(alg_hold(alg_not_equal(v_elements, alg_nil())))) {
                Value ret_331 = alg_hold((q_2 = alg_hold(v_where), alg_invoke(v_this, "ElementsOf", (Value[]){q_2, alg_hold((q_0 = alg_hold(alg_invoke(v_elements, "Bind", (Value[]){v_target}, 1)), q_1 = alg_hold(v_this), alg_invoke(q_0, "Call", (Value[]){q_1, alg_hold(alg_list())}, 2)))}, 2)));
                alg_root_top = rt_base;
                return ret_331;
            }
            alg_hold_top = rh_1221;
            alg_root_top = rt_1220;
        }
    }
    alg_hold_top = rh_1216;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsText", (Value[]){v_target}, 1)))) {
        {
            int32_t rt_1222 = alg_root_top;
            int32_t rh_1223 = alg_hold_top;
            Value v_text = alg_hold(alg_str(v_target));
            (void)v_text;
            alg_root(&v_text, 1);
            alg_hold_top = rh_1223;
            {
                int32_t rt_1224 = alg_root_top;
                int32_t rh_1225 = alg_hold_top;
                Value v_i = alg_int(0);
                (void)v_i;
                alg_root(&v_i, 1);
                alg_hold_top = rh_1225;
                {
                    int32_t rh_1226 = alg_hold_top;
                    for (; (alg_hold_top = rh_1226, alg_truthy(alg_hold((q_3 = alg_hold(v_i), alg_less(q_3, alg_hold(alg_text_length(v_text))))))); (alg_hold_top = rh_1226, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                        alg_safe_point();
                        (void)(alg_hold((q_4 = alg_hold(v_result), alg_invoke(q_4, "Add", (Value[]){alg_hold(alg_subscript_get(v_text, v_i))}, 1))));
                    }
                }
                alg_hold_top = rh_1225;
                alg_root_top = rt_1224;
            }
            alg_hold_top = rh_1223;
            Value ret_332 = v_result;
            alg_root_top = rt_base;
            return ret_332;
            alg_hold_top = rh_1223;
            alg_root_top = rt_1222;
        }
    }
    alg_hold_top = rh_1216;
    alg_raise(alg_literal("Can only iterate a collection or a String."));
    alg_hold_top = rh_1216;
    Value ret_333 = alg_nil();
    alg_root_top = rt_base;
    return ret_333;
}

static Value m_interpreter_walkslazily_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_target = args[0];
    (void)v_target;
    alg_root(&v_target, 1);
    int32_t rh_1227 = alg_hold_top;
    if (alg_truthy(alg_is_class(v_target, k_objcoroutine))) {
        Value ret_334 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_334;
    }
    alg_hold_top = rh_1227;
    if (alg_truthy(alg_hold(alg_not((alg_is_class(v_target, k_objinstance)))))) {
        Value ret_335 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_335;
    }
    alg_hold_top = rh_1227;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(alg_hold(alg_property(v_target, "Klass")), "MethodOfArity", (Value[]){alg_literal("elements"), alg_int(0)}, 2)), alg_nil())))) {
        Value ret_336 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_336;
    }
    alg_hold_top = rh_1227;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_invoke(alg_hold(alg_property(v_target, "Klass")), "MethodOfArity", (Value[]){alg_literal("next"), alg_int(0)}, 2)), alg_nil())))) {
        Value ret_337 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_337;
    }
    alg_hold_top = rh_1227;
    if (alg_truthy(alg_hold(alg_invoke(alg_hold(alg_property(v_target, "Fields")), "Contains", (Value[]){alg_literal("current")}, 1)))) {
        Value ret_338 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_338;
    }
    alg_hold_top = rh_1227;
    Value v_found = alg_hold(alg_invoke(alg_hold(alg_property(v_target, "Klass")), "FindMethod", (Value[]){alg_literal("current")}, 1));
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_1227;
    Value ret_339 = alg_hold((or_slots[82] = alg_hold(alg_not_equal(v_found, alg_nil())), !alg_truthy(or_slots[82]) ? or_slots[82] : alg_hold(alg_property(alg_hold(alg_property(v_found, "Declaration")), "IsProperty"))));
    alg_root_top = rt_base;
    return ret_339;
    alg_hold_top = rh_1227;
    Value ret_340 = alg_nil();
    alg_root_top = rt_base;
    return ret_340;
}

static Value m_interpreter_advanced_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_target = args[0];
    (void)v_target;
    alg_root(&v_target, 1);
    int32_t rh_1228 = alg_hold_top;
    if (alg_truthy(alg_is_class(v_target, k_objcoroutine))) {
        Value ret_341 = alg_hold(alg_invoke(v_this, "IsTruthy", (Value[]){alg_hold((q_0 = alg_hold(v_target), alg_invoke(q_0, "Invoke", (Value[]){alg_literal("resume"), alg_hold(alg_list())}, 2)))}, 1));
        alg_root_top = rt_base;
        return ret_341;
    }
    alg_hold_top = rh_1228;
    Value ret_342 = alg_hold(alg_invoke(v_this, "IsTruthy", (Value[]){alg_hold((q_2 = alg_hold((q_1 = alg_hold(alg_invoke(alg_hold(alg_property(v_target, "Klass")), "MethodOfArity", (Value[]){alg_literal("next"), alg_int(0)}, 2)), alg_invoke(q_1, "Bind", (Value[]){v_target}, 1))), q_3 = alg_hold(v_this), alg_invoke(q_2, "Call", (Value[]){q_3, alg_hold(alg_list())}, 2)))}, 1));
    alg_root_top = rt_base;
    return ret_342;
    alg_hold_top = rh_1228;
    Value ret_343 = alg_nil();
    alg_root_top = rt_base;
    return ret_343;
}

static Value m_interpreter_currentof_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_target = args[0];
    (void)v_target;
    alg_root(&v_target, 1);
    int32_t rh_1229 = alg_hold_top;
    Value v_named = alg_hold(alg_new(k_token, (Value[]){e_tokentype_tokenVidentifier, alg_literal("Current"), alg_nil(), alg_int(0)}, 4));
    (void)v_named;
    alg_root(&v_named, 1);
    alg_hold_top = rh_1229;
    if (alg_truthy(alg_is_class(v_target, k_objinstance))) {
        {
            int32_t rt_1230 = alg_root_top;
            int32_t rh_1231 = alg_hold_top;
            Value v_member = alg_hold(alg_invoke(alg_hold(alg_property(v_target, "Klass")), "MethodOfArity", (Value[]){alg_literal("current"), alg_int(0)}, 2));
            (void)v_member;
            alg_root(&v_member, 1);
            alg_hold_top = rh_1231;
            if (alg_truthy(alg_hold((or_slots[84] = alg_hold((or_slots[83] = alg_hold(alg_not_equal(v_member, alg_nil())), !alg_truthy(or_slots[83]) ? or_slots[83] : alg_hold(alg_property(alg_hold(alg_property(v_member, "Declaration")), "IsProperty")))), !alg_truthy(or_slots[84]) ? or_slots[84] : alg_hold(alg_not(alg_hold(alg_invoke(alg_hold(alg_property(v_target, "Fields")), "Contains", (Value[]){alg_literal("current")}, 1)))))))) {
                Value ret_344 = alg_hold((q_0 = alg_hold(alg_invoke(v_member, "Bind", (Value[]){v_target}, 1)), q_1 = alg_hold(v_this), alg_invoke(q_0, "Call", (Value[]){q_1, alg_hold(alg_list())}, 2)));
                alg_root_top = rt_base;
                return ret_344;
            }
            alg_hold_top = rh_1231;
            alg_root_top = rt_1230;
        }
    }
    alg_hold_top = rh_1229;
    Value ret_345 = alg_hold(alg_invoke(v_target, "Get", (Value[]){v_named}, 1));
    alg_root_top = rt_base;
    return ret_345;
    alg_hold_top = rh_1229;
    Value ret_346 = alg_nil();
    alg_root_top = rt_base;
    return ret_346;
}

static Value f_pass_in_m_interpreter_visitforinstmt_1_forinstmt(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    alg_root(&cells[0], 1);
    alg_root(&cells[1], 1);
    alg_root(&cells[2], 1);
    alg_root(&cells[3], 1);
    volatile Value v_element = args[0];
    (void)v_element;
    alg_root(&v_element, 1);
    int32_t rh_1233 = alg_hold_top;
    volatile Value v_scope = alg_hold(alg_new(k_environment, NULL, 0));
    (void)v_scope;
    alg_root(&v_scope, 1);
    alg_hold_top = rh_1233;
    (void)(alg_hold(alg_set_property(v_scope, "Enclosing", alg_property(alg_cell_get(cells[0]), "Env"))));
    alg_hold_top = rh_1233;
    (void)(alg_hold((q_0 = alg_hold(v_scope), q_1 = alg_hold(alg_property(alg_hold(alg_property(alg_cell_get(cells[1]), "Name")), "Lexeme")), alg_invoke(q_0, "Define", (Value[]){q_1, v_element}, 2))));
    alg_hold_top = rh_1233;
    {
        AlgFrame frame_347;
        alg_push_frame(&frame_347);
        if (ALG_SETJMP(frame_347.jump) == 0) {
            {
                int32_t rh_1234 = alg_hold_top;
                (void)(alg_hold((q_2 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(alg_cell_get(cells[1]), "Body")))), alg_invoke(alg_cell_get(cells[0]), "ExecuteBlock", (Value[]){q_2, v_scope}, 2))));
                alg_hold_top = rh_1234;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_347.raised)) {
                alg_raise(frame_347.raised);
            }
            else {
                static const char *names_347[] = {"Continued"};
                int32_t which_347 = alg_handler(frame_347.raised, names_347, 1);
                if (which_347 == 0) {
                    {
                        int32_t rt_1235 = alg_root_top;
                        volatile Value v_c = frame_347.raised;
                        (void)v_c;
                        alg_root(&v_c, 1);
                        if (alg_truthy(alg_hold(alg_not(alg_hold((q_3 = alg_hold(alg_property(v_c, "Label")), f_names(NULL, (Value[]){q_3, alg_hold(alg_property(alg_cell_get(cells[1]), "Label"))}, 2))))))) {
                            alg_raise(v_c);
                        }
                        alg_root_top = rt_1235;
                    }
                }
                else {
                    alg_raise(frame_347.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1233;
    volatile Value ret_348 = alg_nil();
    alg_root_top = rt_base;
    return ret_348;
}

static Value m_interpreter_visitforinstmt_1_forinstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value volatile c_this = alg_cell(v_this);
    (void)c_this;
    alg_root(&c_this, 1);
    Value volatile c_thestmt = alg_cell(alg_widen(args[0], "ForInStmt"));
    (void)c_thestmt;
    alg_root(&c_thestmt, 1);
    Value volatile c_over = alg_cell(alg_nil());
    (void)c_over;
    alg_root(&c_over, 1);
    Value volatile c_pass = alg_cell(alg_nil());
    (void)c_pass;
    alg_root(&c_pass, 1);
    int32_t rh_1232 = alg_hold_top;
    alg_cell_set(c_over, alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(alg_cell_get(c_thestmt), "Iterable"))}, 1)));
    alg_hold_top = rh_1232;
    (void)alg_cell_put(c_pass, alg_closure("Pass", f_pass_in_m_interpreter_visitforinstmt_1_forinstmt, (Value[]){c_this, c_thestmt, c_over, c_pass}, 4, 1, t_f_pass_in_m_interpreter_visitforinstmt_1_forinstmt));
    alg_hold_top = rh_1232;
    {
        AlgFrame frame_349;
        alg_push_frame(&frame_349);
        if (ALG_SETJMP(frame_349.jump) == 0) {
            {
                int32_t rh_1236 = alg_hold_top;
                if (alg_truthy(alg_hold(alg_invoke(v_this, "WalksLazily", (Value[]){alg_cell_get(c_over)}, 1)))) {
                    {
                        int32_t rh_1237 = alg_hold_top;
                        while ((alg_hold_top = rh_1237, alg_truthy(alg_hold(alg_invoke(v_this, "Advanced", (Value[]){alg_cell_get(c_over)}, 1))))) {
                            alg_safe_point();
                            (void)(alg_hold(alg_call(alg_cell_get(c_pass), (Value[]){alg_hold(alg_invoke(v_this, "CurrentOf", (Value[]){alg_cell_get(c_over)}, 1))}, 1)));
                        }
                    }
                } else {
                    {
                        int32_t rt_1238 = alg_root_top;
                        volatile Value loop_350 = alg_iterable(alg_hold((q_0 = alg_hold(alg_property(alg_cell_get(c_thestmt), "Name")), alg_invoke(v_this, "ElementsOf", (Value[]){q_0, alg_cell_get(c_over)}, 2))));
                        (void)loop_350;
                        alg_root(&loop_350, 1);
                        for (volatile int32_t at_350 = 0; alg_iterable_more(loop_350, at_350); at_350++) {
                            alg_safe_point();
                            int32_t rt_1239 = alg_root_top;
                            Value volatile c_element = alg_cell(alg_iterable_at(loop_350, at_350));
                            (void)c_element;
                            alg_root(&c_element, 1);
                            (void)(alg_hold(alg_call(alg_cell_get(c_pass), (Value[]){alg_cell_get(c_element)}, 1)));
                            alg_root_top = rt_1239;
                        }
                        alg_root_top = rt_1238;
                    }
                }
                alg_hold_top = rh_1236;
            }
            alg_pop_frame();
        }
        else {
            if (alg_closing(frame_349.raised)) {
                alg_raise(frame_349.raised);
            }
            else {
                static const char *names_349[] = {"Broke"};
                int32_t which_349 = alg_handler(frame_349.raised, names_349, 1);
                if (which_349 == 0) {
                    {
                        int32_t rt_1240 = alg_root_top;
                        Value volatile c_e = alg_cell(frame_349.raised);
                        (void)c_e;
                        alg_root(&c_e, 1);
                        if (alg_truthy(alg_hold(alg_not(alg_hold((q_1 = alg_hold(alg_property(alg_cell_get(c_e), "Label")), f_names(NULL, (Value[]){q_1, alg_hold(alg_property(alg_cell_get(c_thestmt), "Label"))}, 2))))))) {
                            alg_raise(alg_cell_get(c_e));
                        }
                        alg_root_top = rt_1240;
                    }
                }
                else {
                    alg_raise(frame_349.raised);
                }
            }
        }
    }
    alg_hold_top = rh_1232;
    volatile Value ret_351 = alg_nil();
    alg_root_top = rt_base;
    return ret_351;
}

static Value m_interpreter_visitbreakstmt_1_breakstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "BreakStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1241 = alg_hold_top;
    alg_raise(alg_hold(alg_new(k_broke, (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1)));
    alg_hold_top = rh_1241;
    Value ret_352 = alg_nil();
    alg_root_top = rt_base;
    return ret_352;
}

static Value m_interpreter_visitcontinuestmt_1_continuestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "ContinueStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1242 = alg_hold_top;
    alg_raise(alg_hold(alg_new(k_continued, (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1)));
    alg_hold_top = rh_1242;
    Value ret_353 = alg_nil();
    alg_root_top = rt_base;
    return ret_353;
}

static Value m_interpreter_visitlabelstmt_1_labelstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "LabelStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1243 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_thestmt, "Inner"))}, 1)));
    alg_hold_top = rh_1243;
    Value ret_354 = alg_nil();
    alg_root_top = rt_base;
    return ret_354;
}

static Value m_interpreter_visitgotostmt_1_gotostmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "GotoStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1244 = alg_hold_top;
    alg_raise(alg_hold(alg_new(k_jumped, (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1)));
    alg_hold_top = rh_1244;
    Value ret_355 = alg_nil();
    alg_root_top = rt_base;
    return ret_355;
}

static Value m_interpreter_visitmodulestmt_1_modulestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "ModuleStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1245 = alg_hold_top;
    Value v_importer = alg_nil();
    (void)v_importer;
    alg_root(&v_importer, 1);
    alg_hold_top = rh_1245;
    Value v_moduleenv = alg_nil();
    (void)v_moduleenv;
    alg_root(&v_moduleenv, 1);
    alg_hold_top = rh_1245;
    Value v_exported = alg_nil();
    (void)v_exported;
    alg_root(&v_exported, 1);
    alg_hold_top = rh_1245;
    (void)((v_importer = alg_property(v_this, "Env")));
    alg_hold_top = rh_1245;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(v_this, "Modules")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(alg_property(v_thestmt, "FileName"))}, 1))))) {
        {
            int32_t rt_1246 = alg_root_top;
            int32_t rh_1247 = alg_hold_top;
            Value v_already = alg_hold(alg_cast_class((q_1 = alg_hold(alg_property(v_this, "Modules")), alg_invoke(q_1, "Get", (Value[]){alg_hold(alg_property(v_thestmt, "FileName"))}, 1)), k_environment, "Environment"));
            (void)v_already;
            alg_root(&v_already, 1);
            alg_hold_top = rh_1247;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_already, "UnitName")), alg_literal(""))))) {
                (void)(alg_hold((q_2 = alg_hold(v_already), alg_set_property(q_2, "UnitName", alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))))));
            }
            alg_hold_top = rh_1247;
            (void)(alg_hold((q_4 = alg_hold(alg_property(v_importer, "Imports")), alg_invoke(q_4, "Add", (Value[]){alg_hold((q_3 = alg_hold(alg_property(v_this, "Modules")), alg_invoke(q_3, "Get", (Value[]){alg_hold(alg_property(v_thestmt, "FileName"))}, 1)))}, 1))));
            alg_hold_top = rh_1247;
            (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "UnitsByName")), q_7 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_thestmt, "UnitName"))}, 1)), alg_invoke(q_6, "Put", (Value[]){q_7, alg_hold((q_5 = alg_hold(alg_property(v_this, "Modules")), alg_invoke(q_5, "Get", (Value[]){alg_hold(alg_property(v_thestmt, "FileName"))}, 1)))}, 2))));
            alg_hold_top = rh_1247;
            Value ret_356 = alg_nil();
            alg_root_top = rt_base;
            return ret_356;
            alg_hold_top = rh_1247;
            alg_root_top = rt_1246;
        }
    }
    alg_hold_top = rh_1245;
    (void)((v_moduleenv = alg_hold(alg_new(k_environment, NULL, 0))));
    alg_hold_top = rh_1245;
    (void)(alg_hold(alg_set_property(v_moduleenv, "Enclosing", alg_property(v_this, "Builtins"))));
    alg_hold_top = rh_1245;
    (void)(alg_hold((q_8 = alg_hold(v_moduleenv), alg_set_property(q_8, "UnitName", alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "UnitName"))))))));
    alg_hold_top = rh_1245;
    (void)(alg_hold((q_9 = alg_hold(alg_property(v_this, "Modules")), q_10 = alg_hold(alg_property(v_thestmt, "FileName")), alg_invoke(q_9, "Put", (Value[]){q_10, v_moduleenv}, 2))));
    alg_hold_top = rh_1245;
    (void)(alg_hold((q_11 = alg_hold(alg_property(v_thestmt, "Statements")), alg_invoke(v_this, "ExecuteBlock", (Value[]){q_11, v_moduleenv}, 2))));
    alg_hold_top = rh_1245;
    (void)((v_exported = alg_hold(alg_list())));
    alg_hold_top = rh_1245;
    Value v_hidden = alg_hold(alg_set());
    (void)v_hidden;
    alg_root(&v_hidden, 1);
    alg_hold_top = rh_1245;
    {
        int32_t rt_1248 = alg_root_top;
        Value loop_357 = alg_iterable(alg_hold(alg_property(v_thestmt, "PrivateNames")));
        (void)loop_357;
        alg_root(&loop_357, 1);
        for (int32_t at_357 = 0; alg_iterable_more(loop_357, at_357); at_357++) {
            alg_safe_point();
            int32_t rt_1249 = alg_root_top;
            Value v_privatename = alg_iterable_at(loop_357, at_357);
            (void)v_privatename;
            alg_root(&v_privatename, 1);
            (void)(alg_hold((q_12 = alg_hold(v_hidden), alg_invoke(q_12, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_privatename}, 1))}, 1))));
            alg_root_top = rt_1249;
        }
        alg_root_top = rt_1248;
    }
    alg_hold_top = rh_1245;
    Value v_names = alg_hold(alg_invoke(alg_hold(alg_property(v_moduleenv, "Values")), "Keys", NULL, 0));
    (void)v_names;
    alg_root(&v_names, 1);
    alg_hold_top = rh_1245;
    {
        int32_t rt_1250 = alg_root_top;
        Value loop_358 = alg_iterable(v_names);
        (void)loop_358;
        alg_root(&loop_358, 1);
        for (int32_t at_358 = 0; alg_iterable_more(loop_358, at_358); at_358++) {
            alg_safe_point();
            int32_t rt_1251 = alg_root_top;
            Value v_thename = alg_iterable_at(loop_358, at_358);
            (void)v_thename;
            alg_root(&v_thename, 1);
            {
                int32_t rh_1252 = alg_hold_top;
                if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_hidden, "Contains", (Value[]){v_thename}, 1)))))) {
                    (void)(alg_hold(alg_invoke(v_exported, "Add", (Value[]){v_thename}, 1)));
                }
                alg_hold_top = rh_1252;
            }
            alg_root_top = rt_1251;
        }
        alg_root_top = rt_1250;
    }
    alg_hold_top = rh_1245;
    (void)(alg_hold((q_13 = alg_hold(v_moduleenv), alg_set_property(q_13, "Exports", alg_hold(alg_set())))));
    alg_hold_top = rh_1245;
    {
        int32_t rt_1253 = alg_root_top;
        Value loop_359 = alg_iterable(v_exported);
        (void)loop_359;
        alg_root(&loop_359, 1);
        for (int32_t at_359 = 0; alg_iterable_more(loop_359, at_359); at_359++) {
            alg_safe_point();
            int32_t rt_1254 = alg_root_top;
            Value v_each = alg_iterable_at(loop_359, at_359);
            (void)v_each;
            alg_root(&v_each, 1);
            (void)(alg_hold((q_14 = alg_hold(alg_property(v_moduleenv, "Exports")), alg_invoke(q_14, "Add", (Value[]){v_each}, 1))));
            alg_root_top = rt_1254;
        }
        alg_root_top = rt_1253;
    }
    alg_hold_top = rh_1245;
    (void)(alg_hold((q_15 = alg_hold(alg_property(v_importer, "Imports")), alg_invoke(q_15, "Add", (Value[]){v_moduleenv}, 1))));
    alg_hold_top = rh_1245;
    (void)(alg_hold((q_16 = alg_hold(alg_property(v_this, "UnitsByName")), q_17 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_thestmt, "UnitName"))}, 1)), alg_invoke(q_16, "Put", (Value[]){q_17, v_moduleenv}, 2))));
    alg_hold_top = rh_1245;
    Value ret_360 = alg_nil();
    alg_root_top = rt_base;
    return ret_360;
}

static Value m_interpreter_visitraisestmt_1_raisestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "RaiseStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1255 = alg_hold_top;
    alg_raise(alg_hold(alg_new(k_raised, (Value[]){alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_thestmt, "Value"))}, 1))}, 1)));
    alg_hold_top = rh_1255;
    Value ret_361 = alg_nil();
    alg_root_top = rt_base;
    return ret_361;
}

static Value m_interpreter_findhandler_2_map(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_handlers = alg_widen(args[0], "Map");
    (void)v_handlers;
    alg_root(&v_handlers, 1);
    Value v_value = args[1];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_1256 = alg_hold_top;
    Value v_klass = alg_nil();
    (void)v_klass;
    alg_root(&v_klass, 1);
    alg_hold_top = rh_1256;
    if (alg_truthy(alg_is_class(v_value, k_objinstance))) {
        {
            int32_t rh_1257 = alg_hold_top;
            (void)((v_klass = alg_hold(alg_cast_class(alg_property(v_value, "Klass"), k_objclass, "ObjClass"))));
            alg_hold_top = rh_1257;
            {
                int32_t rh_1258 = alg_hold_top;
                while ((alg_hold_top = rh_1258, alg_truthy(alg_hold(alg_not_equal(v_klass, alg_nil()))))) {
                    alg_safe_point();
                    {
                        int32_t rt_1259 = alg_root_top;
                        int32_t rh_1260 = alg_hold_top;
                        Value v_thename = alg_hold(alg_str(alg_hold(alg_property(v_klass, "Name"))));
                        (void)v_thename;
                        alg_root(&v_thename, 1);
                        alg_hold_top = rh_1260;
                        if (alg_truthy(alg_hold(alg_invoke(v_handlers, "Contains", (Value[]){v_thename}, 1)))) {
                            Value ret_362 = alg_hold(alg_cast_class(alg_invoke(v_handlers, "Get", (Value[]){v_thename}, 1), k_excepthandler, "ExceptHandler"));
                            alg_root_top = rt_base;
                            return ret_362;
                        }
                        alg_hold_top = rh_1260;
                        (void)((v_klass = alg_hold(alg_property(v_klass, "Superclass"))));
                        alg_hold_top = rh_1260;
                        alg_root_top = rt_1259;
                    }
                }
            }
            alg_hold_top = rh_1257;
            Value ret_363 = alg_nil();
            alg_root_top = rt_base;
            return ret_363;
            alg_hold_top = rh_1257;
        }
    }
    alg_hold_top = rh_1256;
    Value v_typename = alg_hold(f_typenameof(NULL, (Value[]){v_value}, 1));
    (void)v_typename;
    alg_root(&v_typename, 1);
    alg_hold_top = rh_1256;
    if (alg_truthy(alg_hold(alg_invoke(v_handlers, "Contains", (Value[]){v_typename}, 1)))) {
        Value ret_364 = alg_hold(alg_cast_class(alg_invoke(v_handlers, "Get", (Value[]){v_typename}, 1), k_excepthandler, "ExceptHandler"));
        alg_root_top = rt_base;
        return ret_364;
    }
    alg_hold_top = rh_1256;
    Value ret_365 = alg_nil();
    alg_root_top = rt_base;
    return ret_365;
    alg_hold_top = rh_1256;
    Value ret_366 = alg_nil();
    alg_root_top = rt_base;
    return ret_366;
}

static Value m_interpreter_handle_3_trystmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_thestmt = alg_widen(args[0], "TryStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    volatile Value v_value = args[1];
    (void)v_value;
    alg_root(&v_value, 1);
    volatile Value v_original = args[2];
    (void)v_original;
    alg_root(&v_original, 1);
    int32_t rh_1261 = alg_hold_top;
    volatile Value v_handler = alg_nil();
    (void)v_handler;
    alg_root(&v_handler, 1);
    alg_hold_top = rh_1261;
    volatile Value v_previousenv = alg_nil();
    (void)v_previousenv;
    alg_root(&v_previousenv, 1);
    alg_hold_top = rh_1261;
    (void)((v_handler = alg_hold((q_0 = alg_hold(alg_property(v_thestmt, "Handlers")), alg_invoke(v_this, "FindHandler", (Value[]){q_0, v_value}, 2)))));
    alg_hold_top = rh_1261;
    if (alg_truthy(alg_hold((or_slots[85] = alg_hold(alg_equal(v_handler, alg_nil())), !alg_truthy(or_slots[85]) ? or_slots[85] : alg_hold(alg_invoke(alg_hold(alg_property(v_thestmt, "Handlers")), "Contains", (Value[]){alg_literal("default")}, 1)))))) {
        (void)((v_handler = alg_hold(alg_cast_class(alg_invoke(alg_hold(alg_property(v_thestmt, "Handlers")), "Get", (Value[]){alg_literal("default")}, 1), k_excepthandler, "ExceptHandler"))));
    }
    alg_hold_top = rh_1261;
    if (alg_truthy(alg_hold(alg_equal(v_handler, alg_nil())))) {
        alg_raise(v_original);
    }
    alg_hold_top = rh_1261;
    (void)((v_previousenv = alg_hold(alg_cast_class(alg_property(v_this, "Env"), k_environment, "Environment"))));
    alg_hold_top = rh_1261;
    {
        AlgFrame frame_367;
        int32_t reraise_367 = 0;
        alg_push_frame(&frame_367);
        if (ALG_SETJMP(frame_367.jump) == 0) {
            {
                int32_t rt_1262 = alg_root_top;
                int32_t rh_1263 = alg_hold_top;
                volatile Value v_armenv = alg_hold(alg_new(k_environment, NULL, 0));
                (void)v_armenv;
                alg_root(&v_armenv, 1);
                alg_hold_top = rh_1263;
                (void)(alg_hold(alg_set_property(v_armenv, "Enclosing", v_previousenv)));
                alg_hold_top = rh_1263;
                if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_handler, "NameToken")), alg_nil())))) {
                    (void)(alg_hold((q_1 = alg_hold(v_armenv), q_2 = alg_hold(alg_property(v_handler, "Name")), alg_invoke(q_1, "Define", (Value[]){q_2, v_value}, 2))));
                }
                alg_hold_top = rh_1263;
                (void)(alg_hold(alg_set_property(v_this, "Env", v_armenv)));
                alg_hold_top = rh_1263;
                (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_handler, "Body"))}, 1)));
                alg_hold_top = rh_1263;
                alg_root_top = rt_1262;
            }
            alg_pop_frame();
        }
        else {
            reraise_367 = 1;
        }
        {
            int32_t rh_1264 = alg_hold_top;
            (void)(alg_hold(alg_set_property(v_this, "Env", v_previousenv)));
            alg_hold_top = rh_1264;
        }
        if (reraise_367) alg_raise(frame_367.raised);
    }
    alg_hold_top = rh_1261;
    volatile Value ret_368 = alg_nil();
    alg_root_top = rt_base;
    return ret_368;
}

static Value m_interpreter_visittrystmt_1_trystmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_thestmt = alg_widen(args[0], "TryStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1265 = alg_hold_top;
    volatile Value v_failed = alg_nil();
    (void)v_failed;
    alg_root(&v_failed, 1);
    alg_hold_top = rh_1265;
    volatile Value v_blew = alg_nil();
    (void)v_blew;
    alg_root(&v_blew, 1);
    alg_hold_top = rh_1265;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "Ending")), alg_nil())))) {
        {
            int32_t rh_1266 = alg_hold_top;
            {
                AlgFrame frame_369;
                alg_push_frame(&frame_369);
                if (ALG_SETJMP(frame_369.jump) == 0) {
                    {
                        int32_t rh_1267 = alg_hold_top;
                        (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_thestmt, "TryBlock"))}, 1)));
                        alg_hold_top = rh_1267;
                    }
                    alg_pop_frame();
                }
                else {
                    if (alg_closing(frame_369.raised)) {
                        alg_raise(frame_369.raised);
                    }
                    else {
                        static const char *names_369[] = {"Return", "Raised", "String"};
                        int32_t which_369 = alg_handler(frame_369.raised, names_369, 3);
                        if (which_369 == 0) {
                            {
                                int32_t rt_1268 = alg_root_top;
                                volatile Value v_e = frame_369.raised;
                                (void)v_e;
                                alg_root(&v_e, 1);
                                alg_raise(v_e);
                                alg_root_top = rt_1268;
                            }
                        }
                        else if (which_369 == 1) {
                            {
                                int32_t rt_1269 = alg_root_top;
                                volatile Value v_e = frame_369.raised;
                                (void)v_e;
                                alg_root(&v_e, 1);
                                (void)(alg_hold((q_0 = alg_hold(v_thestmt), q_1 = alg_hold(alg_property(v_e, "Value")), alg_invoke(v_this, "Handle", (Value[]){q_0, q_1, v_e}, 3))));
                                alg_root_top = rt_1269;
                            }
                        }
                        else if (which_369 == 2) {
                            {
                                int32_t rt_1270 = alg_root_top;
                                volatile Value v_e = frame_369.raised;
                                (void)v_e;
                                alg_root(&v_e, 1);
                                (void)(alg_hold(alg_invoke(v_this, "Handle", (Value[]){v_thestmt, v_e, v_e}, 3)));
                                alg_root_top = rt_1270;
                            }
                        }
                        else {
                            alg_raise(frame_369.raised);
                        }
                    }
                }
            }
            alg_hold_top = rh_1266;
            volatile Value ret_370 = alg_nil();
            alg_root_top = rt_base;
            return ret_370;
            alg_hold_top = rh_1266;
        }
    }
    alg_hold_top = rh_1265;
    (void)((v_blew = alg_bool(false)));
    alg_hold_top = rh_1265;
    {
        AlgFrame frame_371;
        int32_t reraise_371 = 0;
        alg_push_frame(&frame_371);
        if (ALG_SETJMP(frame_371.jump) == 0) {
            {
                int32_t rh_1271 = alg_hold_top;
                {
                    AlgFrame frame_372;
                    alg_push_frame(&frame_372);
                    if (ALG_SETJMP(frame_372.jump) == 0) {
                        {
                            int32_t rh_1272 = alg_hold_top;
                            {
                                AlgFrame frame_373;
                                alg_push_frame(&frame_373);
                                if (ALG_SETJMP(frame_373.jump) == 0) {
                                    {
                                        int32_t rh_1273 = alg_hold_top;
                                        (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_thestmt, "TryBlock"))}, 1)));
                                        alg_hold_top = rh_1273;
                                    }
                                    alg_pop_frame();
                                }
                                else {
                                    if (alg_closing(frame_373.raised)) {
                                        alg_raise(frame_373.raised);
                                    }
                                    else {
                                        static const char *names_373[] = {"Return", "Raised", "String"};
                                        int32_t which_373 = alg_handler(frame_373.raised, names_373, 3);
                                        if (which_373 == 0) {
                                            {
                                                int32_t rt_1274 = alg_root_top;
                                                volatile Value v_e = frame_373.raised;
                                                (void)v_e;
                                                alg_root(&v_e, 1);
                                                alg_raise(v_e);
                                                alg_root_top = rt_1274;
                                            }
                                        }
                                        else if (which_373 == 1) {
                                            {
                                                int32_t rt_1275 = alg_root_top;
                                                volatile Value v_e = frame_373.raised;
                                                (void)v_e;
                                                alg_root(&v_e, 1);
                                                (void)(alg_hold((q_2 = alg_hold(v_thestmt), q_3 = alg_hold(alg_property(v_e, "Value")), alg_invoke(v_this, "Handle", (Value[]){q_2, q_3, v_e}, 3))));
                                                alg_root_top = rt_1275;
                                            }
                                        }
                                        else if (which_373 == 2) {
                                            {
                                                int32_t rt_1276 = alg_root_top;
                                                volatile Value v_e = frame_373.raised;
                                                (void)v_e;
                                                alg_root(&v_e, 1);
                                                (void)(alg_hold(alg_invoke(v_this, "Handle", (Value[]){v_thestmt, v_e, v_e}, 3)));
                                                alg_root_top = rt_1276;
                                            }
                                        }
                                        else {
                                            alg_raise(frame_373.raised);
                                        }
                                    }
                                }
                            }
                            alg_hold_top = rh_1272;
                        }
                        alg_pop_frame();
                    }
                    else {
                        if (alg_closing(frame_372.raised)) {
                            alg_raise(frame_372.raised);
                        }
                        else {
                            static const char *names_372[] = {"Return", "Broke", "Continued", "Jumped", "Raised", "String"};
                            int32_t which_372 = alg_handler(frame_372.raised, names_372, 6);
                            if (which_372 == 0) {
                                {
                                    int32_t rt_1277 = alg_root_top;
                                    volatile Value v_e = frame_372.raised;
                                    (void)v_e;
                                    alg_root(&v_e, 1);
                                    {
                                        int32_t rh_1278 = alg_hold_top;
                                        (void)((v_failed = v_e));
                                        alg_hold_top = rh_1278;
                                        (void)((v_blew = alg_bool(true)));
                                        alg_hold_top = rh_1278;
                                    }
                                    alg_root_top = rt_1277;
                                }
                            }
                            else if (which_372 == 1) {
                                {
                                    int32_t rt_1279 = alg_root_top;
                                    volatile Value v_e = frame_372.raised;
                                    (void)v_e;
                                    alg_root(&v_e, 1);
                                    {
                                        int32_t rh_1280 = alg_hold_top;
                                        (void)((v_failed = v_e));
                                        alg_hold_top = rh_1280;
                                        (void)((v_blew = alg_bool(true)));
                                        alg_hold_top = rh_1280;
                                    }
                                    alg_root_top = rt_1279;
                                }
                            }
                            else if (which_372 == 2) {
                                {
                                    int32_t rt_1281 = alg_root_top;
                                    volatile Value v_e = frame_372.raised;
                                    (void)v_e;
                                    alg_root(&v_e, 1);
                                    {
                                        int32_t rh_1282 = alg_hold_top;
                                        (void)((v_failed = v_e));
                                        alg_hold_top = rh_1282;
                                        (void)((v_blew = alg_bool(true)));
                                        alg_hold_top = rh_1282;
                                    }
                                    alg_root_top = rt_1281;
                                }
                            }
                            else if (which_372 == 3) {
                                {
                                    int32_t rt_1283 = alg_root_top;
                                    volatile Value v_e = frame_372.raised;
                                    (void)v_e;
                                    alg_root(&v_e, 1);
                                    {
                                        int32_t rh_1284 = alg_hold_top;
                                        (void)((v_failed = v_e));
                                        alg_hold_top = rh_1284;
                                        (void)((v_blew = alg_bool(true)));
                                        alg_hold_top = rh_1284;
                                    }
                                    alg_root_top = rt_1283;
                                }
                            }
                            else if (which_372 == 4) {
                                {
                                    int32_t rt_1285 = alg_root_top;
                                    volatile Value v_e = frame_372.raised;
                                    (void)v_e;
                                    alg_root(&v_e, 1);
                                    {
                                        int32_t rh_1286 = alg_hold_top;
                                        (void)((v_failed = v_e));
                                        alg_hold_top = rh_1286;
                                        (void)((v_blew = alg_bool(true)));
                                        alg_hold_top = rh_1286;
                                    }
                                    alg_root_top = rt_1285;
                                }
                            }
                            else if (which_372 == 5) {
                                {
                                    int32_t rt_1287 = alg_root_top;
                                    volatile Value v_e = frame_372.raised;
                                    (void)v_e;
                                    alg_root(&v_e, 1);
                                    {
                                        int32_t rh_1288 = alg_hold_top;
                                        (void)((v_failed = v_e));
                                        alg_hold_top = rh_1288;
                                        (void)((v_blew = alg_bool(true)));
                                        alg_hold_top = rh_1288;
                                    }
                                    alg_root_top = rt_1287;
                                }
                            }
                            else {
                                alg_raise(frame_372.raised);
                            }
                        }
                    }
                }
                alg_hold_top = rh_1271;
            }
            alg_pop_frame();
        }
        else {
            reraise_371 = 1;
        }
        {
            int32_t rh_1289 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_thestmt, "Ending"))}, 1)));
            alg_hold_top = rh_1289;
        }
        if (reraise_371) alg_raise(frame_371.raised);
    }
    alg_hold_top = rh_1265;
    if (alg_truthy(v_blew)) {
        alg_raise(v_failed);
    }
    alg_hold_top = rh_1265;
    volatile Value ret_374 = alg_nil();
    alg_root_top = rt_base;
    return ret_374;
}

static Value m_interpreter_visitreturnstmt_1_returnstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "ReturnStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_1290 = alg_hold_top;
    Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_1290;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Value")), alg_nil())))) {
        (void)((v_value = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_stmt, "Value"))}, 1))));
    }
    alg_hold_top = rh_1290;
    alg_raise(alg_hold(alg_new(k_return, (Value[]){v_value}, 1)));
    alg_hold_top = rh_1290;
    Value ret_375 = alg_nil();
    alg_root_top = rt_base;
    return ret_375;
}

static Value m_interpreter_visitvarstmt_1_varstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_stmt = alg_widen(args[0], "VarStmt");
    (void)v_stmt;
    alg_root(&v_stmt, 1);
    int32_t rh_1291 = alg_hold_top;
    Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_1291;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_stmt, "Initializer")), alg_nil())))) {
        {
            int32_t rh_1292 = alg_hold_top;
            (void)((v_value = alg_hold((q_0 = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_stmt, "Initializer"))}, 1)), alg_invoke(v_this, "Widen", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(v_stmt, "TypeName"))))}, 2)))));
            alg_hold_top = rh_1292;
        }
    }
    alg_hold_top = rh_1291;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Env")), q_2 = alg_hold(alg_property(alg_hold(alg_property(v_stmt, "Name")), "Lexeme")), alg_invoke(q_1, "Define", (Value[]){q_2, v_value}, 2))));
    alg_hold_top = rh_1291;
    Value ret_376 = alg_nil();
    alg_root_top = rt_base;
    return ret_376;
}

static Value m_interpreter_visitvargroupstmt_1_vargroupstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "VarGroupStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1293 = alg_hold_top;
    Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_1293;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())))) {
        (void)((v_value = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1))));
    }
    alg_hold_top = rh_1293;
    {
        int32_t rt_1294 = alg_root_top;
        Value loop_377 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
        (void)loop_377;
        alg_root(&loop_377, 1);
        for (int32_t at_377 = 0; alg_iterable_more(loop_377, at_377); at_377++) {
            alg_safe_point();
            int32_t rt_1295 = alg_root_top;
            Value v_thename = alg_iterable_at(loop_377, at_377);
            (void)v_thename;
            alg_root(&v_thename, 1);
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Env")), q_1 = alg_hold(alg_property(v_thename, "Lexeme")), alg_invoke(q_0, "Define", (Value[]){q_1, v_value}, 2))));
            alg_root_top = rt_1295;
        }
        alg_root_top = rt_1294;
    }
    alg_hold_top = rh_1293;
    Value ret_378 = alg_nil();
    alg_root_top = rt_base;
    return ret_378;
}

static Value m_interpreter_visitassignexpr_1_assignexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    volatile Value v_expr = alg_widen(args[0], "AssignExpr");
    (void)v_expr;
    alg_root(&v_expr, 1);
    int32_t rh_1296 = alg_hold_top;
    volatile Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_1296;
    volatile Value v_distance = alg_nil();
    (void)v_distance;
    alg_root(&v_distance, 1);
    alg_hold_top = rh_1296;
    (void)((v_value = alg_hold((q_0 = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_expr, "Value"))}, 1)), alg_invoke(v_this, "Widen", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(v_expr, "Declared"))))}, 2)))));
    alg_hold_top = rh_1296;
    (void)((v_distance = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "Locals"), "Get", (Value[]){v_expr}, 1), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_1296;
    if (alg_truthy(alg_hold(alg_property(v_expr, "FieldFirst")))) {
        if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(v_expr, "Name")), alg_invoke(v_this, "SetReceiverField", (Value[]){q_1, v_value}, 2))))) {
            volatile Value ret_379 = v_value;
            alg_root_top = rt_base;
            return ret_379;
        }
    }
    alg_hold_top = rh_1296;
    if (alg_truthy(alg_hold(alg_not_equal(v_distance, alg_nil())))) {
        {
            int32_t rh_1297 = alg_hold_top;
            {
                AlgFrame frame_380;
                alg_push_frame(&frame_380);
                if (ALG_SETJMP(frame_380.jump) == 0) {
                    {
                        int32_t rh_1298 = alg_hold_top;
                        (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Env")), q_3 = alg_hold(v_distance), q_4 = alg_hold(alg_property(v_expr, "Name")), alg_invoke(q_2, "AssignAt", (Value[]){q_3, q_4, v_value}, 3))));
                        alg_hold_top = rh_1298;
                    }
                    alg_pop_frame();
                }
                else {
                    if (alg_closing(frame_380.raised)) {
                        alg_raise(frame_380.raised);
                    }
                    else {
                        static const char *names_380[] = {"String"};
                        int32_t which_380 = alg_handler(frame_380.raised, names_380, 1);
                        if (which_380 == 0) {
                            {
                                int32_t rt_1299 = alg_root_top;
                                volatile Value v_e = frame_380.raised;
                                (void)v_e;
                                alg_root(&v_e, 1);
                                (void)(alg_hold((q_5 = alg_hold(alg_property(v_expr, "Name")), q_6 = alg_hold(v_value), alg_invoke(v_this, "SetThisField", (Value[]){q_5, q_6, v_e}, 3))));
                                alg_root_top = rt_1299;
                            }
                        }
                        else {
                            alg_raise(frame_380.raised);
                        }
                    }
                }
            }
            alg_hold_top = rh_1297;
        }
    } else {
        {
            int32_t rh_1300 = alg_hold_top;
            {
                AlgFrame frame_381;
                alg_push_frame(&frame_381);
                if (ALG_SETJMP(frame_381.jump) == 0) {
                    {
                        int32_t rh_1301 = alg_hold_top;
                        (void)(alg_hold((q_7 = alg_hold(alg_property(v_this, "Env")), q_8 = alg_hold(alg_property(v_expr, "Name")), alg_invoke(q_7, "Assign", (Value[]){q_8, v_value}, 2))));
                        alg_hold_top = rh_1301;
                    }
                    alg_pop_frame();
                }
                else {
                    if (alg_closing(frame_381.raised)) {
                        alg_raise(frame_381.raised);
                    }
                    else {
                        static const char *names_381[] = {"String"};
                        int32_t which_381 = alg_handler(frame_381.raised, names_381, 1);
                        if (which_381 == 0) {
                            {
                                int32_t rt_1302 = alg_root_top;
                                volatile Value v_e = frame_381.raised;
                                (void)v_e;
                                alg_root(&v_e, 1);
                                (void)(alg_hold((q_9 = alg_hold(alg_property(v_expr, "Name")), q_10 = alg_hold(v_value), alg_invoke(v_this, "SetThisField", (Value[]){q_9, q_10, v_e}, 3))));
                                alg_root_top = rt_1302;
                            }
                        }
                        else {
                            alg_raise(frame_381.raised);
                        }
                    }
                }
            }
            alg_hold_top = rh_1300;
        }
    }
    alg_hold_top = rh_1296;
    volatile Value ret_382 = v_value;
    alg_root_top = rt_base;
    return ret_382;
    alg_hold_top = rh_1296;
    volatile Value ret_383 = alg_nil();
    alg_root_top = rt_base;
    return ret_383;
}

static Value i_broke(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Label", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_broke_init_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_label = alg_widen(args[0], "String");
    (void)v_label;
    alg_root(&v_label, 1);
    int32_t rh_1303 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Label", v_label)));
    alg_hold_top = rh_1303;
    Value ret_384 = alg_nil();
    alg_root_top = rt_base;
    return ret_384;
}

static Value i_continued(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Label", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_continued_init_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_label = alg_widen(args[0], "String");
    (void)v_label;
    alg_root(&v_label, 1);
    int32_t rh_1304 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Label", v_label)));
    alg_hold_top = rh_1304;
    Value ret_385 = alg_nil();
    alg_root_top = rt_base;
    return ret_385;
}

static Value i_jumped(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Label", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_jumped_init_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_label = alg_widen(args[0], "String");
    (void)v_label;
    alg_root(&v_label, 1);
    int32_t rh_1305 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Label", v_label)));
    alg_hold_top = rh_1305;
    Value ret_386 = alg_nil();
    alg_root_top = rt_base;
    return ret_386;
}

Value f_labelat(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0, q_1;
    alg_arity(count, 2);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_statements = alg_param_of(args[0], "List", "LabelAt");
    (void)v_statements;
    alg_root(&v_statements, 1);
    Value v_named = alg_param_of(args[1], "String", "LabelAt");
    (void)v_named;
    alg_root(&v_named, 1);
    int32_t rh_1306 = alg_hold_top;
    {
        int32_t rt_1307 = alg_root_top;
        int32_t rh_1308 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1308;
        {
            int32_t rh_1309 = alg_hold_top;
            for (; (alg_hold_top = rh_1309, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_statements, "Length"))))))); (alg_hold_top = rh_1309, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_is_class(alg_hold(alg_subscript_get(v_statements, v_i)), k_labelstmt))) {
                    if (alg_truthy(alg_hold((q_1 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_subscript_get(v_statements, v_i)), "Name")), "Lexeme"))))}, 1)), alg_equal(q_1, alg_hold(f_foldcase(NULL, (Value[]){v_named}, 1))))))) {
                        Value ret_387 = v_i;
                        alg_root_top = rt_base;
                        return ret_387;
                    }
                }
            }
        }
        alg_hold_top = rh_1308;
        alg_root_top = rt_1307;
    }
    alg_hold_top = rh_1306;
    Value ret_388 = alg_hold(alg_negate(alg_int(1)));
    alg_root_top = rt_base;
    return ret_388;
    alg_hold_top = rh_1306;
    Value ret_389 = alg_nil();
    alg_root_top = rt_base;
    return ret_389;
}

Value f_names(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 2);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_wanted = alg_param_of(args[0], "String", "Names");
    (void)v_wanted;
    alg_root(&v_wanted, 1);
    Value v_loop = alg_param_of(args[1], "String", "Names");
    (void)v_loop;
    alg_root(&v_loop, 1);
    int32_t rh_1310 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_wanted, alg_literal(""))))) {
        Value ret_390 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_390;
    }
    alg_hold_top = rh_1310;
    Value ret_391 = alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){v_wanted}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_loop}, 1)))));
    alg_root_top = rt_base;
    return ret_391;
    alg_hold_top = rh_1310;
    Value ret_392 = alg_nil();
    alg_root_top = rt_base;
    return ret_392;
}

Value f_uncaughttext(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    volatile Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_1311 = alg_hold_top;
    volatile Value v_said = alg_nil();
    (void)v_said;
    alg_root(&v_said, 1);
    alg_hold_top = rh_1311;
    volatile Value v_file = (alg_declared(d_interpVsiteVfile, "INTERP_SITE_FILE"), v_interpVsiteVfile);
    (void)v_file;
    alg_root(&v_file, 1);
    alg_hold_top = rh_1311;
    volatile Value v_line = (alg_declared(d_interpVsiteVline, "INTERP_SITE_LINE"), v_interpVsiteVline);
    (void)v_line;
    alg_root(&v_line, 1);
    alg_hold_top = rh_1311;
    volatile Value v_next = v_value;
    (void)v_next;
    alg_root(&v_next, 1);
    alg_hold_top = rh_1311;
    (void)((v_said = alg_literal("The call stack overflowed.")));
    alg_hold_top = rh_1311;
    {
        int32_t rt_1312 = alg_root_top;
        int32_t rh_1313 = alg_hold_top;
        volatile Value v_tries = alg_int(0);
        (void)v_tries;
        alg_root(&v_tries, 1);
        alg_hold_top = rh_1313;
        {
            int32_t rh_1314 = alg_hold_top;
            for (; (alg_hold_top = rh_1314, alg_truthy(alg_hold(alg_less(v_tries, alg_int(1000))))); (alg_hold_top = rh_1314, (v_tries = alg_hold(alg_add(v_tries, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_1315 = alg_root_top;
                    int32_t rh_1316 = alg_hold_top;
                    volatile Value v_again = alg_bool(false);
                    (void)v_again;
                    alg_root(&v_again, 1);
                    alg_hold_top = rh_1316;
                    {
                        AlgFrame frame_393;
                        alg_push_frame(&frame_393);
                        if (ALG_SETJMP(frame_393.jump) == 0) {
                            {
                                int32_t rh_1317 = alg_hold_top;
                                (void)((v_said = alg_hold(alg_str(v_next))));
                                alg_hold_top = rh_1317;
                            }
                            alg_pop_frame();
                        }
                        else {
                            if (alg_closing(frame_393.raised)) {
                                alg_raise(frame_393.raised);
                            }
                            else {
                                static const char *names_393[] = {"Raised", "String"};
                                int32_t which_393 = alg_handler(frame_393.raised, names_393, 2);
                                if (which_393 == 0) {
                                    {
                                        int32_t rt_1318 = alg_root_top;
                                        volatile Value v_e = frame_393.raised;
                                        (void)v_e;
                                        alg_root(&v_e, 1);
                                        {
                                            int32_t rh_1319 = alg_hold_top;
                                            (void)((v_next = alg_hold(alg_property(v_e, "Value"))));
                                            alg_hold_top = rh_1319;
                                            (void)((v_again = alg_bool(true)));
                                            alg_hold_top = rh_1319;
                                        }
                                        alg_root_top = rt_1318;
                                    }
                                }
                                else if (which_393 == 1) {
                                    {
                                        int32_t rt_1320 = alg_root_top;
                                        volatile Value v_e = frame_393.raised;
                                        (void)v_e;
                                        alg_root(&v_e, 1);
                                        (void)((v_said = alg_cast_kind(v_e, ALG_KIND_STRING, "String")));
                                        alg_root_top = rt_1320;
                                    }
                                }
                                else {
                                    alg_raise(frame_393.raised);
                                }
                            }
                        }
                    }
                    alg_hold_top = rh_1316;
                    if (alg_truthy(alg_hold(alg_not(v_again)))) {
                        break;
                    }
                    alg_hold_top = rh_1316;
                    alg_root_top = rt_1315;
                }
            }
        }
        alg_hold_top = rh_1313;
        alg_root_top = rt_1312;
    }
    alg_hold_top = rh_1311;
    (void)((alg_declared(d_interpVsiteVfile, "INTERP_SITE_FILE"), (v_interpVsiteVfile = v_file)));
    alg_hold_top = rh_1311;
    (void)((alg_declared(d_interpVsiteVline, "INTERP_SITE_LINE"), (v_interpVsiteVline = v_line)));
    alg_hold_top = rh_1311;
    volatile Value ret_394 = v_said;
    alg_root_top = rt_base;
    return ret_394;
    alg_hold_top = rh_1311;
    volatile Value ret_395 = alg_nil();
    alg_root_top = rt_base;
    return ret_395;
}

static Value i_raised(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Value", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_raised_init_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_1321 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Value", v_value)));
    alg_hold_top = rh_1321;
    Value ret_396 = alg_nil();
    alg_root_top = rt_base;
    return ret_396;
}

static Value i_return(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Value", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_return_init_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_value = args[0];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_1322 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Value", v_value)));
    alg_hold_top = rh_1322;
    Value ret_397 = alg_nil();
    alg_root_top = rt_base;
    return ret_397;
}

static Value *roots_Interpreter[] = {
    &v_programarguments,
    &fn_setprogramarguments,
    &v_outputsuppressed,
    &fn_suppressoutput,
    &fn_rendered,
    &fn_hostsequence,
    &fn_stringify,
    &v_typeVvalues,
    &v_interpVsiteVfile,
    &v_interpVsiteVline,
    &k_native,
    &fn_parsednumber,
    &k_chainstop,
    &v_chainVstopped,
    &k_interpreter,
    &k_broke,
    &k_continued,
    &k_jumped,
    &fn_labelat,
    &fn_names,
    &fn_uncaughttext,
    &k_raised,
    &k_return,
};

void init_Interpreter(void) {
    alg_roots(roots_Interpreter, 23);
    k_native = alg_class("Native", alg_nil());
    k_chainstop = alg_class("ChainStop", alg_nil());
    k_interpreter = alg_class("Interpreter", alg_nil());
    k_broke = alg_class("Broke", alg_nil());
    k_continued = alg_class("Continued", alg_nil());
    k_jumped = alg_class("Jumped", alg_nil());
    k_raised = alg_class("Raised", alg_nil());
    k_return = alg_class("Return", alg_nil());
    fn_setprogramarguments = alg_closure("SetProgramArguments", f_setprogramarguments, NULL, 0, 1, t_f_setprogramarguments);
    fn_suppressoutput = alg_closure("SuppressOutput", f_suppressoutput, NULL, 0, 1, t_f_suppressoutput);
    fn_rendered = alg_closure("Rendered", f_rendered, NULL, 0, 2, t_f_rendered);
    fn_hostsequence = alg_closure("HostSequence", f_hostsequence, NULL, 0, 1, t_f_hostsequence);
    fn_stringify = alg_closure("Stringify", f_stringify, NULL, 0, 2, t_f_stringify);
    alg_class_field(k_native, "Name", "String");
    alg_class_field(k_native, "TheArity", "Integer");
    alg_class_initializer(k_native, i_native);
    alg_class_method(k_native, "Init", m_native_init_2_string_integer, 2, t_native_init_2_string_integer);
    alg_class_method(k_native, "Arity", m_native_arity_0, 0, NULL);
    alg_class_method(k_native, "ToString", m_native_tostring_0, 0, NULL);
    alg_class_method(k_native, "Call", m_native_call_2, 2, t_native_call_2);
    fn_parsednumber = alg_closure("ParsedNumber", f_parsednumber, NULL, 0, 1, t_f_parsednumber);
    alg_class_initializer(k_chainstop, i_chainstop);
    alg_class_field(k_interpreter, "Env", "Environment");
    alg_class_field(k_interpreter, "Builtins", "Environment");
    alg_class_field(k_interpreter, "Globals", "Environment");
    alg_class_field(k_interpreter, "Locals", "Map");
    alg_class_field(k_interpreter, "Modules", "Map");
    alg_class_field(k_interpreter, "HoistedClasses", "Set");
    alg_class_field(k_interpreter, "RootFile", "String");
    alg_class_field(k_interpreter, "UnitsByName", "Map");
    alg_class_field(k_interpreter, "MemberIsCallee", "Boolean");
    alg_class_field(k_interpreter, "BareIsCallee", "Boolean");
    alg_class_initializer(k_interpreter, i_interpreter);
    alg_class_method(k_interpreter, "Init", m_interpreter_init_0, 0, NULL);
    alg_class_method(k_interpreter, "Hoist", m_interpreter_hoist_1_list, 1, t_interpreter_hoist_1_list);
    alg_class_method(k_interpreter, "HoistedClass", m_interpreter_hoistedclass_1_string, 1, t_interpreter_hoistedclass_1_string);
    alg_class_method(k_interpreter, "RegisterRoot", m_interpreter_registerroot_0, 0, NULL);
    alg_class_method(k_interpreter, "Interpret", m_interpreter_interpret_1_list, 1, t_interpreter_interpret_1_list);
    alg_class_method(k_interpreter, "HoistTests", m_interpreter_hoisttests_11_list_list_map_boolean_environment_map_string_list_map_set_boolean, 11, t_interpreter_hoisttests_11_list_list_map_boolean_environment_map_string_list_map_set_boolean);
    alg_class_method(k_interpreter, "RunTests", m_interpreter_runtests_2_list_string, 2, t_interpreter_runtests_2_list_string);
    alg_class_method(k_interpreter, "VisitLiteral", m_interpreter_visitliteral_1_literalexpr, 1, t_interpreter_visitliteral_1_literalexpr);
    alg_class_method(k_interpreter, "VisitLogical", m_interpreter_visitlogical_1_logicalexpr, 1, t_interpreter_visitlogical_1_logicalexpr);
    alg_class_method(k_interpreter, "VisitGrouping", m_interpreter_visitgrouping_1_groupingexpr, 1, t_interpreter_visitgrouping_1_groupingexpr);
    alg_class_method(k_interpreter, "VisitGuard", m_interpreter_visitguard_1_guardexpr, 1, t_interpreter_visitguard_1_guardexpr);
    alg_class_method(k_interpreter, "VisitChain", m_interpreter_visitchain_1_chainexpr, 1, t_interpreter_visitchain_1_chainexpr);
    alg_class_method(k_interpreter, "VisitUnary", m_interpreter_visitunary_1_unaryexpr, 1, t_interpreter_visitunary_1_unaryexpr);
    alg_class_method(k_interpreter, "VisitCollectionExpr", m_interpreter_visitcollectionexpr_1_collectionexpr, 1, t_interpreter_visitcollectionexpr_1_collectionexpr);
    alg_class_method(k_interpreter, "VisitSubscriptExpr", m_interpreter_visitsubscriptexpr_1_subscriptexpr, 1, t_interpreter_visitsubscriptexpr_1_subscriptexpr);
    alg_class_method(k_interpreter, "VisitSetSubscriptExpr", m_interpreter_visitsetsubscriptexpr_1_setsubscriptexpr, 1, t_interpreter_visitsetsubscriptexpr_1_setsubscriptexpr);
    alg_class_method(k_interpreter, "IsText", m_interpreter_istext_1, 1, t_interpreter_istext_1);
    alg_class_method(k_interpreter, "InSubrange", m_interpreter_insubrange_2_string, 2, t_interpreter_insubrange_2_string);
    alg_class_method(k_interpreter, "SatisfiesType", m_interpreter_satisfiestype_2_string, 2, t_interpreter_satisfiestype_2_string);
    alg_class_method(k_interpreter, "VisitIsExpr", m_interpreter_visitisexpr_1_isexpr, 1, t_interpreter_visitisexpr_1_isexpr);
    alg_class_method(k_interpreter, "VisitVariableExpr", m_interpreter_visitvariableexpr_1_variableexpr, 1, t_interpreter_visitvariableexpr_1_variableexpr);
    alg_class_method(k_interpreter, "ReceiverField", m_interpreter_receiverfield_1_token, 1, t_interpreter_receiverfield_1_token);
    alg_class_method(k_interpreter, "ReceiverMember", m_interpreter_receivermember_1_token, 1, t_interpreter_receivermember_1_token);
    alg_class_method(k_interpreter, "ThisField", m_interpreter_thisfield_2_token_string, 2, t_interpreter_thisfield_2_token_string);
    alg_class_method(k_interpreter, "SetThisField", m_interpreter_setthisfield_3_token_string, 3, t_interpreter_setthisfield_3_token_string);
    alg_class_method(k_interpreter, "SetReceiverField", m_interpreter_setreceiverfield_2_token, 2, t_interpreter_setreceiverfield_2_token);
    alg_class_method(k_interpreter, "LookupVariable", m_interpreter_lookupvariable_2_token_expr, 2, t_interpreter_lookupvariable_2_token_expr);
    alg_class_method(k_interpreter, "Shown", m_interpreter_shown_1, 1, t_interpreter_shown_1);
    alg_class_method(k_interpreter, "SuggestUnit", m_interpreter_suggestunit_2_token_string, 2, t_interpreter_suggestunit_2_token_string);
    alg_class_method(k_interpreter, "IntegerDivide", m_interpreter_integerdivide_2, 2, t_interpreter_integerdivide_2);
    alg_class_method(k_interpreter, "Remainder", m_interpreter_remainder_2, 2, t_interpreter_remainder_2);
    alg_class_method(k_interpreter, "Bitwise", m_interpreter_bitwise_1, 1, t_interpreter_bitwise_1);
    alg_class_method(k_interpreter, "Arithmetic", m_interpreter_arithmetic_1, 1, t_interpreter_arithmetic_1);
    alg_class_method(k_interpreter, "Orders", m_interpreter_orders_1, 1, t_interpreter_orders_1);
    alg_class_method(k_interpreter, "VisitBinary", m_interpreter_visitbinary_1_binaryexpr, 1, t_interpreter_visitbinary_1_binaryexpr);
    alg_class_method(k_interpreter, "Arranged", m_interpreter_arranged_3_list_list, 3, t_interpreter_arranged_3_list_list);
    alg_class_method(k_interpreter, "VisitCall", m_interpreter_visitcall_1_callexpr, 1, t_interpreter_visitcall_1_callexpr);
    alg_class_method(k_interpreter, "AssignQualified", m_interpreter_assignqualified_3_string_token, 3, t_interpreter_assignqualified_3_string_token);
    alg_class_method(k_interpreter, "Qualified", m_interpreter_qualified_2_string_token, 2, t_interpreter_qualified_2_string_token);
    alg_class_method(k_interpreter, "Responds", m_interpreter_responds_2_token, 2, t_interpreter_responds_2_token);
    alg_class_method(k_interpreter, "ExtensionNamed", m_interpreter_extensionnamed_1_getexpr, 1, t_interpreter_extensionnamed_1_getexpr);
    alg_class_method(k_interpreter, "VisitGetExpr", m_interpreter_visitgetexpr_1_getexpr, 1, t_interpreter_visitgetexpr_1_getexpr);
    alg_class_method(k_interpreter, "VisitSetExpr", m_interpreter_visitsetexpr_1_setexpr, 1, t_interpreter_visitsetexpr_1_setexpr);
    alg_class_method(k_interpreter, "VisitSuperExpr", m_interpreter_visitsuperexpr_1_superexpr, 1, t_interpreter_visitsuperexpr_1_superexpr);
    alg_class_method(k_interpreter, "VisitThisExpr", m_interpreter_visitthisexpr_1_thisexpr, 1, t_interpreter_visitthisexpr_1_thisexpr);
    alg_class_method(k_interpreter, "ClassNameOf", m_interpreter_classnameof_1, 1, t_interpreter_classnameof_1);
    alg_class_method(k_interpreter, "IsTruthy", m_interpreter_istruthy_1, 1, t_interpreter_istruthy_1);
    alg_class_method(k_interpreter, "IsEqual", m_interpreter_isequal_2, 2, t_interpreter_isequal_2);
    alg_class_method(k_interpreter, "Widen", m_interpreter_widen_2_string, 2, t_interpreter_widen_2_string);
    alg_class_method(k_interpreter, "Evaluate", m_interpreter_evaluate_1_expr, 1, t_interpreter_evaluate_1_expr);
    alg_class_method(k_interpreter, "Execute", m_interpreter_execute_1_stmt, 1, t_interpreter_execute_1_stmt);
    alg_class_method(k_interpreter, "Resolve", m_interpreter_resolve_2_expr_integer, 2, t_interpreter_resolve_2_expr_integer);
    alg_class_method(k_interpreter, "ExecuteBlock", m_interpreter_executeblock_2_list_environment, 2, t_interpreter_executeblock_2_list_environment);
    alg_class_method(k_interpreter, "VisitBlockStmt", m_interpreter_visitblockstmt_1_blockstmt, 1, t_interpreter_visitblockstmt_1_blockstmt);
    alg_class_method(k_interpreter, "VisitClassStmt", m_interpreter_visitclassstmt_1_classstmt, 1, t_interpreter_visitclassstmt_1_classstmt);
    alg_class_method(k_interpreter, "VisitObjectStmt", m_interpreter_visitobjectstmt_1_objectstmt, 1, t_interpreter_visitobjectstmt_1_objectstmt);
    alg_class_method(k_interpreter, "VisitSubrangeStmt", m_interpreter_visitsubrangestmt_1_subrangestmt, 1, t_interpreter_visitsubrangestmt_1_subrangestmt);
    alg_class_method(k_interpreter, "VisitEnumStmt", m_interpreter_visitenumstmt_1_enumstmt, 1, t_interpreter_visitenumstmt_1_enumstmt);
    alg_class_method(k_interpreter, "VisitExpressionStmt", m_interpreter_visitexpressionstmt_1_expressionstmt, 1, t_interpreter_visitexpressionstmt_1_expressionstmt);
    alg_class_method(k_interpreter, "VisitFunctionStmt", m_interpreter_visitfunctionstmt_1_functionstmt, 1, t_interpreter_visitfunctionstmt_1_functionstmt);
    alg_class_method(k_interpreter, "VisitIfStmt", m_interpreter_visitifstmt_1_ifstmt, 1, t_interpreter_visitifstmt_1_ifstmt);
    alg_class_method(k_interpreter, "VisitWhileStmt", m_interpreter_visitwhilestmt_1_whilestmt, 1, t_interpreter_visitwhilestmt_1_whilestmt);
    alg_class_method(k_interpreter, "Contains", m_interpreter_contains_2, 2, t_interpreter_contains_2);
    alg_class_method(k_interpreter, "IsCallable", m_interpreter_iscallable_1, 1, t_interpreter_iscallable_1);
    alg_class_method(k_interpreter, "Switching", m_interpreter_switching_0, 0, NULL);
    alg_class_method(k_interpreter, "Switched", m_interpreter_switched_1_list, 1, t_interpreter_switched_1_list);
    alg_class_method(k_interpreter, "Gives", m_interpreter_gives_1_list, 1, t_interpreter_gives_1_list);
    alg_class_method(k_interpreter, "Across", m_interpreter_across_2_string, 2, t_interpreter_across_2_string);
    alg_class_method(k_interpreter, "ElementsOf", m_interpreter_elementsof_2_token, 2, t_interpreter_elementsof_2_token);
    alg_class_method(k_interpreter, "WalksLazily", m_interpreter_walkslazily_1, 1, t_interpreter_walkslazily_1);
    alg_class_method(k_interpreter, "Advanced", m_interpreter_advanced_1, 1, t_interpreter_advanced_1);
    alg_class_method(k_interpreter, "CurrentOf", m_interpreter_currentof_1, 1, t_interpreter_currentof_1);
    alg_class_method(k_interpreter, "VisitForInStmt", m_interpreter_visitforinstmt_1_forinstmt, 1, t_interpreter_visitforinstmt_1_forinstmt);
    alg_class_method(k_interpreter, "VisitBreakStmt", m_interpreter_visitbreakstmt_1_breakstmt, 1, t_interpreter_visitbreakstmt_1_breakstmt);
    alg_class_method(k_interpreter, "VisitContinueStmt", m_interpreter_visitcontinuestmt_1_continuestmt, 1, t_interpreter_visitcontinuestmt_1_continuestmt);
    alg_class_method(k_interpreter, "VisitLabelStmt", m_interpreter_visitlabelstmt_1_labelstmt, 1, t_interpreter_visitlabelstmt_1_labelstmt);
    alg_class_method(k_interpreter, "VisitGotoStmt", m_interpreter_visitgotostmt_1_gotostmt, 1, t_interpreter_visitgotostmt_1_gotostmt);
    alg_class_method(k_interpreter, "VisitModuleStmt", m_interpreter_visitmodulestmt_1_modulestmt, 1, t_interpreter_visitmodulestmt_1_modulestmt);
    alg_class_method(k_interpreter, "VisitRaiseStmt", m_interpreter_visitraisestmt_1_raisestmt, 1, t_interpreter_visitraisestmt_1_raisestmt);
    alg_class_method(k_interpreter, "FindHandler", m_interpreter_findhandler_2_map, 2, t_interpreter_findhandler_2_map);
    alg_class_method(k_interpreter, "Handle", m_interpreter_handle_3_trystmt, 3, t_interpreter_handle_3_trystmt);
    alg_class_method(k_interpreter, "VisitTryStmt", m_interpreter_visittrystmt_1_trystmt, 1, t_interpreter_visittrystmt_1_trystmt);
    alg_class_method(k_interpreter, "VisitReturnStmt", m_interpreter_visitreturnstmt_1_returnstmt, 1, t_interpreter_visitreturnstmt_1_returnstmt);
    alg_class_method(k_interpreter, "VisitVarStmt", m_interpreter_visitvarstmt_1_varstmt, 1, t_interpreter_visitvarstmt_1_varstmt);
    alg_class_method(k_interpreter, "VisitVarGroupStmt", m_interpreter_visitvargroupstmt_1_vargroupstmt, 1, t_interpreter_visitvargroupstmt_1_vargroupstmt);
    alg_class_method(k_interpreter, "VisitAssignExpr", m_interpreter_visitassignexpr_1_assignexpr, 1, t_interpreter_visitassignexpr_1_assignexpr);
    alg_class_field(k_broke, "Label", "String");
    alg_class_initializer(k_broke, i_broke);
    alg_class_method(k_broke, "Init", m_broke_init_1_string, 1, t_broke_init_1_string);
    alg_class_field(k_continued, "Label", "String");
    alg_class_initializer(k_continued, i_continued);
    alg_class_method(k_continued, "Init", m_continued_init_1_string, 1, t_continued_init_1_string);
    alg_class_field(k_jumped, "Label", "String");
    alg_class_initializer(k_jumped, i_jumped);
    alg_class_method(k_jumped, "Init", m_jumped_init_1_string, 1, t_jumped_init_1_string);
    fn_labelat = alg_closure("LabelAt", f_labelat, NULL, 0, 2, t_f_labelat);
    fn_names = alg_closure("Names", f_names, NULL, 0, 2, t_f_names);
    fn_uncaughttext = alg_closure("UncaughtText", f_uncaughttext, NULL, 0, 1, t_f_uncaughttext);
    alg_class_field(k_raised, "Value", "Any");
    alg_class_initializer(k_raised, i_raised);
    alg_class_method(k_raised, "Init", m_raised_init_1, 1, t_raised_init_1);
    alg_class_field(k_return, "Value", "Any");
    alg_class_initializer(k_return, i_return);
    alg_class_method(k_return, "Init", m_return_init_1, 1, t_return_init_1);
    int32_t rh_870 = alg_hold_top;
    init_Console();
    alg_hold_top = rh_870;
    init_TestReport();
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    init_ObjBuffer();
    alg_hold_top = rh_870;
    init_ObjCoroutine();
    alg_hold_top = rh_870;
    init_ObjClass();
    alg_hold_top = rh_870;
    init_ObjCollection();
    alg_hold_top = rh_870;
    init_ObjEnum();
    alg_hold_top = rh_870;
    init_ObjFile();
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    init_Parser();
    alg_hold_top = rh_870;
    init_Resolver();
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    v_programarguments = alg_hold(alg_hold(alg_list()));
    d_programarguments = true;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    v_outputsuppressed = alg_bool(false);
    d_outputsuppressed = true;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    v_typeVvalues = alg_hold(alg_map());
    d_typeVvalues = true;
    alg_hold_top = rh_870;
    v_interpVsiteVfile = alg_literal("");
    d_interpVsiteVfile = true;
    alg_hold_top = rh_870;
    v_interpVsiteVline = alg_int(0);
    d_interpVsiteVline = true;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    v_chainVstopped = alg_hold(alg_new(k_chainstop, NULL, 0));
    d_chainVstopped = true;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
    alg_hold_top = rh_870;
}
