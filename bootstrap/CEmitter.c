/* Generated from Algol-24.  Do not edit. */
#include "CEmitter.h"
#include "Console.h"
#include "Expr.h"
#include "ObjFunction.h"
#include "SourceCode.h"
#include "Stmt.h"
#include "TokenType.h"
#include "Token.h"

static ALG_PER_CARRIER Value or_slots[149];

Value f_indentation(Value *cells, Value *args, int32_t count);
Value f_quotec(Value *cells, Value *args, int32_t count);
Value v_hoistVabove;
bool d_hoistVabove;
Value fn_indentation;
static const char *t_f_indentation[] = { "Depth : Integer" };
Value fn_quotec;
static const char *t_f_quotec[] = { "Text : Any" };
Value k_emitunit;
static const char *t_emitunit_init_5_string_list_list_list_string[] = { "Name : String", "Statements : List", "Imports : List", "PrivateNames : List", "FileName : String" };
Value k_cemitter;
static const char *t_cemitter_unsupported_1[] = { "Construct : Any" };
static const char *t_cemitter_line_1[] = { "Text : Any" };
static const char *t_cemitter_mangle_2_string_string[] = { "Prefix : String", "Name : String" };
static const char *t_cemitter_symbolof_2_string_string[] = { "Prefix : String", "Name : String" };
static const char *t_cemitter_classhandle_1_string[] = { "Name : String" };
static const char *t_cemitter_initname_1_string[] = { "Name : String" };
static const char *t_cemitter_enumtypename_1_string[] = { "Name : String" };
static const char *t_cemitter_enummembername_2_string_string[] = { "TypeName : String", "Member : String" };
static const char *t_cemitter_hexof_1_integer[] = { "Code : Integer" };
static const char *t_cemitter_escaped_1_string[] = { "Name : String" };
static const char *t_cemitter_sanitize_1_string[] = { "Text : String" };
static const char *t_cemitter_collectunits_5_list_string_list_list_string[] = { "Statements : List", "Name : String", "Privates : List", "Units : List", "FileName : String" };
static const char *t_cemitter_unitnameof_1_string[] = { "Key : String" };
static const char *t_cemitter_variablename_1_string[] = { "Name : String" };
static const char *t_cemitter_declaredflag_1_string[] = { "Name : String" };
static const char *t_cemitter_functionname_1_string[] = { "Name : String" };
static const char *t_cemitter_handlename_1_string[] = { "Name : String" };
static const char *t_cemitter_setname_1_string[] = { "Name : String" };
static const char *t_cemitter_isoverloadset_1_string[] = { "Name : String" };
static const char *t_cemitter_subprogramvalue_1_string[] = { "Name : String" };
static const char *t_cemitter_functionsymbol_1[] = { "TheStmt : Any" };
static const char *t_cemitter_prototype_1[] = { "TheStmt : Any" };
static const char *t_cemitter_runswhentesting_1_stmt[] = { "TheStmt : Stmt" };
static const char *t_cemitter_exported_1_string[] = { "Name : String" };
static const char *t_cemitter_declarevalue_2_string_string[] = { "Symbol : String", "Name : String" };
static const char *t_cemitter_declarevalue_3_string_string_boolean[] = { "Symbol : String", "Name : String", "PerCarrier : Boolean" };
static const char *t_cemitter_declarevariable_2_string_string[] = { "Symbol : String", "Name : String" };
static const char *t_cemitter_declarevariable_3_string_string_boolean[] = { "Symbol : String", "Name : String", "PerCarrier : Boolean" };
static const char *t_cemitter_istest_1[] = { "TheStmt : Any" };
static const char *t_cemitter_collectfunctions_2_list_boolean[] = { "Statements : List", "TopLevel : Boolean" };
static const char *t_cemitter_collectglobals_1_list[] = { "Statements : List" };
static const char *t_cemitter_compilingfile_1_string[] = { "Name : String" };
static const char *t_cemitter_emit_2_list_string[] = { "Statements : List", "Stem : String" };
static const char *t_cemitter_unitheader_1[] = { "Unit : Any" };
static const char *t_cemitter_unitsource_4_list_boolean_string[] = { "Unit : Any", "Units : List", "IsMain : Boolean", "Written : String" };
static const char *t_cemitter_upper_1_string[] = { "Text : String" };
static const char *t_cemitter_execute_1[] = { "TheStmt : Any" };
static const char *t_cemitter_evaluate_1[] = { "TheExpr : Any" };
static const char *t_cemitter_emittest_1[] = { "TheStmt : Any" };
static const char *t_cemitter_refusebarebinding_1[] = { "Body : Any" };
static const char *t_cemitter_declaresnested_1_list[] = { "Statements : List" };
static const char *t_cemitter_addonce_2_list_string[] = { "Names : List", "Name : String" };
static const char *t_cemitter_collectbindings_2_list_list[] = { "Statements : List", "Names : List" };
static const char *t_cemitter_collectdeclaredtypes_3_list_list_list[] = { "Statements : List", "ClassNames : List", "ObjectNames : List" };
static const char *t_cemitter_opensascope_1[] = { "TheStmt : Any" };
static const char *t_cemitter_boundnames_1[] = { "TheStmt : Any" };
static const char *t_cemitter_boxesfor_1_list[] = { "Body : List" };
static const char *t_cemitter_cell_1_string[] = { "Name : String" };
static const char *t_cemitter_cellpointer_1_string[] = { "Name : String" };
static const char *t_cemitter_visiblecells_2_map_list[] = { "Given : Map", "Own : List" };
static const char *t_cemitter_read_1_string[] = { "Name : String" };
static const char *t_cemitter_assigned_2_string_string[] = { "Name : String", "Value : String" };
static const char *t_cemitter_closureof_2_list[] = { "TheStmt : Any", "Cells : List" };
static const char *t_cemitter_containstry_1_list[] = { "Statements : List" };
static const char *t_cemitter_requirecell_1_string[] = { "Name : String" };
static const char *t_cemitter_closescope_1_list[] = { "Mark : List" };
static const char *t_cemitter_root_2_string_string[] = { "Slots : String", "Count : String" };
static const char *t_cemitter_declarelocal_2_string_string[] = { "Symbol : String", "Initial : String" };
static const char *t_cemitter_emitreturn_1_string[] = { "Value : String" };
static const char *t_cemitter_openroots_1_boolean[] = { "Declares : Boolean" };
static const char *t_cemitter_closeroots_1_string[] = { "Mark : String" };
static const char *t_cemitter_executeheld_2_string[] = { "TheStmt : Any", "Mark : String" };
static const char *t_cemitter_voidcall_1_string[] = { "Text : String" };
static const char *t_cemitter_needshold_1[] = { "TheExpr : Any" };
static const char *t_cemitter_orderconstant_1[] = { "TheExpr : Any" };
static const char *t_cemitter_orderpure_1[] = { "TheExpr : Any" };
static const char *t_cemitter_ordertempdeclaration_1_integer[] = { "Count : Integer" };
static const char *t_cemitter_inorder_2_list_list[] = { "Operands : List", "Texts : List" };
static const char *t_cemitter_orderedtexts_1_list[] = { "Order : List" };
static const char *t_cemitter_sequenced_2_list_string[] = { "Order : List", "Text : String" };
static const char *t_cemitter_declareslocal_1_list[] = { "Statements : List" };
static const char *t_cemitter_declarecell_2_string_string[] = { "Name : String", "Initial : String" };
static const char *t_cemitter_hoistcells_1_list[] = { "Statements : List" };
static const char *t_cemitter_emithandlerbody_3_string[] = { "Handler : Any", "Frame : String", "Ending : Any" };
static const char *t_cemitter_emithandlerbody_2_string[] = { "Handler : Any", "Frame : String" };
static const char *t_cemitter_declaredtypes_1[] = { "TheMethod : Any" };
static const char *t_cemitter_parametertable_1[] = { "TheMethod : Any" };
static const char *t_cemitter_collectshadowarities_2_list_list[] = { "Statements : List", "Hidden : List" };
static const char *t_cemitter_takesover_2_string_integer[] = { "Name : String", "Count : Integer" };
static const char *t_cemitter_variadic_1[] = { "TheStmt : Any" };
static const char *t_cemitter_methodsymbol_2_string[] = { "Owner : String", "TheMethod : Any" };
static const char *t_cemitter_namesvisible_3_string_list_boolean[] = { "SuperName : String", "Own : List", "Fields : Boolean" };
static const char *t_cemitter_emitmethod_2_string[] = { "Owner : String", "TheMethod : Any" };
static const char *t_cemitter_emitclass_5_string_list_list_boolean[] = { "Name : String", "Superclass : Any", "Fields : List", "Methods : List", "IsObject : Boolean" };
static const char *t_cemitter_built_2_boolean_string[] = { "Hoisted : Boolean", "Text : String" };
static const char *t_cemitter_visitvarstmt_1_varstmt[] = { "TheStmt : VarStmt" };
static const char *t_cemitter_visitexpressionstmt_1_expressionstmt[] = { "TheStmt : ExpressionStmt" };
static const char *t_cemitter_pushlabels_1_list[] = { "Statements : List" };
static const char *t_cemitter_depthoflabel_1_string[] = { "TheLabel : String" };
static const char *t_cemitter_gototarget_1_string[] = { "TheLabel : String" };
static const char *t_cemitter_visitgotostmt_1_gotostmt[] = { "TheStmt : GotoStmt" };
static const char *t_cemitter_visitblockstmt_1_blockstmt[] = { "TheStmt : BlockStmt" };
static const char *t_cemitter_visitifstmt_1_ifstmt[] = { "TheStmt : IfStmt" };
static const char *t_cemitter_visitwhilestmt_1_whilestmt[] = { "TheStmt : WhileStmt" };
static const char *t_cemitter_emitcontinuetarget_1_string[] = { "TheLabel : String" };
static const char *t_cemitter_emitbreaktarget_1_string[] = { "TheLabel : String" };
static const char *t_cemitter_visitreturnstmt_1_returnstmt[] = { "TheStmt : ReturnStmt" };
static const char *t_cemitter_emitforeign_1_functionstmt[] = { "TheStmt : FunctionStmt" };
static const char *t_cemitter_visitfunctionstmt_1_functionstmt[] = { "TheStmt : FunctionStmt" };
static const char *t_cemitter_typetable_2_string_list[] = { "Symbol : String", "Types : List" };
static const char *t_cemitter_visitliteral_1_literalexpr[] = { "TheExpr : LiteralExpr" };
static const char *t_cemitter_visitvariableexpr_1_variableexpr[] = { "TheExpr : VariableExpr" };
static const char *t_cemitter_guarded_2_string_string[] = { "Name : String", "Text : String" };
static const char *t_cemitter_ownglobal_1_string[] = { "Name : String" };
static const char *t_cemitter_visibleglobal_1_string[] = { "Name : String" };
static const char *t_cemitter_visiblesubprogram_1_string[] = { "Name : String" };
static const char *t_cemitter_classdeclaredin_2_string_string[] = { "Unit : String", "Name : String" };
static const char *t_cemitter_singletondeclaredin_2_string_string[] = { "Unit : String", "Name : String" };
static const char *t_cemitter_namedin_3_map_string_string[] = { "Where : Map", "Unit : String", "Name : String" };
static const char *t_cemitter_missing_2_string_token[] = { "Name : String", "Where : Token" };
static const char *t_cemitter_missingname_1_string[] = { "Name : String" };
static const char *t_cemitter_spelled_1_string[] = { "Name : String" };
static const char *t_cemitter_unreachable_1_string[] = { "Name : String" };
static const char *t_cemitter_boundvalue_3_string[] = { "Declared : Any", "Value : String", "Actual : Any" };
static const char *t_cemitter_elidable_2[] = { "Declared : Any", "Actual : Any" };
static const char *t_cemitter_visitassignexpr_1_assignexpr[] = { "TheExpr : AssignExpr" };
static const char *t_cemitter_visitgrouping_1_groupingexpr[] = { "TheExpr : GroupingExpr" };
static const char *t_cemitter_visitguard_1_guardexpr[] = { "TheExpr : GuardExpr" };
static const char *t_cemitter_visitchain_1_chainexpr[] = { "TheExpr : ChainExpr" };
static const char *t_cemitter_declarestype_1_string[] = { "Name : String" };
static const char *t_cemitter_resolvedkind_1_string[] = { "Name : String" };
static const char *t_cemitter_builtintypename_1_string[] = { "Name : String" };
static const char *t_cemitter_resolvedclass_1_string[] = { "Name : String" };
static const char *t_cemitter_visitisexpr_1_isexpr[] = { "TheExpr : IsExpr" };
static const char *t_cemitter_visitunary_1_unaryexpr[] = { "TheExpr : UnaryExpr" };
static const char *t_cemitter_visitbinary_1_binaryexpr[] = { "TheExpr : BinaryExpr" };
static const char *t_cemitter_builtincounts_1_string[] = { "Name : String" };
static const char *t_cemitter_countsmessage_2_list_integer[] = { "Counts : List", "Got : Integer" };
static const char *t_cemitter_countsphrase_1_list[] = { "Counts : List" };
static const char *t_cemitter_renamesof_2_string_string[] = { "Unit : String", "Name : String" };
static const char *t_cemitter_markambiguousimport_3_string_string_string[] = { "Name : String", "First : String", "Second : String" };
static const char *t_cemitter_markambiguousmember_3_string_string_string[] = { "Member : String", "First : String", "Second : String" };
static const char *t_cemitter_ambiguousmessage_2_string_string[] = { "Written : String", "Owners : String" };
static const char *t_cemitter_isassertion_1_string[] = { "Name : String" };
static const char *t_cemitter_builtinhandle_1_string[] = { "Name : String" };
static const char *t_cemitter_emitbuiltinthunk_3_string_string_list[] = { "Symbol : String", "Name : String", "Counts : List" };
static const char *t_cemitter_voidbuiltin_1_string[] = { "Name : String" };
static const char *t_cemitter_builtin_2_string_integer[] = { "Name : String", "Count : Integer" };
static const char *t_cemitter_joiningbuiltin_2_string_list[] = { "Name : String", "Arguments : List" };
static const char *t_cemitter_runtogether_1_list[] = { "Arguments : List" };
static const char *t_cemitter_namearray_1_list[] = { "Names : List" };
static const char *t_cemitter_calling_3_string_list_list[] = { "Callee : String", "Emitted : List", "Names : List" };
static const char *t_cemitter_constructing_3_string_list_list[] = { "Handle : String", "Emitted : List", "Names : List" };
static const char *t_cemitter_invoking_4_string_string_list_list[] = { "Receiver : String", "TheName : String", "Emitted : List", "Names : List" };
static const char *t_cemitter_invokingor_5_string_string_list_list_string[] = { "Receiver : String", "TheName : String", "Emitted : List", "Names : List", "Extension : String" };
static const char *t_cemitter_overloadedelsewhere_2_string_string[] = { "Unit : String", "Name : String" };
static const char *t_cemitter_extensionvalue_1_getexpr[] = { "TheExpr : GetExpr" };
static const char *t_cemitter_argumentarray_1_list[] = { "Arguments : List" };
static const char *t_cemitter_exportednames_1_emitunit[] = { "Unit : EmitUnit" };
static const char *t_cemitter_constructorfor_3_string_list_string[] = { "Name : String", "Arguments : List", "Joined : String" };
static const char *t_cemitter_unitspelled_1_string[] = { "Unit : String" };
static const char *t_cemitter_unitcall_5_string_string_list_string_list[] = { "Written : String", "Name : String", "Arguments : List", "Joined : String", "Names : List" };
static const char *t_cemitter_visitcall_1_callexpr[] = { "TheExpr : CallExpr" };
static const char *t_cemitter_orderedcall_2_list_list[] = { "Operands : List", "Texts : List" };
static const char *t_cemitter_calltext_1_callexpr[] = { "TheExpr : CallExpr" };
static const char *t_cemitter_visitlogical_1_logicalexpr[] = { "TheExpr : LogicalExpr" };
static const char *t_cemitter_boundargument_3_integer[] = { "Called : Any", "Types : Any", "I : Integer" };
static const char *t_cemitter_reportedname_1[] = { "TheStmt : Any" };
static const char *t_cemitter_allliterals_1_collectionexpr[] = { "TheExpr : CollectionExpr" };
static const char *t_cemitter_visitcollectionexpr_1_collectionexpr[] = { "TheExpr : CollectionExpr" };
static const char *t_cemitter_hoistedcollection_1_collectionexpr[] = { "TheExpr : CollectionExpr" };
static const char *t_cemitter_computedcollection_1_collectionexpr[] = { "TheExpr : CollectionExpr" };
static const char *t_cemitter_visitsubscriptexpr_1_subscriptexpr[] = { "TheExpr : SubscriptExpr" };
static const char *t_cemitter_visitsetsubscriptexpr_1_setsubscriptexpr[] = { "TheExpr : SetSubscriptExpr" };
static const char *t_cemitter_unitvalue_2_string_string[] = { "Written : String", "Name : String" };
static const char *t_cemitter_visitgetexpr_1_getexpr[] = { "TheExpr : GetExpr" };
static const char *t_cemitter_visitsetexpr_1_setexpr[] = { "TheExpr : SetExpr" };
static const char *t_cemitter_visitsuperexpr_1_superexpr[] = { "TheExpr : SuperExpr" };
static const char *t_cemitter_visitthisexpr_1_thisexpr[] = { "TheExpr : ThisExpr" };
static const char *t_cemitter_visitclassstmt_1_classstmt[] = { "TheStmt : ClassStmt" };
static const char *t_cemitter_visitobjectstmt_1_objectstmt[] = { "TheStmt : ObjectStmt" };
static const char *t_cemitter_visitsubrangestmt_1_subrangestmt[] = { "TheStmt : SubrangeStmt" };
static const char *t_cemitter_visitenumstmt_1_enumstmt[] = { "TheStmt : EnumStmt" };
static const char *t_cemitter_visittrystmt_1_trystmt[] = { "TheStmt : TryStmt" };
static const char *t_cemitter_visitraisestmt_1_raisestmt[] = { "TheStmt : RaiseStmt" };
static const char *t_cemitter_visitforinstmt_1_forinstmt[] = { "TheStmt : ForInStmt" };
static const char *t_cemitter_breaktarget_1_string[] = { "TheLabel : String" };
static const char *t_cemitter_continuetarget_1_string[] = { "TheLabel : String" };
static const char *t_cemitter_depthofloop_1_string[] = { "TheLabel : String" };
static const char *t_cemitter_popframesto_1_integer[] = { "From : Integer" };
static const char *t_cemitter_visitbreakstmt_1_breakstmt[] = { "TheStmt : BreakStmt" };
static const char *t_cemitter_visitcontinuestmt_1_continuestmt[] = { "TheStmt : ContinueStmt" };
static const char *t_cemitter_visitlabelstmt_1_labelstmt[] = { "TheStmt : LabelStmt" };
static const char *t_cemitter_visitvargroupstmt_1_vargroupstmt[] = { "TheStmt : VarGroupStmt" };
static const char *t_cemitter_visitmodulestmt_1_modulestmt[] = { "TheStmt : ModuleStmt" };

Value f_indentation(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_depth = alg_param_of(args[0], "Integer", "Indentation");
    (void)v_depth;
    alg_root(&v_depth, 1);
    int32_t rh_1680 = alg_hold_top;
    Value v_result = alg_literal("");
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_1680;
    {
        int32_t rt_1681 = alg_root_top;
        int32_t rh_1682 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1682;
        {
            int32_t rh_1683 = alg_hold_top;
            for (; (alg_hold_top = rh_1683, alg_truthy(alg_hold(alg_less(v_i, v_depth)))); (alg_hold_top = rh_1683, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                (void)((v_result = alg_hold(alg_add(v_result, alg_literal("    ")))));
            }
        }
        alg_hold_top = rh_1682;
        alg_root_top = rt_1681;
    }
    alg_hold_top = rh_1680;
    Value ret_0 = v_result;
    alg_root_top = rt_base;
    return ret_0;
    alg_hold_top = rh_1680;
    Value ret_1 = alg_nil();
    alg_root_top = rt_base;
    return ret_1;
}

Value f_quotec(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_text = args[0];
    (void)v_text;
    alg_root(&v_text, 1);
    int32_t rh_1684 = alg_hold_top;
    Value v_result = alg_nil();
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_1684;
    (void)((v_result = alg_hold(alg_str(alg_char_value(34)))));
    alg_hold_top = rh_1684;
    {
        int32_t rt_1685 = alg_root_top;
        int32_t rh_1686 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1686;
        {
            int32_t rh_1687 = alg_hold_top;
            for (; (alg_hold_top = rh_1687, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_text_length(v_text))))))); (alg_hold_top = rh_1687, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_1688 = alg_root_top;
                    int32_t rh_1689 = alg_hold_top;
                    Value v_c = alg_hold((q_1 = alg_hold(alg_str(v_text)), alg_subscript_get(q_1, v_i)));
                    (void)v_c;
                    alg_root(&v_c, 1);
                    alg_hold_top = rh_1689;
                    if (alg_truthy(alg_hold(alg_equal(v_c, alg_char_value(34))))) {
                        (void)((v_result = alg_hold(alg_add(v_result, alg_literal("\\\"")))));
                    } else {
                        if (alg_truthy(alg_hold(alg_equal(v_c, alg_char_value(92))))) {
                            (void)((v_result = alg_hold(alg_add(v_result, alg_literal("\\\\")))));
                        } else {
                            if (alg_truthy(alg_hold(alg_equal(v_c, alg_char_value(10))))) {
                                (void)((v_result = alg_hold(alg_add(v_result, alg_literal("\\n")))));
                            } else {
                                if (alg_truthy(alg_hold(alg_equal(v_c, alg_char_value(9))))) {
                                    (void)((v_result = alg_hold(alg_add(v_result, alg_literal("\\t")))));
                                } else {
                                    if (alg_truthy(alg_hold(alg_equal(v_c, alg_char_value(13))))) {
                                        (void)((v_result = alg_hold(alg_add(v_result, alg_literal("\\r")))));
                                    } else {
                                        (void)((v_result = alg_hold((q_2 = alg_hold(v_result), alg_add(q_2, alg_hold(alg_str(v_c)))))));
                                    }
                                }
                            }
                        }
                    }
                    alg_hold_top = rh_1689;
                    alg_root_top = rt_1688;
                }
            }
        }
        alg_hold_top = rh_1686;
        alg_root_top = rt_1685;
    }
    alg_hold_top = rh_1684;
    Value ret_2 = alg_hold((q_3 = alg_hold(v_result), alg_add(q_3, alg_hold(alg_str(alg_char_value(34))))));
    alg_root_top = rt_base;
    return ret_2;
    alg_hold_top = rh_1684;
    Value ret_3 = alg_nil();
    alg_root_top = rt_base;
    return ret_3;
}

static Value i_emitunit(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Name", alg_nil());
    alg_set_property(v_this, "Statements", alg_nil());
    alg_set_property(v_this, "Imports", alg_nil());
    alg_set_property(v_this, "PrivateNames", alg_nil());
    alg_set_property(v_this, "FileName", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_emitunit_init_5_string_list_list_list_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_statements = alg_widen(args[1], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    Value v_imports = alg_widen(args[2], "List");
    (void)v_imports;
    alg_root(&v_imports, 1);
    Value v_privatenames = alg_widen(args[3], "List");
    (void)v_privatenames;
    alg_root(&v_privatenames, 1);
    Value v_filename = alg_widen(args[4], "String");
    (void)v_filename;
    alg_root(&v_filename, 1);
    int32_t rh_1690 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_1690;
    (void)(alg_hold(alg_set_property(v_this, "Statements", v_statements)));
    alg_hold_top = rh_1690;
    (void)(alg_hold(alg_set_property(v_this, "Imports", v_imports)));
    alg_hold_top = rh_1690;
    (void)(alg_hold(alg_set_property(v_this, "PrivateNames", v_privatenames)));
    alg_hold_top = rh_1690;
    (void)(alg_hold(alg_set_property(v_this, "FileName", v_filename)));
    alg_hold_top = rh_1690;
    Value ret_4 = alg_nil();
    alg_root_top = rt_base;
    return ret_4;
}

static Value i_cemitter(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Declarations", alg_widen(alg_hold(alg_buffer(alg_int(0))), "Buffer"));
    alg_set_property(v_this, "RootSymbols", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_set_property(v_this, "CarrierSymbols", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_set_property(v_this, "RootMarks", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "FrameRoots", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "OrderTemps", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "MainOrderTemps", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "ChainGuards", alg_widen(alg_hold(alg_list()), "List"));
    alg_set_property(v_this, "CallPrefix", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "VoidSequenced", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "Functions", alg_widen(alg_hold(alg_buffer(alg_int(0))), "Buffer"));
    alg_set_property(v_this, "MainBody", alg_widen(alg_hold(alg_buffer(alg_int(0))), "Buffer"));
    alg_set_property(v_this, "Setup", alg_widen(alg_hold(alg_buffer(alg_int(0))), "Buffer"));
    alg_set_property(v_this, "Shells", alg_widen(alg_hold(alg_buffer(alg_int(0))), "Buffer"));
    alg_set_property(v_this, "Body", alg_widen(alg_hold(alg_buffer(alg_int(0))), "Buffer"));
    alg_set_property(v_this, "TestSymbols", alg_nil());
    alg_set_property(v_this, "Header", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "UnitName", alg_widen(alg_literal("Main"), "String"));
    alg_set_property(v_this, "PrivateNames", alg_nil());
    alg_set_property(v_this, "RootUnit", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "UnitTests", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "Target", alg_widen(alg_literal("main"), "String"));
    alg_set_property(v_this, "Depth", alg_widen(alg_int(1), "Integer"));
    alg_set_property(v_this, "AtTopLevel", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "Locals", alg_nil());
    alg_set_property(v_this, "Declared", alg_nil());
    alg_set_property(v_this, "CollectingInto", alg_nil());
    alg_set_property(v_this, "DeclaredIn", alg_nil());
    alg_set_property(v_this, "VisibleDeclared", alg_nil());
    alg_set_property(v_this, "ClassesIn", alg_nil());
    alg_set_property(v_this, "ClassCounts", alg_nil());
    alg_set_property(v_this, "VisibleClasses", alg_nil());
    alg_set_property(v_this, "ObjectsIn", alg_nil());
    alg_set_property(v_this, "VisibleObjects", alg_nil());
    alg_set_property(v_this, "Logicals", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "Loops", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "TryDepth", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "TryEndings", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_set_property(v_this, "TryFramed", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_set_property(v_this, "LoopTryDepth", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "LoopLabels", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_set_property(v_this, "LoopDepths", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_set_property(v_this, "Jumped", alg_widen(alg_hold(alg_hold(alg_list())), "Set"));
    alg_set_property(v_this, "LabelDepths", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_set_property(v_this, "Volatiles", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "Renames", alg_nil());
    alg_set_property(v_this, "Overloaded", alg_nil());
    alg_set_property(v_this, "OverloadsIn", alg_nil());
    alg_set_property(v_this, "Tables", alg_nil());
    alg_set_property(v_this, "SetsBuilt", alg_nil());
    alg_set_property(v_this, "Renamed", alg_nil());
    alg_set_property(v_this, "ImportedFrom", alg_nil());
    alg_set_property(v_this, "AmbiguousImports", alg_nil());
    alg_set_property(v_this, "AmbiguousMembers", alg_nil());
    alg_set_property(v_this, "Boxed", alg_nil());
    alg_set_property(v_this, "Cells", alg_nil());
    alg_set_property(v_this, "Captured", alg_nil());
    alg_set_property(v_this, "Globals", alg_nil());
    alg_set_property(v_this, "TopLevel", alg_nil());
    alg_set_property(v_this, "GlobalsIn", alg_nil());
    alg_set_property(v_this, "UnitExports", alg_nil());
    alg_set_property(v_this, "UnitCanonical", alg_nil());
    alg_set_property(v_this, "UnitAll", alg_nil());
    alg_set_property(v_this, "ShadowNames", alg_nil());
    alg_set_property(v_this, "ShadowArities", alg_nil());
    alg_set_property(v_this, "ShadowWhole", alg_nil());
    alg_set_property(v_this, "Warned", alg_nil());
    alg_set_property(v_this, "BuiltinThunks", alg_nil());
    alg_set_property(v_this, "Canonical", alg_nil());
    alg_set_property(v_this, "InsideNested", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "NestedIn", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "EmitTests", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "Tests", alg_nil());
    alg_set_property(v_this, "TestFiles", alg_nil());
    alg_set_property(v_this, "CurrentFile", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "SourceFile", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "Classes", alg_nil());
    alg_set_property(v_this, "OwnClasses", alg_nil());
    alg_set_property(v_this, "Objects", alg_nil());
    alg_set_property(v_this, "EnumTypes", alg_nil());
    alg_set_property(v_this, "EnumMembers", alg_nil());
    alg_set_property(v_this, "CurrentClass", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "VisibleFields", alg_nil());
    alg_set_property(v_this, "VisibleMethods", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_cemitter_init_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30, q_31, q_32, q_33, q_34, q_35, q_36, q_37, q_38, q_39, q_40, q_41, q_42;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1691 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(v_this), alg_set_property(q_0, "Locals", alg_hold(alg_list())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_1 = alg_hold(v_this), alg_set_property(q_1, "Declared", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_2 = alg_hold(v_this), alg_set_property(q_2, "Classes", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_3 = alg_hold(v_this), alg_set_property(q_3, "OwnClasses", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_4 = alg_hold(v_this), alg_set_property(q_4, "Objects", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_5 = alg_hold(v_this), alg_set_property(q_5, "EnumTypes", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_6 = alg_hold(v_this), alg_set_property(q_6, "EnumMembers", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_7 = alg_hold(v_this), alg_set_property(q_7, "VisibleFields", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_8 = alg_hold(v_this), alg_set_property(q_8, "VisibleMethods", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_9 = alg_hold(v_this), alg_set_property(q_9, "Renames", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_10 = alg_hold(v_this), alg_set_property(q_10, "AmbiguousMembers", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_11 = alg_hold(v_this), alg_set_property(q_11, "AmbiguousImports", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_12 = alg_hold(v_this), alg_set_property(q_12, "Renamed", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_13 = alg_hold(v_this), alg_set_property(q_13, "ImportedFrom", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_14 = alg_hold(v_this), alg_set_property(q_14, "Overloaded", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_15 = alg_hold(v_this), alg_set_property(q_15, "OverloadsIn", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_16 = alg_hold(v_this), alg_set_property(q_16, "Tables", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_17 = alg_hold(v_this), alg_set_property(q_17, "SetsBuilt", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_18 = alg_hold(v_this), alg_set_property(q_18, "Boxed", alg_hold(alg_list())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_19 = alg_hold(v_this), alg_set_property(q_19, "Cells", alg_hold(alg_list())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_20 = alg_hold(v_this), alg_set_property(q_20, "Captured", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_21 = alg_hold(v_this), alg_set_property(q_21, "Globals", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_22 = alg_hold(v_this), alg_set_property(q_22, "GlobalsIn", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_23 = alg_hold(v_this), alg_set_property(q_23, "DeclaredIn", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_24 = alg_hold(v_this), alg_set_property(q_24, "CollectingInto", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_25 = alg_hold(v_this), alg_set_property(q_25, "VisibleDeclared", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_26 = alg_hold(v_this), alg_set_property(q_26, "ClassesIn", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_27 = alg_hold(v_this), alg_set_property(q_27, "ClassCounts", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_28 = alg_hold(v_this), alg_set_property(q_28, "VisibleClasses", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_29 = alg_hold(v_this), alg_set_property(q_29, "ObjectsIn", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_30 = alg_hold(v_this), alg_set_property(q_30, "VisibleObjects", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_31 = alg_hold(v_this), alg_set_property(q_31, "TopLevel", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_32 = alg_hold(v_this), alg_set_property(q_32, "UnitExports", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_33 = alg_hold(v_this), alg_set_property(q_33, "UnitCanonical", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold(alg_invoke(alg_hold(alg_property(v_this, "UnitCanonical")), "Put", (Value[]){alg_literal("system"), alg_literal("System")}, 2)));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_34 = alg_hold(v_this), alg_set_property(q_34, "UnitAll", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_35 = alg_hold(v_this), alg_set_property(q_35, "ShadowNames", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_36 = alg_hold(v_this), alg_set_property(q_36, "Warned", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_37 = alg_hold(v_this), alg_set_property(q_37, "BuiltinThunks", alg_hold(alg_set())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_38 = alg_hold(v_this), alg_set_property(q_38, "Canonical", alg_hold(alg_map())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_39 = alg_hold(v_this), alg_set_property(q_39, "Tests", alg_hold(alg_list())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_40 = alg_hold(v_this), alg_set_property(q_40, "TestFiles", alg_hold(alg_list())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_41 = alg_hold(v_this), alg_set_property(q_41, "TestSymbols", alg_hold(alg_list())))));
    alg_hold_top = rh_1691;
    (void)(alg_hold((q_42 = alg_hold(v_this), alg_set_property(q_42, "PrivateNames", alg_hold(alg_list())))));
    alg_hold_top = rh_1691;
    Value ret_5 = alg_nil();
    alg_root_top = rt_base;
    return ret_5;
}

static Value m_cemitter_unsupported_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_construct = args[0];
    (void)v_construct;
    alg_root(&v_construct, 1);
    int32_t rh_1692 = alg_hold_top;
    alg_raise(alg_hold(alg_add(alg_hold(alg_str(v_construct)), alg_literal(" is not supported by the C back end yet."))));
    alg_hold_top = rh_1692;
    Value ret_6 = alg_nil();
    alg_root_top = rt_base;
    return ret_6;
}

static Value m_cemitter_line_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_text = args[0];
    (void)v_text;
    alg_root(&v_text, 1);
    int32_t rh_1693 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Target"), alg_literal("body"))))) {
        (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Body")), alg_invoke(q_1, "Append", (Value[]){alg_hold(alg_add(alg_hold((q_0 = alg_hold(f_indentation(NULL, (Value[]){alg_property(v_this, "Depth")}, 1)), alg_add(q_0, alg_hold(alg_str(v_text))))), alg_char_value(10)))}, 1))));
    } else {
        (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "MainBody")), alg_invoke(q_3, "Append", (Value[]){alg_hold(alg_add(alg_hold((q_2 = alg_hold(f_indentation(NULL, (Value[]){alg_property(v_this, "Depth")}, 1)), alg_add(q_2, alg_hold(alg_str(v_text))))), alg_char_value(10)))}, 1))));
    }
    alg_hold_top = rh_1693;
    Value ret_7 = alg_nil();
    alg_root_top = rt_base;
    return ret_7;
}

static Value m_cemitter_mangle_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_prefix = alg_widen(args[0], "String");
    (void)v_prefix;
    alg_root(&v_prefix, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1694 = alg_hold_top;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(v_this, "Renames")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(alg_str(v_name))}, 1))))) {
        Value ret_8 = alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(v_prefix), alg_add(q_1, alg_hold(alg_invoke(v_this, "Escaped", (Value[]){alg_hold(alg_str(v_name))}, 1))))), alg_literal("__"))), alg_add(q_3, alg_hold(alg_invoke(v_this, "Escaped", (Value[]){alg_hold(alg_str(alg_hold((q_2 = alg_hold(alg_property(v_this, "Renames")), alg_invoke(q_2, "Get", (Value[]){alg_hold(alg_str(v_name))}, 1)))))}, 1)))));
        alg_root_top = rt_base;
        return ret_8;
    }
    alg_hold_top = rh_1694;
    Value ret_9 = alg_hold((q_4 = alg_hold(v_prefix), alg_invoke(v_this, "SymbolOf", (Value[]){q_4, alg_hold(alg_str(v_name))}, 2)));
    alg_root_top = rt_base;
    return ret_9;
    alg_hold_top = rh_1694;
    Value ret_10 = alg_nil();
    alg_root_top = rt_base;
    return ret_10;
}

static Value m_cemitter_symbolof_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_prefix = alg_widen(args[0], "String");
    (void)v_prefix;
    alg_root(&v_prefix, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1695 = alg_hold_top;
    Value ret_11 = alg_hold((q_0 = alg_hold(v_prefix), alg_add(q_0, alg_hold(alg_invoke(v_this, "Escaped", (Value[]){v_name}, 1)))));
    alg_root_top = rt_base;
    return ret_11;
    alg_hold_top = rh_1695;
    Value ret_12 = alg_nil();
    alg_root_top = rt_base;
    return ret_12;
}

static Value m_cemitter_classhandle_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1696 = alg_hold_top;
    Value ret_13 = alg_hold(alg_invoke(v_this, "Mangle", (Value[]){alg_literal("k_"), v_name}, 2));
    alg_root_top = rt_base;
    return ret_13;
    alg_hold_top = rh_1696;
    Value ret_14 = alg_nil();
    alg_root_top = rt_base;
    return ret_14;
}

static Value m_cemitter_initname_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1697 = alg_hold_top;
    Value ret_15 = alg_hold(alg_invoke(v_this, "SymbolOf", (Value[]){alg_literal("i_"), v_name}, 2));
    alg_root_top = rt_base;
    return ret_15;
    alg_hold_top = rh_1697;
    Value ret_16 = alg_nil();
    alg_root_top = rt_base;
    return ret_16;
}

static Value m_cemitter_enumtypename_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1698 = alg_hold_top;
    Value ret_17 = alg_hold(alg_invoke(v_this, "Mangle", (Value[]){alg_literal("e_"), v_name}, 2));
    alg_root_top = rt_base;
    return ret_17;
    alg_hold_top = rh_1698;
    Value ret_18 = alg_nil();
    alg_root_top = rt_base;
    return ret_18;
}

static Value m_cemitter_enummembername_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_typename = alg_widen(args[0], "String");
    (void)v_typename;
    alg_root(&v_typename, 1);
    Value v_member = alg_widen(args[1], "String");
    (void)v_member;
    alg_root(&v_member, 1);
    int32_t rh_1699 = alg_hold_top;
    Value ret_19 = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_invoke(v_this, "Mangle", (Value[]){alg_literal("e_"), v_typename}, 2)), alg_char_value(95))), alg_add(q_0, alg_hold(alg_invoke(v_this, "Escaped", (Value[]){v_member}, 1)))));
    alg_root_top = rt_base;
    return ret_19;
    alg_hold_top = rh_1699;
    Value ret_20 = alg_nil();
    alg_root_top = rt_base;
    return ret_20;
}

static Value m_cemitter_hexof_1_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_code = alg_widen(args[0], "Integer");
    (void)v_code;
    alg_root(&v_code, 1);
    int32_t rh_1700 = alg_hold_top;
    Value v_result = alg_literal("");
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_1700;
    Value v_left = alg_nil();
    (void)v_left;
    alg_root(&v_left, 1);
    alg_hold_top = rh_1700;
    (void)((v_left = v_code));
    alg_hold_top = rh_1700;
    {
        int32_t rt_1701 = alg_root_top;
        int32_t rh_1702 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1702;
        {
            int32_t rh_1703 = alg_hold_top;
            for (; (alg_hold_top = rh_1703, alg_truthy(alg_hold(alg_less(v_i, alg_int(6))))); (alg_hold_top = rh_1703, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_1704 = alg_hold_top;
                    (void)((v_result = alg_hold((q_0 = alg_hold(alg_copy(alg_literal("0123456789ABCDEF"), alg_hold(alg_mod(v_left, alg_int(16))), alg_int(1))), alg_add(q_0, v_result)))));
                    alg_hold_top = rh_1704;
                    (void)((v_left = alg_hold(alg_div_int(v_left, alg_int(16)))));
                    alg_hold_top = rh_1704;
                }
            }
        }
        alg_hold_top = rh_1702;
        alg_root_top = rt_1701;
    }
    alg_hold_top = rh_1700;
    Value ret_21 = v_result;
    alg_root_top = rt_base;
    return ret_21;
    alg_hold_top = rh_1700;
    Value ret_22 = alg_nil();
    alg_root_top = rt_base;
    return ret_22;
}

static Value m_cemitter_escaped_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1705 = alg_hold_top;
    Value v_result = alg_nil();
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_1705;
    (void)((v_result = alg_hold(alg_buffer(alg_int(0)))));
    alg_hold_top = rh_1705;
    {
        int32_t rt_1706 = alg_root_top;
        int32_t rh_1707 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1707;
        {
            int32_t rh_1708 = alg_hold_top;
            for (; (alg_hold_top = rh_1708, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_text_length(v_name))))))); (alg_hold_top = rh_1708, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_1709 = alg_root_top;
                    int32_t rh_1710 = alg_hold_top;
                    Value v_c = alg_hold((q_1 = alg_hold(alg_str(v_name)), alg_subscript_get(q_1, v_i)));
                    (void)v_c;
                    alg_root(&v_c, 1);
                    alg_hold_top = rh_1710;
                    if (alg_truthy(alg_hold((or_slots[0] = alg_hold(alg_greater_equal(v_c, alg_char_value(97))), !alg_truthy(or_slots[0]) ? or_slots[0] : alg_hold(alg_less_equal(v_c, alg_char_value(122))))))) {
                        (void)(alg_hold((q_2 = alg_hold(v_result), alg_invoke(q_2, "Append", (Value[]){alg_hold(alg_str(v_c))}, 1))));
                    } else {
                        if (alg_truthy(alg_hold((or_slots[1] = alg_hold(alg_greater_equal(v_c, alg_char_value(48))), !alg_truthy(or_slots[1]) ? or_slots[1] : alg_hold(alg_less_equal(v_c, alg_char_value(57))))))) {
                            (void)(alg_hold((q_3 = alg_hold(v_result), alg_invoke(q_3, "Append", (Value[]){alg_hold(alg_str(v_c))}, 1))));
                        } else {
                            if (alg_truthy(alg_hold((or_slots[2] = alg_hold(alg_greater_equal(v_c, alg_char_value(65))), !alg_truthy(or_slots[2]) ? or_slots[2] : alg_hold(alg_less_equal(v_c, alg_char_value(90))))))) {
                                (void)(alg_hold((q_4 = alg_hold(v_result), alg_invoke(q_4, "Append", (Value[]){alg_hold(alg_char(alg_hold(alg_add(alg_hold(alg_ord(v_c)), alg_int(32)))))}, 1))));
                            } else {
                                if (alg_truthy(alg_hold(alg_equal(v_c, alg_char_value(63))))) {
                                    (void)(alg_hold(alg_invoke(v_result, "Append", (Value[]){alg_char_value(81)}, 1)));
                                } else {
                                    if (alg_truthy(alg_hold(alg_equal(v_c, alg_char_value(33))))) {
                                        (void)(alg_hold(alg_invoke(v_result, "Append", (Value[]){alg_char_value(69)}, 1)));
                                    } else {
                                        if (alg_truthy(alg_hold(alg_equal(v_c, alg_char_value(95))))) {
                                            (void)(alg_hold(alg_invoke(v_result, "Append", (Value[]){alg_char_value(86)}, 1)));
                                        } else {
                                            (void)(alg_hold((q_5 = alg_hold(v_result), alg_invoke(q_5, "Append", (Value[]){alg_hold(alg_add(alg_char_value(85), alg_hold(alg_invoke(v_this, "HexOf", (Value[]){alg_hold(alg_ord(v_c))}, 1))))}, 1))));
                                        }
                                    }
                                }
                            }
                        }
                    }
                    alg_hold_top = rh_1710;
                    alg_root_top = rt_1709;
                }
            }
        }
        alg_hold_top = rh_1707;
        alg_root_top = rt_1706;
    }
    alg_hold_top = rh_1705;
    Value ret_23 = alg_hold(alg_property(v_result, "Text"));
    alg_root_top = rt_base;
    return ret_23;
    alg_hold_top = rh_1705;
    Value ret_24 = alg_nil();
    alg_root_top = rt_base;
    return ret_24;
}

static Value m_cemitter_sanitize_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_text = alg_widen(args[0], "String");
    (void)v_text;
    alg_root(&v_text, 1);
    int32_t rh_1711 = alg_hold_top;
    Value v_result = alg_literal("");
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_1711;
    {
        int32_t rt_1712 = alg_root_top;
        int32_t rh_1713 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1713;
        {
            int32_t rh_1714 = alg_hold_top;
            for (; (alg_hold_top = rh_1714, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_text_length(v_text))))))); (alg_hold_top = rh_1714, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_1715 = alg_root_top;
                    int32_t rh_1716 = alg_hold_top;
                    Value v_c = alg_hold((q_1 = alg_hold(alg_str(v_text)), alg_subscript_get(q_1, v_i)));
                    (void)v_c;
                    alg_root(&v_c, 1);
                    alg_hold_top = rh_1716;
                    if (alg_truthy(alg_hold((or_slots[7] = alg_hold((or_slots[5] = (alg_hold((or_slots[3] = alg_hold(alg_greater_equal(v_c, alg_char_value(97))), !alg_truthy(or_slots[3]) ? or_slots[3] : alg_hold(alg_less_equal(v_c, alg_char_value(122)))))), alg_truthy(or_slots[5]) ? or_slots[5] : (alg_hold((or_slots[4] = alg_hold(alg_greater_equal(v_c, alg_char_value(65))), !alg_truthy(or_slots[4]) ? or_slots[4] : alg_hold(alg_less_equal(v_c, alg_char_value(90)))))))), alg_truthy(or_slots[7]) ? or_slots[7] : (alg_hold((or_slots[6] = alg_hold(alg_greater_equal(v_c, alg_char_value(48))), !alg_truthy(or_slots[6]) ? or_slots[6] : alg_hold(alg_less_equal(v_c, alg_char_value(57)))))))))) {
                        (void)((v_result = alg_hold((q_2 = alg_hold(v_result), alg_add(q_2, alg_hold(alg_str(v_c)))))));
                    } else {
                        (void)((v_result = alg_hold(alg_add(v_result, alg_char_value(95)))));
                    }
                    alg_hold_top = rh_1716;
                    alg_root_top = rt_1715;
                }
            }
        }
        alg_hold_top = rh_1713;
        alg_root_top = rt_1712;
    }
    alg_hold_top = rh_1711;
    Value ret_25 = v_result;
    alg_root_top = rt_base;
    return ret_25;
    alg_hold_top = rh_1711;
    Value ret_26 = alg_nil();
    alg_root_top = rt_base;
    return ret_26;
}

static Value m_cemitter_collectunits_5_list_string_list_list_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_privates = alg_widen(args[2], "List");
    (void)v_privates;
    alg_root(&v_privates, 1);
    Value v_units = alg_widen(args[3], "List");
    (void)v_units;
    alg_root(&v_units, 1);
    Value v_filename = alg_widen(args[4], "String");
    (void)v_filename;
    alg_root(&v_filename, 1);
    int32_t rh_1717 = alg_hold_top;
    Value v_own = alg_nil();
    (void)v_own;
    alg_root(&v_own, 1);
    alg_hold_top = rh_1717;
    Value v_imports = alg_nil();
    (void)v_imports;
    alg_root(&v_imports, 1);
    alg_hold_top = rh_1717;
    (void)((v_own = alg_hold(alg_list())));
    alg_hold_top = rh_1717;
    (void)((v_imports = alg_hold(alg_list())));
    alg_hold_top = rh_1717;
    {
        int32_t rt_1718 = alg_root_top;
        Value loop_27 = alg_iterable(v_statements);
        (void)loop_27;
        alg_root(&loop_27, 1);
        for (int32_t at_27 = 0; alg_iterable_more(loop_27, at_27); at_27++) {
            alg_safe_point();
            int32_t rt_1719 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_27, at_27);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_1720 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_thestmt, k_modulestmt))) {
                    {
                        int32_t rt_1721 = alg_root_top;
                        int32_t rh_1722 = alg_hold_top;
                        Value v_modulename = alg_hold(alg_invoke(v_this, "UnitNameOf", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "FileName"))))}, 1));
                        (void)v_modulename;
                        alg_root(&v_modulename, 1);
                        alg_hold_top = rh_1722;
                        (void)(alg_hold(alg_invoke(v_imports, "Add", (Value[]){v_modulename}, 1)));
                        alg_hold_top = rh_1722;
                        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))) {
                            (void)(alg_hold((q_0 = alg_hold(alg_property(v_thestmt, "Statements")), q_1 = alg_hold(v_modulename), q_2 = alg_hold(alg_property(v_thestmt, "PrivateNames")), q_3 = alg_hold(v_units), alg_invoke(v_this, "CollectUnits", (Value[]){q_0, q_1, q_2, q_3, alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "FileName"))))}, 5))));
                        }
                        alg_hold_top = rh_1722;
                        alg_root_top = rt_1721;
                    }
                }
                alg_hold_top = rh_1720;
                (void)(alg_hold(alg_invoke(v_own, "Add", (Value[]){v_thestmt}, 1)));
                alg_hold_top = rh_1720;
            }
            alg_root_top = rt_1719;
        }
        alg_root_top = rt_1718;
    }
    alg_hold_top = rh_1717;
    (void)(alg_hold((q_4 = alg_hold(v_units), alg_invoke(q_4, "Add", (Value[]){alg_hold(alg_new(k_emitunit, (Value[]){v_name, v_own, v_imports, v_privates, v_filename}, 5))}, 1))));
    alg_hold_top = rh_1717;
    Value ret_28 = alg_nil();
    alg_root_top = rt_base;
    return ret_28;
}

static Value m_cemitter_unitnameof_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_key = alg_widen(args[0], "String");
    (void)v_key;
    alg_root(&v_key, 1);
    int32_t rh_1723 = alg_hold_top;
    Value v_start = alg_nil();
    (void)v_start;
    alg_root(&v_start, 1);
    alg_hold_top = rh_1723;
    Value v_stem = alg_nil();
    (void)v_stem;
    alg_root(&v_stem, 1);
    alg_hold_top = rh_1723;
    (void)((v_start = alg_int(0)));
    alg_hold_top = rh_1723;
    {
        int32_t rt_1724 = alg_root_top;
        int32_t rh_1725 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1725;
        {
            int32_t rh_1726 = alg_hold_top;
            for (; (alg_hold_top = rh_1726, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_text_length(v_key))))))); (alg_hold_top = rh_1726, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_subscript_get(v_key, v_i)), alg_char_value(47))))) {
                    (void)((v_start = alg_hold(alg_add(v_i, alg_int(1)))));
                }
            }
        }
        alg_hold_top = rh_1725;
        alg_root_top = rt_1724;
    }
    alg_hold_top = rh_1723;
    (void)((v_stem = alg_hold((q_2 = alg_hold(v_key), q_3 = alg_hold(v_start), alg_copy(q_2, q_3, alg_hold((q_1 = alg_hold(alg_text_length(v_key)), alg_subtract(q_1, v_start))))))));
    alg_hold_top = rh_1723;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_text_length(v_stem)), alg_int(4))))) {
        if (alg_truthy(alg_hold(alg_equal(alg_hold((q_4 = alg_hold(v_stem), alg_copy(q_4, alg_hold(alg_subtract(alg_hold(alg_text_length(v_stem)), alg_int(4))), alg_int(4)))), alg_literal(".a24"))))) {
            (void)((v_stem = alg_hold((q_5 = alg_hold(v_stem), alg_copy(q_5, alg_int(0), alg_hold(alg_subtract(alg_hold(alg_text_length(v_stem)), alg_int(4))))))));
        }
    }
    alg_hold_top = rh_1723;
    Value ret_29 = alg_hold(alg_invoke(v_this, "Sanitize", (Value[]){v_stem}, 1));
    alg_root_top = rt_base;
    return ret_29;
    alg_hold_top = rh_1723;
    Value ret_30 = alg_nil();
    alg_root_top = rt_base;
    return ret_30;
}

static Value m_cemitter_variablename_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1727 = alg_hold_top;
    Value ret_31 = alg_hold(alg_invoke(v_this, "Mangle", (Value[]){alg_literal("v_"), v_name}, 2));
    alg_root_top = rt_base;
    return ret_31;
    alg_hold_top = rh_1727;
    Value ret_32 = alg_nil();
    alg_root_top = rt_base;
    return ret_32;
}

static Value m_cemitter_declaredflag_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1728 = alg_hold_top;
    Value ret_33 = alg_hold(alg_invoke(v_this, "Mangle", (Value[]){alg_literal("d_"), v_name}, 2));
    alg_root_top = rt_base;
    return ret_33;
    alg_hold_top = rh_1728;
    Value ret_34 = alg_nil();
    alg_root_top = rt_base;
    return ret_34;
}

static Value m_cemitter_functionname_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1729 = alg_hold_top;
    Value ret_35 = alg_hold(alg_invoke(v_this, "Mangle", (Value[]){alg_literal("f_"), v_name}, 2));
    alg_root_top = rt_base;
    return ret_35;
    alg_hold_top = rh_1729;
    Value ret_36 = alg_nil();
    alg_root_top = rt_base;
    return ret_36;
}

static Value m_cemitter_handlename_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1730 = alg_hold_top;
    Value ret_37 = alg_hold(alg_invoke(v_this, "Mangle", (Value[]){alg_literal("fn_"), v_name}, 2));
    alg_root_top = rt_base;
    return ret_37;
    alg_hold_top = rh_1730;
    Value ret_38 = alg_nil();
    alg_root_top = rt_base;
    return ret_38;
}

static Value m_cemitter_setname_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1731 = alg_hold_top;
    Value ret_39 = alg_hold(alg_invoke(v_this, "Mangle", (Value[]){alg_literal("o_"), v_name}, 2));
    alg_root_top = rt_base;
    return ret_39;
    alg_hold_top = rh_1731;
    Value ret_40 = alg_nil();
    alg_root_top = rt_base;
    return ret_40;
}

static Value m_cemitter_isoverloadset_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1732 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Overloaded"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_41 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_41;
    }
    alg_hold_top = rh_1732;
    {
        int32_t rt_1733 = alg_root_top;
        Value loop_42 = alg_iterable(alg_hold(alg_invoke(alg_property(v_this, "ImportedFrom"), "Keys", NULL, 0)));
        (void)loop_42;
        alg_root(&loop_42, 1);
        for (int32_t at_42 = 0; alg_iterable_more(loop_42, at_42); at_42++) {
            alg_safe_point();
            int32_t rt_1734 = alg_root_top;
            Value v_key = alg_iterable_at(loop_42, at_42);
            (void)v_key;
            alg_root(&v_key, 1);
            {
                int32_t rh_1735 = alg_hold_top;
                if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_key))}, 1)), alg_not_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))))))) {
                    continue;
                }
                alg_hold_top = rh_1735;
                Value ret_43 = alg_hold((q_1 = alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "ImportedFrom"), "Get", (Value[]){v_key}, 1)))), alg_invoke(v_this, "OverloadedElsewhere", (Value[]){q_1, v_name}, 2)));
                alg_root_top = rt_base;
                return ret_43;
                alg_hold_top = rh_1735;
            }
            alg_root_top = rt_1734;
        }
        alg_root_top = rt_1733;
    }
    alg_hold_top = rh_1732;
    Value ret_44 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_44;
    alg_hold_top = rh_1732;
    Value ret_45 = alg_nil();
    alg_root_top = rt_base;
    return ret_45;
}

static Value m_cemitter_subprogramvalue_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1736 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsOverloadSet", (Value[]){v_name}, 1)))) {
        Value ret_46 = alg_hold(alg_invoke(v_this, "SetName", (Value[]){v_name}, 1));
        alg_root_top = rt_base;
        return ret_46;
    }
    alg_hold_top = rh_1736;
    Value ret_47 = alg_hold(alg_invoke(v_this, "HandleName", (Value[]){v_name}, 1));
    alg_root_top = rt_base;
    return ret_47;
    alg_hold_top = rh_1736;
    Value ret_48 = alg_nil();
    alg_root_top = rt_base;
    return ret_48;
}

static Value m_cemitter_functionsymbol_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1737 = alg_hold_top;
    Value v_symbol = alg_nil();
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    alg_hold_top = rh_1737;
    Value v_name = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))));
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_1737;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Overloaded"), "Contains", (Value[]){v_name}, 1)))))) {
        (void)((v_symbol = alg_hold(alg_invoke(v_this, "FunctionName", (Value[]){v_name}, 1))));
    } else {
        {
            int32_t rt_1738 = alg_root_top;
            int32_t rh_1739 = alg_hold_top;
            (void)((v_symbol = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_invoke(v_this, "FunctionName", (Value[]){v_name}, 1)), alg_char_value(95))), alg_add(q_0, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length")))))))));
            alg_hold_top = rh_1739;
            Value v_types = alg_hold(alg_invoke(v_this, "DeclaredTypes", (Value[]){v_thestmt}, 1));
            (void)v_types;
            alg_root(&v_types, 1);
            alg_hold_top = rh_1739;
            {
                int32_t rt_1740 = alg_root_top;
                Value loop_49 = alg_iterable(v_types);
                (void)loop_49;
                alg_root(&loop_49, 1);
                for (int32_t at_49 = 0; alg_iterable_more(loop_49, at_49); at_49++) {
                    alg_safe_point();
                    int32_t rt_1741 = alg_root_top;
                    Value v_thetype = alg_iterable_at(loop_49, at_49);
                    (void)v_thetype;
                    alg_root(&v_thetype, 1);
                    if (alg_truthy(alg_hold(alg_not_equal(v_thetype, alg_literal("Any"))))) {
                        (void)((v_symbol = alg_hold((q_1 = alg_hold(alg_add(v_symbol, alg_char_value(95))), alg_add(q_1, alg_hold(alg_invoke(v_this, "Escaped", (Value[]){alg_hold(alg_str(v_thetype))}, 1)))))));
                    }
                    alg_root_top = rt_1741;
                }
                alg_root_top = rt_1740;
            }
            alg_hold_top = rh_1739;
            alg_root_top = rt_1738;
        }
    }
    alg_hold_top = rh_1737;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "NestedIn"), alg_literal(""))))) {
        (void)((v_symbol = alg_hold((q_2 = alg_hold(alg_add(v_symbol, alg_literal("_in_"))), alg_add(q_2, alg_property(v_this, "NestedIn"))))));
    }
    alg_hold_top = rh_1737;
    Value ret_50 = v_symbol;
    alg_root_top = rt_base;
    return ret_50;
    alg_hold_top = rh_1737;
    Value ret_51 = alg_nil();
    alg_root_top = rt_base;
    return ret_51;
}

static Value m_cemitter_prototype_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1742 = alg_hold_top;
    Value v_lead = alg_nil();
    (void)v_lead;
    alg_root(&v_lead, 1);
    alg_hold_top = rh_1742;
    (void)((v_lead = alg_literal("static Value ")));
    alg_hold_top = rh_1742;
    if (alg_truthy(alg_hold((or_slots[8] = alg_hold(alg_equal(alg_property(v_this, "NestedIn"), alg_literal(""))), !alg_truthy(or_slots[8]) ? or_slots[8] : alg_hold(alg_invoke(v_this, "Exported", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)))))) {
        (void)((v_lead = alg_literal("Value ")));
    }
    alg_hold_top = rh_1742;
    Value ret_52 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(v_lead), alg_add(q_0, alg_hold(alg_invoke(v_this, "FunctionSymbol", (Value[]){v_thestmt}, 1))))), alg_literal("(Value *cells, Value *args, int32_t count)")));
    alg_root_top = rt_base;
    return ret_52;
    alg_hold_top = rh_1742;
    Value ret_53 = alg_nil();
    alg_root_top = rt_base;
    return ret_53;
}

static Value m_cemitter_runswhentesting_1_stmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "Stmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1743 = alg_hold_top;
    Value ret_54 = alg_hold((or_slots[15] = alg_hold((or_slots[14] = alg_hold((or_slots[13] = alg_hold((or_slots[12] = alg_hold((or_slots[11] = alg_hold((or_slots[10] = alg_hold((or_slots[9] = alg_is_class(v_thestmt, k_functionstmt), alg_truthy(or_slots[9]) ? or_slots[9] : alg_is_class(v_thestmt, k_classstmt))), alg_truthy(or_slots[10]) ? or_slots[10] : alg_is_class(v_thestmt, k_objectstmt))), alg_truthy(or_slots[11]) ? or_slots[11] : alg_is_class(v_thestmt, k_enumstmt))), alg_truthy(or_slots[12]) ? or_slots[12] : alg_is_class(v_thestmt, k_vargroupstmt))), alg_truthy(or_slots[13]) ? or_slots[13] : alg_is_class(v_thestmt, k_varstmt))), alg_truthy(or_slots[14]) ? or_slots[14] : alg_is_class(v_thestmt, k_subrangestmt))), alg_truthy(or_slots[15]) ? or_slots[15] : alg_is_class(v_thestmt, k_modulestmt)));
    alg_root_top = rt_base;
    return ret_54;
    alg_hold_top = rh_1743;
    Value ret_55 = alg_nil();
    alg_root_top = rt_base;
    return ret_55;
}

static Value m_cemitter_exported_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1744 = alg_hold_top;
    if (alg_truthy(alg_property(v_this, "RootUnit"))) {
        Value ret_56 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_56;
    }
    alg_hold_top = rh_1744;
    Value ret_57 = alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "PrivateNames"), "Contains", (Value[]){v_name}, 1))));
    alg_root_top = rt_base;
    return ret_57;
    alg_hold_top = rh_1744;
    Value ret_58 = alg_nil();
    alg_root_top = rt_base;
    return ret_58;
}

static Value m_cemitter_declarevalue_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_symbol = alg_widen(args[0], "String");
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1745 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "DeclareValue", (Value[]){v_symbol, v_name, alg_bool(false)}, 3)));
    alg_hold_top = rh_1745;
    Value ret_59 = alg_nil();
    alg_root_top = rt_base;
    return ret_59;
}

static Value m_cemitter_declarevalue_3_string_string_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_symbol = alg_widen(args[0], "String");
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_percarrier = alg_widen(args[2], "Boolean");
    (void)v_percarrier;
    alg_root(&v_percarrier, 1);
    int32_t rh_1746 = alg_hold_top;
    Value v_qualifier = alg_nil();
    (void)v_qualifier;
    alg_root(&v_qualifier, 1);
    alg_hold_top = rh_1746;
    if (alg_truthy(v_percarrier)) {
        {
            int32_t rh_1747 = alg_hold_top;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "CarrierSymbols"), "Add", (Value[]){v_symbol}, 1)));
            alg_hold_top = rh_1747;
        }
    } else {
        {
            int32_t rh_1748 = alg_hold_top;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "RootSymbols"), "Add", (Value[]){v_symbol}, 1)));
            alg_hold_top = rh_1748;
        }
    }
    alg_hold_top = rh_1746;
    (void)((v_qualifier = alg_literal("")));
    alg_hold_top = rh_1746;
    if (alg_truthy(v_percarrier)) {
        (void)((v_qualifier = alg_literal("ALG_PER_CARRIER ")));
    }
    alg_hold_top = rh_1746;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Exported", (Value[]){v_name}, 1)))) {
        {
            int32_t rh_1749 = alg_hold_top;
            (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Declarations")), alg_invoke(q_1, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(v_qualifier, alg_literal("Value "))), alg_add(q_0, v_symbol))), alg_char_value(59))), alg_char_value(10)))}, 1))));
            alg_hold_top = rh_1749;
            (void)(alg_set_property(v_this, "Header", alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_property(v_this, "Header"), alg_literal("extern "))), alg_add(q_2, v_qualifier))), alg_literal("Value "))), alg_add(q_3, v_symbol))), alg_char_value(59))), alg_char_value(10)))));
            alg_hold_top = rh_1749;
        }
    } else {
        (void)(alg_hold((q_5 = alg_hold(alg_property(v_this, "Declarations")), alg_invoke(q_5, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("static "), v_qualifier)), alg_literal("Value "))), alg_add(q_4, v_symbol))), alg_char_value(59))), alg_char_value(10)))}, 1))));
    }
    alg_hold_top = rh_1746;
    Value ret_60 = alg_nil();
    alg_root_top = rt_base;
    return ret_60;
}

static Value m_cemitter_declarevariable_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_symbol = alg_widen(args[0], "String");
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1750 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "DeclareVariable", (Value[]){v_symbol, v_name, alg_bool(false)}, 3)));
    alg_hold_top = rh_1750;
    Value ret_61 = alg_nil();
    alg_root_top = rt_base;
    return ret_61;
}

static Value m_cemitter_declarevariable_3_string_string_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_symbol = alg_widen(args[0], "String");
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_percarrier = alg_widen(args[2], "Boolean");
    (void)v_percarrier;
    alg_root(&v_percarrier, 1);
    int32_t rh_1751 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "DeclareValue", (Value[]){v_symbol, v_name, v_percarrier}, 3)));
    alg_hold_top = rh_1751;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Exported", (Value[]){v_name}, 1)))) {
        {
            int32_t rh_1752 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Declarations")), alg_invoke(q_0, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("bool "), alg_hold(alg_invoke(v_this, "DeclaredFlag", (Value[]){v_name}, 1)))), alg_char_value(59))), alg_char_value(10)))}, 1))));
            alg_hold_top = rh_1752;
            (void)(alg_set_property(v_this, "Header", alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_property(v_this, "Header"), alg_literal("extern bool "))), alg_add(q_1, alg_hold(alg_invoke(v_this, "DeclaredFlag", (Value[]){v_name}, 1))))), alg_char_value(59))), alg_char_value(10)))));
            alg_hold_top = rh_1752;
        }
    } else {
        (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Declarations")), alg_invoke(q_2, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("static bool "), alg_hold(alg_invoke(v_this, "DeclaredFlag", (Value[]){v_name}, 1)))), alg_char_value(59))), alg_char_value(10)))}, 1))));
    }
    alg_hold_top = rh_1751;
    Value ret_62 = alg_nil();
    alg_root_top = rt_base;
    return ret_62;
}

static Value m_cemitter_istest_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1753 = alg_hold_top;
    Value ret_63 = alg_hold(alg_not_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Literal")), alg_nil()));
    alg_root_top = rt_base;
    return ret_63;
    alg_hold_top = rh_1753;
    Value ret_64 = alg_nil();
    alg_root_top = rt_base;
    return ret_64;
}

static Value m_cemitter_collectfunctions_2_list_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    Value v_toplevel = alg_widen(args[1], "Boolean");
    (void)v_toplevel;
    alg_root(&v_toplevel, 1);
    int32_t rh_1754 = alg_hold_top;
    {
        int32_t rt_1755 = alg_root_top;
        Value loop_65 = alg_iterable(v_statements);
        (void)loop_65;
        alg_root(&loop_65, 1);
        for (int32_t at_65 = 0; alg_iterable_more(loop_65, at_65); at_65++) {
            alg_safe_point();
            int32_t rt_1756 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_65, at_65);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_1757 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_thestmt, k_functionstmt))) {
                    {
                        int32_t rh_1758 = alg_hold_top;
                        if (alg_truthy(alg_hold((or_slots[16] = v_toplevel, !alg_truthy(or_slots[16]) ? or_slots[16] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsTest", (Value[]){v_thestmt}, 1)))))))) {
                            {
                                int32_t rh_1759 = alg_hold_top;
                                (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Declared")), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                                alg_hold_top = rh_1759;
                                (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "CollectingInto")), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                                alg_hold_top = rh_1759;
                                (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Canonical")), q_3 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1)), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 2))));
                                alg_hold_top = rh_1759;
                            }
                        }
                        alg_hold_top = rh_1758;
                        (void)(alg_hold(alg_invoke(v_this, "CollectFunctions", (Value[]){alg_hold(alg_property(v_thestmt, "Body")), alg_bool(false)}, 2)));
                        alg_hold_top = rh_1758;
                    }
                }
                alg_hold_top = rh_1757;
                if (alg_truthy(alg_is_class(v_thestmt, k_classstmt))) {
                    {
                        int32_t rh_1760 = alg_hold_top;
                        (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "Classes")), q_5 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1)), alg_invoke(q_4, "Put", (Value[]){q_5, v_thestmt}, 2))));
                        alg_hold_top = rh_1760;
                        (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Canonical")), q_7 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1)), alg_invoke(q_6, "Put", (Value[]){q_7, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 2))));
                        alg_hold_top = rh_1760;
                    }
                }
                alg_hold_top = rh_1757;
                if (alg_truthy(alg_is_class(v_thestmt, k_objectstmt))) {
                    {
                        int32_t rh_1761 = alg_hold_top;
                        (void)(alg_hold((q_8 = alg_hold(alg_property(v_this, "Objects")), alg_invoke(q_8, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1))}, 1))));
                        alg_hold_top = rh_1761;
                        (void)(alg_hold((q_9 = alg_hold(alg_property(v_this, "Canonical")), q_10 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1)), alg_invoke(q_9, "Put", (Value[]){q_10, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 2))));
                        alg_hold_top = rh_1761;
                    }
                }
                alg_hold_top = rh_1757;
                if (alg_truthy(alg_is_class(v_thestmt, k_enumstmt))) {
                    {
                        int32_t rh_1762 = alg_hold_top;
                        (void)(alg_hold((q_11 = alg_hold(alg_property(v_this, "EnumTypes")), alg_invoke(q_11, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                        alg_hold_top = rh_1762;
                        (void)(alg_hold((q_12 = alg_hold(alg_property(v_this, "Canonical")), q_13 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1)), alg_invoke(q_12, "Put", (Value[]){q_13, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 2))));
                        alg_hold_top = rh_1762;
                        {
                            int32_t rt_1763 = alg_root_top;
                            Value loop_66 = alg_iterable(alg_hold(alg_property(v_thestmt, "Members")));
                            (void)loop_66;
                            alg_root(&loop_66, 1);
                            for (int32_t at_66 = 0; alg_iterable_more(loop_66, at_66); at_66++) {
                                alg_safe_point();
                                int32_t rt_1764 = alg_root_top;
                                Value v_themember = alg_iterable_at(loop_66, at_66);
                                (void)v_themember;
                                alg_root(&v_themember, 1);
                                {
                                    int32_t rt_1765 = alg_root_top;
                                    int32_t rh_1766 = alg_hold_top;
                                    Value v_member = alg_hold(alg_str(alg_hold(alg_property(v_themember, "Lexeme"))));
                                    (void)v_member;
                                    alg_root(&v_member, 1);
                                    alg_hold_top = rh_1766;
                                    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "EnumMembers"), "Contains", (Value[]){v_member}, 1)))) {
                                        if (alg_truthy(alg_hold((q_14 = alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "EnumMembers"), "Get", (Value[]){v_member}, 1)))), alg_not_equal(q_14, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))))))) {
                                            (void)(alg_hold((q_15 = alg_hold(v_member), q_16 = alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "EnumMembers"), "Get", (Value[]){v_member}, 1)))), alg_invoke(v_this, "MarkAmbiguousMember", (Value[]){q_15, q_16, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 3))));
                                        }
                                    }
                                    alg_hold_top = rh_1766;
                                    (void)(alg_hold((q_17 = alg_hold(alg_property(v_this, "EnumMembers")), q_18 = alg_hold(v_member), alg_invoke(q_17, "Put", (Value[]){q_18, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 2))));
                                    alg_hold_top = rh_1766;
                                    (void)(alg_hold((q_19 = alg_hold(alg_property(v_this, "Canonical")), q_20 = alg_hold(f_foldcase(NULL, (Value[]){v_member}, 1)), alg_invoke(q_19, "Put", (Value[]){q_20, v_member}, 2))));
                                    alg_hold_top = rh_1766;
                                    alg_root_top = rt_1765;
                                }
                                alg_root_top = rt_1764;
                            }
                            alg_root_top = rt_1763;
                        }
                        alg_hold_top = rh_1762;
                    }
                }
                alg_hold_top = rh_1757;
                if (alg_truthy(alg_is_class(v_thestmt, k_blockstmt))) {
                    (void)(alg_hold((q_21 = alg_hold(alg_property(v_thestmt, "Statements")), alg_invoke(v_this, "CollectFunctions", (Value[]){q_21, v_toplevel}, 2))));
                }
                alg_hold_top = rh_1757;
            }
            alg_root_top = rt_1756;
        }
        alg_root_top = rt_1755;
    }
    alg_hold_top = rh_1754;
    Value ret_67 = alg_nil();
    alg_root_top = rt_base;
    return ret_67;
}

static Value m_cemitter_collectglobals_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_1767 = alg_hold_top;
    {
        int32_t rt_1768 = alg_root_top;
        Value loop_68 = alg_iterable(v_statements);
        (void)loop_68;
        alg_root(&loop_68, 1);
        for (int32_t at_68 = 0; alg_iterable_more(loop_68, at_68); at_68++) {
            alg_safe_point();
            int32_t rt_1769 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_68, at_68);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_1770 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_thestmt, k_varstmt))) {
                    {
                        int32_t rh_1771 = alg_hold_top;
                        (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Globals")), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                        alg_hold_top = rh_1771;
                        (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "CollectingInto")), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                        alg_hold_top = rh_1771;
                        (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Canonical")), q_3 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))}, 1)), alg_invoke(q_2, "Put", (Value[]){q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 2))));
                        alg_hold_top = rh_1771;
                    }
                }
                alg_hold_top = rh_1770;
                if (alg_truthy(alg_is_class(v_thestmt, k_vargroupstmt))) {
                    {
                        int32_t rt_1772 = alg_root_top;
                        Value loop_69 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                        (void)loop_69;
                        alg_root(&loop_69, 1);
                        for (int32_t at_69 = 0; alg_iterable_more(loop_69, at_69); at_69++) {
                            alg_safe_point();
                            int32_t rt_1773 = alg_root_top;
                            Value v_thename = alg_iterable_at(loop_69, at_69);
                            (void)v_thename;
                            alg_root(&v_thename, 1);
                            {
                                int32_t rh_1774 = alg_hold_top;
                                (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "Globals")), alg_invoke(q_4, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme"))))}, 1))));
                                alg_hold_top = rh_1774;
                                (void)(alg_hold((q_5 = alg_hold(alg_property(v_this, "CollectingInto")), alg_invoke(q_5, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme"))))}, 1))));
                                alg_hold_top = rh_1774;
                                (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Canonical")), q_7 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_thename, "Lexeme"))}, 1)), alg_invoke(q_6, "Put", (Value[]){q_7, alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme"))))}, 2))));
                                alg_hold_top = rh_1774;
                            }
                            alg_root_top = rt_1773;
                        }
                        alg_root_top = rt_1772;
                    }
                }
                alg_hold_top = rh_1770;
                if (alg_truthy(alg_hold((or_slots[17] = alg_is_class(v_thestmt, k_functionstmt), !alg_truthy(or_slots[17]) ? or_slots[17] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsTest", (Value[]){v_thestmt}, 1)))))))) {
                    {
                        int32_t rh_1775 = alg_hold_top;
                        if (alg_truthy(alg_hold((or_slots[19] = alg_hold((or_slots[18] = alg_hold((q_8 = alg_hold(alg_property(v_this, "TopLevel")), alg_invoke(q_8, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))), alg_truthy(or_slots[18]) ? or_slots[18] : alg_hold(alg_invoke(v_this, "Variadic", (Value[]){v_thestmt}, 1)))), alg_truthy(or_slots[19]) ? or_slots[19] : alg_hold(alg_greater(alg_hold(alg_property(alg_hold(alg_invoke(v_this, "BuiltinCounts", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)), "Length")), alg_int(0))))))) {
                            (void)(alg_hold((q_9 = alg_hold(alg_property(v_this, "Overloaded")), alg_invoke(q_9, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                        }
                        alg_hold_top = rh_1775;
                        (void)(alg_hold((q_10 = alg_hold(alg_property(v_this, "TopLevel")), alg_invoke(q_10, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                        alg_hold_top = rh_1775;
                    }
                }
                alg_hold_top = rh_1770;
            }
            alg_root_top = rt_1769;
        }
        alg_root_top = rt_1768;
    }
    alg_hold_top = rh_1767;
    Value ret_70 = alg_nil();
    alg_root_top = rt_base;
    return ret_70;
}

static Value m_cemitter_compilingfile_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1776 = alg_hold_top;
    (void)(alg_set_property(v_this, "SourceFile", v_name));
    alg_hold_top = rh_1776;
    Value ret_71 = alg_nil();
    alg_root_top = rt_base;
    return ret_71;
}

static Value m_cemitter_withtests_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1777 = alg_hold_top;
    (void)(alg_set_property(v_this, "EmitTests", alg_bool(true)));
    alg_hold_top = rh_1777;
    Value ret_72 = alg_nil();
    alg_root_top = rt_base;
    return ret_72;
}

static Value m_cemitter_emit_2_list_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30, q_31, q_32, q_33, q_34, q_35, q_36, q_37, q_38, q_39, q_40, q_41, q_42, q_43, q_44, q_45, q_46, q_47, q_48, q_49, q_50, q_51, q_52, q_53, q_54, q_55, q_56, q_57, q_58, q_59, q_60, q_61, q_62, q_63, q_64, q_65, q_66, q_67, q_68, q_69, q_70, q_71, q_72, q_73, q_74, q_75, q_76, q_77, q_78, q_79, q_80, q_81, q_82, q_83, q_84, q_85, q_86, q_87, q_88, q_89, q_90, q_91, q_92, q_93, q_94, q_95, q_96, q_97, q_98, q_99, q_100, q_101, q_102, q_103, q_104, q_105, q_106, q_107, q_108, q_109, q_110, q_111, q_112, q_113, q_114, q_115, q_116, q_117, q_118;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    Value v_stem = alg_widen(args[1], "String");
    (void)v_stem;
    alg_root(&v_stem, 1);
    int32_t rh_1778 = alg_hold_top;
    Value v_units = alg_nil();
    (void)v_units;
    alg_root(&v_units, 1);
    alg_hold_top = rh_1778;
    Value v_files = alg_nil();
    (void)v_files;
    alg_root(&v_files, 1);
    alg_hold_top = rh_1778;
    Value v_mainbodytext = alg_nil();
    (void)v_mainbodytext;
    alg_root(&v_mainbodytext, 1);
    alg_hold_top = rh_1778;
    (void)((v_units = alg_hold(alg_list())));
    alg_hold_top = rh_1778;
    (void)((v_files = alg_hold(alg_map())));
    alg_hold_top = rh_1778;
    (void)((v_mainbodytext = alg_literal("")));
    alg_hold_top = rh_1778;
    (void)(alg_hold((q_0 = alg_hold(v_statements), q_1 = alg_hold(v_stem), q_2 = alg_hold(alg_list()), q_3 = alg_hold(v_units), alg_invoke(v_this, "CollectUnits", (Value[]){q_0, q_1, q_2, q_3, alg_property(v_this, "SourceFile")}, 5))));
    alg_hold_top = rh_1778;
    Value v_seen = alg_hold(alg_set());
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_1778;
    {
        int32_t rt_1779 = alg_root_top;
        Value loop_73 = alg_iterable(v_units);
        (void)loop_73;
        alg_root(&loop_73, 1);
        for (int32_t at_73 = 0; alg_iterable_more(loop_73, at_73); at_73++) {
            alg_safe_point();
            int32_t rt_1780 = alg_root_top;
            Value v_theunit = alg_iterable_at(loop_73, at_73);
            (void)v_theunit;
            alg_root(&v_theunit, 1);
            {
                int32_t rh_1781 = alg_hold_top;
                if (alg_truthy(alg_hold((q_4 = alg_hold(v_seen), alg_invoke(q_4, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_theunit, "Name"))))}, 1))))) {
                    (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("Two modules named '"), alg_hold(alg_str(alg_hold(alg_property(v_theunit, "Name")))))), alg_char_value(39)))}, 1)));
                }
                alg_hold_top = rh_1781;
                (void)(alg_hold((q_5 = alg_hold(v_seen), alg_invoke(q_5, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_theunit, "Name"))))}, 1))));
                alg_hold_top = rh_1781;
            }
            alg_root_top = rt_1780;
        }
        alg_root_top = rt_1779;
    }
    alg_hold_top = rh_1778;
    {
        int32_t rt_1782 = alg_root_top;
        Value loop_74 = alg_iterable(v_units);
        (void)loop_74;
        alg_root(&loop_74, 1);
        for (int32_t at_74 = 0; alg_iterable_more(loop_74, at_74); at_74++) {
            alg_safe_point();
            int32_t rt_1783 = alg_root_top;
            Value v_theunit = alg_iterable_at(loop_74, at_74);
            (void)v_theunit;
            alg_root(&v_theunit, 1);
            {
                int32_t rh_1784 = alg_hold_top;
                (void)(alg_set_property(v_this, "CollectingInto", alg_hold(alg_set())));
                alg_hold_top = rh_1784;
                (void)(alg_hold(alg_invoke(v_this, "CollectFunctions", (Value[]){alg_hold(alg_property(v_theunit, "Statements")), alg_bool(true)}, 2)));
                alg_hold_top = rh_1784;
                (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "DeclaredIn")), q_7 = alg_hold(alg_str(alg_hold(alg_property(v_theunit, "Name")))), alg_invoke(q_6, "Put", (Value[]){q_7, alg_property(v_this, "CollectingInto")}, 2))));
                alg_hold_top = rh_1784;
            }
            alg_root_top = rt_1783;
        }
        alg_root_top = rt_1782;
    }
    alg_hold_top = rh_1778;
    {
        int32_t rt_1785 = alg_root_top;
        Value loop_75 = alg_iterable(v_units);
        (void)loop_75;
        alg_root(&loop_75, 1);
        for (int32_t at_75 = 0; alg_iterable_more(loop_75, at_75); at_75++) {
            alg_safe_point();
            int32_t rt_1786 = alg_root_top;
            Value v_theunit = alg_iterable_at(loop_75, at_75);
            (void)v_theunit;
            alg_root(&v_theunit, 1);
            {
                int32_t rt_1787 = alg_root_top;
                int32_t rh_1788 = alg_hold_top;
                Value v_mine = alg_hold(alg_set());
                (void)v_mine;
                alg_root(&v_mine, 1);
                alg_hold_top = rh_1788;
                Value v_mineobjects = alg_hold(alg_set());
                (void)v_mineobjects;
                alg_root(&v_mineobjects, 1);
                alg_hold_top = rh_1788;
                Value v_classnames = alg_hold(alg_list());
                (void)v_classnames;
                alg_root(&v_classnames, 1);
                alg_hold_top = rh_1788;
                Value v_objectnames = alg_hold(alg_list());
                (void)v_objectnames;
                alg_root(&v_objectnames, 1);
                alg_hold_top = rh_1788;
                (void)(alg_hold((q_8 = alg_hold(alg_property(v_theunit, "Statements")), q_9 = alg_hold(v_classnames), alg_invoke(v_this, "CollectDeclaredTypes", (Value[]){q_8, q_9, v_objectnames}, 3))));
                alg_hold_top = rh_1788;
                {
                    int32_t rt_1789 = alg_root_top;
                    Value loop_76 = alg_iterable(v_objectnames);
                    (void)loop_76;
                    alg_root(&loop_76, 1);
                    for (int32_t at_76 = 0; alg_iterable_more(loop_76, at_76); at_76++) {
                        alg_safe_point();
                        int32_t rt_1790 = alg_root_top;
                        Value v_named = alg_iterable_at(loop_76, at_76);
                        (void)v_named;
                        alg_root(&v_named, 1);
                        (void)(alg_hold((q_10 = alg_hold(v_mineobjects), alg_invoke(q_10, "Add", (Value[]){alg_hold(alg_str(v_named))}, 1))));
                        alg_root_top = rt_1790;
                    }
                    alg_root_top = rt_1789;
                }
                alg_hold_top = rh_1788;
                (void)(alg_hold((q_11 = alg_hold(alg_property(v_this, "ObjectsIn")), q_12 = alg_hold(alg_str(alg_hold(alg_property(v_theunit, "Name")))), alg_invoke(q_11, "Put", (Value[]){q_12, v_mineobjects}, 2))));
                alg_hold_top = rh_1788;
                {
                    int32_t rt_1791 = alg_root_top;
                    Value loop_77 = alg_iterable(v_classnames);
                    (void)loop_77;
                    alg_root(&loop_77, 1);
                    for (int32_t at_77 = 0; alg_iterable_more(loop_77, at_77); at_77++) {
                        alg_safe_point();
                        int32_t rt_1792 = alg_root_top;
                        Value v_named = alg_iterable_at(loop_77, at_77);
                        (void)v_named;
                        alg_root(&v_named, 1);
                        {
                            int32_t rt_1793 = alg_root_top;
                            int32_t rh_1794 = alg_hold_top;
                            Value v_spelt = alg_hold(alg_str(v_named));
                            (void)v_spelt;
                            alg_root(&v_spelt, 1);
                            alg_hold_top = rh_1794;
                            Value v_key = alg_hold(f_foldcase(NULL, (Value[]){v_spelt}, 1));
                            (void)v_key;
                            alg_root(&v_key, 1);
                            alg_hold_top = rh_1794;
                            (void)(alg_hold(alg_invoke(v_mine, "Add", (Value[]){v_spelt}, 1)));
                            alg_hold_top = rh_1794;
                            if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "ClassCounts"), "Contains", (Value[]){v_key}, 1)))) {
                                (void)(alg_hold((q_13 = alg_hold(alg_property(v_this, "ClassCounts")), q_14 = alg_hold(v_key), alg_invoke(q_13, "Put", (Value[]){q_14, alg_hold(alg_add((alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "ClassCounts"), "Get", (Value[]){v_key}, 1), ALG_KIND_INTEGER, "Integer"))), alg_int(1)))}, 2))));
                            } else {
                                (void)(alg_hold(alg_invoke(alg_property(v_this, "ClassCounts"), "Put", (Value[]){v_key, alg_int(1)}, 2)));
                            }
                            alg_hold_top = rh_1794;
                            alg_root_top = rt_1793;
                        }
                        alg_root_top = rt_1792;
                    }
                    alg_root_top = rt_1791;
                }
                alg_hold_top = rh_1788;
                (void)(alg_hold((q_15 = alg_hold(alg_property(v_this, "ClassesIn")), q_16 = alg_hold(alg_str(alg_hold(alg_property(v_theunit, "Name")))), alg_invoke(q_15, "Put", (Value[]){q_16, v_mine}, 2))));
                alg_hold_top = rh_1788;
                alg_root_top = rt_1787;
            }
            alg_root_top = rt_1786;
        }
        alg_root_top = rt_1785;
    }
    alg_hold_top = rh_1778;
    {
        int32_t rt_1795 = alg_root_top;
        Value loop_78 = alg_iterable(v_units);
        (void)loop_78;
        alg_root(&loop_78, 1);
        for (int32_t at_78 = 0; alg_iterable_more(loop_78, at_78); at_78++) {
            alg_safe_point();
            int32_t rt_1796 = alg_root_top;
            Value v_theunit = alg_iterable_at(loop_78, at_78);
            (void)v_theunit;
            alg_root(&v_theunit, 1);
            {
                int32_t rh_1797 = alg_hold_top;
                (void)(alg_set_property(v_this, "TopLevel", alg_hold(alg_set())));
                alg_hold_top = rh_1797;
                (void)(alg_set_property(v_this, "Overloaded", alg_hold(alg_set())));
                alg_hold_top = rh_1797;
                (void)(alg_set_property(v_this, "CollectingInto", alg_hold(alg_set())));
                alg_hold_top = rh_1797;
                (void)(alg_hold(alg_invoke(v_this, "CollectGlobals", (Value[]){alg_hold(alg_property(v_theunit, "Statements"))}, 1)));
                alg_hold_top = rh_1797;
                (void)(alg_hold((q_17 = alg_hold(alg_property(v_this, "GlobalsIn")), q_18 = alg_hold(alg_str(alg_hold(alg_property(v_theunit, "Name")))), alg_invoke(q_17, "Put", (Value[]){q_18, alg_property(v_this, "CollectingInto")}, 2))));
                alg_hold_top = rh_1797;
                (void)(alg_hold((q_19 = alg_hold(alg_property(v_this, "OverloadsIn")), q_20 = alg_hold(alg_str(alg_hold(alg_property(v_theunit, "Name")))), alg_invoke(q_19, "Put", (Value[]){q_20, alg_property(v_this, "Overloaded")}, 2))));
                alg_hold_top = rh_1797;
            }
            alg_root_top = rt_1796;
        }
        alg_root_top = rt_1795;
    }
    alg_hold_top = rh_1778;
    (void)(alg_set_property(v_this, "CollectingInto", alg_hold(alg_set())));
    alg_hold_top = rh_1778;
    {
        int32_t rt_1798 = alg_root_top;
        Value loop_79 = alg_iterable(v_units);
        (void)loop_79;
        alg_root(&loop_79, 1);
        for (int32_t at_79 = 0; alg_iterable_more(loop_79, at_79); at_79++) {
            alg_safe_point();
            int32_t rt_1799 = alg_root_top;
            Value v_theunit = alg_iterable_at(loop_79, at_79);
            (void)v_theunit;
            alg_root(&v_theunit, 1);
            {
                int32_t rt_1800 = alg_root_top;
                int32_t rh_1801 = alg_hold_top;
                Value v_exported = alg_hold(alg_set());
                (void)v_exported;
                alg_root(&v_exported, 1);
                alg_hold_top = rh_1801;
                Value v_own = alg_hold(alg_property(v_theunit, "Statements"));
                (void)v_own;
                alg_root(&v_own, 1);
                alg_hold_top = rh_1801;
                {
                    int32_t rt_1802 = alg_root_top;
                    int32_t rh_1803 = alg_hold_top;
                    Value v_i = alg_int(0);
                    (void)v_i;
                    alg_root(&v_i, 1);
                    alg_hold_top = rh_1803;
                    {
                        int32_t rh_1804 = alg_hold_top;
                        for (; (alg_hold_top = rh_1804, alg_truthy(alg_hold((q_21 = alg_hold(v_i), alg_less(q_21, alg_hold(alg_property(v_own, "Length"))))))); (alg_hold_top = rh_1804, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                            alg_safe_point();
                            {
                                int32_t rt_1805 = alg_root_top;
                                int32_t rh_1806 = alg_hold_top;
                                Value v_thestmt = alg_hold(alg_subscript_get(v_own, v_i));
                                (void)v_thestmt;
                                alg_root(&v_thestmt, 1);
                                alg_hold_top = rh_1806;
                                if (alg_truthy(alg_hold((or_slots[20] = alg_is_class(v_thestmt, k_functionstmt), !alg_truthy(or_slots[20]) ? or_slots[20] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsTest", (Value[]){v_thestmt}, 1)))))))) {
                                    (void)(alg_hold((q_22 = alg_hold(v_exported), alg_invoke(q_22, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                                }
                                alg_hold_top = rh_1806;
                                if (alg_truthy(alg_is_class(v_thestmt, k_classstmt))) {
                                    (void)(alg_hold((q_23 = alg_hold(v_exported), alg_invoke(q_23, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                                }
                                alg_hold_top = rh_1806;
                                if (alg_truthy(alg_is_class(v_thestmt, k_objectstmt))) {
                                    (void)(alg_hold((q_24 = alg_hold(v_exported), alg_invoke(q_24, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                                }
                                alg_hold_top = rh_1806;
                                if (alg_truthy(alg_is_class(v_thestmt, k_varstmt))) {
                                    (void)(alg_hold((q_25 = alg_hold(v_exported), alg_invoke(q_25, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                                }
                                alg_hold_top = rh_1806;
                                if (alg_truthy(alg_is_class(v_thestmt, k_enumstmt))) {
                                    {
                                        int32_t rh_1807 = alg_hold_top;
                                        (void)(alg_hold((q_26 = alg_hold(v_exported), alg_invoke(q_26, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                                        alg_hold_top = rh_1807;
                                        {
                                            int32_t rt_1808 = alg_root_top;
                                            Value loop_80 = alg_iterable(alg_hold(alg_property(v_thestmt, "Members")));
                                            (void)loop_80;
                                            alg_root(&loop_80, 1);
                                            for (int32_t at_80 = 0; alg_iterable_more(loop_80, at_80); at_80++) {
                                                alg_safe_point();
                                                int32_t rt_1809 = alg_root_top;
                                                Value v_member = alg_iterable_at(loop_80, at_80);
                                                (void)v_member;
                                                alg_root(&v_member, 1);
                                                (void)(alg_hold((q_27 = alg_hold(v_exported), alg_invoke(q_27, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_member, "Lexeme"))))}, 1))));
                                                alg_root_top = rt_1809;
                                            }
                                            alg_root_top = rt_1808;
                                        }
                                        alg_hold_top = rh_1807;
                                    }
                                }
                                alg_hold_top = rh_1806;
                                if (alg_truthy(alg_is_class(v_thestmt, k_vargroupstmt))) {
                                    {
                                        int32_t rt_1810 = alg_root_top;
                                        Value loop_81 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                                        (void)loop_81;
                                        alg_root(&loop_81, 1);
                                        for (int32_t at_81 = 0; alg_iterable_more(loop_81, at_81); at_81++) {
                                            alg_safe_point();
                                            int32_t rt_1811 = alg_root_top;
                                            Value v_eachname = alg_iterable_at(loop_81, at_81);
                                            (void)v_eachname;
                                            alg_root(&v_eachname, 1);
                                            (void)(alg_hold((q_28 = alg_hold(v_exported), alg_invoke(q_28, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_eachname, "Lexeme"))))}, 1))));
                                            alg_root_top = rt_1811;
                                        }
                                        alg_root_top = rt_1810;
                                    }
                                }
                                alg_hold_top = rh_1806;
                                alg_root_top = rt_1805;
                            }
                        }
                    }
                    alg_hold_top = rh_1803;
                    alg_root_top = rt_1802;
                }
                alg_hold_top = rh_1801;
                Value v_everything = alg_hold(alg_set());
                (void)v_everything;
                alg_root(&v_everything, 1);
                alg_hold_top = rh_1801;
                {
                    int32_t rt_1812 = alg_root_top;
                    int32_t rh_1813 = alg_hold_top;
                    Value v_i = alg_int(0);
                    (void)v_i;
                    alg_root(&v_i, 1);
                    alg_hold_top = rh_1813;
                    {
                        int32_t rh_1814 = alg_hold_top;
                        for (; (alg_hold_top = rh_1814, alg_truthy(alg_hold((q_29 = alg_hold(v_i), alg_less(q_29, alg_hold(alg_property(alg_hold(alg_invoke(v_exported, "ToList", NULL, 0)), "Length"))))))); (alg_hold_top = rh_1814, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                            alg_safe_point();
                            (void)(alg_hold((q_31 = alg_hold(v_everything), alg_invoke(q_31, "Add", (Value[]){alg_hold((q_30 = alg_hold(alg_invoke(v_exported, "ToList", NULL, 0)), alg_subscript_get(q_30, v_i)))}, 1))));
                        }
                    }
                    alg_hold_top = rh_1813;
                    alg_root_top = rt_1812;
                }
                alg_hold_top = rh_1801;
                (void)(alg_hold((q_32 = alg_hold(alg_property(v_this, "UnitAll")), q_33 = alg_hold(alg_str(alg_hold(alg_property(v_theunit, "Name")))), alg_invoke(q_32, "Put", (Value[]){q_33, v_everything}, 2))));
                alg_hold_top = rh_1801;
                Value v_hidden = alg_hold(alg_property(v_theunit, "PrivateNames"));
                (void)v_hidden;
                alg_root(&v_hidden, 1);
                alg_hold_top = rh_1801;
                {
                    int32_t rt_1815 = alg_root_top;
                    int32_t rh_1816 = alg_hold_top;
                    Value v_i = alg_int(0);
                    (void)v_i;
                    alg_root(&v_i, 1);
                    alg_hold_top = rh_1816;
                    {
                        int32_t rh_1817 = alg_hold_top;
                        for (; (alg_hold_top = rh_1817, alg_truthy(alg_hold((q_34 = alg_hold(v_i), alg_less(q_34, alg_hold(alg_property(v_hidden, "Length"))))))); (alg_hold_top = rh_1817, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                            alg_safe_point();
                            (void)(alg_hold((q_35 = alg_hold(v_exported), alg_invoke(q_35, "Remove", (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_hidden, v_i))))}, 1))));
                        }
                    }
                    alg_hold_top = rh_1816;
                    alg_root_top = rt_1815;
                }
                alg_hold_top = rh_1801;
                (void)(alg_hold((q_36 = alg_hold(alg_property(v_this, "UnitExports")), q_37 = alg_hold(alg_str(alg_hold(alg_property(v_theunit, "Name")))), alg_invoke(q_36, "Put", (Value[]){q_37, v_exported}, 2))));
                alg_hold_top = rh_1801;
                (void)(alg_hold((q_38 = alg_hold(alg_property(v_this, "UnitCanonical")), q_39 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_theunit, "Name"))))}, 1)), alg_invoke(q_38, "Put", (Value[]){q_39, alg_hold(alg_str(alg_hold(alg_property(v_theunit, "Name"))))}, 2))));
                alg_hold_top = rh_1801;
                alg_root_top = rt_1800;
            }
            alg_root_top = rt_1799;
        }
        alg_root_top = rt_1798;
    }
    alg_hold_top = rh_1778;
    Value v_exportedby = alg_hold(alg_map());
    (void)v_exportedby;
    alg_root(&v_exportedby, 1);
    alg_hold_top = rh_1778;
    {
        int32_t rt_1818 = alg_root_top;
        int32_t rh_1819 = alg_hold_top;
        Value v_u = alg_int(0);
        (void)v_u;
        alg_root(&v_u, 1);
        alg_hold_top = rh_1819;
        {
            int32_t rh_1820 = alg_hold_top;
            for (; (alg_hold_top = rh_1820, alg_truthy(alg_hold((q_40 = alg_hold(v_u), alg_less(q_40, alg_hold(alg_subtract(alg_hold(alg_property(v_units, "Length")), alg_int(1)))))))); (alg_hold_top = rh_1820, (v_u = alg_hold(alg_add(v_u, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_1821 = alg_root_top;
                    int32_t rh_1822 = alg_hold_top;
                    Value v_visible = alg_hold(alg_cast_kind((q_41 = alg_hold(alg_property(v_this, "UnitExports")), alg_invoke(q_41, "Get", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_subscript_get(v_units, v_u)), "Name"))))}, 1)), ALG_KIND_SET, "Set"));
                    (void)v_visible;
                    alg_root(&v_visible, 1);
                    alg_hold_top = rh_1822;
                    Value v_names = alg_hold(alg_invoke(v_this, "ExportedNames", (Value[]){alg_hold(alg_subscript_get(v_units, v_u))}, 1));
                    (void)v_names;
                    alg_root(&v_names, 1);
                    alg_hold_top = rh_1822;
                    {
                        int32_t rt_1823 = alg_root_top;
                        int32_t rh_1824 = alg_hold_top;
                        Value v_i = alg_int(0);
                        (void)v_i;
                        alg_root(&v_i, 1);
                        alg_hold_top = rh_1824;
                        {
                            int32_t rh_1825 = alg_hold_top;
                            for (; (alg_hold_top = rh_1825, alg_truthy(alg_hold((q_42 = alg_hold(v_i), alg_less(q_42, alg_hold(alg_property(v_names, "Length"))))))); (alg_hold_top = rh_1825, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                                alg_safe_point();
                                {
                                    int32_t rt_1826 = alg_root_top;
                                    int32_t rh_1827 = alg_hold_top;
                                    Value v_thename = alg_hold(alg_str(alg_hold(alg_subscript_get(v_names, v_i))));
                                    (void)v_thename;
                                    alg_root(&v_thename, 1);
                                    alg_hold_top = rh_1827;
                                    if (alg_truthy(alg_hold(alg_invoke(v_visible, "Contains", (Value[]){v_thename}, 1)))) {
                                        {
                                            int32_t rh_1828 = alg_hold_top;
                                            if (alg_truthy(alg_hold(alg_invoke(v_exportedby, "Contains", (Value[]){v_thename}, 1)))) {
                                                {
                                                    int32_t rh_1829 = alg_hold_top;
                                                    if (alg_truthy(alg_hold((q_43 = alg_hold(alg_str(alg_hold(alg_invoke(v_exportedby, "Get", (Value[]){v_thename}, 1)))), alg_not_equal(q_43, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_subscript_get(v_units, v_u)), "Name"))))))))) {
                                                        (void)(alg_hold(alg_invoke(alg_property(v_this, "Renamed"), "Add", (Value[]){v_thename}, 1)));
                                                    }
                                                    alg_hold_top = rh_1829;
                                                }
                                            } else {
                                                (void)(alg_hold((q_44 = alg_hold(v_exportedby), q_45 = alg_hold(v_thename), alg_invoke(q_44, "Put", (Value[]){q_45, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_subscript_get(v_units, v_u)), "Name"))))}, 2))));
                                            }
                                            alg_hold_top = rh_1828;
                                        }
                                    }
                                    alg_hold_top = rh_1827;
                                    alg_root_top = rt_1826;
                                }
                            }
                        }
                        alg_hold_top = rh_1824;
                        alg_root_top = rt_1823;
                    }
                    alg_hold_top = rh_1822;
                    alg_root_top = rt_1821;
                }
            }
        }
        alg_hold_top = rh_1819;
        alg_root_top = rt_1818;
    }
    alg_hold_top = rh_1778;
    {
        int32_t rt_1830 = alg_root_top;
        int32_t rh_1831 = alg_hold_top;
        Value v_u = alg_int(0);
        (void)v_u;
        alg_root(&v_u, 1);
        alg_hold_top = rh_1831;
        {
            int32_t rh_1832 = alg_hold_top;
            for (; (alg_hold_top = rh_1832, alg_truthy(alg_hold((q_46 = alg_hold(v_u), alg_less(q_46, alg_hold(alg_property(v_units, "Length"))))))); (alg_hold_top = rh_1832, (v_u = alg_hold(alg_add(v_u, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_1833 = alg_root_top;
                    int32_t rh_1834 = alg_hold_top;
                    Value v_unit = alg_hold(alg_subscript_get(v_units, v_u));
                    (void)v_unit;
                    alg_root(&v_unit, 1);
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "Declarations", alg_hold(alg_buffer(alg_int(0)))));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "RootSymbols", alg_hold(alg_list())));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "CarrierSymbols", alg_hold(alg_list())));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "Functions", alg_hold(alg_buffer(alg_int(0)))));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "Setup", alg_hold(alg_buffer(alg_int(0)))));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "Shells", alg_hold(alg_buffer(alg_int(0)))));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "BuiltinThunks", alg_hold(alg_set())));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "Tables", alg_hold(alg_set())));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "Overloaded", alg_hold(alg_cast_kind((q_47 = alg_hold(alg_property(v_this, "OverloadsIn")), alg_invoke(q_47, "Get", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))}, 1)), ALG_KIND_SET, "Set"))));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "SetsBuilt", alg_hold(alg_set())));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "OwnClasses", alg_hold(alg_set())));
                    alg_hold_top = rh_1834;
                    {
                        int32_t rt_1835 = alg_root_top;
                        Value loop_82 = alg_iterable(alg_hold(alg_property(v_unit, "Statements")));
                        (void)loop_82;
                        alg_root(&loop_82, 1);
                        for (int32_t at_82 = 0; alg_iterable_more(loop_82, at_82); at_82++) {
                            alg_safe_point();
                            int32_t rt_1836 = alg_root_top;
                            Value v_statement = alg_iterable_at(loop_82, at_82);
                            (void)v_statement;
                            alg_root(&v_statement, 1);
                            if (alg_truthy(alg_hold((or_slots[21] = alg_is_class(v_statement, k_classstmt), alg_truthy(or_slots[21]) ? or_slots[21] : alg_is_class(v_statement, k_objectstmt))))) {
                                (void)(alg_hold((q_48 = alg_hold(alg_property(v_this, "OwnClasses")), alg_invoke(q_48, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_statement, "Name")), "Lexeme"))}, 1))}, 1))));
                            }
                            alg_root_top = rt_1836;
                        }
                        alg_root_top = rt_1835;
                    }
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "MainBody", alg_hold(alg_buffer(alg_int(0)))));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "MainOrderTemps", alg_int(0)));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "Header", alg_literal("")));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "Target", alg_literal("main")));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "Logicals", alg_int(0)));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "Loops", alg_int(0)));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "UnitTests", alg_int(0)));
                    alg_hold_top = rh_1834;
                    Value v_ismain = alg_hold((q_49 = alg_hold(v_u), alg_equal(q_49, alg_hold(alg_subtract(alg_hold(alg_property(v_units, "Length")), alg_int(1))))));
                    (void)v_ismain;
                    alg_root(&v_ismain, 1);
                    alg_hold_top = rh_1834;
                    if (alg_truthy(v_ismain)) {
                        (void)(alg_hold(alg_invoke(v_this, "EmitSubranges", NULL, 0)));
                    }
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "UnitName", alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "PrivateNames", alg_hold(alg_cast_kind(alg_property(v_unit, "PrivateNames"), ALG_KIND_LIST, "List"))));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "RootUnit", v_ismain));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "CurrentFile", alg_hold(alg_str(alg_hold(alg_property(v_unit, "FileName"))))));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "Renames", alg_hold(alg_map())));
                    alg_hold_top = rh_1834;
                    Value v_visible = alg_hold(alg_set());
                    (void)v_visible;
                    alg_root(&v_visible, 1);
                    alg_hold_top = rh_1834;
                    Value v_importowner = alg_hold(alg_map());
                    (void)v_importowner;
                    alg_root(&v_importowner, 1);
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "AmbiguousImports", alg_hold(alg_map())));
                    alg_hold_top = rh_1834;
                    {
                        int32_t rt_1837 = alg_root_top;
                        Value loop_83 = alg_iterable(alg_hold(alg_property(v_unit, "Imports")));
                        (void)loop_83;
                        alg_root(&loop_83, 1);
                        for (int32_t at_83 = 0; alg_iterable_more(loop_83, at_83); at_83++) {
                            alg_safe_point();
                            int32_t rt_1838 = alg_root_top;
                            Value v_import = alg_iterable_at(loop_83, at_83);
                            (void)v_import;
                            alg_root(&v_import, 1);
                            if (alg_truthy(alg_hold((q_50 = alg_hold(alg_property(v_this, "UnitExports")), alg_invoke(q_50, "Contains", (Value[]){alg_hold(alg_str(v_import))}, 1))))) {
                                {
                                    int32_t rt_1839 = alg_root_top;
                                    int32_t rh_1840 = alg_hold_top;
                                    Value v_from = alg_hold(alg_str(v_import));
                                    (void)v_from;
                                    alg_root(&v_from, 1);
                                    alg_hold_top = rh_1840;
                                    Value v_seen = alg_hold(alg_invoke((alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "UnitExports"), "Get", (Value[]){v_from}, 1), ALG_KIND_SET, "Set"))), "ToList", NULL, 0));
                                    (void)v_seen;
                                    alg_root(&v_seen, 1);
                                    alg_hold_top = rh_1840;
                                    {
                                        int32_t rt_1841 = alg_root_top;
                                        int32_t rh_1842 = alg_hold_top;
                                        Value v_j = alg_int(0);
                                        (void)v_j;
                                        alg_root(&v_j, 1);
                                        alg_hold_top = rh_1842;
                                        {
                                            int32_t rh_1843 = alg_hold_top;
                                            for (; (alg_hold_top = rh_1843, alg_truthy(alg_hold((q_51 = alg_hold(v_j), alg_less(q_51, alg_hold(alg_property(v_seen, "Length"))))))); (alg_hold_top = rh_1843, (v_j = alg_hold(alg_add(v_j, alg_int(1)))))) {
                                                alg_safe_point();
                                                {
                                                    int32_t rt_1844 = alg_root_top;
                                                    int32_t rh_1845 = alg_hold_top;
                                                    Value v_thename = alg_hold(alg_str(alg_hold(alg_subscript_get(v_seen, v_j))));
                                                    (void)v_thename;
                                                    alg_root(&v_thename, 1);
                                                    alg_hold_top = rh_1845;
                                                    (void)(alg_hold(alg_invoke(v_visible, "Add", (Value[]){v_thename}, 1)));
                                                    alg_hold_top = rh_1845;
                                                    if (alg_truthy(alg_hold(alg_invoke(v_importowner, "Contains", (Value[]){v_thename}, 1)))) {
                                                        {
                                                            int32_t rh_1846 = alg_hold_top;
                                                            if (alg_truthy(alg_hold((q_52 = alg_hold(alg_str(alg_hold(alg_invoke(v_importowner, "Get", (Value[]){v_thename}, 1)))), alg_not_equal(q_52, v_from))))) {
                                                                (void)(alg_hold((q_53 = alg_hold(v_thename), q_54 = alg_hold(alg_str(alg_hold(alg_invoke(v_importowner, "Get", (Value[]){v_thename}, 1)))), alg_invoke(v_this, "MarkAmbiguousImport", (Value[]){q_53, q_54, v_from}, 3))));
                                                            }
                                                            alg_hold_top = rh_1846;
                                                        }
                                                    } else {
                                                        (void)(alg_hold(alg_invoke(v_importowner, "Put", (Value[]){v_thename, v_from}, 2)));
                                                    }
                                                    alg_hold_top = rh_1845;
                                                    alg_root_top = rt_1844;
                                                }
                                            }
                                        }
                                        alg_hold_top = rh_1842;
                                        alg_root_top = rt_1841;
                                    }
                                    alg_hold_top = rh_1840;
                                    alg_root_top = rt_1839;
                                }
                            }
                            alg_root_top = rt_1838;
                        }
                        alg_root_top = rt_1837;
                    }
                    alg_hold_top = rh_1834;
                    if (alg_truthy(alg_hold((q_55 = alg_hold(alg_property(v_this, "UnitAll")), alg_invoke(q_55, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))}, 1))))) {
                        {
                            int32_t rt_1847 = alg_root_top;
                            int32_t rh_1848 = alg_hold_top;
                            Value v_declares = alg_hold(alg_invoke((alg_hold(alg_cast_kind((q_56 = alg_hold(alg_property(v_this, "UnitAll")), alg_invoke(q_56, "Get", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))}, 1)), ALG_KIND_SET, "Set"))), "ToList", NULL, 0));
                            (void)v_declares;
                            alg_root(&v_declares, 1);
                            alg_hold_top = rh_1848;
                            {
                                int32_t rt_1849 = alg_root_top;
                                Value loop_84 = alg_iterable(v_declares);
                                (void)loop_84;
                                alg_root(&loop_84, 1);
                                for (int32_t at_84 = 0; alg_iterable_more(loop_84, at_84); at_84++) {
                                    alg_safe_point();
                                    int32_t rt_1850 = alg_root_top;
                                    Value v_declare = alg_iterable_at(loop_84, at_84);
                                    (void)v_declare;
                                    alg_root(&v_declare, 1);
                                    (void)(alg_hold((q_57 = alg_hold(alg_property(v_this, "AmbiguousImports")), alg_invoke(q_57, "Remove", (Value[]){alg_hold(alg_str(v_declare))}, 1))));
                                    alg_root_top = rt_1850;
                                }
                                alg_root_top = rt_1849;
                            }
                            alg_hold_top = rh_1848;
                            alg_root_top = rt_1847;
                        }
                    }
                    alg_hold_top = rh_1834;
                    Value v_mine = alg_hold(alg_invoke(v_this, "ExportedNames", (Value[]){v_unit}, 1));
                    (void)v_mine;
                    alg_root(&v_mine, 1);
                    alg_hold_top = rh_1834;
                    {
                        int32_t rt_1851 = alg_root_top;
                        int32_t rh_1852 = alg_hold_top;
                        Value v_i = alg_int(0);
                        (void)v_i;
                        alg_root(&v_i, 1);
                        alg_hold_top = rh_1852;
                        {
                            int32_t rh_1853 = alg_hold_top;
                            for (; (alg_hold_top = rh_1853, alg_truthy(alg_hold((q_58 = alg_hold(v_i), alg_less(q_58, alg_hold(alg_property(v_mine, "Length"))))))); (alg_hold_top = rh_1853, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                                alg_safe_point();
                                {
                                    int32_t rt_1854 = alg_root_top;
                                    int32_t rh_1855 = alg_hold_top;
                                    Value v_thename = alg_hold(alg_str(alg_hold(alg_subscript_get(v_mine, v_i))));
                                    (void)v_thename;
                                    alg_root(&v_thename, 1);
                                    alg_hold_top = rh_1855;
                                    if (alg_truthy(alg_hold(alg_invoke(v_visible, "Contains", (Value[]){v_thename}, 1)))) {
                                        if (alg_truthy(alg_hold((or_slots[22] = v_ismain, alg_truthy(or_slots[22]) ? or_slots[22] : alg_hold((q_59 = alg_hold(alg_property(v_unit, "PrivateNames")), alg_invoke(q_59, "Contains", (Value[]){v_thename}, 1))))))) {
                                            (void)(alg_hold((q_60 = alg_hold(alg_property(v_this, "Renames")), q_61 = alg_hold(v_thename), alg_invoke(q_60, "Put", (Value[]){q_61, alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))}, 2))));
                                        }
                                    }
                                    alg_hold_top = rh_1855;
                                    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Renamed"), "Contains", (Value[]){v_thename}, 1)))) {
                                        if (alg_truthy(alg_hold(alg_not(alg_hold((q_62 = alg_hold(alg_property(v_unit, "PrivateNames")), alg_invoke(q_62, "Contains", (Value[]){v_thename}, 1))))))) {
                                            (void)(alg_hold((q_63 = alg_hold(alg_property(v_this, "Renames")), q_64 = alg_hold(v_thename), alg_invoke(q_63, "Put", (Value[]){q_64, alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))}, 2))));
                                        }
                                    }
                                    alg_hold_top = rh_1855;
                                    alg_root_top = rt_1854;
                                }
                            }
                        }
                        alg_hold_top = rh_1852;
                        alg_root_top = rt_1851;
                    }
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "ImportedFrom", v_importowner));
                    alg_hold_top = rh_1834;
                    Value v_reached = alg_hold(alg_invoke(v_importowner, "Keys", NULL, 0));
                    (void)v_reached;
                    alg_root(&v_reached, 1);
                    alg_hold_top = rh_1834;
                    {
                        int32_t rt_1856 = alg_root_top;
                        int32_t rh_1857 = alg_hold_top;
                        Value v_i = alg_int(0);
                        (void)v_i;
                        alg_root(&v_i, 1);
                        alg_hold_top = rh_1857;
                        {
                            int32_t rh_1858 = alg_hold_top;
                            for (; (alg_hold_top = rh_1858, alg_truthy(alg_hold((q_65 = alg_hold(v_i), alg_less(q_65, alg_hold(alg_property(v_reached, "Length"))))))); (alg_hold_top = rh_1858, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                                alg_safe_point();
                                {
                                    int32_t rt_1859 = alg_root_top;
                                    int32_t rh_1860 = alg_hold_top;
                                    Value v_thename = alg_hold(alg_str(alg_hold(alg_subscript_get(v_reached, v_i))));
                                    (void)v_thename;
                                    alg_root(&v_thename, 1);
                                    alg_hold_top = rh_1860;
                                    if (alg_truthy(alg_hold((or_slots[23] = alg_hold(alg_invoke(alg_property(v_this, "Renamed"), "Contains", (Value[]){v_thename}, 1)), !alg_truthy(or_slots[23]) ? or_slots[23] : alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Renames"), "Contains", (Value[]){v_thename}, 1)))))))) {
                                        if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "AmbiguousImports"), "Contains", (Value[]){v_thename}, 1)))))) {
                                            (void)(alg_hold((q_66 = alg_hold(alg_property(v_this, "Renames")), q_67 = alg_hold(v_thename), alg_invoke(q_66, "Put", (Value[]){q_67, alg_hold(alg_str(alg_hold(alg_invoke(v_importowner, "Get", (Value[]){v_thename}, 1))))}, 2))));
                                        }
                                    }
                                    alg_hold_top = rh_1860;
                                    alg_root_top = rt_1859;
                                }
                            }
                        }
                        alg_hold_top = rh_1857;
                        alg_root_top = rt_1856;
                    }
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "ShadowNames", alg_hold(alg_set())));
                    alg_hold_top = rh_1834;
                    if (alg_truthy(alg_hold((q_68 = alg_hold(alg_property(v_this, "UnitAll")), alg_invoke(q_68, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))}, 1))))) {
                        {
                            int32_t rt_1861 = alg_root_top;
                            int32_t rh_1862 = alg_hold_top;
                            Value v_own = alg_hold(alg_invoke((alg_hold(alg_cast_kind((q_69 = alg_hold(alg_property(v_this, "UnitAll")), alg_invoke(q_69, "Get", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))}, 1)), ALG_KIND_SET, "Set"))), "ToList", NULL, 0));
                            (void)v_own;
                            alg_root(&v_own, 1);
                            alg_hold_top = rh_1862;
                            {
                                int32_t rt_1863 = alg_root_top;
                                int32_t rh_1864 = alg_hold_top;
                                Value v_i = alg_int(0);
                                (void)v_i;
                                alg_root(&v_i, 1);
                                alg_hold_top = rh_1864;
                                {
                                    int32_t rh_1865 = alg_hold_top;
                                    for (; (alg_hold_top = rh_1865, alg_truthy(alg_hold((q_70 = alg_hold(v_i), alg_less(q_70, alg_hold(alg_property(v_own, "Length"))))))); (alg_hold_top = rh_1865, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                                        alg_safe_point();
                                        (void)(alg_hold((q_71 = alg_hold(alg_property(v_this, "ShadowNames")), alg_invoke(q_71, "Add", (Value[]){alg_hold(alg_subscript_get(v_own, v_i))}, 1))));
                                    }
                                }
                                alg_hold_top = rh_1864;
                                alg_root_top = rt_1863;
                            }
                            alg_hold_top = rh_1862;
                            alg_root_top = rt_1861;
                        }
                    }
                    alg_hold_top = rh_1834;
                    {
                        int32_t rt_1866 = alg_root_top;
                        Value loop_85 = alg_iterable(alg_hold(alg_property(v_unit, "Imports")));
                        (void)loop_85;
                        alg_root(&loop_85, 1);
                        for (int32_t at_85 = 0; alg_iterable_more(loop_85, at_85); at_85++) {
                            alg_safe_point();
                            int32_t rt_1867 = alg_root_top;
                            Value v_theimport = alg_iterable_at(loop_85, at_85);
                            (void)v_theimport;
                            alg_root(&v_theimport, 1);
                            if (alg_truthy(alg_hold((q_72 = alg_hold(alg_property(v_this, "UnitExports")), alg_invoke(q_72, "Contains", (Value[]){alg_hold(alg_str(v_theimport))}, 1))))) {
                                {
                                    int32_t rt_1868 = alg_root_top;
                                    int32_t rh_1869 = alg_hold_top;
                                    Value v_seen = alg_hold(alg_invoke((alg_hold(alg_cast_kind((q_73 = alg_hold(alg_property(v_this, "UnitExports")), alg_invoke(q_73, "Get", (Value[]){alg_hold(alg_str(v_theimport))}, 1)), ALG_KIND_SET, "Set"))), "ToList", NULL, 0));
                                    (void)v_seen;
                                    alg_root(&v_seen, 1);
                                    alg_hold_top = rh_1869;
                                    {
                                        int32_t rt_1870 = alg_root_top;
                                        int32_t rh_1871 = alg_hold_top;
                                        Value v_j = alg_int(0);
                                        (void)v_j;
                                        alg_root(&v_j, 1);
                                        alg_hold_top = rh_1871;
                                        {
                                            int32_t rh_1872 = alg_hold_top;
                                            for (; (alg_hold_top = rh_1872, alg_truthy(alg_hold((q_74 = alg_hold(v_j), alg_less(q_74, alg_hold(alg_property(v_seen, "Length"))))))); (alg_hold_top = rh_1872, (v_j = alg_hold(alg_add(v_j, alg_int(1)))))) {
                                                alg_safe_point();
                                                (void)(alg_hold((q_75 = alg_hold(alg_property(v_this, "ShadowNames")), alg_invoke(q_75, "Add", (Value[]){alg_hold(alg_subscript_get(v_seen, v_j))}, 1))));
                                            }
                                        }
                                        alg_hold_top = rh_1871;
                                        alg_root_top = rt_1870;
                                    }
                                    alg_hold_top = rh_1869;
                                    alg_root_top = rt_1868;
                                }
                            }
                            alg_root_top = rt_1867;
                        }
                        alg_root_top = rt_1866;
                    }
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "VisibleDeclared", alg_hold(alg_set())));
                    alg_hold_top = rh_1834;
                    if (alg_truthy(alg_hold((q_76 = alg_hold(alg_property(v_this, "DeclaredIn")), alg_invoke(q_76, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))}, 1))))) {
                        {
                            int32_t rt_1873 = alg_root_top;
                            int32_t rh_1874 = alg_hold_top;
                            Value v_mine = alg_hold(alg_invoke((alg_hold(alg_cast_kind((q_77 = alg_hold(alg_property(v_this, "DeclaredIn")), alg_invoke(q_77, "Get", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))}, 1)), ALG_KIND_SET, "Set"))), "ToList", NULL, 0));
                            (void)v_mine;
                            alg_root(&v_mine, 1);
                            alg_hold_top = rh_1874;
                            {
                                int32_t rt_1875 = alg_root_top;
                                int32_t rh_1876 = alg_hold_top;
                                Value v_i = alg_int(0);
                                (void)v_i;
                                alg_root(&v_i, 1);
                                alg_hold_top = rh_1876;
                                {
                                    int32_t rh_1877 = alg_hold_top;
                                    for (; (alg_hold_top = rh_1877, alg_truthy(alg_hold((q_78 = alg_hold(v_i), alg_less(q_78, alg_hold(alg_property(v_mine, "Length"))))))); (alg_hold_top = rh_1877, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                                        alg_safe_point();
                                        (void)(alg_hold((q_79 = alg_hold(alg_property(v_this, "VisibleDeclared")), alg_invoke(q_79, "Add", (Value[]){alg_hold(alg_subscript_get(v_mine, v_i))}, 1))));
                                    }
                                }
                                alg_hold_top = rh_1876;
                                alg_root_top = rt_1875;
                            }
                            alg_hold_top = rh_1874;
                            alg_root_top = rt_1873;
                        }
                    }
                    alg_hold_top = rh_1834;
                    {
                        int32_t rt_1878 = alg_root_top;
                        Value loop_86 = alg_iterable(alg_hold(alg_property(v_unit, "Imports")));
                        (void)loop_86;
                        alg_root(&loop_86, 1);
                        for (int32_t at_86 = 0; alg_iterable_more(loop_86, at_86); at_86++) {
                            alg_safe_point();
                            int32_t rt_1879 = alg_root_top;
                            Value v_theimport = alg_iterable_at(loop_86, at_86);
                            (void)v_theimport;
                            alg_root(&v_theimport, 1);
                            if (alg_truthy(alg_hold((or_slots[24] = alg_hold((q_80 = alg_hold(alg_property(v_this, "DeclaredIn")), alg_invoke(q_80, "Contains", (Value[]){alg_hold(alg_str(v_theimport))}, 1))), !alg_truthy(or_slots[24]) ? or_slots[24] : alg_hold((q_81 = alg_hold(alg_property(v_this, "UnitExports")), alg_invoke(q_81, "Contains", (Value[]){alg_hold(alg_str(v_theimport))}, 1))))))) {
                                {
                                    int32_t rt_1880 = alg_root_top;
                                    int32_t rh_1881 = alg_hold_top;
                                    Value v_theirs = alg_hold(alg_invoke((alg_hold(alg_cast_kind((q_82 = alg_hold(alg_property(v_this, "DeclaredIn")), alg_invoke(q_82, "Get", (Value[]){alg_hold(alg_str(v_theimport))}, 1)), ALG_KIND_SET, "Set"))), "ToList", NULL, 0));
                                    (void)v_theirs;
                                    alg_root(&v_theirs, 1);
                                    alg_hold_top = rh_1881;
                                    Value v_shown = alg_hold(alg_cast_kind((q_83 = alg_hold(alg_property(v_this, "UnitExports")), alg_invoke(q_83, "Get", (Value[]){alg_hold(alg_str(v_theimport))}, 1)), ALG_KIND_SET, "Set"));
                                    (void)v_shown;
                                    alg_root(&v_shown, 1);
                                    alg_hold_top = rh_1881;
                                    {
                                        int32_t rt_1882 = alg_root_top;
                                        int32_t rh_1883 = alg_hold_top;
                                        Value v_j = alg_int(0);
                                        (void)v_j;
                                        alg_root(&v_j, 1);
                                        alg_hold_top = rh_1883;
                                        {
                                            int32_t rh_1884 = alg_hold_top;
                                            for (; (alg_hold_top = rh_1884, alg_truthy(alg_hold((q_84 = alg_hold(v_j), alg_less(q_84, alg_hold(alg_property(v_theirs, "Length"))))))); (alg_hold_top = rh_1884, (v_j = alg_hold(alg_add(v_j, alg_int(1)))))) {
                                                alg_safe_point();
                                                if (alg_truthy(alg_hold((q_85 = alg_hold(v_shown), alg_invoke(q_85, "Contains", (Value[]){alg_hold(alg_subscript_get(v_theirs, v_j))}, 1))))) {
                                                    (void)(alg_hold((q_86 = alg_hold(alg_property(v_this, "VisibleDeclared")), alg_invoke(q_86, "Add", (Value[]){alg_hold(alg_subscript_get(v_theirs, v_j))}, 1))));
                                                }
                                            }
                                        }
                                        alg_hold_top = rh_1883;
                                        alg_root_top = rt_1882;
                                    }
                                    alg_hold_top = rh_1881;
                                    alg_root_top = rt_1880;
                                }
                            }
                            alg_root_top = rt_1879;
                        }
                        alg_root_top = rt_1878;
                    }
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "VisibleClasses", alg_hold(alg_set())));
                    alg_hold_top = rh_1834;
                    if (alg_truthy(alg_hold((q_87 = alg_hold(alg_property(v_this, "ClassesIn")), alg_invoke(q_87, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))}, 1))))) {
                        {
                            int32_t rt_1885 = alg_root_top;
                            int32_t rh_1886 = alg_hold_top;
                            Value v_myclasses = alg_hold(alg_invoke((alg_hold(alg_cast_kind((q_88 = alg_hold(alg_property(v_this, "ClassesIn")), alg_invoke(q_88, "Get", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))}, 1)), ALG_KIND_SET, "Set"))), "ToList", NULL, 0));
                            (void)v_myclasses;
                            alg_root(&v_myclasses, 1);
                            alg_hold_top = rh_1886;
                            {
                                int32_t rt_1887 = alg_root_top;
                                int32_t rh_1888 = alg_hold_top;
                                Value v_i = alg_int(0);
                                (void)v_i;
                                alg_root(&v_i, 1);
                                alg_hold_top = rh_1888;
                                {
                                    int32_t rh_1889 = alg_hold_top;
                                    for (; (alg_hold_top = rh_1889, alg_truthy(alg_hold((q_89 = alg_hold(v_i), alg_less(q_89, alg_hold(alg_property(v_myclasses, "Length"))))))); (alg_hold_top = rh_1889, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                                        alg_safe_point();
                                        (void)(alg_hold((q_90 = alg_hold(alg_property(v_this, "VisibleClasses")), alg_invoke(q_90, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_myclasses, v_i))))}, 1))}, 1))));
                                    }
                                }
                                alg_hold_top = rh_1888;
                                alg_root_top = rt_1887;
                            }
                            alg_hold_top = rh_1886;
                            alg_root_top = rt_1885;
                        }
                    }
                    alg_hold_top = rh_1834;
                    {
                        int32_t rt_1890 = alg_root_top;
                        Value loop_87 = alg_iterable(alg_hold(alg_property(v_unit, "Imports")));
                        (void)loop_87;
                        alg_root(&loop_87, 1);
                        for (int32_t at_87 = 0; alg_iterable_more(loop_87, at_87); at_87++) {
                            alg_safe_point();
                            int32_t rt_1891 = alg_root_top;
                            Value v_theimport = alg_iterable_at(loop_87, at_87);
                            (void)v_theimport;
                            alg_root(&v_theimport, 1);
                            if (alg_truthy(alg_hold((or_slots[25] = alg_hold((q_91 = alg_hold(alg_property(v_this, "ClassesIn")), alg_invoke(q_91, "Contains", (Value[]){alg_hold(alg_str(v_theimport))}, 1))), !alg_truthy(or_slots[25]) ? or_slots[25] : alg_hold((q_92 = alg_hold(alg_property(v_this, "UnitExports")), alg_invoke(q_92, "Contains", (Value[]){alg_hold(alg_str(v_theimport))}, 1))))))) {
                                {
                                    int32_t rt_1892 = alg_root_top;
                                    int32_t rh_1893 = alg_hold_top;
                                    Value v_theirs = alg_hold(alg_invoke((alg_hold(alg_cast_kind((q_93 = alg_hold(alg_property(v_this, "ClassesIn")), alg_invoke(q_93, "Get", (Value[]){alg_hold(alg_str(v_theimport))}, 1)), ALG_KIND_SET, "Set"))), "ToList", NULL, 0));
                                    (void)v_theirs;
                                    alg_root(&v_theirs, 1);
                                    alg_hold_top = rh_1893;
                                    Value v_shown = alg_hold(alg_cast_kind((q_94 = alg_hold(alg_property(v_this, "UnitExports")), alg_invoke(q_94, "Get", (Value[]){alg_hold(alg_str(v_theimport))}, 1)), ALG_KIND_SET, "Set"));
                                    (void)v_shown;
                                    alg_root(&v_shown, 1);
                                    alg_hold_top = rh_1893;
                                    {
                                        int32_t rt_1894 = alg_root_top;
                                        int32_t rh_1895 = alg_hold_top;
                                        Value v_j = alg_int(0);
                                        (void)v_j;
                                        alg_root(&v_j, 1);
                                        alg_hold_top = rh_1895;
                                        {
                                            int32_t rh_1896 = alg_hold_top;
                                            for (; (alg_hold_top = rh_1896, alg_truthy(alg_hold((q_95 = alg_hold(v_j), alg_less(q_95, alg_hold(alg_property(v_theirs, "Length"))))))); (alg_hold_top = rh_1896, (v_j = alg_hold(alg_add(v_j, alg_int(1)))))) {
                                                alg_safe_point();
                                                if (alg_truthy(alg_hold((q_96 = alg_hold(v_shown), alg_invoke(q_96, "Contains", (Value[]){alg_hold(alg_subscript_get(v_theirs, v_j))}, 1))))) {
                                                    (void)(alg_hold((q_97 = alg_hold(alg_property(v_this, "VisibleClasses")), alg_invoke(q_97, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_theirs, v_j))))}, 1))}, 1))));
                                                }
                                            }
                                        }
                                        alg_hold_top = rh_1895;
                                        alg_root_top = rt_1894;
                                    }
                                    alg_hold_top = rh_1893;
                                    alg_root_top = rt_1892;
                                }
                            }
                            alg_root_top = rt_1891;
                        }
                        alg_root_top = rt_1890;
                    }
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "VisibleObjects", alg_hold(alg_set())));
                    alg_hold_top = rh_1834;
                    if (alg_truthy(alg_hold((q_98 = alg_hold(alg_property(v_this, "ObjectsIn")), alg_invoke(q_98, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))}, 1))))) {
                        {
                            int32_t rt_1897 = alg_root_top;
                            int32_t rh_1898 = alg_hold_top;
                            Value v_myobjects = alg_hold(alg_invoke((alg_hold(alg_cast_kind((q_99 = alg_hold(alg_property(v_this, "ObjectsIn")), alg_invoke(q_99, "Get", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))}, 1)), ALG_KIND_SET, "Set"))), "ToList", NULL, 0));
                            (void)v_myobjects;
                            alg_root(&v_myobjects, 1);
                            alg_hold_top = rh_1898;
                            {
                                int32_t rt_1899 = alg_root_top;
                                int32_t rh_1900 = alg_hold_top;
                                Value v_i = alg_int(0);
                                (void)v_i;
                                alg_root(&v_i, 1);
                                alg_hold_top = rh_1900;
                                {
                                    int32_t rh_1901 = alg_hold_top;
                                    for (; (alg_hold_top = rh_1901, alg_truthy(alg_hold((q_100 = alg_hold(v_i), alg_less(q_100, alg_hold(alg_property(v_myobjects, "Length"))))))); (alg_hold_top = rh_1901, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                                        alg_safe_point();
                                        (void)(alg_hold((q_101 = alg_hold(alg_property(v_this, "VisibleObjects")), alg_invoke(q_101, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_myobjects, v_i))))}, 1))}, 1))));
                                    }
                                }
                                alg_hold_top = rh_1900;
                                alg_root_top = rt_1899;
                            }
                            alg_hold_top = rh_1898;
                            alg_root_top = rt_1897;
                        }
                    }
                    alg_hold_top = rh_1834;
                    {
                        int32_t rt_1902 = alg_root_top;
                        Value loop_88 = alg_iterable(alg_hold(alg_property(v_unit, "Imports")));
                        (void)loop_88;
                        alg_root(&loop_88, 1);
                        for (int32_t at_88 = 0; alg_iterable_more(loop_88, at_88); at_88++) {
                            alg_safe_point();
                            int32_t rt_1903 = alg_root_top;
                            Value v_theimport = alg_iterable_at(loop_88, at_88);
                            (void)v_theimport;
                            alg_root(&v_theimport, 1);
                            if (alg_truthy(alg_hold((or_slots[26] = alg_hold((q_102 = alg_hold(alg_property(v_this, "ObjectsIn")), alg_invoke(q_102, "Contains", (Value[]){alg_hold(alg_str(v_theimport))}, 1))), !alg_truthy(or_slots[26]) ? or_slots[26] : alg_hold((q_103 = alg_hold(alg_property(v_this, "UnitExports")), alg_invoke(q_103, "Contains", (Value[]){alg_hold(alg_str(v_theimport))}, 1))))))) {
                                {
                                    int32_t rt_1904 = alg_root_top;
                                    int32_t rh_1905 = alg_hold_top;
                                    Value v_theirs = alg_hold(alg_invoke((alg_hold(alg_cast_kind((q_104 = alg_hold(alg_property(v_this, "ObjectsIn")), alg_invoke(q_104, "Get", (Value[]){alg_hold(alg_str(v_theimport))}, 1)), ALG_KIND_SET, "Set"))), "ToList", NULL, 0));
                                    (void)v_theirs;
                                    alg_root(&v_theirs, 1);
                                    alg_hold_top = rh_1905;
                                    Value v_shown = alg_hold(alg_cast_kind((q_105 = alg_hold(alg_property(v_this, "UnitExports")), alg_invoke(q_105, "Get", (Value[]){alg_hold(alg_str(v_theimport))}, 1)), ALG_KIND_SET, "Set"));
                                    (void)v_shown;
                                    alg_root(&v_shown, 1);
                                    alg_hold_top = rh_1905;
                                    {
                                        int32_t rt_1906 = alg_root_top;
                                        int32_t rh_1907 = alg_hold_top;
                                        Value v_j = alg_int(0);
                                        (void)v_j;
                                        alg_root(&v_j, 1);
                                        alg_hold_top = rh_1907;
                                        {
                                            int32_t rh_1908 = alg_hold_top;
                                            for (; (alg_hold_top = rh_1908, alg_truthy(alg_hold((q_106 = alg_hold(v_j), alg_less(q_106, alg_hold(alg_property(v_theirs, "Length"))))))); (alg_hold_top = rh_1908, (v_j = alg_hold(alg_add(v_j, alg_int(1)))))) {
                                                alg_safe_point();
                                                if (alg_truthy(alg_hold((q_107 = alg_hold(v_shown), alg_invoke(q_107, "Contains", (Value[]){alg_hold(alg_subscript_get(v_theirs, v_j))}, 1))))) {
                                                    (void)(alg_hold((q_108 = alg_hold(alg_property(v_this, "VisibleObjects")), alg_invoke(q_108, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_theirs, v_j))))}, 1))}, 1))));
                                                }
                                            }
                                        }
                                        alg_hold_top = rh_1907;
                                        alg_root_top = rt_1906;
                                    }
                                    alg_hold_top = rh_1905;
                                    alg_root_top = rt_1904;
                                }
                            }
                            alg_root_top = rt_1903;
                        }
                        alg_root_top = rt_1902;
                    }
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "ShadowArities", alg_hold(alg_set())));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "ShadowWhole", alg_hold(alg_set())));
                    alg_hold_top = rh_1834;
                    (void)(alg_hold((q_109 = alg_hold(alg_property(v_unit, "Statements")), alg_invoke(v_this, "CollectShadowArities", (Value[]){q_109, alg_hold(alg_list())}, 2))));
                    alg_hold_top = rh_1834;
                    {
                        int32_t rt_1909 = alg_root_top;
                        Value loop_89 = alg_iterable(alg_hold(alg_property(v_unit, "Imports")));
                        (void)loop_89;
                        alg_root(&loop_89, 1);
                        for (int32_t at_89 = 0; alg_iterable_more(loop_89, at_89); at_89++) {
                            alg_safe_point();
                            int32_t rt_1910 = alg_root_top;
                            Value v_theimport = alg_iterable_at(loop_89, at_89);
                            (void)v_theimport;
                            alg_root(&v_theimport, 1);
                            {
                                int32_t rt_1911 = alg_root_top;
                                Value loop_90 = alg_iterable(v_units);
                                (void)loop_90;
                                alg_root(&loop_90, 1);
                                for (int32_t at_90 = 0; alg_iterable_more(loop_90, at_90); at_90++) {
                                    alg_safe_point();
                                    int32_t rt_1912 = alg_root_top;
                                    Value v_other = alg_iterable_at(loop_90, at_90);
                                    (void)v_other;
                                    alg_root(&v_other, 1);
                                    if (alg_truthy(alg_hold((q_110 = alg_hold(alg_str(alg_hold(alg_property(v_other, "Name")))), alg_equal(q_110, alg_hold(alg_str(v_theimport))))))) {
                                        (void)(alg_hold((q_111 = alg_hold(alg_property(v_other, "Statements")), alg_invoke(v_this, "CollectShadowArities", (Value[]){q_111, alg_hold(alg_property(v_other, "PrivateNames"))}, 2))));
                                    }
                                    alg_root_top = rt_1912;
                                }
                                alg_root_top = rt_1911;
                            }
                            alg_root_top = rt_1910;
                        }
                        alg_root_top = rt_1909;
                    }
                    alg_hold_top = rh_1834;
                    {
                        int32_t rt_1913 = alg_root_top;
                        Value loop_91 = alg_iterable(alg_hold(alg_property(v_unit, "Statements")));
                        (void)loop_91;
                        alg_root(&loop_91, 1);
                        for (int32_t at_91 = 0; alg_iterable_more(loop_91, at_91); at_91++) {
                            alg_safe_point();
                            int32_t rt_1914 = alg_root_top;
                            Value v_thestmt = alg_iterable_at(loop_91, at_91);
                            (void)v_thestmt;
                            alg_root(&v_thestmt, 1);
                            {
                                int32_t rh_1915 = alg_hold_top;
                                if (alg_truthy(alg_hold((or_slots[27] = alg_is_class(v_thestmt, k_functionstmt), !alg_truthy(or_slots[27]) ? or_slots[27] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsTest", (Value[]){v_thestmt}, 1)))))))) {
                                    {
                                        int32_t rh_1916 = alg_hold_top;
                                        (void)(alg_hold((q_112 = alg_hold(alg_property(v_this, "Declarations")), alg_invoke(q_112, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_invoke(v_this, "Prototype", (Value[]){v_thestmt}, 1)), alg_char_value(59))), alg_char_value(10)))}, 1))));
                                        alg_hold_top = rh_1916;
                                        if (alg_truthy(alg_hold(alg_invoke(v_this, "Exported", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)))) {
                                            (void)(alg_set_property(v_this, "Header", alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_113 = alg_hold(alg_property(v_this, "Header")), alg_add(q_113, alg_hold(alg_invoke(v_this, "Prototype", (Value[]){v_thestmt}, 1))))), alg_char_value(59))), alg_char_value(10)))));
                                        }
                                        alg_hold_top = rh_1916;
                                    }
                                }
                                alg_hold_top = rh_1915;
                            }
                            alg_root_top = rt_1914;
                        }
                        alg_root_top = rt_1913;
                    }
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "AtTopLevel", alg_bool(true)));
                    alg_hold_top = rh_1834;
                    (void)(alg_hold(alg_invoke(v_this, "PushLabels", (Value[]){alg_hold(alg_property(v_unit, "Statements"))}, 1)));
                    alg_hold_top = rh_1834;
                    Value v_holds = alg_hold(alg_invoke(v_this, "OpenHolds", NULL, 0));
                    (void)v_holds;
                    alg_root(&v_holds, 1);
                    alg_hold_top = rh_1834;
                    {
                        int32_t rt_1917 = alg_root_top;
                        Value loop_92 = alg_iterable(alg_hold(alg_property(v_unit, "Statements")));
                        (void)loop_92;
                        alg_root(&loop_92, 1);
                        for (int32_t at_92 = 0; alg_iterable_more(loop_92, at_92); at_92++) {
                            alg_safe_point();
                            int32_t rt_1918 = alg_root_top;
                            Value v_thestmt = alg_iterable_at(loop_92, at_92);
                            (void)v_thestmt;
                            alg_root(&v_thestmt, 1);
                            {
                                int32_t rh_1919 = alg_hold_top;
                                if (alg_truthy(alg_hold((or_slots[29] = alg_hold(alg_invoke(v_this, "RunsWhenTesting", (Value[]){v_thestmt}, 1)), alg_truthy(or_slots[29]) ? or_slots[29] : alg_hold(alg_not((alg_hold((or_slots[28] = alg_property(v_this, "EmitTests"), !alg_truthy(or_slots[28]) ? or_slots[28] : v_ismain))))))))) {
                                    {
                                        int32_t rh_1920 = alg_hold_top;
                                        if (alg_truthy(alg_hold(alg_invoke(v_this, "OpensAScope", (Value[]){v_thestmt}, 1)))) {
                                            {
                                                int32_t rh_1921 = alg_hold_top;
                                                (void)(alg_set_property(v_this, "Volatiles", alg_hold(alg_invoke(v_this, "ContainsTry", (Value[]){alg_hold(alg_list_keep(alg_hold(alg_list()), v_thestmt))}, 1))));
                                                alg_hold_top = rh_1921;
                                                (void)(alg_set_property(v_this, "Boxed", alg_hold(alg_invoke(v_this, "BoxesFor", (Value[]){alg_hold(alg_list_keep(alg_hold(alg_list()), v_thestmt))}, 1))));
                                                alg_hold_top = rh_1921;
                                                (void)(alg_set_property(v_this, "Cells", alg_hold(alg_list())));
                                                alg_hold_top = rh_1921;
                                                (void)(alg_hold(alg_invoke(v_this, "ExecuteHeld", (Value[]){v_thestmt, v_holds}, 2)));
                                                alg_hold_top = rh_1921;
                                                (void)(alg_set_property(v_this, "Boxed", alg_hold(alg_list())));
                                                alg_hold_top = rh_1921;
                                                (void)(alg_set_property(v_this, "Cells", alg_hold(alg_list())));
                                                alg_hold_top = rh_1921;
                                                (void)(alg_set_property(v_this, "Volatiles", alg_bool(false)));
                                                alg_hold_top = rh_1921;
                                            }
                                        } else {
                                            (void)(alg_hold(alg_invoke(v_this, "ExecuteHeld", (Value[]){v_thestmt, v_holds}, 2)));
                                        }
                                        alg_hold_top = rh_1920;
                                    }
                                }
                                alg_hold_top = rh_1919;
                            }
                            alg_root_top = rt_1918;
                        }
                        alg_root_top = rt_1917;
                    }
                    alg_hold_top = rh_1834;
                    (void)(alg_hold(alg_invoke(v_this, "PopLabels", NULL, 0)));
                    alg_hold_top = rh_1834;
                    (void)(alg_set_property(v_this, "AtTopLevel", alg_bool(false)));
                    alg_hold_top = rh_1834;
                    if (alg_truthy(v_ismain)) {
                        {
                            int32_t rt_1922 = alg_root_top;
                            int32_t rh_1923 = alg_hold_top;
                            Value v_initbody = alg_property(v_this, "MainBody");
                            (void)v_initbody;
                            alg_root(&v_initbody, 1);
                            alg_hold_top = rh_1923;
                            (void)(alg_set_property(v_this, "MainBody", alg_hold(alg_buffer(alg_int(0)))));
                            alg_hold_top = rh_1923;
                            Value v_inittemps = alg_property(v_this, "MainOrderTemps");
                            (void)v_inittemps;
                            alg_root(&v_inittemps, 1);
                            alg_hold_top = rh_1923;
                            (void)(alg_set_property(v_this, "MainOrderTemps", alg_int(0)));
                            alg_hold_top = rh_1923;
                            if (alg_truthy(alg_property(v_this, "EmitTests"))) {
                                (void)(alg_hold(alg_invoke(v_this, "EmitTestRunner", NULL, 0)));
                            }
                            alg_hold_top = rh_1923;
                            (void)((v_mainbodytext = alg_hold((q_114 = alg_hold(alg_invoke(v_this, "OrderTempDeclaration", (Value[]){alg_property(v_this, "MainOrderTemps")}, 1)), alg_add(q_114, alg_hold(alg_property(alg_property(v_this, "MainBody"), "Text")))))));
                            alg_hold_top = rh_1923;
                            (void)(alg_set_property(v_this, "MainBody", v_initbody));
                            alg_hold_top = rh_1923;
                            (void)(alg_set_property(v_this, "MainOrderTemps", v_inittemps));
                            alg_hold_top = rh_1923;
                            alg_root_top = rt_1922;
                        }
                    }
                    alg_hold_top = rh_1834;
                    (void)(alg_hold((q_115 = alg_hold(v_files), q_116 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name")))), alg_literal(".h"))), alg_invoke(q_115, "Put", (Value[]){q_116, alg_hold(alg_invoke(v_this, "UnitHeader", (Value[]){v_unit}, 1))}, 2))));
                    alg_hold_top = rh_1834;
                    (void)(alg_hold((q_117 = alg_hold(v_files), q_118 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name")))), alg_literal(".c"))), alg_invoke(q_117, "Put", (Value[]){q_118, alg_hold(alg_invoke(v_this, "UnitSource", (Value[]){v_unit, v_units, v_ismain, v_mainbodytext}, 4))}, 2))));
                    alg_hold_top = rh_1834;
                    alg_root_top = rt_1833;
                }
            }
        }
        alg_hold_top = rh_1831;
        alg_root_top = rt_1830;
    }
    alg_hold_top = rh_1778;
    Value ret_93 = v_files;
    alg_root_top = rt_base;
    return ret_93;
    alg_hold_top = rh_1778;
    Value ret_94 = alg_nil();
    alg_root_top = rt_base;
    return ret_94;
}

static Value m_cemitter_unitheader_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_unit = args[0];
    (void)v_unit;
    alg_root(&v_unit, 1);
    int32_t rh_1924 = alg_hold_top;
    Value v_guard = alg_nil();
    (void)v_guard;
    alg_root(&v_guard, 1);
    alg_hold_top = rh_1924;
    Value v_text = alg_nil();
    (void)v_text;
    alg_root(&v_text, 1);
    alg_hold_top = rh_1924;
    (void)((v_guard = alg_hold(alg_add(alg_hold(alg_add(alg_literal("ALG_"), alg_hold(alg_invoke(v_this, "Upper", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))}, 1)))), alg_literal("_H")))));
    alg_hold_top = rh_1924;
    (void)((v_text = alg_hold(alg_add(alg_literal("/* Generated from Algol-24.  Do not edit. */"), alg_char_value(10)))));
    alg_hold_top = rh_1924;
    (void)((v_text = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(v_text, alg_literal("#ifndef "))), alg_add(q_0, v_guard))), alg_char_value(10)))));
    alg_hold_top = rh_1924;
    (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(v_text, alg_literal("#define "))), alg_add(q_1, v_guard))), alg_char_value(10))), alg_char_value(10)))));
    alg_hold_top = rh_1924;
    (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(v_text, alg_literal("#include \"algol.h\""))), alg_char_value(10))), alg_char_value(10)))));
    alg_hold_top = rh_1924;
    (void)((v_text = alg_hold(alg_add(v_text, alg_property(v_this, "Header")))));
    alg_hold_top = rh_1924;
    (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(v_text, alg_literal("void init_"))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))))), alg_literal("(void);"))), alg_char_value(10)))));
    alg_hold_top = rh_1924;
    (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(v_text, alg_char_value(10))), alg_literal("#endif"))), alg_char_value(10)))));
    alg_hold_top = rh_1924;
    Value ret_95 = v_text;
    alg_root_top = rt_base;
    return ret_95;
    alg_hold_top = rh_1924;
    Value ret_96 = alg_nil();
    alg_root_top = rt_base;
    return ret_96;
}

static Value m_cemitter_unitsource_4_list_boolean_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_unit = args[0];
    (void)v_unit;
    alg_root(&v_unit, 1);
    Value v_units = alg_widen(args[1], "List");
    (void)v_units;
    alg_root(&v_units, 1);
    Value v_ismain = alg_widen(args[2], "Boolean");
    (void)v_ismain;
    alg_root(&v_ismain, 1);
    Value v_written = alg_widen(args[3], "String");
    (void)v_written;
    alg_root(&v_written, 1);
    int32_t rh_1925 = alg_hold_top;
    Value v_text = alg_nil();
    (void)v_text;
    alg_root(&v_text, 1);
    alg_hold_top = rh_1925;
    (void)((v_text = alg_hold(alg_add(alg_literal("/* Generated from Algol-24.  Do not edit. */"), alg_char_value(10)))));
    alg_hold_top = rh_1925;
    (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(v_text, alg_literal("#include \""))), alg_add(q_0, alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))))), alg_literal(".h\""))), alg_char_value(10)))));
    alg_hold_top = rh_1925;
    {
        int32_t rt_1926 = alg_root_top;
        Value loop_97 = alg_iterable(alg_hold(alg_property(v_unit, "Imports")));
        (void)loop_97;
        alg_root(&loop_97, 1);
        for (int32_t at_97 = 0; alg_iterable_more(loop_97, at_97); at_97++) {
            alg_safe_point();
            int32_t rt_1927 = alg_root_top;
            Value v_import = alg_iterable_at(loop_97, at_97);
            (void)v_import;
            alg_root(&v_import, 1);
            (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(v_text, alg_literal("#include \""))), alg_add(q_1, alg_hold(alg_str(v_import))))), alg_literal(".h\""))), alg_char_value(10)))));
            alg_root_top = rt_1927;
        }
        alg_root_top = rt_1926;
    }
    alg_hold_top = rh_1925;
    (void)((v_text = alg_hold(alg_add(v_text, alg_char_value(10)))));
    alg_hold_top = rh_1925;
    if (alg_truthy(alg_hold(alg_greater(alg_property(v_this, "Logicals"), alg_int(0))))) {
        (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(v_text, alg_literal("static ALG_PER_CARRIER Value or_slots["))), alg_add(q_2, alg_hold(alg_str(alg_property(v_this, "Logicals")))))), alg_literal("];"))), alg_char_value(10))), alg_char_value(10)))));
    }
    alg_hold_top = rh_1925;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(alg_property(v_this, "Declarations"), "Length")), alg_int(0))))) {
        (void)((v_text = alg_hold(alg_add(alg_hold((q_3 = alg_hold(v_text), alg_add(q_3, alg_hold(alg_property(alg_property(v_this, "Declarations"), "Text"))))), alg_char_value(10)))));
    }
    alg_hold_top = rh_1925;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(alg_property(v_this, "Functions"), "Length")), alg_int(0))))) {
        (void)((v_text = alg_hold((q_4 = alg_hold(v_text), alg_add(q_4, alg_hold(alg_property(alg_property(v_this, "Functions"), "Text")))))));
    }
    alg_hold_top = rh_1925;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(alg_property(v_this, "RootSymbols"), "Length")), alg_int(0))))) {
        {
            int32_t rh_1928 = alg_hold_top;
            (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(v_text, alg_literal("static Value *roots_"))), alg_add(q_5, alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))))), alg_literal("[] = {"))), alg_char_value(10)))));
            alg_hold_top = rh_1928;
            {
                int32_t rt_1929 = alg_root_top;
                Value loop_98 = alg_iterable(alg_property(v_this, "RootSymbols"));
                (void)loop_98;
                alg_root(&loop_98, 1);
                for (int32_t at_98 = 0; alg_iterable_more(loop_98, at_98); at_98++) {
                    alg_safe_point();
                    int32_t rt_1930 = alg_root_top;
                    Value v_each = alg_iterable_at(loop_98, at_98);
                    (void)v_each;
                    alg_root(&v_each, 1);
                    (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(v_text, alg_literal("    &"))), alg_add(q_6, alg_hold(alg_str(v_each))))), alg_char_value(44))), alg_char_value(10)))));
                    alg_root_top = rt_1930;
                }
                alg_root_top = rt_1929;
            }
            alg_hold_top = rh_1928;
            (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(v_text, alg_literal("};"))), alg_char_value(10))), alg_char_value(10)))));
            alg_hold_top = rh_1928;
        }
    }
    alg_hold_top = rh_1925;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(alg_property(v_this, "CarrierSymbols"), "Length")), alg_int(0))))) {
        {
            int32_t rt_1931 = alg_root_top;
            int32_t rh_1932 = alg_hold_top;
            (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_8 = alg_hold(alg_add(alg_hold((q_7 = alg_hold(alg_add(v_text, alg_literal("static ALG_PER_CARRIER Value *carrier_roots_"))), alg_add(q_7, alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))))), alg_char_value(91))), alg_add(q_8, alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "CarrierSymbols"), "Length"))))))), alg_literal("];"))), alg_char_value(10))), alg_char_value(10)))));
            alg_hold_top = rh_1932;
            (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_9 = alg_hold(alg_add(v_text, alg_literal("static void fill_carrier_roots_"))), alg_add(q_9, alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))))), alg_literal("(void) {"))), alg_char_value(10)))));
            alg_hold_top = rh_1932;
            Value v_at = alg_int(0);
            (void)v_at;
            alg_root(&v_at, 1);
            alg_hold_top = rh_1932;
            {
                int32_t rt_1933 = alg_root_top;
                Value loop_99 = alg_iterable(alg_property(v_this, "CarrierSymbols"));
                (void)loop_99;
                alg_root(&loop_99, 1);
                for (int32_t at_99 = 0; alg_iterable_more(loop_99, at_99); at_99++) {
                    alg_safe_point();
                    int32_t rt_1934 = alg_root_top;
                    Value v_each = alg_iterable_at(loop_99, at_99);
                    (void)v_each;
                    alg_root(&v_each, 1);
                    {
                        int32_t rh_1935 = alg_hold_top;
                        (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_12 = alg_hold(alg_add(alg_hold((q_11 = alg_hold(alg_add(alg_hold((q_10 = alg_hold(alg_add(v_text, alg_literal("    carrier_roots_"))), alg_add(q_10, alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))))), alg_char_value(91))), alg_add(q_11, alg_hold(alg_str(v_at))))), alg_literal("] = &"))), alg_add(q_12, alg_hold(alg_str(v_each))))), alg_char_value(59))), alg_char_value(10)))));
                        alg_hold_top = rh_1935;
                        (void)((v_at = alg_hold(alg_add(v_at, alg_int(1)))));
                        alg_hold_top = rh_1935;
                    }
                    alg_root_top = rt_1934;
                }
                alg_root_top = rt_1933;
            }
            alg_hold_top = rh_1932;
            (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_14 = alg_hold(alg_add(alg_hold((q_13 = alg_hold(alg_add(v_text, alg_literal("    alg_carrier_roots(carrier_roots_"))), alg_add(q_13, alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))))), alg_literal(", "))), alg_add(q_14, alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "CarrierSymbols"), "Length"))))))), alg_literal(");"))), alg_char_value(10)))));
            alg_hold_top = rh_1932;
            (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(v_text, alg_char_value(125))), alg_char_value(10))), alg_char_value(10)))));
            alg_hold_top = rh_1932;
            alg_root_top = rt_1931;
        }
    }
    alg_hold_top = rh_1925;
    (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_15 = alg_hold(alg_add(v_text, alg_literal("void init_"))), alg_add(q_15, alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))))), alg_literal("(void) {"))), alg_char_value(10)))));
    alg_hold_top = rh_1925;
    (void)((v_text = alg_hold((q_16 = alg_hold(v_text), alg_add(q_16, alg_hold(alg_invoke(v_this, "OrderTempDeclaration", (Value[]){alg_property(v_this, "MainOrderTemps")}, 1)))))));
    alg_hold_top = rh_1925;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(alg_property(v_this, "RootSymbols"), "Length")), alg_int(0))))) {
        (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_18 = alg_hold(alg_add(alg_hold((q_17 = alg_hold(alg_add(v_text, alg_literal("    alg_roots(roots_"))), alg_add(q_17, alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))))), alg_literal(", "))), alg_add(q_18, alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "RootSymbols"), "Length"))))))), alg_literal(");"))), alg_char_value(10)))));
    }
    alg_hold_top = rh_1925;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(alg_property(v_this, "CarrierSymbols"), "Length")), alg_int(0))))) {
        {
            int32_t rh_1936 = alg_hold_top;
            (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_19 = alg_hold(alg_add(v_text, alg_literal("    alg_carrier_roots_filler(fill_carrier_roots_"))), alg_add(q_19, alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))))), alg_literal(");"))), alg_char_value(10)))));
            alg_hold_top = rh_1936;
            (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_20 = alg_hold(alg_add(v_text, alg_literal("    fill_carrier_roots_"))), alg_add(q_20, alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))))), alg_literal("();"))), alg_char_value(10)))));
            alg_hold_top = rh_1936;
        }
    }
    alg_hold_top = rh_1925;
    (void)((v_text = alg_hold((q_21 = alg_hold(v_text), alg_add(q_21, alg_hold(alg_property(alg_property(v_this, "Shells"), "Text")))))));
    alg_hold_top = rh_1925;
    (void)((v_text = alg_hold((q_22 = alg_hold(v_text), alg_add(q_22, alg_hold(alg_property(alg_property(v_this, "Setup"), "Text")))))));
    alg_hold_top = rh_1925;
    (void)((v_text = alg_hold((q_23 = alg_hold(v_text), alg_add(q_23, alg_hold(alg_property(alg_property(v_this, "MainBody"), "Text")))))));
    alg_hold_top = rh_1925;
    (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(v_text, alg_char_value(125))), alg_char_value(10)))));
    alg_hold_top = rh_1925;
    if (alg_truthy(v_ismain)) {
        {
            int32_t rh_1937 = alg_hold_top;
            (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(v_text, alg_char_value(10))), alg_literal("int main(int argc, char **argv) {"))), alg_char_value(10)))));
            alg_hold_top = rh_1937;
            (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(v_text, alg_literal("    alg_set_arguments(argc, argv);"))), alg_char_value(10)))));
            alg_hold_top = rh_1937;
            (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_24 = alg_hold(alg_add(v_text, alg_literal("    init_"))), alg_add(q_24, alg_hold(alg_str(alg_hold(alg_property(v_unit, "Name"))))))), alg_literal("();"))), alg_char_value(10)))));
            alg_hold_top = rh_1937;
            (void)((v_text = alg_hold(alg_add(v_text, v_written))));
            alg_hold_top = rh_1937;
            (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(v_text, alg_literal("    return 0;"))), alg_char_value(10))), alg_char_value(125))), alg_char_value(10)))));
            alg_hold_top = rh_1937;
        }
    }
    alg_hold_top = rh_1925;
    Value ret_100 = v_text;
    alg_root_top = rt_base;
    return ret_100;
    alg_hold_top = rh_1925;
    Value ret_101 = alg_nil();
    alg_root_top = rt_base;
    return ret_101;
}

static Value m_cemitter_upper_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_text = alg_widen(args[0], "String");
    (void)v_text;
    alg_root(&v_text, 1);
    int32_t rh_1938 = alg_hold_top;
    Value v_result = alg_nil();
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_1938;
    (void)((v_result = alg_literal("")));
    alg_hold_top = rh_1938;
    {
        int32_t rt_1939 = alg_root_top;
        int32_t rh_1940 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_1940;
        {
            int32_t rh_1941 = alg_hold_top;
            for (; (alg_hold_top = rh_1941, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_text_length(v_text))))))); (alg_hold_top = rh_1941, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_1942 = alg_root_top;
                    int32_t rh_1943 = alg_hold_top;
                    Value v_c = alg_hold(alg_subscript_get(v_text, v_i));
                    (void)v_c;
                    alg_root(&v_c, 1);
                    alg_hold_top = rh_1943;
                    if (alg_truthy(alg_hold(alg_greater_equal(v_c, alg_char_value(97))))) {
                        if (alg_truthy(alg_hold(alg_less_equal(v_c, alg_char_value(122))))) {
                            (void)((v_c = alg_hold(alg_char(alg_hold(alg_subtract(alg_hold(alg_ord(v_c)), alg_int(32)))))));
                        }
                    }
                    alg_hold_top = rh_1943;
                    (void)((v_result = alg_hold(alg_add(v_result, v_c))));
                    alg_hold_top = rh_1943;
                    alg_root_top = rt_1942;
                }
            }
        }
        alg_hold_top = rh_1940;
        alg_root_top = rt_1939;
    }
    alg_hold_top = rh_1938;
    Value ret_102 = v_result;
    alg_root_top = rt_base;
    return ret_102;
    alg_hold_top = rh_1938;
    Value ret_103 = alg_nil();
    alg_root_top = rt_base;
    return ret_103;
}

static Value m_cemitter_emittestrunner_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_1944 = alg_hold_top;
    Value v_files = alg_nil();
    (void)v_files;
    alg_root(&v_files, 1);
    alg_hold_top = rh_1944;
    {
        int32_t rt_1945 = alg_root_top;
        Value loop_104 = alg_iterable(alg_property(v_this, "TestSymbols"));
        (void)loop_104;
        alg_root(&loop_104, 1);
        for (int32_t at_104 = 0; alg_iterable_more(loop_104, at_104); at_104++) {
            alg_safe_point();
            int32_t rt_1946 = alg_root_top;
            Value v_testsymbol = alg_iterable_at(loop_104, at_104);
            (void)v_testsymbol;
            alg_root(&v_testsymbol, 1);
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Declarations")), alg_invoke(q_0, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Value "), alg_hold(alg_str(v_testsymbol)))), alg_literal("(Value *cells, Value *args, int32_t count);"))), alg_char_value(10)))}, 1))));
            alg_root_top = rt_1946;
        }
        alg_root_top = rt_1945;
    }
    alg_hold_top = rh_1944;
    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "MainBody")), alg_invoke(q_2, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    alg_test_begin("), alg_hold(alg_str(alg_hold(alg_property(alg_property(v_this, "Tests"), "Length")))))), alg_literal(", "))), alg_add(q_1, alg_hold(f_quotec(NULL, (Value[]){alg_property(v_this, "SourceFile")}, 1))))), alg_literal(");"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_1944;
    (void)((v_files = alg_hold(alg_list())));
    alg_hold_top = rh_1944;
    {
        int32_t rt_1947 = alg_root_top;
        Value loop_105 = alg_iterable(alg_property(v_this, "TestFiles"));
        (void)loop_105;
        alg_root(&loop_105, 1);
        for (int32_t at_105 = 0; alg_iterable_more(loop_105, at_105); at_105++) {
            alg_safe_point();
            int32_t rt_1948 = alg_root_top;
            Value v_testfile = alg_iterable_at(loop_105, at_105);
            (void)v_testfile;
            alg_root(&v_testfile, 1);
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_files, "Contains", (Value[]){v_testfile}, 1)))))) {
                (void)(alg_hold(alg_invoke(v_files, "Add", (Value[]){v_testfile}, 1)));
            }
            alg_root_top = rt_1948;
        }
        alg_root_top = rt_1947;
    }
    alg_hold_top = rh_1944;
    {
        int32_t rt_1949 = alg_root_top;
        Value loop_106 = alg_iterable(v_files);
        (void)loop_106;
        alg_root(&loop_106, 1);
        for (int32_t at_106 = 0; alg_iterable_more(loop_106, at_106); at_106++) {
            alg_safe_point();
            int32_t rt_1950 = alg_root_top;
            Value v_file = alg_iterable_at(loop_106, at_106);
            (void)v_file;
            alg_root(&v_file, 1);
            {
                int32_t rt_1951 = alg_root_top;
                int32_t rh_1952 = alg_hold_top;
                (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "MainBody")), alg_invoke(q_3, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("    alg_test_file("), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(v_file))}, 1)))), alg_literal(");"))), alg_char_value(10)))}, 1))));
                alg_hold_top = rh_1952;
                Value v_ordered = alg_hold(alg_list());
                (void)v_ordered;
                alg_root(&v_ordered, 1);
                alg_hold_top = rh_1952;
                {
                    int32_t rt_1953 = alg_root_top;
                    int32_t rh_1954 = alg_hold_top;
                    Value v_i = alg_int(0);
                    (void)v_i;
                    alg_root(&v_i, 1);
                    alg_hold_top = rh_1954;
                    {
                        int32_t rh_1955 = alg_hold_top;
                        for (; (alg_hold_top = rh_1955, alg_truthy(alg_hold((q_4 = alg_hold(v_i), alg_less(q_4, alg_hold(alg_property(alg_property(v_this, "Tests"), "Length"))))))); (alg_hold_top = rh_1955, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                            alg_safe_point();
                            if (alg_truthy(alg_hold((q_5 = alg_hold(alg_subscript_get(alg_property(v_this, "TestFiles"), v_i)), alg_equal(q_5, v_file))))) {
                                (void)(alg_hold(alg_invoke(v_ordered, "Add", (Value[]){v_i}, 1)));
                            }
                        }
                    }
                    alg_hold_top = rh_1954;
                    alg_root_top = rt_1953;
                }
                alg_hold_top = rh_1952;
                {
                    int32_t rt_1956 = alg_root_top;
                    int32_t rh_1957 = alg_hold_top;
                    Value v_a = alg_int(0);
                    (void)v_a;
                    alg_root(&v_a, 1);
                    alg_hold_top = rh_1957;
                    {
                        int32_t rh_1958 = alg_hold_top;
                        for (; (alg_hold_top = rh_1958, alg_truthy(alg_hold((q_6 = alg_hold(v_a), alg_less(q_6, alg_hold(alg_property(v_ordered, "Length"))))))); (alg_hold_top = rh_1958, (v_a = alg_hold(alg_add(v_a, alg_int(1)))))) {
                            alg_safe_point();
                            {
                                int32_t rt_1959 = alg_root_top;
                                int32_t rh_1960 = alg_hold_top;
                                Value v_b = alg_hold(alg_add(v_a, alg_int(1)));
                                (void)v_b;
                                alg_root(&v_b, 1);
                                alg_hold_top = rh_1960;
                                {
                                    int32_t rh_1961 = alg_hold_top;
                                    for (; (alg_hold_top = rh_1961, alg_truthy(alg_hold((q_7 = alg_hold(v_b), alg_less(q_7, alg_hold(alg_property(v_ordered, "Length"))))))); (alg_hold_top = rh_1961, (v_b = alg_hold(alg_add(v_b, alg_int(1)))))) {
                                        alg_safe_point();
                                        if (alg_truthy(alg_hold((q_10 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold((q_8 = alg_hold(alg_property(v_this, "Tests")), alg_subscript_get(q_8, alg_hold(alg_subscript_get(v_ordered, v_b))))), "Name")), "Lexeme")))), alg_less(q_10, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold((q_9 = alg_hold(alg_property(v_this, "Tests")), alg_subscript_get(q_9, alg_hold(alg_subscript_get(v_ordered, v_a))))), "Name")), "Lexeme"))))))))) {
                                            {
                                                int32_t rt_1962 = alg_root_top;
                                                int32_t rh_1963 = alg_hold_top;
                                                Value v_swap = alg_hold(alg_subscript_get(v_ordered, v_a));
                                                (void)v_swap;
                                                alg_root(&v_swap, 1);
                                                alg_hold_top = rh_1963;
                                                (void)(alg_hold((q_11 = alg_hold(v_ordered), q_12 = alg_hold(v_a), alg_subscript_set(q_11, q_12, alg_hold(alg_subscript_get(v_ordered, v_b))))));
                                                alg_hold_top = rh_1963;
                                                (void)(alg_hold(alg_subscript_set(v_ordered, v_b, v_swap)));
                                                alg_hold_top = rh_1963;
                                                alg_root_top = rt_1962;
                                            }
                                        }
                                    }
                                }
                                alg_hold_top = rh_1960;
                                alg_root_top = rt_1959;
                            }
                        }
                    }
                    alg_hold_top = rh_1957;
                    alg_root_top = rt_1956;
                }
                alg_hold_top = rh_1952;
                {
                    int32_t rt_1964 = alg_root_top;
                    Value loop_107 = alg_iterable(v_ordered);
                    (void)loop_107;
                    alg_root(&loop_107, 1);
                    for (int32_t at_107 = 0; alg_iterable_more(loop_107, at_107); at_107++) {
                        alg_safe_point();
                        int32_t rt_1965 = alg_root_top;
                        Value v_each = alg_iterable_at(loop_107, at_107);
                        (void)v_each;
                        alg_root(&v_each, 1);
                        (void)(alg_hold((q_14 = alg_hold(alg_property(v_this, "MainBody")), alg_invoke(q_14, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_13 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    alg_test_run("), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_subscript_get(alg_property(v_this, "Tests"), v_each)), "Name")), "Literal"))))}, 1)))), alg_literal(", "))), alg_add(q_13, alg_hold(alg_str(alg_hold(alg_subscript_get(alg_property(v_this, "TestSymbols"), v_each))))))), alg_literal(");"))), alg_char_value(10)))}, 1))));
                        alg_root_top = rt_1965;
                    }
                    alg_root_top = rt_1964;
                }
                alg_hold_top = rh_1952;
                (void)(alg_hold((q_15 = alg_hold(alg_property(v_this, "MainBody")), alg_invoke(q_15, "Append", (Value[]){alg_hold(alg_add(alg_literal("    alg_test_end_file();"), alg_char_value(10)))}, 1))));
                alg_hold_top = rh_1952;
                alg_root_top = rt_1951;
            }
            alg_root_top = rt_1950;
        }
        alg_root_top = rt_1949;
    }
    alg_hold_top = rh_1944;
    (void)(alg_hold((q_16 = alg_hold(alg_property(v_this, "MainBody")), alg_invoke(q_16, "Append", (Value[]){alg_hold(alg_add(alg_literal("    return alg_test_summary();"), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_1944;
    Value ret_108 = alg_nil();
    alg_root_top = rt_base;
    return ret_108;
}

static Value m_cemitter_execute_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1966 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_thestmt, "Accept", (Value[]){v_this}, 1)));
    alg_hold_top = rh_1966;
    Value ret_109 = alg_nil();
    alg_root_top = rt_base;
    return ret_109;
}

static Value m_cemitter_evaluate_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_1967 = alg_hold_top;
    Value v_text = alg_nil();
    (void)v_text;
    alg_root(&v_text, 1);
    alg_hold_top = rh_1967;
    (void)((v_text = alg_hold(alg_cast_kind(alg_invoke(v_theexpr, "Accept", (Value[]){v_this}, 1), ALG_KIND_STRING, "String"))));
    alg_hold_top = rh_1967;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Cast")), alg_literal(""))))) {
        {
            int32_t rt_1968 = alg_root_top;
            int32_t rh_1969 = alg_hold_top;
            Value v_kind = alg_hold(alg_invoke(v_this, "ResolvedKind", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Cast"))))}, 1));
            (void)v_kind;
            alg_root(&v_kind, 1);
            alg_hold_top = rh_1969;
            if (alg_truthy(alg_hold(alg_not_equal(v_kind, alg_literal(""))))) {
                (void)((v_text = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_cast_kind("), v_text)), alg_literal(", "))), alg_add(q_0, v_kind))), alg_literal(", "))), alg_add(q_1, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Cast"))))}, 1))))), alg_char_value(41)))));
            } else {
                {
                    int32_t rt_1970 = alg_root_top;
                    int32_t rh_1971 = alg_hold_top;
                    Value v_handle = alg_hold(alg_invoke(v_this, "ResolvedClass", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Cast"))))}, 1));
                    (void)v_handle;
                    alg_root(&v_handle, 1);
                    alg_hold_top = rh_1971;
                    if (alg_truthy(alg_hold(alg_not_equal(v_handle, alg_literal(""))))) {
                        (void)((v_text = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_cast_class("), v_text)), alg_literal(", "))), alg_add(q_2, v_handle))), alg_literal(", "))), alg_add(q_3, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Cast"))))}, 1))))), alg_char_value(41)))));
                    } else {
                        (void)((v_text = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_cast("), v_text)), alg_literal(", "))), alg_add(q_4, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Cast"))))}, 1))))), alg_char_value(41)))));
                    }
                    alg_hold_top = rh_1971;
                    alg_root_top = rt_1970;
                }
            }
            alg_hold_top = rh_1969;
            alg_root_top = rt_1968;
        }
    }
    alg_hold_top = rh_1967;
    if (alg_truthy(alg_hold((or_slots[30] = alg_hold(alg_invoke(v_this, "NeedsHold", (Value[]){v_theexpr}, 1)), !alg_truthy(or_slots[30]) ? or_slots[30] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "VoidCall", (Value[]){v_text}, 1)))))))) {
        Value ret_110 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_hold("), v_text)), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_110;
    }
    alg_hold_top = rh_1967;
    Value ret_111 = v_text;
    alg_root_top = rt_base;
    return ret_111;
    alg_hold_top = rh_1967;
    Value ret_112 = alg_nil();
    alg_root_top = rt_base;
    return ret_112;
}

static Value m_cemitter_emittest_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_1972 = alg_hold_top;
    Value v_symbol = alg_nil();
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    alg_hold_top = rh_1972;
    (void)((v_symbol = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("t_"), alg_property(v_this, "UnitName"))), alg_char_value(95))), alg_add(q_0, alg_hold(alg_str(alg_property(v_this, "UnitTests"))))))));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "UnitTests", alg_hold(alg_add(alg_property(v_this, "UnitTests"), alg_int(1)))));
    alg_hold_top = rh_1972;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Tests"), "Add", (Value[]){v_thestmt}, 1)));
    alg_hold_top = rh_1972;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "TestFiles"), "Add", (Value[]){alg_property(v_this, "CurrentFile")}, 1)));
    alg_hold_top = rh_1972;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "TestSymbols"), "Add", (Value[]){v_symbol}, 1)));
    alg_hold_top = rh_1972;
    Value v_enclosingtarget = alg_property(v_this, "Target");
    (void)v_enclosingtarget;
    alg_root(&v_enclosingtarget, 1);
    alg_hold_top = rh_1972;
    Value v_enclosingbody = alg_property(v_this, "Body");
    (void)v_enclosingbody;
    alg_root(&v_enclosingbody, 1);
    alg_hold_top = rh_1972;
    Value v_enclosinglocals = alg_property(v_this, "Locals");
    (void)v_enclosinglocals;
    alg_root(&v_enclosinglocals, 1);
    alg_hold_top = rh_1972;
    Value v_enclosingtop = alg_property(v_this, "AtTopLevel");
    (void)v_enclosingtop;
    alg_root(&v_enclosingtop, 1);
    alg_hold_top = rh_1972;
    Value v_enclosingvolatiles = alg_property(v_this, "Volatiles");
    (void)v_enclosingvolatiles;
    alg_root(&v_enclosingvolatiles, 1);
    alg_hold_top = rh_1972;
    Value v_enclosingdepth = alg_property(v_this, "Depth");
    (void)v_enclosingdepth;
    alg_root(&v_enclosingdepth, 1);
    alg_hold_top = rh_1972;
    Value v_enclosingboxed = alg_property(v_this, "Boxed");
    (void)v_enclosingboxed;
    alg_root(&v_enclosingboxed, 1);
    alg_hold_top = rh_1972;
    Value v_enclosingcaptured = alg_property(v_this, "Captured");
    (void)v_enclosingcaptured;
    alg_root(&v_enclosingcaptured, 1);
    alg_hold_top = rh_1972;
    Value v_enclosingcells = alg_property(v_this, "Cells");
    (void)v_enclosingcells;
    alg_root(&v_enclosingcells, 1);
    alg_hold_top = rh_1972;
    Value v_enclosingframeroots = alg_property(v_this, "FrameRoots");
    (void)v_enclosingframeroots;
    alg_root(&v_enclosingframeroots, 1);
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "FrameRoots", alg_literal("rt_base")));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Target", alg_literal("body")));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Body", alg_hold(alg_buffer(alg_int(0)))));
    alg_hold_top = rh_1972;
    Value v_enclosingordertemps = alg_property(v_this, "OrderTemps");
    (void)v_enclosingordertemps;
    alg_root(&v_enclosingordertemps, 1);
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "OrderTemps", alg_int(0)));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Depth", alg_int(1)));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "AtTopLevel", alg_bool(false)));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Volatiles", alg_hold(alg_invoke(v_this, "ContainsTry", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1))));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Boxed", alg_hold(alg_invoke(v_this, "BoxesFor", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1))));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Captured", alg_hold(alg_map())));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Cells", alg_hold(alg_list())));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Locals", alg_hold(alg_list())));
    alg_hold_top = rh_1972;
    Value v_enclosingtrydepth = alg_property(v_this, "TryDepth");
    (void)v_enclosingtrydepth;
    alg_root(&v_enclosingtrydepth, 1);
    alg_hold_top = rh_1972;
    Value v_enclosinglooptry = alg_property(v_this, "LoopTryDepth");
    (void)v_enclosinglooptry;
    alg_root(&v_enclosinglooptry, 1);
    alg_hold_top = rh_1972;
    Value v_enclosingendings = alg_property(v_this, "TryEndings");
    (void)v_enclosingendings;
    alg_root(&v_enclosingendings, 1);
    alg_hold_top = rh_1972;
    Value v_enclosingframed = alg_property(v_this, "TryFramed");
    (void)v_enclosingframed;
    alg_root(&v_enclosingframed, 1);
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "TryDepth", alg_int(0)));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "LoopTryDepth", alg_int(0)));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "TryEndings", alg_hold(alg_hold(alg_list()))));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "TryFramed", alg_hold(alg_hold(alg_list()))));
    alg_hold_top = rh_1972;
    Value v_enclosingnestedin = alg_property(v_this, "NestedIn");
    (void)v_enclosingnestedin;
    alg_root(&v_enclosingnestedin, 1);
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "NestedIn", v_symbol));
    alg_hold_top = rh_1972;
    (void)(alg_hold(alg_invoke(v_this, "HoistCells", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
    alg_hold_top = rh_1972;
    (void)(alg_hold(alg_invoke(v_this, "PushLabels", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
    alg_hold_top = rh_1972;
    Value v_holds = alg_hold(alg_invoke(v_this, "OpenHolds", NULL, 0));
    (void)v_holds;
    alg_root(&v_holds, 1);
    alg_hold_top = rh_1972;
    {
        int32_t rt_1973 = alg_root_top;
        Value loop_113 = alg_iterable(alg_hold(alg_property(v_thestmt, "Body")));
        (void)loop_113;
        alg_root(&loop_113, 1);
        for (int32_t at_113 = 0; alg_iterable_more(loop_113, at_113); at_113++) {
            alg_safe_point();
            int32_t rt_1974 = alg_root_top;
            Value v_each = alg_iterable_at(loop_113, at_113);
            (void)v_each;
            alg_root(&v_each, 1);
            (void)(alg_hold(alg_invoke(v_this, "ExecuteHeld", (Value[]){v_each, v_holds}, 2)));
            alg_root_top = rt_1974;
        }
        alg_root_top = rt_1973;
    }
    alg_hold_top = rh_1972;
    (void)(alg_hold(alg_invoke(v_this, "PopLabels", NULL, 0)));
    alg_hold_top = rh_1972;
    Value v_written = alg_hold(alg_property(alg_property(v_this, "Body"), "Text"));
    (void)v_written;
    alg_root(&v_written, 1);
    alg_hold_top = rh_1972;
    Value v_orderdeclaration = alg_hold(alg_invoke(v_this, "OrderTempDeclaration", (Value[]){alg_property(v_this, "OrderTemps")}, 1));
    (void)v_orderdeclaration;
    alg_root(&v_orderdeclaration, 1);
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "OrderTemps", v_enclosingordertemps));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Target", v_enclosingtarget));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Body", v_enclosingbody));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Locals", v_enclosinglocals));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "AtTopLevel", v_enclosingtop));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Volatiles", v_enclosingvolatiles));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Depth", v_enclosingdepth));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Boxed", v_enclosingboxed));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Captured", v_enclosingcaptured));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "Cells", v_enclosingcells));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "TryDepth", v_enclosingtrydepth));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "LoopTryDepth", v_enclosinglooptry));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "TryEndings", alg_cast_kind(v_enclosingendings, ALG_KIND_LIST, "List")));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "TryFramed", alg_cast_kind(v_enclosingframed, ALG_KIND_LIST, "List")));
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "NestedIn", v_enclosingnestedin));
    alg_hold_top = rh_1972;
    Value v_base = alg_property(v_this, "FrameRoots");
    (void)v_base;
    alg_root(&v_base, 1);
    alg_hold_top = rh_1972;
    (void)(alg_set_property(v_this, "FrameRoots", v_enclosingframeroots));
    alg_hold_top = rh_1972;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Declarations")), alg_invoke(q_1, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Value "), v_symbol)), alg_literal("(Value *cells, Value *args, int32_t count);"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_1972;
    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_2, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Value "), v_symbol)), alg_literal("(Value *cells, Value *args, int32_t count) {"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_1972;
    (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_3, "Append", (Value[]){alg_hold(alg_add(alg_literal("    (void)cells; (void)args; (void)count;"), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_1972;
    (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_4, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("    int32_t "), v_base)), alg_literal(" = alg_root_top;"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_1972;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Functions"), "Append", (Value[]){v_orderdeclaration}, 1)));
    alg_hold_top = rh_1972;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Functions"), "Append", (Value[]){v_written}, 1)));
    alg_hold_top = rh_1972;
    (void)(alg_hold((q_5 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_5, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("    alg_root_top = "), v_base)), alg_char_value(59))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_1972;
    (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_6, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("    return alg_nil();"), alg_char_value(10))), alg_char_value(125))), alg_char_value(10))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_1972;
    Value ret_114 = alg_nil();
    alg_root_top = rt_base;
    return ret_114;
}

static Value m_cemitter_refusebarebinding_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_body = args[0];
    (void)v_body;
    alg_root(&v_body, 1);
    int32_t rh_1975 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[31] = alg_is_class(v_body, k_varstmt), alg_truthy(or_slots[31]) ? or_slots[31] : alg_is_class(v_body, k_vargroupstmt))))) {
        (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_literal("A 'var' as an unbraced branch or loop body")}, 1)));
    }
    alg_hold_top = rh_1975;
    Value ret_115 = alg_nil();
    alg_root_top = rt_base;
    return ret_115;
}

static Value m_cemitter_declaresnested_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_1976 = alg_hold_top;
    {
        int32_t rt_1977 = alg_root_top;
        Value loop_116 = alg_iterable(v_statements);
        (void)loop_116;
        alg_root(&loop_116, 1);
        for (int32_t at_116 = 0; alg_iterable_more(loop_116, at_116); at_116++) {
            alg_safe_point();
            int32_t rt_1978 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_116, at_116);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_1979 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_thestmt, k_functionstmt))) {
                    Value ret_117 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_117;
                }
                alg_hold_top = rh_1979;
                if (alg_truthy(alg_hold((or_slots[32] = alg_is_class(v_thestmt, k_blockstmt), !alg_truthy(or_slots[32]) ? or_slots[32] : alg_hold(alg_invoke(v_this, "DeclaresNested", (Value[]){alg_hold(alg_property(v_thestmt, "Statements"))}, 1)))))) {
                    Value ret_118 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_118;
                }
                alg_hold_top = rh_1979;
                if (alg_truthy(alg_hold((or_slots[33] = alg_is_class(v_thestmt, k_whilestmt), !alg_truthy(or_slots[33]) ? or_slots[33] : alg_hold(alg_invoke(v_this, "DeclaresNested", (Value[]){alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "Body"))))}, 1)))))) {
                    Value ret_119 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_119;
                }
                alg_hold_top = rh_1979;
                if (alg_truthy(alg_hold((or_slots[34] = alg_is_class(v_thestmt, k_forinstmt), !alg_truthy(or_slots[34]) ? or_slots[34] : alg_hold(alg_invoke(v_this, "DeclaresNested", (Value[]){alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "Body"))))}, 1)))))) {
                    Value ret_120 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_120;
                }
                alg_hold_top = rh_1979;
                if (alg_truthy(alg_hold((or_slots[35] = alg_is_class(v_thestmt, k_labelstmt), !alg_truthy(or_slots[35]) ? or_slots[35] : alg_hold(alg_invoke(v_this, "DeclaresNested", (Value[]){alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "Inner"))))}, 1)))))) {
                    Value ret_121 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_121;
                }
                alg_hold_top = rh_1979;
                if (alg_truthy(alg_is_class(v_thestmt, k_ifstmt))) {
                    {
                        int32_t rh_1980 = alg_hold_top;
                        if (alg_truthy(alg_hold(alg_invoke(v_this, "DeclaresNested", (Value[]){alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "ThenBranch"))))}, 1)))) {
                            Value ret_122 = alg_bool(true);
                            alg_root_top = rt_base;
                            return ret_122;
                        }
                        alg_hold_top = rh_1980;
                        if (alg_truthy(alg_hold((or_slots[36] = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "ElseBranch")), alg_nil())), !alg_truthy(or_slots[36]) ? or_slots[36] : alg_hold(alg_invoke(v_this, "DeclaresNested", (Value[]){alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "ElseBranch"))))}, 1)))))) {
                            Value ret_123 = alg_bool(true);
                            alg_root_top = rt_base;
                            return ret_123;
                        }
                        alg_hold_top = rh_1980;
                    }
                }
                alg_hold_top = rh_1979;
                if (alg_truthy(alg_is_class(v_thestmt, k_trystmt))) {
                    {
                        int32_t rt_1981 = alg_root_top;
                        int32_t rh_1982 = alg_hold_top;
                        if (alg_truthy(alg_hold(alg_invoke(v_this, "DeclaresNested", (Value[]){alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "TryBlock"))))}, 1)))) {
                            Value ret_124 = alg_bool(true);
                            alg_root_top = rt_base;
                            return ret_124;
                        }
                        alg_hold_top = rh_1982;
                        Value v_handlers = alg_hold(alg_invoke(alg_hold(alg_property(v_thestmt, "Handlers")), "Values", NULL, 0));
                        (void)v_handlers;
                        alg_root(&v_handlers, 1);
                        alg_hold_top = rh_1982;
                        {
                            int32_t rt_1983 = alg_root_top;
                            Value loop_125 = alg_iterable(v_handlers);
                            (void)loop_125;
                            alg_root(&loop_125, 1);
                            for (int32_t at_125 = 0; alg_iterable_more(loop_125, at_125); at_125++) {
                                alg_safe_point();
                                int32_t rt_1984 = alg_root_top;
                                Value v_handler = alg_iterable_at(loop_125, at_125);
                                (void)v_handler;
                                alg_root(&v_handler, 1);
                                if (alg_truthy(alg_hold(alg_invoke(v_this, "DeclaresNested", (Value[]){alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_handler, "Body"))))}, 1)))) {
                                    Value ret_126 = alg_bool(true);
                                    alg_root_top = rt_base;
                                    return ret_126;
                                }
                                alg_root_top = rt_1984;
                            }
                            alg_root_top = rt_1983;
                        }
                        alg_hold_top = rh_1982;
                        alg_root_top = rt_1981;
                    }
                }
                alg_hold_top = rh_1979;
            }
            alg_root_top = rt_1978;
        }
        alg_root_top = rt_1977;
    }
    alg_hold_top = rh_1976;
    Value ret_127 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_127;
    alg_hold_top = rh_1976;
    Value ret_128 = alg_nil();
    alg_root_top = rt_base;
    return ret_128;
}

static Value m_cemitter_addonce_2_list_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_names = alg_widen(args[0], "List");
    (void)v_names;
    alg_root(&v_names, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_1985 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_names, "Contains", (Value[]){v_name}, 1)))))) {
        (void)(alg_hold(alg_invoke(v_names, "Add", (Value[]){v_name}, 1)));
    }
    alg_hold_top = rh_1985;
    Value ret_129 = alg_nil();
    alg_root_top = rt_base;
    return ret_129;
}

static Value m_cemitter_collectbindings_2_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    Value v_names = alg_widen(args[1], "List");
    (void)v_names;
    alg_root(&v_names, 1);
    int32_t rh_1986 = alg_hold_top;
    {
        int32_t rt_1987 = alg_root_top;
        Value loop_130 = alg_iterable(v_statements);
        (void)loop_130;
        alg_root(&loop_130, 1);
        for (int32_t at_130 = 0; alg_iterable_more(loop_130, at_130); at_130++) {
            alg_safe_point();
            int32_t rt_1988 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_130, at_130);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_1989 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_thestmt, k_varstmt))) {
                    (void)(alg_hold((q_0 = alg_hold(v_names), alg_invoke(v_this, "AddOnce", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 2))));
                }
                alg_hold_top = rh_1989;
                if (alg_truthy(alg_hold((or_slots[38] = alg_hold((or_slots[37] = alg_is_class(v_thestmt, k_functionstmt), !alg_truthy(or_slots[37]) ? or_slots[37] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsTest", (Value[]){v_thestmt}, 1)))))), !alg_truthy(or_slots[38]) ? or_slots[38] : alg_hold(alg_equal(alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "Symbol")))), alg_literal(""))))))) {
                    (void)(alg_hold((q_1 = alg_hold(v_names), alg_invoke(v_this, "AddOnce", (Value[]){q_1, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 2))));
                }
                alg_hold_top = rh_1989;
                if (alg_truthy(alg_is_class(v_thestmt, k_vargroupstmt))) {
                    {
                        int32_t rt_1990 = alg_root_top;
                        Value loop_131 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                        (void)loop_131;
                        alg_root(&loop_131, 1);
                        for (int32_t at_131 = 0; alg_iterable_more(loop_131, at_131); at_131++) {
                            alg_safe_point();
                            int32_t rt_1991 = alg_root_top;
                            Value v_thename = alg_iterable_at(loop_131, at_131);
                            (void)v_thename;
                            alg_root(&v_thename, 1);
                            (void)(alg_hold((q_2 = alg_hold(v_names), alg_invoke(v_this, "AddOnce", (Value[]){q_2, alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme"))))}, 2))));
                            alg_root_top = rt_1991;
                        }
                        alg_root_top = rt_1990;
                    }
                }
                alg_hold_top = rh_1989;
                if (alg_truthy(alg_is_class(v_thestmt, k_forinstmt))) {
                    {
                        int32_t rh_1992 = alg_hold_top;
                        (void)(alg_hold((q_3 = alg_hold(v_names), alg_invoke(v_this, "AddOnce", (Value[]){q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 2))));
                        alg_hold_top = rh_1992;
                        (void)(alg_hold((q_4 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "Body")))), alg_invoke(v_this, "CollectBindings", (Value[]){q_4, v_names}, 2))));
                        alg_hold_top = rh_1992;
                    }
                }
                alg_hold_top = rh_1989;
                if (alg_truthy(alg_is_class(v_thestmt, k_blockstmt))) {
                    (void)(alg_hold((q_5 = alg_hold(alg_property(v_thestmt, "Statements")), alg_invoke(v_this, "CollectBindings", (Value[]){q_5, v_names}, 2))));
                }
                alg_hold_top = rh_1989;
                if (alg_truthy(alg_is_class(v_thestmt, k_whilestmt))) {
                    (void)(alg_hold((q_6 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "Body")))), alg_invoke(v_this, "CollectBindings", (Value[]){q_6, v_names}, 2))));
                }
                alg_hold_top = rh_1989;
                if (alg_truthy(alg_is_class(v_thestmt, k_labelstmt))) {
                    (void)(alg_hold((q_7 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "Inner")))), alg_invoke(v_this, "CollectBindings", (Value[]){q_7, v_names}, 2))));
                }
                alg_hold_top = rh_1989;
                if (alg_truthy(alg_is_class(v_thestmt, k_ifstmt))) {
                    {
                        int32_t rh_1993 = alg_hold_top;
                        (void)(alg_hold((q_8 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "ThenBranch")))), alg_invoke(v_this, "CollectBindings", (Value[]){q_8, v_names}, 2))));
                        alg_hold_top = rh_1993;
                        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "ElseBranch")), alg_nil())))) {
                            (void)(alg_hold((q_9 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "ElseBranch")))), alg_invoke(v_this, "CollectBindings", (Value[]){q_9, v_names}, 2))));
                        }
                        alg_hold_top = rh_1993;
                    }
                }
                alg_hold_top = rh_1989;
                if (alg_truthy(alg_is_class(v_thestmt, k_trystmt))) {
                    {
                        int32_t rt_1994 = alg_root_top;
                        int32_t rh_1995 = alg_hold_top;
                        (void)(alg_hold((q_10 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "TryBlock")))), alg_invoke(v_this, "CollectBindings", (Value[]){q_10, v_names}, 2))));
                        alg_hold_top = rh_1995;
                        Value v_handlers = alg_hold(alg_invoke(alg_hold(alg_property(v_thestmt, "Handlers")), "Values", NULL, 0));
                        (void)v_handlers;
                        alg_root(&v_handlers, 1);
                        alg_hold_top = rh_1995;
                        {
                            int32_t rt_1996 = alg_root_top;
                            Value loop_132 = alg_iterable(v_handlers);
                            (void)loop_132;
                            alg_root(&loop_132, 1);
                            for (int32_t at_132 = 0; alg_iterable_more(loop_132, at_132); at_132++) {
                                alg_safe_point();
                                int32_t rt_1997 = alg_root_top;
                                Value v_handler = alg_iterable_at(loop_132, at_132);
                                (void)v_handler;
                                alg_root(&v_handler, 1);
                                {
                                    int32_t rh_1998 = alg_hold_top;
                                    (void)(alg_hold((q_11 = alg_hold(v_names), alg_invoke(v_this, "AddOnce", (Value[]){q_11, alg_hold(alg_str(alg_hold(alg_property(v_handler, "Name"))))}, 2))));
                                    alg_hold_top = rh_1998;
                                    (void)(alg_hold((q_12 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_handler, "Body")))), alg_invoke(v_this, "CollectBindings", (Value[]){q_12, v_names}, 2))));
                                    alg_hold_top = rh_1998;
                                }
                                alg_root_top = rt_1997;
                            }
                            alg_root_top = rt_1996;
                        }
                        alg_hold_top = rh_1995;
                        alg_root_top = rt_1994;
                    }
                }
                alg_hold_top = rh_1989;
            }
            alg_root_top = rt_1988;
        }
        alg_root_top = rt_1987;
    }
    alg_hold_top = rh_1986;
    Value ret_133 = alg_nil();
    alg_root_top = rt_base;
    return ret_133;
}

static Value m_cemitter_collectdeclaredtypes_3_list_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    Value v_classnames = alg_widen(args[1], "List");
    (void)v_classnames;
    alg_root(&v_classnames, 1);
    Value v_objectnames = alg_widen(args[2], "List");
    (void)v_objectnames;
    alg_root(&v_objectnames, 1);
    int32_t rh_1999 = alg_hold_top;
    {
        int32_t rt_2000 = alg_root_top;
        Value loop_134 = alg_iterable(v_statements);
        (void)loop_134;
        alg_root(&loop_134, 1);
        for (int32_t at_134 = 0; alg_iterable_more(loop_134, at_134); at_134++) {
            alg_safe_point();
            int32_t rt_2001 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_134, at_134);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_2002 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_thestmt, k_classstmt))) {
                    {
                        int32_t rh_2003 = alg_hold_top;
                        (void)(alg_hold((q_0 = alg_hold(v_classnames), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                        alg_hold_top = rh_2003;
                        {
                            int32_t rt_2004 = alg_root_top;
                            Value loop_135 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
                            (void)loop_135;
                            alg_root(&loop_135, 1);
                            for (int32_t at_135 = 0; alg_iterable_more(loop_135, at_135); at_135++) {
                                alg_safe_point();
                                int32_t rt_2005 = alg_root_top;
                                Value v_method = alg_iterable_at(loop_135, at_135);
                                (void)v_method;
                                alg_root(&v_method, 1);
                                if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_method, "Body")), alg_nil())))) {
                                    (void)(alg_hold((q_1 = alg_hold(alg_property(v_method, "Body")), q_2 = alg_hold(v_classnames), alg_invoke(v_this, "CollectDeclaredTypes", (Value[]){q_1, q_2, v_objectnames}, 3))));
                                }
                                alg_root_top = rt_2005;
                            }
                            alg_root_top = rt_2004;
                        }
                        alg_hold_top = rh_2003;
                    }
                }
                alg_hold_top = rh_2002;
                if (alg_truthy(alg_is_class(v_thestmt, k_objectstmt))) {
                    {
                        int32_t rh_2006 = alg_hold_top;
                        (void)(alg_hold((q_3 = alg_hold(v_objectnames), alg_invoke(q_3, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                        alg_hold_top = rh_2006;
                        {
                            int32_t rt_2007 = alg_root_top;
                            Value loop_136 = alg_iterable(alg_hold(alg_property(v_thestmt, "Methods")));
                            (void)loop_136;
                            alg_root(&loop_136, 1);
                            for (int32_t at_136 = 0; alg_iterable_more(loop_136, at_136); at_136++) {
                                alg_safe_point();
                                int32_t rt_2008 = alg_root_top;
                                Value v_member = alg_iterable_at(loop_136, at_136);
                                (void)v_member;
                                alg_root(&v_member, 1);
                                if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_member, "Body")), alg_nil())))) {
                                    (void)(alg_hold((q_4 = alg_hold(alg_property(v_member, "Body")), q_5 = alg_hold(v_classnames), alg_invoke(v_this, "CollectDeclaredTypes", (Value[]){q_4, q_5, v_objectnames}, 3))));
                                }
                                alg_root_top = rt_2008;
                            }
                            alg_root_top = rt_2007;
                        }
                        alg_hold_top = rh_2006;
                    }
                }
                alg_hold_top = rh_2002;
                if (alg_truthy(alg_hold((or_slots[39] = alg_is_class(v_thestmt, k_functionstmt), !alg_truthy(or_slots[39]) ? or_slots[39] : alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Body")), alg_nil())))))) {
                    (void)(alg_hold((q_6 = alg_hold(alg_property(v_thestmt, "Body")), q_7 = alg_hold(v_classnames), alg_invoke(v_this, "CollectDeclaredTypes", (Value[]){q_6, q_7, v_objectnames}, 3))));
                }
                alg_hold_top = rh_2002;
                if (alg_truthy(alg_is_class(v_thestmt, k_blockstmt))) {
                    (void)(alg_hold((q_8 = alg_hold(alg_property(v_thestmt, "Statements")), q_9 = alg_hold(v_classnames), alg_invoke(v_this, "CollectDeclaredTypes", (Value[]){q_8, q_9, v_objectnames}, 3))));
                }
                alg_hold_top = rh_2002;
                if (alg_truthy(alg_is_class(v_thestmt, k_whilestmt))) {
                    (void)(alg_hold((q_10 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "Body")))), q_11 = alg_hold(v_classnames), alg_invoke(v_this, "CollectDeclaredTypes", (Value[]){q_10, q_11, v_objectnames}, 3))));
                }
                alg_hold_top = rh_2002;
                if (alg_truthy(alg_is_class(v_thestmt, k_forinstmt))) {
                    (void)(alg_hold((q_12 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "Body")))), q_13 = alg_hold(v_classnames), alg_invoke(v_this, "CollectDeclaredTypes", (Value[]){q_12, q_13, v_objectnames}, 3))));
                }
                alg_hold_top = rh_2002;
                if (alg_truthy(alg_is_class(v_thestmt, k_labelstmt))) {
                    (void)(alg_hold((q_14 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "Inner")))), q_15 = alg_hold(v_classnames), alg_invoke(v_this, "CollectDeclaredTypes", (Value[]){q_14, q_15, v_objectnames}, 3))));
                }
                alg_hold_top = rh_2002;
                if (alg_truthy(alg_is_class(v_thestmt, k_ifstmt))) {
                    {
                        int32_t rh_2009 = alg_hold_top;
                        (void)(alg_hold((q_16 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "ThenBranch")))), q_17 = alg_hold(v_classnames), alg_invoke(v_this, "CollectDeclaredTypes", (Value[]){q_16, q_17, v_objectnames}, 3))));
                        alg_hold_top = rh_2009;
                        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "ElseBranch")), alg_nil())))) {
                            (void)(alg_hold((q_18 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "ElseBranch")))), q_19 = alg_hold(v_classnames), alg_invoke(v_this, "CollectDeclaredTypes", (Value[]){q_18, q_19, v_objectnames}, 3))));
                        }
                        alg_hold_top = rh_2009;
                    }
                }
                alg_hold_top = rh_2002;
                if (alg_truthy(alg_is_class(v_thestmt, k_trystmt))) {
                    {
                        int32_t rt_2010 = alg_root_top;
                        int32_t rh_2011 = alg_hold_top;
                        (void)(alg_hold((q_20 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "TryBlock")))), q_21 = alg_hold(v_classnames), alg_invoke(v_this, "CollectDeclaredTypes", (Value[]){q_20, q_21, v_objectnames}, 3))));
                        alg_hold_top = rh_2011;
                        Value v_handlers = alg_hold(alg_invoke(alg_hold(alg_property(v_thestmt, "Handlers")), "Values", NULL, 0));
                        (void)v_handlers;
                        alg_root(&v_handlers, 1);
                        alg_hold_top = rh_2011;
                        {
                            int32_t rt_2012 = alg_root_top;
                            Value loop_137 = alg_iterable(v_handlers);
                            (void)loop_137;
                            alg_root(&loop_137, 1);
                            for (int32_t at_137 = 0; alg_iterable_more(loop_137, at_137); at_137++) {
                                alg_safe_point();
                                int32_t rt_2013 = alg_root_top;
                                Value v_handler = alg_iterable_at(loop_137, at_137);
                                (void)v_handler;
                                alg_root(&v_handler, 1);
                                (void)(alg_hold((q_22 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_handler, "Body")))), q_23 = alg_hold(v_classnames), alg_invoke(v_this, "CollectDeclaredTypes", (Value[]){q_22, q_23, v_objectnames}, 3))));
                                alg_root_top = rt_2013;
                            }
                            alg_root_top = rt_2012;
                        }
                        alg_hold_top = rh_2011;
                        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Ending")), alg_nil())))) {
                            (void)(alg_hold((q_24 = alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "Ending")))), q_25 = alg_hold(v_classnames), alg_invoke(v_this, "CollectDeclaredTypes", (Value[]){q_24, q_25, v_objectnames}, 3))));
                        }
                        alg_hold_top = rh_2011;
                        alg_root_top = rt_2010;
                    }
                }
                alg_hold_top = rh_2002;
            }
            alg_root_top = rt_2001;
        }
        alg_root_top = rt_2000;
    }
    alg_hold_top = rh_1999;
    Value ret_138 = alg_nil();
    alg_root_top = rt_base;
    return ret_138;
}

static Value m_cemitter_opensascope_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2014 = alg_hold_top;
    Value ret_139 = alg_hold((or_slots[44] = alg_hold((or_slots[43] = alg_hold((or_slots[42] = alg_hold((or_slots[41] = alg_hold((or_slots[40] = alg_is_class(v_thestmt, k_blockstmt), alg_truthy(or_slots[40]) ? or_slots[40] : alg_is_class(v_thestmt, k_whilestmt))), alg_truthy(or_slots[41]) ? or_slots[41] : alg_is_class(v_thestmt, k_forinstmt))), alg_truthy(or_slots[42]) ? or_slots[42] : alg_is_class(v_thestmt, k_ifstmt))), alg_truthy(or_slots[43]) ? or_slots[43] : alg_is_class(v_thestmt, k_trystmt))), alg_truthy(or_slots[44]) ? or_slots[44] : alg_is_class(v_thestmt, k_labelstmt)));
    alg_root_top = rt_base;
    return ret_139;
    alg_hold_top = rh_2014;
    Value ret_140 = alg_nil();
    alg_root_top = rt_base;
    return ret_140;
}

static Value m_cemitter_boundnames_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2015 = alg_hold_top;
    Value v_names = alg_nil();
    (void)v_names;
    alg_root(&v_names, 1);
    alg_hold_top = rh_2015;
    (void)((v_names = alg_hold(alg_list())));
    alg_hold_top = rh_2015;
    {
        int32_t rt_2016 = alg_root_top;
        Value loop_141 = alg_iterable(alg_hold(alg_property(v_thestmt, "Params")));
        (void)loop_141;
        alg_root(&loop_141, 1);
        for (int32_t at_141 = 0; alg_iterable_more(loop_141, at_141); at_141++) {
            alg_safe_point();
            int32_t rt_2017 = alg_root_top;
            Value v_param = alg_iterable_at(loop_141, at_141);
            (void)v_param;
            alg_root(&v_param, 1);
            (void)(alg_hold((q_0 = alg_hold(v_names), alg_invoke(v_this, "AddOnce", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(v_param, "Lexeme"))))}, 2))));
            alg_root_top = rt_2017;
        }
        alg_root_top = rt_2016;
    }
    alg_hold_top = rh_2015;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_thestmt, "Body")), alg_invoke(v_this, "CollectBindings", (Value[]){q_1, v_names}, 2))));
    alg_hold_top = rh_2015;
    Value ret_142 = v_names;
    alg_root_top = rt_base;
    return ret_142;
    alg_hold_top = rh_2015;
    Value ret_143 = alg_nil();
    alg_root_top = rt_base;
    return ret_143;
}

static Value m_cemitter_boxesfor_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_body = alg_widen(args[0], "List");
    (void)v_body;
    alg_root(&v_body, 1);
    int32_t rh_2018 = alg_hold_top;
    Value v_names = alg_nil();
    (void)v_names;
    alg_root(&v_names, 1);
    alg_hold_top = rh_2018;
    (void)((v_names = alg_hold(alg_list())));
    alg_hold_top = rh_2018;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "DeclaresNested", (Value[]){v_body}, 1)))) {
        (void)(alg_hold(alg_invoke(v_this, "CollectBindings", (Value[]){v_body, v_names}, 2)));
    }
    alg_hold_top = rh_2018;
    Value ret_144 = v_names;
    alg_root_top = rt_base;
    return ret_144;
    alg_hold_top = rh_2018;
    Value ret_145 = alg_nil();
    alg_root_top = rt_base;
    return ret_145;
}

static Value m_cemitter_cell_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2019 = alg_hold_top;
    Value ret_146 = alg_hold(alg_invoke(v_this, "Mangle", (Value[]){alg_literal("c_"), v_name}, 2));
    alg_root_top = rt_base;
    return ret_146;
    alg_hold_top = rh_2019;
    Value ret_147 = alg_nil();
    alg_root_top = rt_base;
    return ret_147;
}

static Value m_cemitter_thisref_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_2020 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Captured"), "Contains", (Value[]){alg_literal("this")}, 1)))) {
        Value ret_148 = alg_hold(alg_invoke(v_this, "Read", (Value[]){alg_literal("this")}, 1));
        alg_root_top = rt_base;
        return ret_148;
    }
    alg_hold_top = rh_2020;
    Value ret_149 = alg_literal("v_this");
    alg_root_top = rt_base;
    return ret_149;
    alg_hold_top = rh_2020;
    Value ret_150 = alg_nil();
    alg_root_top = rt_base;
    return ret_150;
}

static Value m_cemitter_cellpointer_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2021 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Captured"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_151 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("cells["), alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "Captured"), "Get", (Value[]){v_name}, 1)))))), alg_char_value(93)));
        alg_root_top = rt_base;
        return ret_151;
    }
    alg_hold_top = rh_2021;
    Value ret_152 = alg_hold(alg_invoke(v_this, "Cell", (Value[]){v_name}, 1));
    alg_root_top = rt_base;
    return ret_152;
    alg_hold_top = rh_2021;
    Value ret_153 = alg_nil();
    alg_root_top = rt_base;
    return ret_153;
}

static Value m_cemitter_visiblecells_2_map_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_given = alg_widen(args[0], "Map");
    (void)v_given;
    alg_root(&v_given, 1);
    Value v_own = alg_widen(args[1], "List");
    (void)v_own;
    alg_root(&v_own, 1);
    int32_t rh_2022 = alg_hold_top;
    Value v_names = alg_nil();
    (void)v_names;
    alg_root(&v_names, 1);
    alg_hold_top = rh_2022;
    (void)((v_names = alg_hold(alg_invoke(v_given, "Keys", NULL, 0))));
    alg_hold_top = rh_2022;
    {
        int32_t rt_2023 = alg_root_top;
        Value loop_154 = alg_iterable(v_own);
        (void)loop_154;
        alg_root(&loop_154, 1);
        for (int32_t at_154 = 0; alg_iterable_more(loop_154, at_154); at_154++) {
            alg_safe_point();
            int32_t rt_2024 = alg_root_top;
            Value v_each = alg_iterable_at(loop_154, at_154);
            (void)v_each;
            alg_root(&v_each, 1);
            (void)(alg_hold((q_0 = alg_hold(v_names), alg_invoke(v_this, "AddOnce", (Value[]){q_0, alg_hold(alg_str(v_each))}, 2))));
            alg_root_top = rt_2024;
        }
        alg_root_top = rt_2023;
    }
    alg_hold_top = rh_2022;
    Value ret_155 = v_names;
    alg_root_top = rt_base;
    return ret_155;
    alg_hold_top = rh_2022;
    Value ret_156 = alg_nil();
    alg_root_top = rt_base;
    return ret_156;
}

static Value m_cemitter_read_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2025 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Boxed"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_157 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_cell_get("), alg_hold(alg_invoke(v_this, "Cell", (Value[]){v_name}, 1)))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_157;
    }
    alg_hold_top = rh_2025;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_158 = alg_hold((q_0 = alg_hold(v_name), alg_invoke(v_this, "Guarded", (Value[]){q_0, alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_name}, 1))}, 2)));
        alg_root_top = rt_base;
        return ret_158;
    }
    alg_hold_top = rh_2025;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Captured"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_159 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_cell_get(cells["), alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "Captured"), "Get", (Value[]){v_name}, 1)))))), alg_literal("])")));
        alg_root_top = rt_base;
        return ret_159;
    }
    alg_hold_top = rh_2025;
    Value ret_160 = alg_hold((q_1 = alg_hold(v_name), alg_invoke(v_this, "Guarded", (Value[]){q_1, alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_name}, 1))}, 2)));
    alg_root_top = rt_base;
    return ret_160;
    alg_hold_top = rh_2025;
    Value ret_161 = alg_nil();
    alg_root_top = rt_base;
    return ret_161;
}

static Value m_cemitter_assigned_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_value = alg_widen(args[1], "String");
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_2026 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Boxed"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_162 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_cell_put("), alg_hold(alg_invoke(v_this, "Cell", (Value[]){v_name}, 1)))), alg_literal(", "))), alg_add(q_0, v_value))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_162;
    }
    alg_hold_top = rh_2026;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_163 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(40), alg_hold((q_1 = alg_hold(v_name), alg_invoke(v_this, "Guarded", (Value[]){q_1, alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_name}, 1))}, 2))))), alg_literal(" = "))), alg_add(q_2, v_value))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_163;
    }
    alg_hold_top = rh_2026;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Captured"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_164 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_cell_put(cells["), alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "Captured"), "Get", (Value[]){v_name}, 1)))))), alg_literal("], "))), alg_add(q_3, v_value))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_164;
    }
    alg_hold_top = rh_2026;
    Value ret_165 = alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(40), alg_hold((q_4 = alg_hold(v_name), alg_invoke(v_this, "Guarded", (Value[]){q_4, alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_name}, 1))}, 2))))), alg_literal(" = "))), alg_add(q_5, v_value))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_165;
    alg_hold_top = rh_2026;
    Value ret_166 = alg_nil();
    alg_root_top = rt_base;
    return ret_166;
}

static Value m_cemitter_closureof_2_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    Value v_cells = alg_widen(args[1], "List");
    (void)v_cells;
    alg_root(&v_cells, 1);
    int32_t rh_2027 = alg_hold_top;
    Value v_array = alg_nil();
    (void)v_array;
    alg_root(&v_array, 1);
    alg_hold_top = rh_2027;
    (void)((v_array = alg_literal("NULL, 0")));
    alg_hold_top = rh_2027;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(v_cells, "Length")), alg_int(0))))) {
        {
            int32_t rt_2028 = alg_root_top;
            int32_t rh_2029 = alg_hold_top;
            Value v_joined = alg_literal("");
            (void)v_joined;
            alg_root(&v_joined, 1);
            alg_hold_top = rh_2029;
            {
                int32_t rt_2030 = alg_root_top;
                int32_t rh_2031 = alg_hold_top;
                Value v_i = alg_int(0);
                (void)v_i;
                alg_root(&v_i, 1);
                alg_hold_top = rh_2031;
                {
                    int32_t rh_2032 = alg_hold_top;
                    for (; (alg_hold_top = rh_2032, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_cells, "Length"))))))); (alg_hold_top = rh_2032, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                        alg_safe_point();
                        {
                            int32_t rh_2033 = alg_hold_top;
                            if (alg_truthy(alg_hold(alg_greater(v_i, alg_int(0))))) {
                                (void)((v_joined = alg_hold(alg_add(v_joined, alg_literal(", ")))));
                            }
                            alg_hold_top = rh_2033;
                            (void)((v_joined = alg_hold((q_1 = alg_hold(v_joined), alg_add(q_1, alg_hold(alg_invoke(v_this, "CellPointer", (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_cells, v_i))))}, 1)))))));
                            alg_hold_top = rh_2033;
                        }
                    }
                }
                alg_hold_top = rh_2031;
                alg_root_top = rt_2030;
            }
            alg_hold_top = rh_2029;
            (void)((v_array = alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(Value[]){"), v_joined)), alg_literal("}, "))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_property(v_cells, "Length")))))))));
            alg_hold_top = rh_2029;
            alg_root_top = rt_2028;
        }
    }
    alg_hold_top = rh_2027;
    Value ret_167 = alg_hold(alg_add(alg_hold((q_7 = alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_closure("), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)))), alg_literal(", "))), alg_add(q_3, alg_hold(alg_invoke(v_this, "FunctionSymbol", (Value[]){v_thestmt}, 1))))), alg_literal(", "))), alg_add(q_4, v_array))), alg_literal(", "))), alg_add(q_5, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"))))))), alg_literal(", "))), alg_add(q_7, alg_hold((q_6 = alg_hold(alg_invoke(v_this, "FunctionSymbol", (Value[]){v_thestmt}, 1)), alg_invoke(v_this, "TypeTable", (Value[]){q_6, alg_hold(alg_invoke(v_this, "ParameterTable", (Value[]){v_thestmt}, 1))}, 2)))))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_167;
    alg_hold_top = rh_2027;
    Value ret_168 = alg_nil();
    alg_root_top = rt_base;
    return ret_168;
}

static Value m_cemitter_containstry_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_2034 = alg_hold_top;
    {
        int32_t rt_2035 = alg_root_top;
        Value loop_169 = alg_iterable(v_statements);
        (void)loop_169;
        alg_root(&loop_169, 1);
        for (int32_t at_169 = 0; alg_iterable_more(loop_169, at_169); at_169++) {
            alg_safe_point();
            int32_t rt_2036 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_169, at_169);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_2037 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_thestmt, k_trystmt))) {
                    Value ret_170 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_170;
                }
                alg_hold_top = rh_2037;
                if (alg_truthy(alg_hold((or_slots[45] = alg_is_class(v_thestmt, k_blockstmt), !alg_truthy(or_slots[45]) ? or_slots[45] : alg_hold(alg_invoke(v_this, "ContainsTry", (Value[]){alg_hold(alg_property(v_thestmt, "Statements"))}, 1)))))) {
                    Value ret_171 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_171;
                }
                alg_hold_top = rh_2037;
                if (alg_truthy(alg_hold((or_slots[46] = alg_is_class(v_thestmt, k_whilestmt), !alg_truthy(or_slots[46]) ? or_slots[46] : alg_hold(alg_invoke(v_this, "ContainsTry", (Value[]){alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "Body"))))}, 1)))))) {
                    Value ret_172 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_172;
                }
                alg_hold_top = rh_2037;
                if (alg_truthy(alg_hold((or_slots[47] = alg_is_class(v_thestmt, k_forinstmt), !alg_truthy(or_slots[47]) ? or_slots[47] : alg_hold(alg_invoke(v_this, "ContainsTry", (Value[]){alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "Body"))))}, 1)))))) {
                    Value ret_173 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_173;
                }
                alg_hold_top = rh_2037;
                if (alg_truthy(alg_is_class(v_thestmt, k_ifstmt))) {
                    {
                        int32_t rh_2038 = alg_hold_top;
                        if (alg_truthy(alg_hold(alg_invoke(v_this, "ContainsTry", (Value[]){alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "ThenBranch"))))}, 1)))) {
                            Value ret_174 = alg_bool(true);
                            alg_root_top = rt_base;
                            return ret_174;
                        }
                        alg_hold_top = rh_2038;
                        if (alg_truthy(alg_hold((or_slots[48] = alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "ElseBranch")), alg_nil())), !alg_truthy(or_slots[48]) ? or_slots[48] : alg_hold(alg_invoke(v_this, "ContainsTry", (Value[]){alg_hold(alg_list_keep(alg_hold(alg_list()), alg_hold(alg_property(v_thestmt, "ElseBranch"))))}, 1)))))) {
                            Value ret_175 = alg_bool(true);
                            alg_root_top = rt_base;
                            return ret_175;
                        }
                        alg_hold_top = rh_2038;
                    }
                }
                alg_hold_top = rh_2037;
            }
            alg_root_top = rt_2036;
        }
        alg_root_top = rt_2035;
    }
    alg_hold_top = rh_2034;
    Value ret_176 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_176;
    alg_hold_top = rh_2034;
    Value ret_177 = alg_nil();
    alg_root_top = rt_base;
    return ret_177;
}

static Value m_cemitter_local_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_2039 = alg_hold_top;
    if (alg_truthy(alg_property(v_this, "Volatiles"))) {
        Value ret_178 = alg_literal("volatile Value ");
        alg_root_top = rt_base;
        return ret_178;
    }
    alg_hold_top = rh_2039;
    Value ret_179 = alg_literal("Value ");
    alg_root_top = rt_base;
    return ret_179;
    alg_hold_top = rh_2039;
    Value ret_180 = alg_nil();
    alg_root_top = rt_base;
    return ret_180;
}

static Value m_cemitter_requirecell_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2040 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Cells"), "Contains", (Value[]){v_name}, 1)))))) {
        (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("A capture of '"), v_name)), alg_char_value(39)))}, 1)));
    }
    alg_hold_top = rh_2040;
    Value ret_181 = alg_nil();
    alg_root_top = rt_base;
    return ret_181;
}

static Value m_cemitter_openscope_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_2041 = alg_hold_top;
    Value ret_182 = alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Cells"), "Length")), alg_list_keep(alg_list_keep(alg_hold(alg_list()), q_0), alg_hold(alg_property(alg_property(v_this, "Locals"), "Length")))));
    alg_root_top = rt_base;
    return ret_182;
    alg_hold_top = rh_2041;
    Value ret_183 = alg_nil();
    alg_root_top = rt_base;
    return ret_183;
}

static Value m_cemitter_closescope_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_mark = alg_widen(args[0], "List");
    (void)v_mark;
    alg_root(&v_mark, 1);
    int32_t rh_2042 = alg_hold_top;
    {
        int32_t rh_2043 = alg_hold_top;
        while ((alg_hold_top = rh_2043, alg_truthy(alg_hold((q_0 = alg_hold(alg_property(alg_property(v_this, "Cells"), "Length")), alg_greater(q_0, alg_hold(alg_subscript_get(v_mark, alg_int(0))))))))) {
            alg_safe_point();
            (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Cells")), alg_invoke(q_1, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Cells"), "Length")), alg_int(1)))}, 1))));
        }
    }
    alg_hold_top = rh_2042;
    {
        int32_t rh_2044 = alg_hold_top;
        while ((alg_hold_top = rh_2044, alg_truthy(alg_hold((q_2 = alg_hold(alg_property(alg_property(v_this, "Locals"), "Length")), alg_greater(q_2, alg_hold(alg_subscript_get(v_mark, alg_int(1))))))))) {
            alg_safe_point();
            (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Locals")), alg_invoke(q_3, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Locals"), "Length")), alg_int(1)))}, 1))));
        }
    }
    alg_hold_top = rh_2042;
    Value ret_184 = alg_nil();
    alg_root_top = rt_base;
    return ret_184;
}

static Value m_cemitter_root_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_slots = alg_widen(args[0], "String");
    (void)v_slots;
    alg_root(&v_slots, 1);
    Value v_count = alg_widen(args[1], "String");
    (void)v_count;
    alg_root(&v_count, 1);
    int32_t rh_2045 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_root("), v_slots)), alg_literal(", "))), alg_add(q_0, v_count))), alg_literal(");")))}, 1)));
    alg_hold_top = rh_2045;
    Value ret_185 = alg_nil();
    alg_root_top = rt_base;
    return ret_185;
}

static Value m_cemitter_emitsafepoint_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_2046 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_literal("alg_safe_point();")}, 1)));
    alg_hold_top = rh_2046;
    Value ret_186 = alg_nil();
    alg_root_top = rt_base;
    return ret_186;
}

static Value m_cemitter_declarelocal_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_symbol = alg_widen(args[0], "String");
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    Value v_initial = alg_widen(args[1], "String");
    (void)v_initial;
    alg_root(&v_initial, 1);
    int32_t rh_2047 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_invoke(v_this, "Local", NULL, 0)), alg_add(q_0, v_symbol))), alg_literal(" = "))), alg_add(q_1, v_initial))), alg_char_value(59)))}, 1)));
    alg_hold_top = rh_2047;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("(void)"), v_symbol)), alg_char_value(59)))}, 1)));
    alg_hold_top = rh_2047;
    (void)(alg_hold(alg_invoke(v_this, "Root", (Value[]){alg_hold(alg_add(alg_char_value(38), v_symbol)), alg_char_value(49)}, 2)));
    alg_hold_top = rh_2047;
    Value ret_187 = alg_nil();
    alg_root_top = rt_base;
    return ret_187;
}

static Value m_cemitter_emitreturn_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_value = alg_widen(args[0], "String");
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_2048 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "FrameRoots"), alg_literal(""))))) {
        {
            int32_t rh_2049 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("return "), v_value)), alg_char_value(59)))}, 1)));
            alg_hold_top = rh_2049;
            Value ret_188 = alg_nil();
            alg_root_top = rt_base;
            return ret_188;
            alg_hold_top = rh_2049;
        }
    }
    alg_hold_top = rh_2048;
    Value v_slot = alg_hold(alg_add(alg_literal("ret_"), alg_hold(alg_str(alg_property(v_this, "Loops")))));
    (void)v_slot;
    alg_root(&v_slot, 1);
    alg_hold_top = rh_2048;
    (void)(alg_set_property(v_this, "Loops", alg_hold(alg_add(alg_property(v_this, "Loops"), alg_int(1)))));
    alg_hold_top = rh_2048;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_invoke(v_this, "Local", NULL, 0)), alg_add(q_0, v_slot))), alg_literal(" = "))), alg_add(q_1, v_value))), alg_char_value(59)))}, 1)));
    alg_hold_top = rh_2048;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_root_top = "), alg_property(v_this, "FrameRoots"))), alg_char_value(59)))}, 1)));
    alg_hold_top = rh_2048;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("return "), v_slot)), alg_char_value(59)))}, 1)));
    alg_hold_top = rh_2048;
    Value ret_189 = alg_nil();
    alg_root_top = rt_base;
    return ret_189;
}

static Value m_cemitter_openroots_1_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_declares = alg_widen(args[0], "Boolean");
    (void)v_declares;
    alg_root(&v_declares, 1);
    int32_t rh_2050 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(v_declares)))) {
        Value ret_190 = alg_literal("");
        alg_root_top = rt_base;
        return ret_190;
    }
    alg_hold_top = rh_2050;
    Value v_mark = alg_hold(alg_add(alg_literal("rt_"), alg_hold(alg_str(alg_property(v_this, "RootMarks")))));
    (void)v_mark;
    alg_root(&v_mark, 1);
    alg_hold_top = rh_2050;
    (void)(alg_set_property(v_this, "RootMarks", alg_hold(alg_add(alg_property(v_this, "RootMarks"), alg_int(1)))));
    alg_hold_top = rh_2050;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("int32_t "), v_mark)), alg_literal(" = alg_root_top;")))}, 1)));
    alg_hold_top = rh_2050;
    Value ret_191 = v_mark;
    alg_root_top = rt_base;
    return ret_191;
    alg_hold_top = rh_2050;
    Value ret_192 = alg_nil();
    alg_root_top = rt_base;
    return ret_192;
}

static Value m_cemitter_closeroots_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_mark = alg_widen(args[0], "String");
    (void)v_mark;
    alg_root(&v_mark, 1);
    int32_t rh_2051 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_mark, alg_literal(""))))) {
        Value ret_193 = alg_nil();
        alg_root_top = rt_base;
        return ret_193;
    }
    alg_hold_top = rh_2051;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_root_top = "), v_mark)), alg_char_value(59)))}, 1)));
    alg_hold_top = rh_2051;
    Value ret_194 = alg_nil();
    alg_root_top = rt_base;
    return ret_194;
}

static Value m_cemitter_openholds_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_2052 = alg_hold_top;
    Value v_mark = alg_hold(alg_add(alg_literal("rh_"), alg_hold(alg_str(alg_property(v_this, "RootMarks")))));
    (void)v_mark;
    alg_root(&v_mark, 1);
    alg_hold_top = rh_2052;
    (void)(alg_set_property(v_this, "RootMarks", alg_hold(alg_add(alg_property(v_this, "RootMarks"), alg_int(1)))));
    alg_hold_top = rh_2052;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("int32_t "), v_mark)), alg_literal(" = alg_hold_top;")))}, 1)));
    alg_hold_top = rh_2052;
    Value ret_195 = v_mark;
    alg_root_top = rt_base;
    return ret_195;
    alg_hold_top = rh_2052;
    Value ret_196 = alg_nil();
    alg_root_top = rt_base;
    return ret_196;
}

static Value m_cemitter_executeheld_2_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    Value v_mark = alg_widen(args[1], "String");
    (void)v_mark;
    alg_root(&v_mark, 1);
    int32_t rh_2053 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){v_thestmt}, 1)));
    alg_hold_top = rh_2053;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_hold_top = "), v_mark)), alg_char_value(59)))}, 1)));
    alg_hold_top = rh_2053;
    Value ret_197 = alg_nil();
    alg_root_top = rt_base;
    return ret_197;
}

static Value m_cemitter_voidcall_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_text = alg_widen(args[0], "String");
    (void)v_text;
    alg_root(&v_text, 1);
    int32_t rh_2054 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_text, alg_property(v_this, "VoidSequenced"))))) {
        Value ret_198 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_198;
    }
    alg_hold_top = rh_2054;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_pos(v_text, alg_literal("alg_writeln("))), alg_int(0))))) {
        Value ret_199 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_199;
    }
    alg_hold_top = rh_2054;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_pos(v_text, alg_literal("alg_writeln_blank("))), alg_int(0))))) {
        Value ret_200 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_200;
    }
    alg_hold_top = rh_2054;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_pos(v_text, alg_literal("alg_write("))), alg_int(0))))) {
        Value ret_201 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_201;
    }
    alg_hold_top = rh_2054;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_pos(v_text, alg_literal("alg_stderr_line("))), alg_int(0))))) {
        Value ret_202 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_202;
    }
    alg_hold_top = rh_2054;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_pos(v_text, alg_literal("alg_halt("))), alg_int(0))))) {
        Value ret_203 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_203;
    }
    alg_hold_top = rh_2054;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_pos(v_text, alg_literal("alg_assert_true("))), alg_int(0))))) {
        Value ret_204 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_204;
    }
    alg_hold_top = rh_2054;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_pos(v_text, alg_literal("alg_assert_equal("))), alg_int(0))))) {
        Value ret_205 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_205;
    }
    alg_hold_top = rh_2054;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_pos(v_text, alg_literal("alg_assert_fail("))), alg_int(0))))) {
        Value ret_206 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_206;
    }
    alg_hold_top = rh_2054;
    Value ret_207 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_207;
    alg_hold_top = rh_2054;
    Value ret_208 = alg_nil();
    alg_root_top = rt_base;
    return ret_208;
}

static Value m_cemitter_needshold_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2055 = alg_hold_top;
    Value ret_209 = alg_hold(alg_not((alg_hold((or_slots[55] = alg_hold((or_slots[54] = alg_hold((or_slots[53] = alg_hold((or_slots[52] = alg_hold((or_slots[51] = alg_hold((or_slots[50] = alg_hold((or_slots[49] = alg_is_class(v_theexpr, k_literalexpr), alg_truthy(or_slots[49]) ? or_slots[49] : alg_is_class(v_theexpr, k_variableexpr))), alg_truthy(or_slots[50]) ? or_slots[50] : alg_is_class(v_theexpr, k_thisexpr))), alg_truthy(or_slots[51]) ? or_slots[51] : alg_is_class(v_theexpr, k_isexpr))), alg_truthy(or_slots[52]) ? or_slots[52] : alg_is_class(v_theexpr, k_groupingexpr))), alg_truthy(or_slots[53]) ? or_slots[53] : alg_is_class(v_theexpr, k_assignexpr))), alg_truthy(or_slots[54]) ? or_slots[54] : alg_is_class(v_theexpr, k_guardexpr))), alg_truthy(or_slots[55]) ? or_slots[55] : alg_is_class(v_theexpr, k_chainexpr))))));
    alg_root_top = rt_base;
    return ret_209;
    alg_hold_top = rh_2055;
    Value ret_210 = alg_nil();
    alg_root_top = rt_base;
    return ret_210;
}

static Value m_cemitter_orderconstant_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2056 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Cast")))), alg_literal(""))))) {
        Value ret_211 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_211;
    }
    alg_hold_top = rh_2056;
    if (alg_truthy(alg_is_class(v_theexpr, k_groupingexpr))) {
        Value ret_212 = alg_hold(alg_invoke(v_this, "OrderConstant", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1));
        alg_root_top = rt_base;
        return ret_212;
    }
    alg_hold_top = rh_2056;
    Value ret_213 = alg_is_class(v_theexpr, k_literalexpr);
    alg_root_top = rt_base;
    return ret_213;
    alg_hold_top = rh_2056;
    Value ret_214 = alg_nil();
    alg_root_top = rt_base;
    return ret_214;
}

static Value m_cemitter_orderpure_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = args[0];
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2057 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Cast")))), alg_literal(""))))) {
        Value ret_215 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_215;
    }
    alg_hold_top = rh_2057;
    if (alg_truthy(alg_is_class(v_theexpr, k_groupingexpr))) {
        Value ret_216 = alg_hold(alg_invoke(v_this, "OrderPure", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1));
        alg_root_top = rt_base;
        return ret_216;
    }
    alg_hold_top = rh_2057;
    Value ret_217 = alg_hold((or_slots[57] = alg_hold((or_slots[56] = alg_is_class(v_theexpr, k_literalexpr), alg_truthy(or_slots[56]) ? or_slots[56] : alg_is_class(v_theexpr, k_variableexpr))), alg_truthy(or_slots[57]) ? or_slots[57] : alg_is_class(v_theexpr, k_thisexpr)));
    alg_root_top = rt_base;
    return ret_217;
    alg_hold_top = rh_2057;
    Value ret_218 = alg_nil();
    alg_root_top = rt_base;
    return ret_218;
}

static Value m_cemitter_ordertemp_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_2058 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Target"), alg_literal("body"))))) {
        {
            int32_t rh_2059 = alg_hold_top;
            (void)(alg_set_property(v_this, "OrderTemps", alg_hold(alg_add(alg_property(v_this, "OrderTemps"), alg_int(1)))));
            alg_hold_top = rh_2059;
            Value ret_219 = alg_hold(alg_add(alg_literal("q_"), alg_hold(alg_str(alg_hold(alg_subtract(alg_property(v_this, "OrderTemps"), alg_int(1)))))));
            alg_root_top = rt_base;
            return ret_219;
            alg_hold_top = rh_2059;
        }
    }
    alg_hold_top = rh_2058;
    (void)(alg_set_property(v_this, "MainOrderTemps", alg_hold(alg_add(alg_property(v_this, "MainOrderTemps"), alg_int(1)))));
    alg_hold_top = rh_2058;
    Value ret_220 = alg_hold(alg_add(alg_literal("q_"), alg_hold(alg_str(alg_hold(alg_subtract(alg_property(v_this, "MainOrderTemps"), alg_int(1)))))));
    alg_root_top = rt_base;
    return ret_220;
    alg_hold_top = rh_2058;
    Value ret_221 = alg_nil();
    alg_root_top = rt_base;
    return ret_221;
}

static Value m_cemitter_ordertempdeclaration_1_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_count = alg_widen(args[0], "Integer");
    (void)v_count;
    alg_root(&v_count, 1);
    int32_t rh_2060 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_count, alg_int(0))))) {
        Value ret_222 = alg_literal("");
        alg_root_top = rt_base;
        return ret_222;
    }
    alg_hold_top = rh_2060;
    Value v_names = alg_literal("");
    (void)v_names;
    alg_root(&v_names, 1);
    alg_hold_top = rh_2060;
    {
        int32_t rt_2061 = alg_root_top;
        int32_t rh_2062 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2062;
        {
            int32_t rh_2063 = alg_hold_top;
            for (; (alg_hold_top = rh_2063, alg_truthy(alg_hold(alg_less(v_i, v_count)))); (alg_hold_top = rh_2063, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_2064 = alg_hold_top;
                    if (alg_truthy(alg_hold(alg_greater(v_i, alg_int(0))))) {
                        (void)((v_names = alg_hold(alg_add(v_names, alg_literal(", ")))));
                    }
                    alg_hold_top = rh_2064;
                    (void)((v_names = alg_hold((q_0 = alg_hold(alg_add(v_names, alg_literal("q_"))), alg_add(q_0, alg_hold(alg_str(v_i)))))));
                    alg_hold_top = rh_2064;
                }
            }
        }
        alg_hold_top = rh_2062;
        alg_root_top = rt_2061;
    }
    alg_hold_top = rh_2060;
    Value ret_223 = alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("    Value "), v_names)), alg_char_value(59))), alg_char_value(10)));
    alg_root_top = rt_base;
    return ret_223;
    alg_hold_top = rh_2060;
    Value ret_224 = alg_nil();
    alg_root_top = rt_base;
    return ret_224;
}

static Value m_cemitter_inorder_2_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_operands = alg_widen(args[0], "List");
    (void)v_operands;
    alg_root(&v_operands, 1);
    Value v_texts = alg_widen(args[1], "List");
    (void)v_texts;
    alg_root(&v_texts, 1);
    int32_t rh_2065 = alg_hold_top;
    Value v_answer = alg_nil();
    (void)v_answer;
    alg_root(&v_answer, 1);
    alg_hold_top = rh_2065;
    (void)((v_answer = alg_hold(alg_list())));
    alg_hold_top = rh_2065;
    (void)(alg_hold(alg_invoke(v_answer, "Add", (Value[]){alg_literal("")}, 1)));
    alg_hold_top = rh_2065;
    Value v_live = alg_int(0);
    (void)v_live;
    alg_root(&v_live, 1);
    alg_hold_top = rh_2065;
    Value v_impure = alg_int(0);
    (void)v_impure;
    alg_root(&v_impure, 1);
    alg_hold_top = rh_2065;
    Value v_last = alg_hold(alg_subtract(alg_int(0), alg_int(1)));
    (void)v_last;
    alg_root(&v_last, 1);
    alg_hold_top = rh_2065;
    {
        int32_t rt_2066 = alg_root_top;
        int32_t rh_2067 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2067;
        {
            int32_t rh_2068 = alg_hold_top;
            for (; (alg_hold_top = rh_2068, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_operands, "Length"))))))); (alg_hold_top = rh_2068, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_2069 = alg_hold_top;
                    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "OrderConstant", (Value[]){alg_hold(alg_subscript_get(v_operands, v_i))}, 1)))))) {
                        {
                            int32_t rh_2070 = alg_hold_top;
                            (void)((v_live = alg_hold(alg_add(v_live, alg_int(1)))));
                            alg_hold_top = rh_2070;
                            (void)((v_last = v_i));
                            alg_hold_top = rh_2070;
                        }
                    }
                    alg_hold_top = rh_2069;
                    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "OrderPure", (Value[]){alg_hold(alg_subscript_get(v_operands, v_i))}, 1)))))) {
                        (void)((v_impure = alg_hold(alg_add(v_impure, alg_int(1)))));
                    }
                    alg_hold_top = rh_2069;
                }
            }
        }
        alg_hold_top = rh_2067;
        alg_root_top = rt_2066;
    }
    alg_hold_top = rh_2065;
    if (alg_truthy(alg_hold((or_slots[58] = alg_hold(alg_less(v_live, alg_int(2))), alg_truthy(or_slots[58]) ? or_slots[58] : alg_hold(alg_equal(v_impure, alg_int(0))))))) {
        {
            int32_t rh_2071 = alg_hold_top;
            {
                int32_t rt_2072 = alg_root_top;
                Value loop_225 = alg_iterable(v_texts);
                (void)loop_225;
                alg_root(&loop_225, 1);
                for (int32_t at_225 = 0; alg_iterable_more(loop_225, at_225); at_225++) {
                    alg_safe_point();
                    int32_t rt_2073 = alg_root_top;
                    Value v_text = alg_iterable_at(loop_225, at_225);
                    (void)v_text;
                    alg_root(&v_text, 1);
                    (void)(alg_hold((q_1 = alg_hold(v_answer), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(v_text))}, 1))));
                    alg_root_top = rt_2073;
                }
                alg_root_top = rt_2072;
            }
            alg_hold_top = rh_2071;
            Value ret_226 = v_answer;
            alg_root_top = rt_base;
            return ret_226;
            alg_hold_top = rh_2071;
        }
    }
    alg_hold_top = rh_2065;
    Value v_prefix = alg_literal("");
    (void)v_prefix;
    alg_root(&v_prefix, 1);
    alg_hold_top = rh_2065;
    {
        int32_t rt_2074 = alg_root_top;
        int32_t rh_2075 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2075;
        {
            int32_t rh_2076 = alg_hold_top;
            for (; (alg_hold_top = rh_2076, alg_truthy(alg_hold((q_2 = alg_hold(v_i), alg_less(q_2, alg_hold(alg_property(v_operands, "Length"))))))); (alg_hold_top = rh_2076, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_2077 = alg_hold_top;
                    if (alg_truthy(alg_hold((or_slots[59] = alg_hold(alg_less(v_i, v_last)), !alg_truthy(or_slots[59]) ? or_slots[59] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "OrderConstant", (Value[]){alg_hold(alg_subscript_get(v_operands, v_i))}, 1)))))))) {
                        {
                            int32_t rt_2078 = alg_root_top;
                            int32_t rh_2079 = alg_hold_top;
                            Value v_held = alg_hold(alg_str(alg_hold(alg_subscript_get(v_texts, v_i))));
                            (void)v_held;
                            alg_root(&v_held, 1);
                            alg_hold_top = rh_2079;
                            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "NeedsHold", (Value[]){alg_hold(alg_subscript_get(v_operands, v_i))}, 1)))))) {
                                (void)((v_held = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_hold("), v_held)), alg_char_value(41)))));
                            }
                            alg_hold_top = rh_2079;
                            Value v_temp = alg_hold(alg_invoke(v_this, "OrderTemp", NULL, 0));
                            (void)v_temp;
                            alg_root(&v_temp, 1);
                            alg_hold_top = rh_2079;
                            (void)((v_prefix = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_add(v_prefix, v_temp)), alg_literal(" = "))), alg_add(q_3, v_held))), alg_literal(", ")))));
                            alg_hold_top = rh_2079;
                            (void)(alg_hold(alg_invoke(v_answer, "Add", (Value[]){v_temp}, 1)));
                            alg_hold_top = rh_2079;
                            alg_root_top = rt_2078;
                        }
                    } else {
                        (void)(alg_hold((q_4 = alg_hold(v_answer), alg_invoke(q_4, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_texts, v_i))))}, 1))));
                    }
                    alg_hold_top = rh_2077;
                }
            }
        }
        alg_hold_top = rh_2075;
        alg_root_top = rt_2074;
    }
    alg_hold_top = rh_2065;
    (void)(alg_hold(alg_subscript_set(v_answer, alg_int(0), v_prefix)));
    alg_hold_top = rh_2065;
    Value ret_227 = v_answer;
    alg_root_top = rt_base;
    return ret_227;
    alg_hold_top = rh_2065;
    Value ret_228 = alg_nil();
    alg_root_top = rt_base;
    return ret_228;
}

static Value m_cemitter_orderedtexts_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_order = alg_widen(args[0], "List");
    (void)v_order;
    alg_root(&v_order, 1);
    int32_t rh_2080 = alg_hold_top;
    Value v_texts = alg_nil();
    (void)v_texts;
    alg_root(&v_texts, 1);
    alg_hold_top = rh_2080;
    (void)((v_texts = alg_hold(alg_list())));
    alg_hold_top = rh_2080;
    {
        int32_t rt_2081 = alg_root_top;
        int32_t rh_2082 = alg_hold_top;
        Value v_i = alg_int(1);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2082;
        {
            int32_t rh_2083 = alg_hold_top;
            for (; (alg_hold_top = rh_2083, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_order, "Length"))))))); (alg_hold_top = rh_2083, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                (void)(alg_hold((q_1 = alg_hold(v_texts), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_subscript_get(v_order, v_i))}, 1))));
            }
        }
        alg_hold_top = rh_2082;
        alg_root_top = rt_2081;
    }
    alg_hold_top = rh_2080;
    Value ret_229 = v_texts;
    alg_root_top = rt_base;
    return ret_229;
    alg_hold_top = rh_2080;
    Value ret_230 = alg_nil();
    alg_root_top = rt_base;
    return ret_230;
}

static Value m_cemitter_sequenced_2_list_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_order = alg_widen(args[0], "List");
    (void)v_order;
    alg_root(&v_order, 1);
    Value v_text = alg_widen(args[1], "String");
    (void)v_text;
    alg_root(&v_text, 1);
    int32_t rh_2084 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_str(alg_hold(alg_subscript_get(v_order, alg_int(0))))), alg_literal(""))))) {
        Value ret_231 = v_text;
        alg_root_top = rt_base;
        return ret_231;
    }
    alg_hold_top = rh_2084;
    Value ret_232 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_char_value(40), alg_hold(alg_str(alg_hold(alg_subscript_get(v_order, alg_int(0))))))), alg_add(q_0, v_text))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_232;
    alg_hold_top = rh_2084;
    Value ret_233 = alg_nil();
    alg_root_top = rt_base;
    return ret_233;
}

static Value m_cemitter_declareslocal_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_2085 = alg_hold_top;
    {
        int32_t rt_2086 = alg_root_top;
        Value loop_234 = alg_iterable(v_statements);
        (void)loop_234;
        alg_root(&loop_234, 1);
        for (int32_t at_234 = 0; alg_iterable_more(loop_234, at_234); at_234++) {
            alg_safe_point();
            int32_t rt_2087 = alg_root_top;
            Value v_each = alg_iterable_at(loop_234, at_234);
            (void)v_each;
            alg_root(&v_each, 1);
            {
                int32_t rh_2088 = alg_hold_top;
                if (alg_truthy(alg_hold((or_slots[60] = alg_is_class(v_each, k_varstmt), alg_truthy(or_slots[60]) ? or_slots[60] : alg_is_class(v_each, k_vargroupstmt))))) {
                    Value ret_235 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_235;
                }
                alg_hold_top = rh_2088;
                if (alg_truthy(alg_is_class(v_each, k_functionstmt))) {
                    Value ret_236 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_236;
                }
                alg_hold_top = rh_2088;
                if (alg_truthy(alg_hold((or_slots[61] = alg_is_class(v_each, k_labelstmt), !alg_truthy(or_slots[61]) ? or_slots[61] : alg_hold(alg_not_equal(alg_hold(alg_property(v_each, "Inner")), alg_nil())))))) {
                    if (alg_truthy(alg_hold((or_slots[62] = alg_is_class(alg_hold(alg_property(v_each, "Inner")), k_varstmt), alg_truthy(or_slots[62]) ? or_slots[62] : alg_is_class(alg_hold(alg_property(v_each, "Inner")), k_vargroupstmt))))) {
                        Value ret_237 = alg_bool(true);
                        alg_root_top = rt_base;
                        return ret_237;
                    }
                }
                alg_hold_top = rh_2088;
            }
            alg_root_top = rt_2087;
        }
        alg_root_top = rt_2086;
    }
    alg_hold_top = rh_2085;
    Value ret_238 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_238;
    alg_hold_top = rh_2085;
    Value ret_239 = alg_nil();
    alg_root_top = rt_base;
    return ret_239;
}

static Value m_cemitter_declarecell_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_initial = alg_widen(args[1], "String");
    (void)v_initial;
    alg_root(&v_initial, 1);
    int32_t rh_2089 = alg_hold_top;
    Value v_qualifier = alg_nil();
    (void)v_qualifier;
    alg_root(&v_qualifier, 1);
    alg_hold_top = rh_2089;
    (void)((v_qualifier = alg_literal("")));
    alg_hold_top = rh_2089;
    if (alg_truthy(alg_property(v_this, "Volatiles"))) {
        (void)((v_qualifier = alg_literal("volatile ")));
    }
    alg_hold_top = rh_2089;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_literal("Value "), v_qualifier)), alg_add(q_0, alg_hold(alg_invoke(v_this, "Cell", (Value[]){v_name}, 1))))), alg_literal(" = alg_cell("))), alg_add(q_1, v_initial))), alg_literal(");")))}, 1)));
    alg_hold_top = rh_2089;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("(void)"), alg_hold(alg_invoke(v_this, "Cell", (Value[]){v_name}, 1)))), alg_char_value(59)))}, 1)));
    alg_hold_top = rh_2089;
    (void)(alg_hold(alg_invoke(v_this, "Root", (Value[]){alg_hold(alg_add(alg_char_value(38), alg_hold(alg_invoke(v_this, "Cell", (Value[]){v_name}, 1)))), alg_char_value(49)}, 2)));
    alg_hold_top = rh_2089;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Cells"), "Add", (Value[]){v_name}, 1)));
    alg_hold_top = rh_2089;
    Value ret_240 = alg_nil();
    alg_root_top = rt_base;
    return ret_240;
}

static Value m_cemitter_hoistcells_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_2090 = alg_hold_top;
    {
        int32_t rt_2091 = alg_root_top;
        Value loop_241 = alg_iterable(v_statements);
        (void)loop_241;
        alg_root(&loop_241, 1);
        for (int32_t at_241 = 0; alg_iterable_more(loop_241, at_241); at_241++) {
            alg_safe_point();
            int32_t rt_2092 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_241, at_241);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_2093 = alg_hold_top;
                if (alg_truthy(alg_hold((or_slots[63] = alg_is_class(v_thestmt, k_varstmt), !alg_truthy(or_slots[63]) ? or_slots[63] : alg_hold((q_0 = alg_hold(alg_property(v_this, "Boxed")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))))))) {
                    {
                        int32_t rh_2094 = alg_hold_top;
                        (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Locals")), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                        alg_hold_top = rh_2094;
                        (void)(alg_hold(alg_invoke(v_this, "DeclareCell", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_literal("alg_nil()")}, 2)));
                        alg_hold_top = rh_2094;
                    }
                }
                alg_hold_top = rh_2093;
                if (alg_truthy(alg_hold((or_slots[66] = alg_hold((or_slots[65] = alg_hold((or_slots[64] = alg_is_class(v_thestmt, k_functionstmt), !alg_truthy(or_slots[64]) ? or_slots[64] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsTest", (Value[]){v_thestmt}, 1)))))), !alg_truthy(or_slots[65]) ? or_slots[65] : alg_hold(alg_equal(alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "Symbol")))), alg_literal(""))))), !alg_truthy(or_slots[66]) ? or_slots[66] : alg_hold((q_2 = alg_hold(alg_property(v_this, "Boxed")), alg_invoke(q_2, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))))))) {
                    {
                        int32_t rh_2095 = alg_hold_top;
                        (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Locals")), alg_invoke(q_3, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                        alg_hold_top = rh_2095;
                        (void)(alg_hold(alg_invoke(v_this, "DeclareCell", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_literal("alg_nil()")}, 2)));
                        alg_hold_top = rh_2095;
                    }
                }
                alg_hold_top = rh_2093;
                if (alg_truthy(alg_is_class(v_thestmt, k_vargroupstmt))) {
                    {
                        int32_t rt_2096 = alg_root_top;
                        Value loop_242 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                        (void)loop_242;
                        alg_root(&loop_242, 1);
                        for (int32_t at_242 = 0; alg_iterable_more(loop_242, at_242); at_242++) {
                            alg_safe_point();
                            int32_t rt_2097 = alg_root_top;
                            Value v_thename = alg_iterable_at(loop_242, at_242);
                            (void)v_thename;
                            alg_root(&v_thename, 1);
                            if (alg_truthy(alg_hold((q_4 = alg_hold(alg_property(v_this, "Boxed")), alg_invoke(q_4, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme"))))}, 1))))) {
                                {
                                    int32_t rh_2098 = alg_hold_top;
                                    (void)(alg_hold((q_5 = alg_hold(alg_property(v_this, "Locals")), alg_invoke(q_5, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme"))))}, 1))));
                                    alg_hold_top = rh_2098;
                                    (void)(alg_hold(alg_invoke(v_this, "DeclareCell", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme")))), alg_literal("alg_nil()")}, 2)));
                                    alg_hold_top = rh_2098;
                                }
                            }
                            alg_root_top = rt_2097;
                        }
                        alg_root_top = rt_2096;
                    }
                }
                alg_hold_top = rh_2093;
            }
            alg_root_top = rt_2092;
        }
        alg_root_top = rt_2091;
    }
    alg_hold_top = rh_2090;
    Value ret_243 = alg_nil();
    alg_root_top = rt_base;
    return ret_243;
}

static Value m_cemitter_emithandlerbody_3_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_handler = args[0];
    (void)v_handler;
    alg_root(&v_handler, 1);
    Value v_frame = alg_widen(args[1], "String");
    (void)v_frame;
    alg_root(&v_frame, 1);
    Value v_ending = args[2];
    (void)v_ending;
    alg_root(&v_ending, 1);
    int32_t rh_2099 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_ending, alg_nil())))) {
        {
            int32_t rh_2100 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "EmitHandlerBody", (Value[]){v_handler, v_frame}, 2)));
            alg_hold_top = rh_2100;
            Value ret_244 = alg_nil();
            alg_root_top = rt_base;
            return ret_244;
            alg_hold_top = rh_2100;
        }
    }
    alg_hold_top = rh_2099;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "TryEndings"), "Add", (Value[]){v_ending}, 1)));
    alg_hold_top = rh_2099;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "TryFramed"), "Add", (Value[]){alg_bool(false)}, 1)));
    alg_hold_top = rh_2099;
    (void)(alg_set_property(v_this, "TryDepth", alg_hold(alg_add(alg_property(v_this, "TryDepth"), alg_int(1)))));
    alg_hold_top = rh_2099;
    (void)(alg_hold(alg_invoke(v_this, "EmitHandlerBody", (Value[]){v_handler, v_frame}, 2)));
    alg_hold_top = rh_2099;
    (void)(alg_set_property(v_this, "TryDepth", alg_hold(alg_subtract(alg_property(v_this, "TryDepth"), alg_int(1)))));
    alg_hold_top = rh_2099;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "TryEndings")), alg_invoke(q_0, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "TryEndings"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_2099;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "TryFramed")), alg_invoke(q_1, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "TryFramed"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_2099;
    Value ret_245 = alg_nil();
    alg_root_top = rt_base;
    return ret_245;
}

static Value m_cemitter_emithandlerbody_2_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_handler = args[0];
    (void)v_handler;
    alg_root(&v_handler, 1);
    Value v_frame = alg_widen(args[1], "String");
    (void)v_frame;
    alg_root(&v_frame, 1);
    int32_t rh_2101 = alg_hold_top;
    Value v_mark = alg_hold(alg_invoke(v_this, "OpenScope", NULL, 0));
    (void)v_mark;
    alg_root(&v_mark, 1);
    alg_hold_top = rh_2101;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(123)}, 1)));
    alg_hold_top = rh_2101;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2101;
    Value v_roots = alg_hold(alg_invoke(v_this, "OpenRoots", (Value[]){alg_bool(true)}, 1));
    (void)v_roots;
    alg_root(&v_roots, 1);
    alg_hold_top = rh_2101;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Locals")), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_handler, "Name"))))}, 1))));
    alg_hold_top = rh_2101;
    if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(v_this, "Boxed")), alg_invoke(q_1, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_handler, "Name"))))}, 1))))) {
        (void)(alg_hold((q_2 = alg_hold(alg_str(alg_hold(alg_property(v_handler, "Name")))), alg_invoke(v_this, "DeclareCell", (Value[]){q_2, alg_hold(alg_add(v_frame, alg_literal(".raised")))}, 2))));
    } else {
        {
            int32_t rh_2102 = alg_hold_top;
            (void)(alg_hold((q_3 = alg_hold(alg_invoke(v_this, "VariableName", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_handler, "Name"))))}, 1)), alg_invoke(v_this, "DeclareLocal", (Value[]){q_3, alg_hold(alg_add(v_frame, alg_literal(".raised")))}, 2))));
            alg_hold_top = rh_2102;
        }
    }
    alg_hold_top = rh_2101;
    (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_handler, "Body"))}, 1)));
    alg_hold_top = rh_2101;
    (void)(alg_hold(alg_invoke(v_this, "CloseRoots", (Value[]){v_roots}, 1)));
    alg_hold_top = rh_2101;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2101;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(125)}, 1)));
    alg_hold_top = rh_2101;
    (void)(alg_hold(alg_invoke(v_this, "CloseScope", (Value[]){v_mark}, 1)));
    alg_hold_top = rh_2101;
    Value ret_246 = alg_nil();
    alg_root_top = rt_base;
    return ret_246;
}

static Value m_cemitter_declaredtypes_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_themethod = args[0];
    (void)v_themethod;
    alg_root(&v_themethod, 1);
    int32_t rh_2103 = alg_hold_top;
    Value v_types = alg_nil();
    (void)v_types;
    alg_root(&v_types, 1);
    alg_hold_top = rh_2103;
    (void)((v_types = alg_hold(alg_list())));
    alg_hold_top = rh_2103;
    {
        int32_t rt_2104 = alg_root_top;
        int32_t rh_2105 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2105;
        {
            int32_t rh_2106 = alg_hold_top;
            for (; (alg_hold_top = rh_2106, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(alg_hold(alg_property(v_themethod, "Params")), "Length"))))))); (alg_hold_top = rh_2106, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_2107 = alg_root_top;
                    int32_t rh_2108 = alg_hold_top;
                    Value v_declared = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(v_themethod, "ParamTypes")), alg_subscript_get(q_1, v_i)))));
                    (void)v_declared;
                    alg_root(&v_declared, 1);
                    alg_hold_top = rh_2108;
                    if (alg_truthy(alg_hold(alg_equal(v_declared, alg_literal(""))))) {
                        (void)((v_declared = alg_literal("Any")));
                    }
                    alg_hold_top = rh_2108;
                    (void)(alg_hold(alg_invoke(v_types, "Add", (Value[]){v_declared}, 1)));
                    alg_hold_top = rh_2108;
                    alg_root_top = rt_2107;
                }
            }
        }
        alg_hold_top = rh_2105;
        alg_root_top = rt_2104;
    }
    alg_hold_top = rh_2103;
    Value ret_247 = v_types;
    alg_root_top = rt_base;
    return ret_247;
    alg_hold_top = rh_2103;
    Value ret_248 = alg_nil();
    alg_root_top = rt_base;
    return ret_248;
}

static Value m_cemitter_parametertable_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_themethod = args[0];
    (void)v_themethod;
    alg_root(&v_themethod, 1);
    int32_t rh_2109 = alg_hold_top;
    Value v_written = alg_nil();
    (void)v_written;
    alg_root(&v_written, 1);
    alg_hold_top = rh_2109;
    (void)((v_written = alg_hold(alg_list())));
    alg_hold_top = rh_2109;
    {
        int32_t rt_2110 = alg_root_top;
        int32_t rh_2111 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2111;
        {
            int32_t rh_2112 = alg_hold_top;
            for (; (alg_hold_top = rh_2112, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(alg_hold(alg_property(v_themethod, "Params")), "Length"))))))); (alg_hold_top = rh_2112, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_2113 = alg_root_top;
                    int32_t rh_2114 = alg_hold_top;
                    Value v_declared = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(v_themethod, "ParamTypes")), alg_subscript_get(q_1, v_i)))));
                    (void)v_declared;
                    alg_root(&v_declared, 1);
                    alg_hold_top = rh_2114;
                    if (alg_truthy(alg_hold(alg_equal(v_declared, alg_literal(""))))) {
                        (void)((v_declared = alg_literal("Any")));
                    }
                    alg_hold_top = rh_2114;
                    if (alg_truthy(alg_hold((q_2 = alg_hold(v_i), alg_less(q_2, alg_hold(alg_property(alg_hold(alg_property(v_themethod, "ParamGenerics")), "Length"))))))) {
                        {
                            int32_t rt_2115 = alg_root_top;
                            int32_t rh_2116 = alg_hold_top;
                            Value v_element = alg_hold(alg_str(alg_hold((q_3 = alg_hold(alg_property(v_themethod, "ParamGenerics")), alg_subscript_get(q_3, v_i)))));
                            (void)v_element;
                            alg_root(&v_element, 1);
                            alg_hold_top = rh_2116;
                            if (alg_truthy(alg_hold(alg_not_equal(v_element, alg_literal(""))))) {
                                (void)((v_declared = alg_hold((q_4 = alg_hold(alg_add(v_declared, alg_literal(" of "))), alg_add(q_4, v_element)))));
                            }
                            alg_hold_top = rh_2116;
                            alg_root_top = rt_2115;
                        }
                    }
                    alg_hold_top = rh_2114;
                    (void)(alg_hold((q_7 = alg_hold(v_written), alg_invoke(q_7, "Add", (Value[]){alg_hold((q_6 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_property(alg_hold((q_5 = alg_hold(alg_property(v_themethod, "Params")), alg_subscript_get(q_5, v_i))), "Lexeme")))), alg_literal(" : "))), alg_add(q_6, v_declared)))}, 1))));
                    alg_hold_top = rh_2114;
                    alg_root_top = rt_2113;
                }
            }
        }
        alg_hold_top = rh_2111;
        alg_root_top = rt_2110;
    }
    alg_hold_top = rh_2109;
    Value ret_249 = v_written;
    alg_root_top = rt_base;
    return ret_249;
    alg_hold_top = rh_2109;
    Value ret_250 = alg_nil();
    alg_root_top = rt_base;
    return ret_250;
}

static Value m_cemitter_collectshadowarities_2_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    Value v_hidden = alg_widen(args[1], "List");
    (void)v_hidden;
    alg_root(&v_hidden, 1);
    int32_t rh_2117 = alg_hold_top;
    {
        int32_t rt_2118 = alg_root_top;
        Value loop_251 = alg_iterable(v_statements);
        (void)loop_251;
        alg_root(&loop_251, 1);
        for (int32_t at_251 = 0; alg_iterable_more(loop_251, at_251); at_251++) {
            alg_safe_point();
            int32_t rt_2119 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_251, at_251);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rt_2120 = alg_root_top;
                int32_t rh_2121 = alg_hold_top;
                Value v_named = alg_hold((or_slots[70] = alg_hold((or_slots[69] = alg_hold((or_slots[68] = alg_hold((or_slots[67] = alg_is_class(v_thestmt, k_functionstmt), alg_truthy(or_slots[67]) ? or_slots[67] : alg_is_class(v_thestmt, k_classstmt))), alg_truthy(or_slots[68]) ? or_slots[68] : alg_is_class(v_thestmt, k_objectstmt))), alg_truthy(or_slots[69]) ? or_slots[69] : alg_is_class(v_thestmt, k_varstmt))), alg_truthy(or_slots[70]) ? or_slots[70] : alg_is_class(v_thestmt, k_enumstmt)));
                (void)v_named;
                alg_root(&v_named, 1);
                alg_hold_top = rh_2121;
                if (alg_truthy(alg_hold(alg_not(v_named)))) {
                    continue;
                }
                alg_hold_top = rh_2121;
                Value v_thename = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))));
                (void)v_thename;
                alg_root(&v_thename, 1);
                alg_hold_top = rh_2121;
                Value v_privateQ = alg_bool(false);
                (void)v_privateQ;
                alg_root(&v_privateQ, 1);
                alg_hold_top = rh_2121;
                {
                    int32_t rt_2122 = alg_root_top;
                    Value loop_252 = alg_iterable(v_hidden);
                    (void)loop_252;
                    alg_root(&loop_252, 1);
                    for (int32_t at_252 = 0; alg_iterable_more(loop_252, at_252); at_252++) {
                        alg_safe_point();
                        int32_t rt_2123 = alg_root_top;
                        Value v_each = alg_iterable_at(loop_252, at_252);
                        (void)v_each;
                        alg_root(&v_each, 1);
                        if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_each))}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_thename}, 1))))))) {
                            (void)((v_privateQ = alg_bool(true)));
                        }
                        alg_root_top = rt_2123;
                    }
                    alg_root_top = rt_2122;
                }
                alg_hold_top = rh_2121;
                if (alg_truthy(v_privateQ)) {
                    continue;
                }
                alg_hold_top = rh_2121;
                if (alg_truthy(alg_hold(alg_not((alg_is_class(v_thestmt, k_functionstmt)))))) {
                    {
                        int32_t rh_2124 = alg_hold_top;
                        (void)(alg_hold(alg_invoke(alg_property(v_this, "ShadowWhole"), "Add", (Value[]){v_thename}, 1)));
                        alg_hold_top = rh_2124;
                        continue;
                        alg_hold_top = rh_2124;
                    }
                }
                alg_hold_top = rh_2121;
                if (alg_truthy(alg_hold(alg_invoke(v_this, "IsTest", (Value[]){v_thestmt}, 1)))) {
                    continue;
                }
                alg_hold_top = rh_2121;
                if (alg_truthy(alg_hold(alg_invoke(v_this, "Variadic", (Value[]){v_thestmt}, 1)))) {
                    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "ShadowArities")), alg_invoke(q_2, "Add", (Value[]){alg_hold((q_1 = alg_hold(alg_add(v_thename, alg_literal("/~"))), alg_add(q_1, alg_hold(alg_str(alg_hold(alg_subtract(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length")), alg_int(1))))))))}, 1))));
                } else {
                    (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "ShadowArities")), alg_invoke(q_4, "Add", (Value[]){alg_hold((q_3 = alg_hold(alg_add(v_thename, alg_char_value(47))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length")))))))}, 1))));
                }
                alg_hold_top = rh_2121;
                alg_root_top = rt_2120;
            }
            alg_root_top = rt_2119;
        }
        alg_root_top = rt_2118;
    }
    alg_hold_top = rh_2117;
    Value ret_253 = alg_nil();
    alg_root_top = rt_base;
    return ret_253;
}

static Value m_cemitter_takesover_2_string_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_count = alg_widen(args[1], "Integer");
    (void)v_count;
    alg_root(&v_count, 1);
    int32_t rh_2125 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "ShadowNames"), "Contains", (Value[]){v_name}, 1)))))) {
        Value ret_254 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_254;
    }
    alg_hold_top = rh_2125;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "ShadowWhole"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_255 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_255;
    }
    alg_hold_top = rh_2125;
    if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(v_this, "ShadowArities")), alg_invoke(q_1, "Contains", (Value[]){alg_hold((q_0 = alg_hold(alg_add(v_name, alg_char_value(47))), alg_add(q_0, alg_hold(alg_str(v_count)))))}, 1))))) {
        Value ret_256 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_256;
    }
    alg_hold_top = rh_2125;
    {
        int32_t rt_2126 = alg_root_top;
        int32_t rh_2127 = alg_hold_top;
        Value v_fixed = alg_int(0);
        (void)v_fixed;
        alg_root(&v_fixed, 1);
        alg_hold_top = rh_2127;
        {
            int32_t rh_2128 = alg_hold_top;
            for (; (alg_hold_top = rh_2128, alg_truthy(alg_hold(alg_less_equal(v_fixed, v_count)))); (alg_hold_top = rh_2128, (v_fixed = alg_hold(alg_add(v_fixed, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_3 = alg_hold(alg_property(v_this, "ShadowArities")), alg_invoke(q_3, "Contains", (Value[]){alg_hold((q_2 = alg_hold(alg_add(v_name, alg_literal("/~"))), alg_add(q_2, alg_hold(alg_str(v_fixed)))))}, 1))))) {
                    Value ret_257 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_257;
                }
            }
        }
        alg_hold_top = rh_2127;
        alg_root_top = rt_2126;
    }
    alg_hold_top = rh_2125;
    Value ret_258 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_258;
    alg_hold_top = rh_2125;
    Value ret_259 = alg_nil();
    alg_root_top = rt_base;
    return ret_259;
}

static Value m_cemitter_variadic_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2129 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length")), alg_int(0))))) {
        Value ret_260 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_260;
    }
    alg_hold_top = rh_2129;
    Value v_last = alg_hold(alg_subtract(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length")), alg_int(1)));
    (void)v_last;
    alg_root(&v_last, 1);
    alg_hold_top = rh_2129;
    if (alg_truthy(alg_hold((q_0 = alg_hold(v_last), alg_greater_equal(q_0, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "ParamTypes")), "Length"))))))) {
        Value ret_261 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_261;
    }
    alg_hold_top = rh_2129;
    if (alg_truthy(alg_hold((q_1 = alg_hold(v_last), alg_greater_equal(q_1, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "ParamGenerics")), "Length"))))))) {
        Value ret_262 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_262;
    }
    alg_hold_top = rh_2129;
    Value ret_263 = alg_hold((or_slots[71] = alg_hold(alg_equal(alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold((q_2 = alg_hold(alg_property(v_thestmt, "ParamTypes")), alg_subscript_get(q_2, v_last)))}, 1)), alg_literal("List"))), !alg_truthy(or_slots[71]) ? or_slots[71] : alg_hold(alg_not_equal(alg_hold(alg_str(alg_hold((q_3 = alg_hold(alg_property(v_thestmt, "ParamGenerics")), alg_subscript_get(q_3, v_last))))), alg_literal("")))));
    alg_root_top = rt_base;
    return ret_263;
    alg_hold_top = rh_2129;
    Value ret_264 = alg_nil();
    alg_root_top = rt_base;
    return ret_264;
}

static Value m_cemitter_methodsymbol_2_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_owner = alg_widen(args[0], "String");
    (void)v_owner;
    alg_root(&v_owner, 1);
    Value v_themethod = args[1];
    (void)v_themethod;
    alg_root(&v_themethod, 1);
    int32_t rh_2130 = alg_hold_top;
    Value v_symbol = alg_nil();
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    alg_hold_top = rh_2130;
    (void)((v_symbol = alg_hold((q_1 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("m_"), alg_hold(alg_invoke(v_this, "Escaped", (Value[]){v_owner}, 1)))), alg_char_value(95))), alg_add(q_0, alg_hold(alg_invoke(v_this, "Escaped", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_themethod, "Name")), "Lexeme"))))}, 1))))), alg_char_value(95))), alg_add(q_1, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_themethod, "Params")), "Length")))))))));
    alg_hold_top = rh_2130;
    Value v_types = alg_hold(alg_invoke(v_this, "DeclaredTypes", (Value[]){v_themethod}, 1));
    (void)v_types;
    alg_root(&v_types, 1);
    alg_hold_top = rh_2130;
    {
        int32_t rt_2131 = alg_root_top;
        Value loop_265 = alg_iterable(v_types);
        (void)loop_265;
        alg_root(&loop_265, 1);
        for (int32_t at_265 = 0; alg_iterable_more(loop_265, at_265); at_265++) {
            alg_safe_point();
            int32_t rt_2132 = alg_root_top;
            Value v_thetype = alg_iterable_at(loop_265, at_265);
            (void)v_thetype;
            alg_root(&v_thetype, 1);
            if (alg_truthy(alg_hold(alg_not_equal(v_thetype, alg_literal("Any"))))) {
                (void)((v_symbol = alg_hold((q_2 = alg_hold(alg_add(v_symbol, alg_char_value(95))), alg_add(q_2, alg_hold(alg_invoke(v_this, "Escaped", (Value[]){alg_hold(alg_str(v_thetype))}, 1)))))));
            }
            alg_root_top = rt_2132;
        }
        alg_root_top = rt_2131;
    }
    alg_hold_top = rh_2130;
    Value ret_266 = v_symbol;
    alg_root_top = rt_base;
    return ret_266;
    alg_hold_top = rh_2130;
    Value ret_267 = alg_nil();
    alg_root_top = rt_base;
    return ret_267;
}

static Value m_cemitter_namesvisible_3_string_list_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_supername = alg_widen(args[0], "String");
    (void)v_supername;
    alg_root(&v_supername, 1);
    Value v_own = alg_widen(args[1], "List");
    (void)v_own;
    alg_root(&v_own, 1);
    Value v_fields = alg_widen(args[2], "Boolean");
    (void)v_fields;
    alg_root(&v_fields, 1);
    int32_t rh_2133 = alg_hold_top;
    Value v_names = alg_nil();
    (void)v_names;
    alg_root(&v_names, 1);
    alg_hold_top = rh_2133;
    Value v_at = alg_nil();
    (void)v_at;
    alg_root(&v_at, 1);
    alg_hold_top = rh_2133;
    (void)((v_names = alg_hold(alg_set())));
    alg_hold_top = rh_2133;
    {
        int32_t rt_2134 = alg_root_top;
        Value loop_268 = alg_iterable(v_own);
        (void)loop_268;
        alg_root(&loop_268, 1);
        for (int32_t at_268 = 0; alg_iterable_more(loop_268, at_268); at_268++) {
            alg_safe_point();
            int32_t rt_2135 = alg_root_top;
            Value v_each = alg_iterable_at(loop_268, at_268);
            (void)v_each;
            alg_root(&v_each, 1);
            (void)(alg_hold((q_0 = alg_hold(v_names), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_each, "Name")), "Lexeme"))}, 1))}, 1))));
            alg_root_top = rt_2135;
        }
        alg_root_top = rt_2134;
    }
    alg_hold_top = rh_2133;
    (void)((v_at = v_supername));
    alg_hold_top = rh_2133;
    {
        int32_t rh_2136 = alg_hold_top;
        while ((alg_hold_top = rh_2136, alg_truthy(alg_hold(alg_not_equal(v_at, alg_literal("")))))) {
            alg_safe_point();
            {
                int32_t rt_2137 = alg_root_top;
                int32_t rh_2138 = alg_hold_top;
                if (alg_truthy(alg_hold(alg_not(alg_hold((q_1 = alg_hold(alg_property(v_this, "Classes")), alg_invoke(q_1, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_at}, 1))}, 1))))))) {
                    Value ret_269 = v_names;
                    alg_root_top = rt_base;
                    return ret_269;
                }
                alg_hold_top = rh_2138;
                Value v_ancestor = alg_hold((q_2 = alg_hold(alg_property(v_this, "Classes")), alg_invoke(q_2, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_at}, 1))}, 1)));
                (void)v_ancestor;
                alg_root(&v_ancestor, 1);
                alg_hold_top = rh_2138;
                Value v_inherited = alg_hold(alg_property(v_ancestor, "Methods"));
                (void)v_inherited;
                alg_root(&v_inherited, 1);
                alg_hold_top = rh_2138;
                if (alg_truthy(v_fields)) {
                    (void)((v_inherited = alg_hold(alg_property(v_ancestor, "Fields"))));
                }
                alg_hold_top = rh_2138;
                {
                    int32_t rt_2139 = alg_root_top;
                    Value loop_270 = alg_iterable(v_inherited);
                    (void)loop_270;
                    alg_root(&loop_270, 1);
                    for (int32_t at_270 = 0; alg_iterable_more(loop_270, at_270); at_270++) {
                        alg_safe_point();
                        int32_t rt_2140 = alg_root_top;
                        Value v_item = alg_iterable_at(loop_270, at_270);
                        (void)v_item;
                        alg_root(&v_item, 1);
                        (void)(alg_hold((q_3 = alg_hold(v_names), alg_invoke(q_3, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_item, "Name")), "Lexeme"))}, 1))}, 1))));
                        alg_root_top = rt_2140;
                    }
                    alg_root_top = rt_2139;
                }
                alg_hold_top = rh_2138;
                (void)((v_at = alg_literal("")));
                alg_hold_top = rh_2138;
                if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_ancestor, "Superclass")), alg_nil())))) {
                    (void)((v_at = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_ancestor, "Superclass")), "Name")), "Lexeme"))))));
                }
                alg_hold_top = rh_2138;
                alg_root_top = rt_2137;
            }
        }
    }
    alg_hold_top = rh_2133;
    Value ret_271 = v_names;
    alg_root_top = rt_base;
    return ret_271;
    alg_hold_top = rh_2133;
    Value ret_272 = alg_nil();
    alg_root_top = rt_base;
    return ret_272;
}

static Value m_cemitter_emitmethod_2_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_owner = alg_widen(args[0], "String");
    (void)v_owner;
    alg_root(&v_owner, 1);
    Value v_themethod = args[1];
    (void)v_themethod;
    alg_root(&v_themethod, 1);
    int32_t rh_2141 = alg_hold_top;
    Value v_enclosinglocals = alg_nil();
    (void)v_enclosinglocals;
    alg_root(&v_enclosinglocals, 1);
    alg_hold_top = rh_2141;
    Value v_enclosingtop = alg_nil();
    (void)v_enclosingtop;
    alg_root(&v_enclosingtop, 1);
    alg_hold_top = rh_2141;
    Value v_enclosingdepth = alg_nil();
    (void)v_enclosingdepth;
    alg_root(&v_enclosingdepth, 1);
    alg_hold_top = rh_2141;
    Value v_opening = alg_nil();
    (void)v_opening;
    alg_root(&v_opening, 1);
    alg_hold_top = rh_2141;
    (void)((v_enclosinglocals = alg_property(v_this, "Locals")));
    alg_hold_top = rh_2141;
    (void)((v_enclosingtop = alg_property(v_this, "AtTopLevel")));
    alg_hold_top = rh_2141;
    (void)((v_enclosingdepth = alg_property(v_this, "Depth")));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Locals", alg_hold(alg_list())));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "AtTopLevel", alg_bool(false)));
    alg_hold_top = rh_2141;
    Value v_enclosingtarget = alg_property(v_this, "Target");
    (void)v_enclosingtarget;
    alg_root(&v_enclosingtarget, 1);
    alg_hold_top = rh_2141;
    Value v_enclosingbody = alg_property(v_this, "Body");
    (void)v_enclosingbody;
    alg_root(&v_enclosingbody, 1);
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Target", alg_literal("body")));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Body", alg_hold(alg_buffer(alg_int(0)))));
    alg_hold_top = rh_2141;
    Value v_enclosingordertemps = alg_property(v_this, "OrderTemps");
    (void)v_enclosingordertemps;
    alg_root(&v_enclosingordertemps, 1);
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "OrderTemps", alg_int(0)));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Depth", alg_int(1)));
    alg_hold_top = rh_2141;
    Value v_enclosingvolatiles = alg_property(v_this, "Volatiles");
    (void)v_enclosingvolatiles;
    alg_root(&v_enclosingvolatiles, 1);
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Volatiles", alg_hold(alg_invoke(v_this, "ContainsTry", (Value[]){alg_hold(alg_property(v_themethod, "Body"))}, 1))));
    alg_hold_top = rh_2141;
    Value v_enclosingnestedin = alg_property(v_this, "NestedIn");
    (void)v_enclosingnestedin;
    alg_root(&v_enclosingnestedin, 1);
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "NestedIn", alg_hold(alg_invoke(v_this, "MethodSymbol", (Value[]){v_owner, v_themethod}, 2))));
    alg_hold_top = rh_2141;
    Value v_enclosingframeroots = alg_property(v_this, "FrameRoots");
    (void)v_enclosingframeroots;
    alg_root(&v_enclosingframeroots, 1);
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "FrameRoots", alg_literal("rt_base")));
    alg_hold_top = rh_2141;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("int32_t "), alg_property(v_this, "FrameRoots"))), alg_literal(" = alg_root_top;")))}, 1)));
    alg_hold_top = rh_2141;
    (void)(alg_hold(alg_invoke(v_this, "Root", (Value[]){alg_literal("&v_this"), alg_char_value(49)}, 2)));
    alg_hold_top = rh_2141;
    (void)(alg_hold(alg_invoke(v_this, "Root", (Value[]){alg_literal("args"), alg_literal("count")}, 2)));
    alg_hold_top = rh_2141;
    Value v_enclosingboxed = alg_property(v_this, "Boxed");
    (void)v_enclosingboxed;
    alg_root(&v_enclosingboxed, 1);
    alg_hold_top = rh_2141;
    Value v_enclosingcaptured = alg_property(v_this, "Captured");
    (void)v_enclosingcaptured;
    alg_root(&v_enclosingcaptured, 1);
    alg_hold_top = rh_2141;
    Value v_enclosingcells = alg_property(v_this, "Cells");
    (void)v_enclosingcells;
    alg_root(&v_enclosingcells, 1);
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Boxed", alg_hold(alg_list())));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Captured", alg_hold(alg_map())));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Cells", alg_hold(alg_list())));
    alg_hold_top = rh_2141;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "DeclaresNested", (Value[]){alg_hold(alg_property(v_themethod, "Body"))}, 1)))) {
        {
            int32_t rh_2142 = alg_hold_top;
            (void)(alg_set_property(v_this, "Boxed", alg_hold(alg_invoke(v_this, "BoundNames", (Value[]){v_themethod}, 1))));
            alg_hold_top = rh_2142;
            (void)(alg_hold(alg_invoke(v_this, "AddOnce", (Value[]){alg_property(v_this, "Boxed"), alg_literal("this")}, 2)));
            alg_hold_top = rh_2142;
            (void)(alg_hold(alg_invoke(v_this, "DeclareCell", (Value[]){alg_literal("this"), alg_literal("v_this")}, 2)));
            alg_hold_top = rh_2142;
        }
    }
    alg_hold_top = rh_2141;
    Value v_enclosingtrydepth = alg_property(v_this, "TryDepth");
    (void)v_enclosingtrydepth;
    alg_root(&v_enclosingtrydepth, 1);
    alg_hold_top = rh_2141;
    Value v_enclosinglooptry = alg_property(v_this, "LoopTryDepth");
    (void)v_enclosinglooptry;
    alg_root(&v_enclosinglooptry, 1);
    alg_hold_top = rh_2141;
    Value v_enclosingendings = alg_property(v_this, "TryEndings");
    (void)v_enclosingendings;
    alg_root(&v_enclosingendings, 1);
    alg_hold_top = rh_2141;
    Value v_enclosingframed = alg_property(v_this, "TryFramed");
    (void)v_enclosingframed;
    alg_root(&v_enclosingframed, 1);
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "TryDepth", alg_int(0)));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "LoopTryDepth", alg_int(0)));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "TryEndings", alg_hold(alg_hold(alg_list()))));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "TryFramed", alg_hold(alg_hold(alg_list()))));
    alg_hold_top = rh_2141;
    {
        int32_t rt_2143 = alg_root_top;
        int32_t rh_2144 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2144;
        {
            int32_t rh_2145 = alg_hold_top;
            for (; (alg_hold_top = rh_2145, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(alg_hold(alg_property(v_themethod, "Params")), "Length"))))))); (alg_hold_top = rh_2145, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_2146 = alg_root_top;
                    int32_t rh_2147 = alg_hold_top;
                    Value v_name = alg_hold(alg_str(alg_hold(alg_property(alg_hold((q_1 = alg_hold(alg_property(v_themethod, "Params")), alg_subscript_get(q_1, v_i))), "Lexeme"))));
                    (void)v_name;
                    alg_root(&v_name, 1);
                    alg_hold_top = rh_2147;
                    (void)(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Add", (Value[]){v_name}, 1)));
                    alg_hold_top = rh_2147;
                    Value v_slot = alg_hold(alg_add(alg_hold(alg_add(alg_literal("args["), alg_hold(alg_str(v_i)))), alg_char_value(93)));
                    (void)v_slot;
                    alg_root(&v_slot, 1);
                    alg_hold_top = rh_2147;
                    if (alg_truthy(alg_hold((q_2 = alg_hold(v_i), alg_less(q_2, alg_hold(alg_property(alg_hold(alg_property(v_themethod, "ParamTypes")), "Length"))))))) {
                        {
                            int32_t rt_2148 = alg_root_top;
                            int32_t rh_2149 = alg_hold_top;
                            Value v_declared = alg_hold(alg_str(alg_hold((q_3 = alg_hold(alg_property(v_themethod, "ParamTypes")), alg_subscript_get(q_3, v_i)))));
                            (void)v_declared;
                            alg_root(&v_declared, 1);
                            alg_hold_top = rh_2149;
                            if (alg_truthy(alg_hold((or_slots[72] = alg_hold(alg_not_equal(v_declared, alg_literal(""))), !alg_truthy(or_slots[72]) ? or_slots[72] : alg_hold(alg_not_equal(v_declared, alg_literal("Any"))))))) {
                                (void)((v_slot = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_widen("), v_slot)), alg_literal(", "))), alg_add(q_4, alg_hold(f_quotec(NULL, (Value[]){v_declared}, 1))))), alg_char_value(41)))));
                            }
                            alg_hold_top = rh_2149;
                            alg_root_top = rt_2148;
                        }
                    }
                    alg_hold_top = rh_2147;
                    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Boxed"), "Contains", (Value[]){v_name}, 1)))) {
                        (void)(alg_hold(alg_invoke(v_this, "DeclareCell", (Value[]){v_name, v_slot}, 2)));
                    } else {
                        {
                            int32_t rh_2150 = alg_hold_top;
                            (void)(alg_hold((q_5 = alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_name}, 1)), alg_invoke(v_this, "DeclareLocal", (Value[]){q_5, v_slot}, 2))));
                            alg_hold_top = rh_2150;
                        }
                    }
                    alg_hold_top = rh_2147;
                    alg_root_top = rt_2146;
                }
            }
        }
        alg_hold_top = rh_2144;
        alg_root_top = rt_2143;
    }
    alg_hold_top = rh_2141;
    (void)(alg_hold(alg_invoke(v_this, "HoistCells", (Value[]){alg_hold(alg_property(v_themethod, "Body"))}, 1)));
    alg_hold_top = rh_2141;
    (void)(alg_hold(alg_invoke(v_this, "PushLabels", (Value[]){alg_hold(alg_property(v_themethod, "Body"))}, 1)));
    alg_hold_top = rh_2141;
    Value v_holds = alg_hold(alg_invoke(v_this, "OpenHolds", NULL, 0));
    (void)v_holds;
    alg_root(&v_holds, 1);
    alg_hold_top = rh_2141;
    {
        int32_t rt_2151 = alg_root_top;
        Value loop_273 = alg_iterable(alg_hold(alg_property(v_themethod, "Body")));
        (void)loop_273;
        alg_root(&loop_273, 1);
        for (int32_t at_273 = 0; alg_iterable_more(loop_273, at_273); at_273++) {
            alg_safe_point();
            int32_t rt_2152 = alg_root_top;
            Value v_each = alg_iterable_at(loop_273, at_273);
            (void)v_each;
            alg_root(&v_each, 1);
            (void)(alg_hold(alg_invoke(v_this, "ExecuteHeld", (Value[]){v_each, v_holds}, 2)));
            alg_root_top = rt_2152;
        }
        alg_root_top = rt_2151;
    }
    alg_hold_top = rh_2141;
    (void)(alg_hold(alg_invoke(v_this, "PopLabels", NULL, 0)));
    alg_hold_top = rh_2141;
    (void)(alg_hold(alg_invoke(v_this, "EmitReturn", (Value[]){alg_literal("alg_nil()")}, 1)));
    alg_hold_top = rh_2141;
    Value v_written = alg_hold(alg_property(alg_property(v_this, "Body"), "Text"));
    (void)v_written;
    alg_root(&v_written, 1);
    alg_hold_top = rh_2141;
    Value v_orderdeclaration = alg_hold(alg_invoke(v_this, "OrderTempDeclaration", (Value[]){alg_property(v_this, "OrderTemps")}, 1));
    (void)v_orderdeclaration;
    alg_root(&v_orderdeclaration, 1);
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "OrderTemps", v_enclosingordertemps));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Target", v_enclosingtarget));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Body", v_enclosingbody));
    alg_hold_top = rh_2141;
    (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_6, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("static Value "), alg_hold(alg_invoke(v_this, "MethodSymbol", (Value[]){v_owner, v_themethod}, 2)))), alg_literal("(Value v_this, Value *args, int32_t count) {"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2141;
    (void)(alg_hold((q_7 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_7, "Append", (Value[]){alg_hold(alg_add(alg_literal("    (void)v_this; (void)args; (void)count;"), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2141;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Functions"), "Append", (Value[]){v_orderdeclaration}, 1)));
    alg_hold_top = rh_2141;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Functions"), "Append", (Value[]){v_written}, 1)));
    alg_hold_top = rh_2141;
    (void)(alg_hold((q_8 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_8, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_char_value(125), alg_char_value(10))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Depth", v_enclosingdepth));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "AtTopLevel", v_enclosingtop));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Locals", v_enclosinglocals));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Volatiles", v_enclosingvolatiles));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Boxed", v_enclosingboxed));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Captured", v_enclosingcaptured));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "Cells", v_enclosingcells));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "TryDepth", v_enclosingtrydepth));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "LoopTryDepth", v_enclosinglooptry));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "TryEndings", alg_cast_kind(v_enclosingendings, ALG_KIND_LIST, "List")));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "TryFramed", alg_cast_kind(v_enclosingframed, ALG_KIND_LIST, "List")));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "FrameRoots", v_enclosingframeroots));
    alg_hold_top = rh_2141;
    (void)(alg_set_property(v_this, "NestedIn", v_enclosingnestedin));
    alg_hold_top = rh_2141;
    Value ret_274 = alg_nil();
    alg_root_top = rt_base;
    return ret_274;
}

static Value m_cemitter_emitclass_5_string_list_list_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30, q_31, q_32, q_33, q_34, q_35, q_36, q_37, q_38, q_39, q_40, q_41;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_superclass = args[1];
    (void)v_superclass;
    alg_root(&v_superclass, 1);
    Value v_fields = alg_widen(args[2], "List");
    (void)v_fields;
    alg_root(&v_fields, 1);
    Value v_methods = alg_widen(args[3], "List");
    (void)v_methods;
    alg_root(&v_methods, 1);
    Value v_isobject = alg_widen(args[4], "Boolean");
    (void)v_isobject;
    alg_root(&v_isobject, 1);
    int32_t rh_2153 = alg_hold_top;
    Value v_handle = alg_nil();
    (void)v_handle;
    alg_root(&v_handle, 1);
    alg_hold_top = rh_2153;
    Value v_supername = alg_nil();
    (void)v_supername;
    alg_root(&v_supername, 1);
    alg_hold_top = rh_2153;
    Value v_applied = alg_nil();
    (void)v_applied;
    alg_root(&v_applied, 1);
    alg_hold_top = rh_2153;
    Value v_initializer = alg_nil();
    (void)v_initializer;
    alg_root(&v_initializer, 1);
    alg_hold_top = rh_2153;
    Value v_enclosingclass = alg_nil();
    (void)v_enclosingclass;
    alg_root(&v_enclosingclass, 1);
    alg_hold_top = rh_2153;
    Value v_enclosingfields = alg_nil();
    (void)v_enclosingfields;
    alg_root(&v_enclosingfields, 1);
    alg_hold_top = rh_2153;
    Value v_enclosingmethods = alg_nil();
    (void)v_enclosingmethods;
    alg_root(&v_enclosingmethods, 1);
    alg_hold_top = rh_2153;
    (void)((v_handle = alg_hold(alg_invoke(v_this, "ClassHandle", (Value[]){v_name}, 1))));
    alg_hold_top = rh_2153;
    (void)(alg_hold(alg_invoke(v_this, "DeclareValue", (Value[]){v_handle, v_name}, 2)));
    alg_hold_top = rh_2153;
    (void)((v_enclosingclass = alg_property(v_this, "CurrentClass")));
    alg_hold_top = rh_2153;
    (void)((v_enclosingfields = alg_property(v_this, "VisibleFields")));
    alg_hold_top = rh_2153;
    (void)((v_enclosingmethods = alg_property(v_this, "VisibleMethods")));
    alg_hold_top = rh_2153;
    (void)((v_supername = alg_literal("")));
    alg_hold_top = rh_2153;
    if (alg_truthy(alg_hold(alg_not_equal(v_superclass, alg_nil())))) {
        (void)((v_supername = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_superclass, "Name")), "Lexeme"))))));
    }
    alg_hold_top = rh_2153;
    (void)(alg_set_property(v_this, "CurrentClass", v_name));
    alg_hold_top = rh_2153;
    (void)(alg_set_property(v_this, "VisibleFields", alg_hold(alg_invoke(v_this, "NamesVisible", (Value[]){v_supername, v_fields, alg_bool(true)}, 3))));
    alg_hold_top = rh_2153;
    (void)(alg_set_property(v_this, "VisibleMethods", alg_hold(alg_invoke(v_this, "NamesVisible", (Value[]){v_supername, v_methods, alg_bool(false)}, 3))));
    alg_hold_top = rh_2153;
    Value v_declaresid = alg_bool(false);
    (void)v_declaresid;
    alg_root(&v_declaresid, 1);
    alg_hold_top = rh_2153;
    {
        int32_t rt_2154 = alg_root_top;
        Value loop_275 = alg_iterable(v_fields);
        (void)loop_275;
        alg_root(&loop_275, 1);
        for (int32_t at_275 = 0; alg_iterable_more(loop_275, at_275); at_275++) {
            alg_safe_point();
            int32_t rt_2155 = alg_root_top;
            Value v_field = alg_iterable_at(loop_275, at_275);
            (void)v_field;
            alg_root(&v_field, 1);
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_field, "Name")), "Lexeme")))), alg_literal("Id"))))) {
                (void)((v_declaresid = alg_bool(true)));
            }
            alg_root_top = rt_2155;
        }
        alg_root_top = rt_2154;
    }
    alg_hold_top = rh_2153;
    Value v_addid = alg_hold((or_slots[73] = v_isobject, !alg_truthy(or_slots[73]) ? or_slots[73] : alg_hold(alg_not(v_declaresid))));
    (void)v_addid;
    alg_root(&v_addid, 1);
    alg_hold_top = rh_2153;
    if (alg_truthy(v_addid)) {
        (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "VisibleFields")), alg_invoke(q_0, "Add", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_literal("Id")}, 1))}, 1))));
    }
    alg_hold_top = rh_2153;
    (void)((v_applied = alg_literal("")));
    alg_hold_top = rh_2153;
    {
        int32_t rt_2156 = alg_root_top;
        Value loop_276 = alg_iterable(v_fields);
        (void)loop_276;
        alg_root(&loop_276, 1);
        for (int32_t at_276 = 0; alg_iterable_more(loop_276, at_276); at_276++) {
            alg_safe_point();
            int32_t rt_2157 = alg_root_top;
            Value v_thefield = alg_iterable_at(loop_276, at_276);
            (void)v_thefield;
            alg_root(&v_thefield, 1);
            {
                int32_t rt_2158 = alg_root_top;
                int32_t rh_2159 = alg_hold_top;
                Value v_value = alg_literal("alg_nil()");
                (void)v_value;
                alg_root(&v_value, 1);
                alg_hold_top = rh_2159;
                if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thefield, "Initializer")), alg_nil())))) {
                    {
                        int32_t rh_2160 = alg_hold_top;
                        (void)((v_value = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_thefield, "Initializer"))}, 1))));
                        alg_hold_top = rh_2160;
                        (void)((v_value = alg_hold((q_1 = alg_hold(alg_property(v_thefield, "TypeName")), alg_invoke(v_this, "BoundValue", (Value[]){q_1, v_value, alg_literal("")}, 3)))));
                        alg_hold_top = rh_2160;
                    }
                }
                alg_hold_top = rh_2159;
                (void)((v_applied = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(v_applied, alg_literal("    alg_set_property(v_this, "))), alg_add(q_2, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thefield, "Name")), "Lexeme"))))}, 1))))), alg_literal(", "))), alg_add(q_3, v_value))), alg_literal(");"))), alg_char_value(10)))));
                alg_hold_top = rh_2159;
                alg_root_top = rt_2158;
            }
            alg_root_top = rt_2157;
        }
        alg_root_top = rt_2156;
    }
    alg_hold_top = rh_2153;
    if (alg_truthy(v_addid)) {
        (void)((v_applied = alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(v_applied, alg_literal("    alg_set_property(v_this, \"Id\", alg_literal("))), alg_add(q_4, alg_hold(f_quotec(NULL, (Value[]){v_name}, 1))))), alg_literal("));"))), alg_char_value(10)))));
    }
    alg_hold_top = rh_2153;
    (void)((v_initializer = alg_hold(alg_invoke(v_this, "InitName", (Value[]){v_name}, 1))));
    alg_hold_top = rh_2153;
    (void)(alg_hold((q_5 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_5, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("static Value "), v_initializer)), alg_literal("(Value v_this, Value *args, int32_t count) {"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2153;
    (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_6, "Append", (Value[]){alg_hold(alg_add(alg_literal("    (void)v_this; (void)args; (void)count;"), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2153;
    (void)(alg_hold((q_7 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_7, "Append", (Value[]){alg_hold(alg_add(alg_literal("    int32_t rt_base = alg_root_top;"), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2153;
    (void)(alg_hold((q_8 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_8, "Append", (Value[]){alg_hold(alg_add(alg_literal("    alg_root(&v_this, 1);"), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2153;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Functions"), "Append", (Value[]){v_applied}, 1)));
    alg_hold_top = rh_2153;
    (void)(alg_hold((q_9 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_9, "Append", (Value[]){alg_hold(alg_add(alg_literal("    alg_root_top = rt_base;"), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2153;
    (void)(alg_hold((q_10 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_10, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("    return alg_nil();"), alg_char_value(10))), alg_char_value(125))), alg_char_value(10))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2153;
    {
        int32_t rt_2161 = alg_root_top;
        Value loop_277 = alg_iterable(v_methods);
        (void)loop_277;
        alg_root(&loop_277, 1);
        for (int32_t at_277 = 0; alg_iterable_more(loop_277, at_277); at_277++) {
            alg_safe_point();
            int32_t rt_2162 = alg_root_top;
            Value v_method = alg_iterable_at(loop_277, at_277);
            (void)v_method;
            alg_root(&v_method, 1);
            (void)(alg_hold(alg_invoke(v_this, "EmitMethod", (Value[]){v_name, v_method}, 2)));
            alg_root_top = rt_2162;
        }
        alg_root_top = rt_2161;
    }
    alg_hold_top = rh_2153;
    (void)(alg_set_property(v_this, "CurrentClass", v_enclosingclass));
    alg_hold_top = rh_2153;
    (void)(alg_set_property(v_this, "VisibleFields", v_enclosingfields));
    alg_hold_top = rh_2153;
    (void)(alg_set_property(v_this, "VisibleMethods", v_enclosingmethods));
    alg_hold_top = rh_2153;
    (void)(alg_hold((q_12 = alg_hold(alg_property(v_this, "Shells")), alg_invoke(q_12, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_11 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    "), v_handle)), alg_literal(" = alg_class("))), alg_add(q_11, alg_hold(f_quotec(NULL, (Value[]){v_name}, 1))))), alg_literal(", alg_nil());"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2153;
    Value v_hoisted = alg_hold((or_slots[74] = alg_hold(alg_equal(v_supername, alg_literal(""))), alg_truthy(or_slots[74]) ? or_slots[74] : alg_hold((q_13 = alg_hold(alg_property(v_this, "OwnClasses")), alg_invoke(q_13, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_supername}, 1))}, 1)))));
    (void)v_hoisted;
    alg_root(&v_hoisted, 1);
    alg_hold_top = rh_2153;
    if (alg_truthy(alg_hold(alg_not_equal(v_supername, alg_literal(""))))) {
        {
            int32_t rh_2163 = alg_hold_top;
            if (alg_truthy(alg_hold((or_slots[75] = alg_hold(alg_not(alg_hold((q_14 = alg_hold(alg_property(v_this, "Classes")), alg_invoke(q_14, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_supername}, 1))}, 1))))), !alg_truthy(or_slots[75]) ? or_slots[75] : alg_hold(alg_not(alg_hold((q_15 = alg_hold(alg_property(v_this, "Objects")), alg_invoke(q_15, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_supername}, 1))}, 1))))))))) {
                alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_supername)), alg_literal("' is not a class."))));
            }
            alg_hold_top = rh_2163;
            if (alg_truthy(alg_hold((q_16 = alg_hold(alg_property(v_this, "Classes")), alg_invoke(q_16, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_supername}, 1))}, 1))))) {
                (void)((v_supername = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold((q_17 = alg_hold(alg_property(v_this, "Classes")), alg_invoke(q_17, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_supername}, 1))}, 1))), "Name")), "Lexeme"))))));
            }
            alg_hold_top = rh_2163;
            if (alg_truthy(alg_hold(alg_not(v_hoisted)))) {
                (void)(alg_hold((q_19 = alg_hold(v_hoisted), alg_invoke(v_this, "Built", (Value[]){q_19, alg_hold(alg_add(alg_hold((q_18 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_class_declared("), alg_hold(alg_invoke(v_this, "ClassHandle", (Value[]){v_supername}, 1)))), alg_literal(", "))), alg_add(q_18, alg_hold(f_quotec(NULL, (Value[]){v_supername}, 1))))), alg_literal(");")))}, 2))));
            }
            alg_hold_top = rh_2163;
            (void)(alg_hold((q_21 = alg_hold(v_hoisted), alg_invoke(v_this, "Built", (Value[]){q_21, alg_hold(alg_add(alg_hold((q_20 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_class_super("), v_handle)), alg_literal(", "))), alg_add(q_20, alg_hold(alg_invoke(v_this, "ClassHandle", (Value[]){v_supername}, 1))))), alg_literal(");")))}, 2))));
            alg_hold_top = rh_2163;
        }
    }
    alg_hold_top = rh_2153;
    {
        int32_t rt_2164 = alg_root_top;
        Value loop_278 = alg_iterable(v_fields);
        (void)loop_278;
        alg_root(&loop_278, 1);
        for (int32_t at_278 = 0; alg_iterable_more(loop_278, at_278); at_278++) {
            alg_safe_point();
            int32_t rt_2165 = alg_root_top;
            Value v_eachfield = alg_iterable_at(loop_278, at_278);
            (void)v_eachfield;
            alg_root(&v_eachfield, 1);
            (void)(alg_hold((q_24 = alg_hold(v_hoisted), alg_invoke(v_this, "Built", (Value[]){q_24, alg_hold(alg_add(alg_hold((q_23 = alg_hold(alg_add(alg_hold((q_22 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_class_field("), v_handle)), alg_literal(", "))), alg_add(q_22, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_eachfield, "Name")), "Lexeme"))))}, 1))))), alg_literal(", "))), alg_add(q_23, alg_hold(f_quotec(NULL, (Value[]){alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_eachfield, "TypeName"))))}, 1))}, 1))))), alg_literal(");")))}, 2))));
            alg_root_top = rt_2165;
        }
        alg_root_top = rt_2164;
    }
    alg_hold_top = rh_2153;
    if (alg_truthy(v_addid)) {
        (void)(alg_hold((q_25 = alg_hold(v_hoisted), alg_invoke(v_this, "Built", (Value[]){q_25, alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_class_field("), v_handle)), alg_literal(", \"Id\", \"String\");")))}, 2))));
    }
    alg_hold_top = rh_2153;
    (void)(alg_hold((q_27 = alg_hold(v_hoisted), alg_invoke(v_this, "Built", (Value[]){q_27, alg_hold(alg_add(alg_hold((q_26 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_class_initializer("), v_handle)), alg_literal(", "))), alg_add(q_26, v_initializer))), alg_literal(");")))}, 2))));
    alg_hold_top = rh_2153;
    {
        int32_t rt_2166 = alg_root_top;
        Value loop_279 = alg_iterable(v_methods);
        (void)loop_279;
        alg_root(&loop_279, 1);
        for (int32_t at_279 = 0; alg_iterable_more(loop_279, at_279); at_279++) {
            alg_safe_point();
            int32_t rt_2167 = alg_root_top;
            Value v_themethod = alg_iterable_at(loop_279, at_279);
            (void)v_themethod;
            alg_root(&v_themethod, 1);
            {
                int32_t rt_2168 = alg_root_top;
                int32_t rh_2169 = alg_hold_top;
                Value v_types = alg_hold(alg_invoke(v_this, "ParameterTable", (Value[]){v_themethod}, 1));
                (void)v_types;
                alg_root(&v_types, 1);
                alg_hold_top = rh_2169;
                Value v_table = alg_literal("NULL");
                (void)v_table;
                alg_root(&v_table, 1);
                alg_hold_top = rh_2169;
                if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(v_types, "Length")), alg_int(0))))) {
                    {
                        int32_t rt_2170 = alg_root_top;
                        int32_t rh_2171 = alg_hold_top;
                        (void)((v_table = alg_hold(alg_add(alg_literal("t_"), alg_hold((q_28 = alg_hold(alg_invoke(v_this, "MethodSymbol", (Value[]){v_name, v_themethod}, 2)), alg_copy(q_28, alg_int(2), alg_hold(alg_subtract(alg_hold(alg_text_length(alg_hold(alg_invoke(v_this, "MethodSymbol", (Value[]){v_name, v_themethod}, 2)))), alg_int(2))))))))));
                        alg_hold_top = rh_2171;
                        Value v_quoted = alg_literal("");
                        (void)v_quoted;
                        alg_root(&v_quoted, 1);
                        alg_hold_top = rh_2171;
                        {
                            int32_t rt_2172 = alg_root_top;
                            int32_t rh_2173 = alg_hold_top;
                            Value v_j = alg_int(0);
                            (void)v_j;
                            alg_root(&v_j, 1);
                            alg_hold_top = rh_2173;
                            {
                                int32_t rh_2174 = alg_hold_top;
                                for (; (alg_hold_top = rh_2174, alg_truthy(alg_hold((q_29 = alg_hold(v_j), alg_less(q_29, alg_hold(alg_property(v_types, "Length"))))))); (alg_hold_top = rh_2174, (v_j = alg_hold(alg_add(v_j, alg_int(1)))))) {
                                    alg_safe_point();
                                    {
                                        int32_t rh_2175 = alg_hold_top;
                                        if (alg_truthy(alg_hold(alg_greater(v_j, alg_int(0))))) {
                                            (void)((v_quoted = alg_hold(alg_add(v_quoted, alg_literal(", ")))));
                                        }
                                        alg_hold_top = rh_2175;
                                        (void)((v_quoted = alg_hold((q_30 = alg_hold(v_quoted), alg_add(q_30, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_types, v_j))))}, 1)))))));
                                        alg_hold_top = rh_2175;
                                    }
                                }
                            }
                            alg_hold_top = rh_2173;
                            alg_root_top = rt_2172;
                        }
                        alg_hold_top = rh_2171;
                        (void)(alg_hold((q_32 = alg_hold(alg_property(v_this, "Declarations")), alg_invoke(q_32, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_31 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("static const char *"), v_table)), alg_literal("[] = { "))), alg_add(q_31, v_quoted))), alg_literal(" };"))), alg_char_value(10)))}, 1))));
                        alg_hold_top = rh_2171;
                        alg_root_top = rt_2170;
                    }
                }
                alg_hold_top = rh_2169;
                if (alg_truthy(alg_hold(alg_property(v_themethod, "IsProperty")))) {
                    (void)(alg_hold((q_35 = alg_hold(v_hoisted), alg_invoke(v_this, "Built", (Value[]){q_35, alg_hold(alg_add(alg_hold((q_34 = alg_hold(alg_add(alg_hold((q_33 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_class_property("), v_handle)), alg_literal(", "))), alg_add(q_33, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_themethod, "Name")), "Lexeme"))))}, 1))))), alg_literal(", "))), alg_add(q_34, alg_hold(alg_invoke(v_this, "MethodSymbol", (Value[]){v_name, v_themethod}, 2))))), alg_literal(");")))}, 2))));
                } else {
                    (void)(alg_hold((q_40 = alg_hold(v_hoisted), alg_invoke(v_this, "Built", (Value[]){q_40, alg_hold(alg_add(alg_hold((q_39 = alg_hold(alg_add(alg_hold((q_38 = alg_hold(alg_add(alg_hold((q_37 = alg_hold(alg_add(alg_hold((q_36 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_class_method("), v_handle)), alg_literal(", "))), alg_add(q_36, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_themethod, "Name")), "Lexeme"))))}, 1))))), alg_literal(", "))), alg_add(q_37, alg_hold(alg_invoke(v_this, "MethodSymbol", (Value[]){v_name, v_themethod}, 2))))), alg_literal(", "))), alg_add(q_38, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_themethod, "Params")), "Length"))))))), alg_literal(", "))), alg_add(q_39, v_table))), alg_literal(");")))}, 2))));
                }
                alg_hold_top = rh_2169;
                alg_root_top = rt_2168;
            }
            alg_root_top = rt_2167;
        }
        alg_root_top = rt_2166;
    }
    alg_hold_top = rh_2153;
    if (alg_truthy(v_isobject)) {
        (void)(alg_hold((q_41 = alg_hold(v_hoisted), alg_invoke(v_this, "Built", (Value[]){q_41, alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_class_is_object("), v_handle)), alg_literal(");")))}, 2))));
    }
    alg_hold_top = rh_2153;
    Value ret_280 = alg_nil();
    alg_root_top = rt_base;
    return ret_280;
}

static Value m_cemitter_built_2_boolean_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_hoisted = alg_widen(args[0], "Boolean");
    (void)v_hoisted;
    alg_root(&v_hoisted, 1);
    Value v_text = alg_widen(args[1], "String");
    (void)v_text;
    alg_root(&v_text, 1);
    int32_t rh_2176 = alg_hold_top;
    if (alg_truthy(v_hoisted)) {
        (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Setup")), alg_invoke(q_0, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("    "), v_text)), alg_char_value(10)))}, 1))));
    } else {
        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){v_text}, 1)));
    }
    alg_hold_top = rh_2176;
    Value ret_281 = alg_nil();
    alg_root_top = rt_base;
    return ret_281;
}

static Value m_cemitter_visitvarstmt_1_varstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "VarStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2177 = alg_hold_top;
    Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_2177;
    (void)((v_value = alg_literal("alg_nil()")));
    alg_hold_top = rh_2177;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())))) {
        {
            int32_t rh_2178 = alg_hold_top;
            (void)((v_value = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1))));
            alg_hold_top = rh_2178;
            (void)((v_value = alg_hold((q_0 = alg_hold(alg_property(v_thestmt, "TypeName")), q_1 = alg_hold(v_value), alg_invoke(v_this, "BoundValue", (Value[]){q_0, q_1, alg_hold(alg_property(v_thestmt, "Actual"))}, 3)))));
            alg_hold_top = rh_2178;
        }
    }
    alg_hold_top = rh_2177;
    if (alg_truthy(alg_property(v_this, "AtTopLevel"))) {
        {
            int32_t rh_2179 = alg_hold_top;
            (void)(alg_hold((q_2 = alg_hold(alg_invoke(v_this, "VariableName", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)), q_3 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(v_this, "DeclareVariable", (Value[]){q_2, q_3, alg_hold(alg_property(v_thestmt, "PerCarrier"))}, 3))));
            alg_hold_top = rh_2179;
            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold(alg_invoke(v_this, "VariableName", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)), alg_literal(" = "))), alg_add(q_4, v_value))), alg_char_value(59)))}, 1)));
            alg_hold_top = rh_2179;
            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_invoke(v_this, "DeclaredFlag", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)), alg_literal(" = true;")))}, 1)));
            alg_hold_top = rh_2179;
        }
    } else {
        if (alg_truthy(alg_hold((q_5 = alg_hold(alg_property(v_this, "Boxed")), alg_invoke(q_5, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))))) {
            {
                int32_t rh_2180 = alg_hold_top;
                (void)(alg_hold(alg_invoke(v_this, "RequireCell", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)));
                alg_hold_top = rh_2180;
                (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Locals")), alg_invoke(q_6, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                alg_hold_top = rh_2180;
                (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_7 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_cell_set("), alg_hold(alg_invoke(v_this, "Cell", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)))), alg_literal(", "))), alg_add(q_7, v_value))), alg_literal(");")))}, 1)));
                alg_hold_top = rh_2180;
            }
        } else {
            {
                int32_t rh_2181 = alg_hold_top;
                (void)(alg_hold((q_8 = alg_hold(alg_property(v_this, "Locals")), alg_invoke(q_8, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                alg_hold_top = rh_2181;
                (void)(alg_hold((q_9 = alg_hold(alg_invoke(v_this, "VariableName", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)), alg_invoke(v_this, "DeclareLocal", (Value[]){q_9, v_value}, 2))));
                alg_hold_top = rh_2181;
            }
        }
    }
    alg_hold_top = rh_2177;
    Value ret_282 = alg_nil();
    alg_root_top = rt_base;
    return ret_282;
}

static Value m_cemitter_visitexpressionstmt_1_expressionstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "ExpressionStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2182 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("(void)("), alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_thestmt, "Expression"))}, 1)))), alg_literal(");")))}, 1)));
    alg_hold_top = rh_2182;
    Value ret_283 = alg_nil();
    alg_root_top = rt_base;
    return ret_283;
}

static Value m_cemitter_pushlabels_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_2183 = alg_hold_top;
    Value v_here = alg_nil();
    (void)v_here;
    alg_root(&v_here, 1);
    alg_hold_top = rh_2183;
    (void)((v_here = alg_hold(alg_map())));
    alg_hold_top = rh_2183;
    {
        int32_t rt_2184 = alg_root_top;
        Value loop_284 = alg_iterable(v_statements);
        (void)loop_284;
        alg_root(&loop_284, 1);
        for (int32_t at_284 = 0; alg_iterable_more(loop_284, at_284); at_284++) {
            alg_safe_point();
            int32_t rt_2185 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_284, at_284);
            (void)v_statement;
            alg_root(&v_statement, 1);
            if (alg_truthy(alg_is_class(v_statement, k_labelstmt))) {
                (void)(alg_hold((q_0 = alg_hold(v_here), q_1 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_statement, "Name")), "Lexeme"))))}, 1)), alg_invoke(q_0, "Put", (Value[]){q_1, alg_property(v_this, "TryDepth")}, 2))));
            }
            alg_root_top = rt_2185;
        }
        alg_root_top = rt_2184;
    }
    alg_hold_top = rh_2183;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "LabelDepths"), "Add", (Value[]){v_here}, 1)));
    alg_hold_top = rh_2183;
    Value ret_285 = alg_nil();
    alg_root_top = rt_base;
    return ret_285;
}

static Value m_cemitter_poplabels_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_2186 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "LabelDepths")), alg_invoke(q_0, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LabelDepths"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_2186;
    Value ret_286 = alg_nil();
    alg_root_top = rt_base;
    return ret_286;
}

static Value m_cemitter_depthoflabel_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thelabel = alg_widen(args[0], "String");
    (void)v_thelabel;
    alg_root(&v_thelabel, 1);
    int32_t rh_2187 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_2187;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_thelabel}, 1))));
    alg_hold_top = rh_2187;
    {
        int32_t rt_2188 = alg_root_top;
        int32_t rh_2189 = alg_hold_top;
        Value v_s = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LabelDepths"), "Length")), alg_int(1)));
        (void)v_s;
        alg_root(&v_s, 1);
        alg_hold_top = rh_2189;
        {
            int32_t rh_2190 = alg_hold_top;
            for (; (alg_hold_top = rh_2190, alg_truthy(alg_hold(alg_greater_equal(v_s, alg_int(0))))); (alg_hold_top = rh_2190, (v_s = alg_hold(alg_subtract(v_s, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_subscript_get(alg_property(v_this, "LabelDepths"), v_s)), alg_invoke(q_0, "Contains", (Value[]){v_folded}, 1))))) {
                    Value ret_287 = alg_hold(alg_cast_kind((q_1 = alg_hold(alg_subscript_get(alg_property(v_this, "LabelDepths"), v_s)), alg_invoke(q_1, "Get", (Value[]){v_folded}, 1)), ALG_KIND_INTEGER, "Integer"));
                    alg_root_top = rt_base;
                    return ret_287;
                }
            }
        }
        alg_hold_top = rh_2189;
        alg_root_top = rt_2188;
    }
    alg_hold_top = rh_2187;
    Value ret_288 = alg_property(v_this, "TryDepth");
    alg_root_top = rt_base;
    return ret_288;
    alg_hold_top = rh_2187;
    Value ret_289 = alg_nil();
    alg_root_top = rt_base;
    return ret_289;
}

static Value m_cemitter_gototarget_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thelabel = alg_widen(args[0], "String");
    (void)v_thelabel;
    alg_root(&v_thelabel, 1);
    int32_t rh_2191 = alg_hold_top;
    Value ret_290 = alg_hold(alg_add(alg_literal("lg_"), alg_hold(alg_invoke(v_this, "Escaped", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_thelabel}, 1))}, 1))));
    alg_root_top = rt_base;
    return ret_290;
    alg_hold_top = rh_2191;
    Value ret_291 = alg_nil();
    alg_root_top = rt_base;
    return ret_291;
}

static Value m_cemitter_visitgotostmt_1_gotostmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "GotoStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2192 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "PopFramesTo", (Value[]){alg_hold(alg_invoke(v_this, "DepthOfLabel", (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1))}, 1)));
    alg_hold_top = rh_2192;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("goto "), alg_hold(alg_invoke(v_this, "GotoTarget", (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1)))), alg_char_value(59)))}, 1)));
    alg_hold_top = rh_2192;
    Value ret_292 = alg_nil();
    alg_root_top = rt_base;
    return ret_292;
}

static Value m_cemitter_visitblockstmt_1_blockstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "BlockStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2193 = alg_hold_top;
    Value v_mark = alg_hold(alg_invoke(v_this, "OpenScope", NULL, 0));
    (void)v_mark;
    alg_root(&v_mark, 1);
    alg_hold_top = rh_2193;
    Value v_enclosingtop = alg_property(v_this, "AtTopLevel");
    (void)v_enclosingtop;
    alg_root(&v_enclosingtop, 1);
    alg_hold_top = rh_2193;
    (void)(alg_set_property(v_this, "AtTopLevel", alg_bool(false)));
    alg_hold_top = rh_2193;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(123)}, 1)));
    alg_hold_top = rh_2193;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2193;
    Value v_roots = alg_hold(alg_invoke(v_this, "OpenRoots", (Value[]){alg_hold(alg_invoke(v_this, "DeclaresLocal", (Value[]){alg_hold(alg_property(v_thestmt, "Statements"))}, 1))}, 1));
    (void)v_roots;
    alg_root(&v_roots, 1);
    alg_hold_top = rh_2193;
    (void)(alg_hold(alg_invoke(v_this, "HoistCells", (Value[]){alg_hold(alg_property(v_thestmt, "Statements"))}, 1)));
    alg_hold_top = rh_2193;
    (void)(alg_hold(alg_invoke(v_this, "PushLabels", (Value[]){alg_hold(alg_property(v_thestmt, "Statements"))}, 1)));
    alg_hold_top = rh_2193;
    Value v_holds = alg_hold(alg_invoke(v_this, "OpenHolds", NULL, 0));
    (void)v_holds;
    alg_root(&v_holds, 1);
    alg_hold_top = rh_2193;
    {
        int32_t rt_2194 = alg_root_top;
        Value loop_293 = alg_iterable(alg_hold(alg_property(v_thestmt, "Statements")));
        (void)loop_293;
        alg_root(&loop_293, 1);
        for (int32_t at_293 = 0; alg_iterable_more(loop_293, at_293); at_293++) {
            alg_safe_point();
            int32_t rt_2195 = alg_root_top;
            Value v_statement = alg_iterable_at(loop_293, at_293);
            (void)v_statement;
            alg_root(&v_statement, 1);
            (void)(alg_hold(alg_invoke(v_this, "ExecuteHeld", (Value[]){v_statement, v_holds}, 2)));
            alg_root_top = rt_2195;
        }
        alg_root_top = rt_2194;
    }
    alg_hold_top = rh_2193;
    (void)(alg_hold(alg_invoke(v_this, "PopLabels", NULL, 0)));
    alg_hold_top = rh_2193;
    (void)(alg_hold(alg_invoke(v_this, "CloseRoots", (Value[]){v_roots}, 1)));
    alg_hold_top = rh_2193;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2193;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(125)}, 1)));
    alg_hold_top = rh_2193;
    (void)(alg_set_property(v_this, "AtTopLevel", v_enclosingtop));
    alg_hold_top = rh_2193;
    (void)(alg_hold(alg_invoke(v_this, "CloseScope", (Value[]){v_mark}, 1)));
    alg_hold_top = rh_2193;
    Value ret_294 = alg_nil();
    alg_root_top = rt_base;
    return ret_294;
}

static Value m_cemitter_visitifstmt_1_ifstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "IfStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2196 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "RefuseBareBinding", (Value[]){alg_hold(alg_property(v_thestmt, "ThenBranch"))}, 1)));
    alg_hold_top = rh_2196;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "ElseBranch")), alg_nil())))) {
        (void)(alg_hold(alg_invoke(v_this, "RefuseBareBinding", (Value[]){alg_hold(alg_property(v_thestmt, "ElseBranch"))}, 1)));
    }
    alg_hold_top = rh_2196;
    Value v_mark = alg_hold(alg_invoke(v_this, "OpenScope", NULL, 0));
    (void)v_mark;
    alg_root(&v_mark, 1);
    alg_hold_top = rh_2196;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("if (alg_truthy("), alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_thestmt, "Condition"))}, 1)))), alg_literal(")) {")))}, 1)));
    alg_hold_top = rh_2196;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2196;
    (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_thestmt, "ThenBranch"))}, 1)));
    alg_hold_top = rh_2196;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2196;
    (void)(alg_hold(alg_invoke(v_this, "CloseScope", (Value[]){v_mark}, 1)));
    alg_hold_top = rh_2196;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "ElseBranch")), alg_nil())))) {
        {
            int32_t rh_2197 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_literal("} else {")}, 1)));
            alg_hold_top = rh_2197;
            (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
            alg_hold_top = rh_2197;
            (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_thestmt, "ElseBranch"))}, 1)));
            alg_hold_top = rh_2197;
            (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
            alg_hold_top = rh_2197;
            (void)(alg_hold(alg_invoke(v_this, "CloseScope", (Value[]){v_mark}, 1)));
            alg_hold_top = rh_2197;
        }
    }
    alg_hold_top = rh_2196;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(125)}, 1)));
    alg_hold_top = rh_2196;
    Value ret_295 = alg_nil();
    alg_root_top = rt_base;
    return ret_295;
}

static Value m_cemitter_visitwhilestmt_1_whilestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "WhileStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2198 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "RefuseBareBinding", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
    alg_hold_top = rh_2198;
    Value v_mark = alg_hold(alg_invoke(v_this, "OpenScope", NULL, 0));
    (void)v_mark;
    alg_root(&v_mark, 1);
    alg_hold_top = rh_2198;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(123)}, 1)));
    alg_hold_top = rh_2198;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2198;
    Value v_holds = alg_hold(alg_invoke(v_this, "OpenHolds", NULL, 0));
    (void)v_holds;
    alg_root(&v_holds, 1);
    alg_hold_top = rh_2198;
    Value v_reset = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(alg_hold_top = "), v_holds)), alg_literal(", ")));
    (void)v_reset;
    alg_root(&v_reset, 1);
    alg_hold_top = rh_2198;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Increment")), alg_nil())))) {
        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_2 = alg_hold((q_1 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("for (; "), v_reset)), alg_literal("alg_truthy("))), alg_add(q_0, alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_thestmt, "Condition"))}, 1))))), alg_literal(")); "))), alg_add(q_1, v_reset))), alg_add(q_2, alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_thestmt, "Increment"))}, 1))))), alg_literal(")) {")))}, 1)));
    } else {
        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("while ("), v_reset)), alg_literal("alg_truthy("))), alg_add(q_3, alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_thestmt, "Condition"))}, 1))))), alg_literal("))) {")))}, 1)));
    }
    alg_hold_top = rh_2198;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2198;
    (void)(alg_hold(alg_invoke(v_this, "EmitSafePoint", NULL, 0)));
    alg_hold_top = rh_2198;
    Value v_enclosingloopdepth = alg_property(v_this, "LoopTryDepth");
    (void)v_enclosingloopdepth;
    alg_root(&v_enclosingloopdepth, 1);
    alg_hold_top = rh_2198;
    (void)(alg_set_property(v_this, "LoopTryDepth", alg_property(v_this, "TryDepth")));
    alg_hold_top = rh_2198;
    (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "LoopLabels")), alg_invoke(q_4, "Add", (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1))));
    alg_hold_top = rh_2198;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "LoopDepths"), "Add", (Value[]){alg_property(v_this, "TryDepth")}, 1)));
    alg_hold_top = rh_2198;
    (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
    alg_hold_top = rh_2198;
    (void)(alg_hold((q_5 = alg_hold(alg_property(v_this, "LoopLabels")), alg_invoke(q_5, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LoopLabels"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_2198;
    (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "LoopDepths")), alg_invoke(q_6, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LoopDepths"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_2198;
    (void)(alg_set_property(v_this, "LoopTryDepth", v_enclosingloopdepth));
    alg_hold_top = rh_2198;
    (void)(alg_hold(alg_invoke(v_this, "EmitContinueTarget", (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1)));
    alg_hold_top = rh_2198;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2198;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(125)}, 1)));
    alg_hold_top = rh_2198;
    (void)(alg_hold(alg_invoke(v_this, "EmitBreakTarget", (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1)));
    alg_hold_top = rh_2198;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2198;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(125)}, 1)));
    alg_hold_top = rh_2198;
    (void)(alg_hold(alg_invoke(v_this, "CloseScope", (Value[]){v_mark}, 1)));
    alg_hold_top = rh_2198;
    Value ret_296 = alg_nil();
    alg_root_top = rt_base;
    return ret_296;
}

static Value m_cemitter_emitcontinuetarget_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thelabel = alg_widen(args[0], "String");
    (void)v_thelabel;
    alg_root(&v_thelabel, 1);
    int32_t rh_2199 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_thelabel, alg_literal(""))))) {
        Value ret_297 = alg_nil();
        alg_root_top = rt_base;
        return ret_297;
    }
    alg_hold_top = rh_2199;
    if (alg_truthy(alg_hold(alg_not(alg_hold((q_0 = alg_hold(alg_property(v_this, "Jumped")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(alg_invoke(v_this, "ContinueTarget", (Value[]){v_thelabel}, 1))}, 1))))))) {
        Value ret_298 = alg_nil();
        alg_root_top = rt_base;
        return ret_298;
    }
    alg_hold_top = rh_2199;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_invoke(v_this, "ContinueTarget", (Value[]){v_thelabel}, 1)), alg_literal(": ;")))}, 1)));
    alg_hold_top = rh_2199;
    Value ret_299 = alg_nil();
    alg_root_top = rt_base;
    return ret_299;
}

static Value m_cemitter_emitbreaktarget_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thelabel = alg_widen(args[0], "String");
    (void)v_thelabel;
    alg_root(&v_thelabel, 1);
    int32_t rh_2200 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(v_thelabel, alg_literal(""))))) {
        Value ret_300 = alg_nil();
        alg_root_top = rt_base;
        return ret_300;
    }
    alg_hold_top = rh_2200;
    if (alg_truthy(alg_hold(alg_not(alg_hold((q_0 = alg_hold(alg_property(v_this, "Jumped")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(alg_invoke(v_this, "BreakTarget", (Value[]){v_thelabel}, 1))}, 1))))))) {
        Value ret_301 = alg_nil();
        alg_root_top = rt_base;
        return ret_301;
    }
    alg_hold_top = rh_2200;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_invoke(v_this, "BreakTarget", (Value[]){v_thelabel}, 1)), alg_literal(": ;")))}, 1)));
    alg_hold_top = rh_2200;
    Value ret_302 = alg_nil();
    alg_root_top = rt_base;
    return ret_302;
}

static Value m_cemitter_visitreturnstmt_1_returnstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "ReturnStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2201 = alg_hold_top;
    Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_2201;
    (void)((v_value = alg_literal("alg_nil()")));
    alg_hold_top = rh_2201;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Value")), alg_nil())))) {
        (void)((v_value = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_thestmt, "Value"))}, 1))));
    }
    alg_hold_top = rh_2201;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "TryDepth"), alg_int(0))))) {
        {
            int32_t rh_2202 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "EmitReturn", (Value[]){v_value}, 1)));
            alg_hold_top = rh_2202;
            Value ret_303 = alg_nil();
            alg_root_top = rt_base;
            return ret_303;
            alg_hold_top = rh_2202;
        }
    }
    alg_hold_top = rh_2201;
    Value v_slot = alg_hold(alg_add(alg_literal("ret_"), alg_hold(alg_str(alg_property(v_this, "Loops")))));
    (void)v_slot;
    alg_root(&v_slot, 1);
    alg_hold_top = rh_2201;
    (void)(alg_set_property(v_this, "Loops", alg_hold(alg_add(alg_property(v_this, "Loops"), alg_int(1)))));
    alg_hold_top = rh_2201;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_invoke(v_this, "Local", NULL, 0)), alg_add(q_0, v_slot))), alg_literal(" = "))), alg_add(q_1, v_value))), alg_char_value(59)))}, 1)));
    alg_hold_top = rh_2201;
    (void)(alg_hold(alg_invoke(v_this, "PopFramesTo", (Value[]){alg_int(0)}, 1)));
    alg_hold_top = rh_2201;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "FrameRoots"), alg_literal(""))))) {
        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_root_top = "), alg_property(v_this, "FrameRoots"))), alg_char_value(59)))}, 1)));
    }
    alg_hold_top = rh_2201;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("return "), v_slot)), alg_char_value(59)))}, 1)));
    alg_hold_top = rh_2201;
    Value ret_304 = alg_nil();
    alg_root_top = rt_base;
    return ret_304;
}

static Value m_cemitter_emitforeign_1_functionstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "FunctionStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2203 = alg_hold_top;
    Value v_symbol = alg_nil();
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    alg_hold_top = rh_2203;
    (void)((v_symbol = alg_hold(alg_invoke(v_this, "FunctionSymbol", (Value[]){v_thestmt}, 1))));
    alg_hold_top = rh_2203;
    Value v_table = alg_hold((q_0 = alg_hold(v_symbol), alg_invoke(v_this, "TypeTable", (Value[]){q_0, alg_hold(alg_invoke(v_this, "ParameterTable", (Value[]){v_thestmt}, 1))}, 2)));
    (void)v_table;
    alg_root(&v_table, 1);
    alg_hold_top = rh_2203;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_1, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Value "), v_symbol)), alg_literal("(Value *cells, Value *args, int32_t count) {"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2203;
    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_2, "Append", (Value[]){alg_hold(alg_add(alg_literal("    (void)cells; (void)count;"), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2203;
    (void)(alg_hold((q_7 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_7, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    return alg_foreign("), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "Symbol"))))}, 1)))), alg_literal(", "))), alg_add(q_3, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "Library"))))}, 1))))), alg_literal(", "))), alg_add(q_4, v_table))), alg_literal(", "))), alg_add(q_5, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"))))))), alg_literal(", "))), alg_add(q_6, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "ReturnType"))))}, 1))))), alg_literal(", args);"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2203;
    (void)(alg_hold((q_8 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_8, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_char_value(125), alg_char_value(10))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2203;
    Value v_name = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))));
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_2203;
    if (alg_truthy(alg_hold(alg_not(alg_property(v_this, "AtTopLevel"))))) {
        {
            int32_t rh_2204 = alg_hold_top;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Add", (Value[]){v_name}, 1)));
            alg_hold_top = rh_2204;
            (void)(alg_hold((q_12 = alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_name}, 1)), alg_invoke(v_this, "DeclareLocal", (Value[]){q_12, alg_hold(alg_add(alg_hold((q_11 = alg_hold(alg_add(alg_hold((q_10 = alg_hold(alg_add(alg_hold((q_9 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_closure("), alg_hold(f_quotec(NULL, (Value[]){v_name}, 1)))), alg_literal(", "))), alg_add(q_9, v_symbol))), alg_literal(", NULL, 0, "))), alg_add(q_10, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"))))))), alg_literal(", "))), alg_add(q_11, v_table))), alg_char_value(41)))}, 2))));
            alg_hold_top = rh_2204;
            Value ret_305 = alg_nil();
            alg_root_top = rt_base;
            return ret_305;
            alg_hold_top = rh_2204;
        }
    }
    alg_hold_top = rh_2203;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Overloaded"), "Contains", (Value[]){v_name}, 1)))) {
        {
            int32_t rh_2205 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "SetsBuilt"), "Contains", (Value[]){v_name}, 1)))))) {
                {
                    int32_t rh_2206 = alg_hold_top;
                    (void)(alg_hold(alg_invoke(alg_property(v_this, "SetsBuilt"), "Add", (Value[]){v_name}, 1)));
                    alg_hold_top = rh_2206;
                    (void)(alg_hold((q_13 = alg_hold(alg_invoke(v_this, "SetName", (Value[]){v_name}, 1)), alg_invoke(v_this, "DeclareValue", (Value[]){q_13, v_name}, 2))));
                    alg_hold_top = rh_2206;
                    (void)(alg_hold((q_15 = alg_hold(alg_property(v_this, "Setup")), alg_invoke(q_15, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_14 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    "), alg_hold(alg_invoke(v_this, "SetName", (Value[]){v_name}, 1)))), alg_literal(" = alg_overloads("))), alg_add(q_14, alg_hold(f_quotec(NULL, (Value[]){v_name}, 1))))), alg_literal(");"))), alg_char_value(10)))}, 1))));
                    alg_hold_top = rh_2206;
                }
            }
            alg_hold_top = rh_2205;
            (void)(alg_hold((q_19 = alg_hold(alg_property(v_this, "Setup")), alg_invoke(q_19, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_18 = alg_hold(alg_add(alg_hold((q_17 = alg_hold(alg_add(alg_hold((q_16 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    alg_overload("), alg_hold(alg_invoke(v_this, "SetName", (Value[]){v_name}, 1)))), alg_literal(", "))), alg_add(q_16, v_symbol))), alg_literal(", "))), alg_add(q_17, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"))))))), alg_literal(", "))), alg_add(q_18, v_table))), alg_literal(");"))), alg_char_value(10)))}, 1))));
            alg_hold_top = rh_2205;
            Value ret_306 = alg_nil();
            alg_root_top = rt_base;
            return ret_306;
            alg_hold_top = rh_2205;
        }
    }
    alg_hold_top = rh_2203;
    (void)(alg_hold((q_20 = alg_hold(alg_invoke(v_this, "HandleName", (Value[]){v_name}, 1)), alg_invoke(v_this, "DeclareValue", (Value[]){q_20, v_name}, 2))));
    alg_hold_top = rh_2203;
    (void)(alg_hold((q_25 = alg_hold(alg_property(v_this, "Setup")), alg_invoke(q_25, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_24 = alg_hold(alg_add(alg_hold((q_23 = alg_hold(alg_add(alg_hold((q_22 = alg_hold(alg_add(alg_hold((q_21 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    "), alg_hold(alg_invoke(v_this, "HandleName", (Value[]){v_name}, 1)))), alg_literal(" = alg_closure("))), alg_add(q_21, alg_hold(f_quotec(NULL, (Value[]){v_name}, 1))))), alg_literal(", "))), alg_add(q_22, v_symbol))), alg_literal(", NULL, 0, "))), alg_add(q_23, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"))))))), alg_literal(", "))), alg_add(q_24, v_table))), alg_literal(");"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2203;
    Value ret_307 = alg_nil();
    alg_root_top = rt_base;
    return ret_307;
}

static Value m_cemitter_visitfunctionstmt_1_functionstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "FunctionStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2207 = alg_hold_top;
    Value v_enclosinglocals = alg_nil();
    (void)v_enclosinglocals;
    alg_root(&v_enclosinglocals, 1);
    alg_hold_top = rh_2207;
    Value v_enclosingtop = alg_nil();
    (void)v_enclosingtop;
    alg_root(&v_enclosingtop, 1);
    alg_hold_top = rh_2207;
    Value v_enclosingdepth = alg_nil();
    (void)v_enclosingdepth;
    alg_root(&v_enclosingdepth, 1);
    alg_hold_top = rh_2207;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsTest", (Value[]){v_thestmt}, 1)))) {
        {
            int32_t rh_2208 = alg_hold_top;
            if (alg_truthy(alg_property(v_this, "EmitTests"))) {
                (void)(alg_hold(alg_invoke(v_this, "EmitTest", (Value[]){v_thestmt}, 1)));
            }
            alg_hold_top = rh_2208;
            Value ret_308 = alg_nil();
            alg_root_top = rt_base;
            return ret_308;
            alg_hold_top = rh_2208;
        }
    }
    alg_hold_top = rh_2207;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Symbol")), alg_literal(""))))) {
        {
            int32_t rh_2209 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "EmitForeign", (Value[]){v_thestmt}, 1)));
            alg_hold_top = rh_2209;
            Value ret_309 = alg_nil();
            alg_root_top = rt_base;
            return ret_309;
            alg_hold_top = rh_2209;
        }
    }
    alg_hold_top = rh_2207;
    Value v_nested = alg_hold(alg_not(alg_property(v_this, "AtTopLevel")));
    (void)v_nested;
    alg_root(&v_nested, 1);
    alg_hold_top = rh_2207;
    Value v_enclosingsymbol = alg_hold(alg_invoke(v_this, "FunctionSymbol", (Value[]){v_thestmt}, 1));
    (void)v_enclosingsymbol;
    alg_root(&v_enclosingsymbol, 1);
    alg_hold_top = rh_2207;
    (void)((v_enclosinglocals = alg_property(v_this, "Locals")));
    alg_hold_top = rh_2207;
    (void)((v_enclosingtop = alg_property(v_this, "AtTopLevel")));
    alg_hold_top = rh_2207;
    (void)((v_enclosingdepth = alg_property(v_this, "Depth")));
    alg_hold_top = rh_2207;
    Value v_enclosingboxed = alg_property(v_this, "Boxed");
    (void)v_enclosingboxed;
    alg_root(&v_enclosingboxed, 1);
    alg_hold_top = rh_2207;
    Value v_enclosingcaptured = alg_property(v_this, "Captured");
    (void)v_enclosingcaptured;
    alg_root(&v_enclosingcaptured, 1);
    alg_hold_top = rh_2207;
    Value v_enclosingcells = alg_property(v_this, "Cells");
    (void)v_enclosingcells;
    alg_root(&v_enclosingcells, 1);
    alg_hold_top = rh_2207;
    Value v_enclosingnested = alg_property(v_this, "InsideNested");
    (void)v_enclosingnested;
    alg_root(&v_enclosingnested, 1);
    alg_hold_top = rh_2207;
    Value v_enclosingnestedin = alg_property(v_this, "NestedIn");
    (void)v_enclosingnestedin;
    alg_root(&v_enclosingnestedin, 1);
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "NestedIn", v_enclosingsymbol));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Locals", alg_hold(alg_list())));
    alg_hold_top = rh_2207;
    Value v_inherited = alg_hold(alg_invoke(v_this, "VisibleCells", (Value[]){alg_property(v_this, "Captured"), v_enclosingcells}, 2));
    (void)v_inherited;
    alg_root(&v_inherited, 1);
    alg_hold_top = rh_2207;
    if (alg_truthy(v_nested)) {
        {
            int32_t rt_2210 = alg_root_top;
            int32_t rh_2211 = alg_hold_top;
            Value v_index = alg_hold(alg_map());
            (void)v_index;
            alg_root(&v_index, 1);
            alg_hold_top = rh_2211;
            {
                int32_t rt_2212 = alg_root_top;
                int32_t rh_2213 = alg_hold_top;
                Value v_i = alg_int(0);
                (void)v_i;
                alg_root(&v_i, 1);
                alg_hold_top = rh_2213;
                {
                    int32_t rh_2214 = alg_hold_top;
                    for (; (alg_hold_top = rh_2214, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_inherited, "Length"))))))); (alg_hold_top = rh_2214, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                        alg_safe_point();
                        (void)(alg_hold((q_1 = alg_hold(v_index), q_2 = alg_hold(alg_str(alg_hold(alg_subscript_get(v_inherited, v_i)))), alg_invoke(q_1, "Put", (Value[]){q_2, v_i}, 2))));
                    }
                }
                alg_hold_top = rh_2213;
                alg_root_top = rt_2212;
            }
            alg_hold_top = rh_2211;
            (void)(alg_set_property(v_this, "Captured", v_index));
            alg_hold_top = rh_2211;
            (void)(alg_set_property(v_this, "InsideNested", alg_bool(true)));
            alg_hold_top = rh_2211;
            alg_root_top = rt_2210;
        }
    } else {
        (void)(alg_set_property(v_this, "Captured", alg_hold(alg_map())));
    }
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Cells", alg_hold(alg_list())));
    alg_hold_top = rh_2207;
    Value v_enclosingvolatiles = alg_property(v_this, "Volatiles");
    (void)v_enclosingvolatiles;
    alg_root(&v_enclosingvolatiles, 1);
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Volatiles", alg_hold(alg_invoke(v_this, "ContainsTry", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1))));
    alg_hold_top = rh_2207;
    Value v_enclosingtrydepth = alg_property(v_this, "TryDepth");
    (void)v_enclosingtrydepth;
    alg_root(&v_enclosingtrydepth, 1);
    alg_hold_top = rh_2207;
    Value v_enclosinglooptry = alg_property(v_this, "LoopTryDepth");
    (void)v_enclosinglooptry;
    alg_root(&v_enclosinglooptry, 1);
    alg_hold_top = rh_2207;
    Value v_enclosingendings = alg_property(v_this, "TryEndings");
    (void)v_enclosingendings;
    alg_root(&v_enclosingendings, 1);
    alg_hold_top = rh_2207;
    Value v_enclosingframed = alg_property(v_this, "TryFramed");
    (void)v_enclosingframed;
    alg_root(&v_enclosingframed, 1);
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "TryDepth", alg_int(0)));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "LoopTryDepth", alg_int(0)));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "TryEndings", alg_hold(alg_hold(alg_list()))));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "TryFramed", alg_hold(alg_hold(alg_list()))));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Boxed", alg_hold(alg_list())));
    alg_hold_top = rh_2207;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "DeclaresNested", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)))) {
        (void)(alg_set_property(v_this, "Boxed", alg_hold(alg_invoke(v_this, "BoundNames", (Value[]){v_thestmt}, 1))));
    }
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "AtTopLevel", alg_bool(false)));
    alg_hold_top = rh_2207;
    Value v_enclosingtarget = alg_property(v_this, "Target");
    (void)v_enclosingtarget;
    alg_root(&v_enclosingtarget, 1);
    alg_hold_top = rh_2207;
    Value v_enclosingbody = alg_property(v_this, "Body");
    (void)v_enclosingbody;
    alg_root(&v_enclosingbody, 1);
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Target", alg_literal("body")));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Body", alg_hold(alg_buffer(alg_int(0)))));
    alg_hold_top = rh_2207;
    Value v_enclosingordertemps = alg_property(v_this, "OrderTemps");
    (void)v_enclosingordertemps;
    alg_root(&v_enclosingordertemps, 1);
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "OrderTemps", alg_int(0)));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Depth", alg_int(1)));
    alg_hold_top = rh_2207;
    if (alg_truthy(alg_hold(alg_not(v_nested)))) {
        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_arity(count, "), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length")))))), alg_literal(");")))}, 1)));
    }
    alg_hold_top = rh_2207;
    Value v_enclosingframeroots = alg_property(v_this, "FrameRoots");
    (void)v_enclosingframeroots;
    alg_root(&v_enclosingframeroots, 1);
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "FrameRoots", alg_literal("rt_base")));
    alg_hold_top = rh_2207;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("int32_t "), alg_property(v_this, "FrameRoots"))), alg_literal(" = alg_root_top;")))}, 1)));
    alg_hold_top = rh_2207;
    (void)(alg_hold(alg_invoke(v_this, "Root", (Value[]){alg_literal("args"), alg_literal("count")}, 2)));
    alg_hold_top = rh_2207;
    if (alg_truthy(v_nested)) {
        {
            int32_t rt_2215 = alg_root_top;
            int32_t rh_2216 = alg_hold_top;
            Value v_i = alg_int(0);
            (void)v_i;
            alg_root(&v_i, 1);
            alg_hold_top = rh_2216;
            {
                int32_t rh_2217 = alg_hold_top;
                for (; (alg_hold_top = rh_2217, alg_truthy(alg_hold((q_3 = alg_hold(v_i), alg_less(q_3, alg_hold(alg_property(v_inherited, "Length"))))))); (alg_hold_top = rh_2217, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                    alg_safe_point();
                    (void)(alg_hold(alg_invoke(v_this, "Root", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("&cells["), alg_hold(alg_str(v_i)))), alg_char_value(93))), alg_char_value(49)}, 2)));
                }
            }
            alg_hold_top = rh_2216;
            alg_root_top = rt_2215;
        }
    }
    alg_hold_top = rh_2207;
    {
        int32_t rt_2218 = alg_root_top;
        int32_t rh_2219 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2219;
        {
            int32_t rh_2220 = alg_hold_top;
            for (; (alg_hold_top = rh_2220, alg_truthy(alg_hold((q_4 = alg_hold(v_i), alg_less(q_4, alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"))))))); (alg_hold_top = rh_2220, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_2221 = alg_root_top;
                    int32_t rh_2222 = alg_hold_top;
                    Value v_paramname = alg_hold(alg_str(alg_hold(alg_property(alg_hold((q_5 = alg_hold(alg_property(v_thestmt, "Params")), alg_subscript_get(q_5, v_i))), "Lexeme"))));
                    (void)v_paramname;
                    alg_root(&v_paramname, 1);
                    alg_hold_top = rh_2222;
                    (void)(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Add", (Value[]){v_paramname}, 1)));
                    alg_hold_top = rh_2222;
                    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Boxed"), "Contains", (Value[]){v_paramname}, 1)))) {
                        {
                            int32_t rt_2223 = alg_root_top;
                            int32_t rh_2224 = alg_hold_top;
                            Value v_qualifier = alg_literal("Value ");
                            (void)v_qualifier;
                            alg_root(&v_qualifier, 1);
                            alg_hold_top = rh_2224;
                            if (alg_truthy(alg_property(v_this, "Volatiles"))) {
                                (void)((v_qualifier = alg_literal("Value volatile ")));
                            }
                            alg_hold_top = rh_2224;
                            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_9 = alg_hold(alg_add(alg_hold((q_6 = alg_hold(v_qualifier), alg_add(q_6, alg_hold(alg_invoke(v_this, "Cell", (Value[]){v_paramname}, 1))))), alg_literal(" = alg_cell("))), alg_add(q_9, alg_hold((q_7 = alg_hold(alg_invoke(v_this, "ReportedName", (Value[]){v_thestmt}, 1)), q_8 = alg_hold(alg_property(v_thestmt, "ParamTypes")), alg_invoke(v_this, "BoundArgument", (Value[]){q_7, q_8, v_i}, 3)))))), alg_literal(");")))}, 1)));
                            alg_hold_top = rh_2224;
                            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("(void)"), alg_hold(alg_invoke(v_this, "Cell", (Value[]){v_paramname}, 1)))), alg_char_value(59)))}, 1)));
                            alg_hold_top = rh_2224;
                            (void)(alg_hold(alg_invoke(v_this, "Root", (Value[]){alg_hold(alg_add(alg_char_value(38), alg_hold(alg_invoke(v_this, "Cell", (Value[]){v_paramname}, 1)))), alg_char_value(49)}, 2)));
                            alg_hold_top = rh_2224;
                            (void)(alg_hold(alg_invoke(alg_property(v_this, "Cells"), "Add", (Value[]){v_paramname}, 1)));
                            alg_hold_top = rh_2224;
                            alg_root_top = rt_2223;
                        }
                    } else {
                        {
                            int32_t rh_2225 = alg_hold_top;
                            (void)(alg_hold((q_12 = alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_paramname}, 1)), alg_invoke(v_this, "DeclareLocal", (Value[]){q_12, alg_hold((q_10 = alg_hold(alg_invoke(v_this, "ReportedName", (Value[]){v_thestmt}, 1)), q_11 = alg_hold(alg_property(v_thestmt, "ParamTypes")), alg_invoke(v_this, "BoundArgument", (Value[]){q_10, q_11, v_i}, 3)))}, 2))));
                            alg_hold_top = rh_2225;
                        }
                    }
                    alg_hold_top = rh_2222;
                    alg_root_top = rt_2221;
                }
            }
        }
        alg_hold_top = rh_2219;
        alg_root_top = rt_2218;
    }
    alg_hold_top = rh_2207;
    (void)(alg_hold(alg_invoke(v_this, "HoistCells", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
    alg_hold_top = rh_2207;
    (void)(alg_hold(alg_invoke(v_this, "PushLabels", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
    alg_hold_top = rh_2207;
    Value v_holds = alg_hold(alg_invoke(v_this, "OpenHolds", NULL, 0));
    (void)v_holds;
    alg_root(&v_holds, 1);
    alg_hold_top = rh_2207;
    {
        int32_t rt_2226 = alg_root_top;
        Value loop_310 = alg_iterable(alg_hold(alg_property(v_thestmt, "Body")));
        (void)loop_310;
        alg_root(&loop_310, 1);
        for (int32_t at_310 = 0; alg_iterable_more(loop_310, at_310); at_310++) {
            alg_safe_point();
            int32_t rt_2227 = alg_root_top;
            Value v_each = alg_iterable_at(loop_310, at_310);
            (void)v_each;
            alg_root(&v_each, 1);
            (void)(alg_hold(alg_invoke(v_this, "ExecuteHeld", (Value[]){v_each, v_holds}, 2)));
            alg_root_top = rt_2227;
        }
        alg_root_top = rt_2226;
    }
    alg_hold_top = rh_2207;
    (void)(alg_hold(alg_invoke(v_this, "PopLabels", NULL, 0)));
    alg_hold_top = rh_2207;
    (void)(alg_hold(alg_invoke(v_this, "EmitReturn", (Value[]){alg_literal("alg_nil()")}, 1)));
    alg_hold_top = rh_2207;
    Value v_written = alg_hold(alg_property(alg_property(v_this, "Body"), "Text"));
    (void)v_written;
    alg_root(&v_written, 1);
    alg_hold_top = rh_2207;
    Value v_orderdeclaration = alg_hold(alg_invoke(v_this, "OrderTempDeclaration", (Value[]){alg_property(v_this, "OrderTemps")}, 1));
    (void)v_orderdeclaration;
    alg_root(&v_orderdeclaration, 1);
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "OrderTemps", v_enclosingordertemps));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Target", v_enclosingtarget));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Body", v_enclosingbody));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "NestedIn", v_enclosingnestedin));
    alg_hold_top = rh_2207;
    (void)(alg_hold((q_13 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_13, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_invoke(v_this, "Prototype", (Value[]){v_thestmt}, 1)), alg_literal(" {"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2207;
    (void)(alg_hold((q_14 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_14, "Append", (Value[]){alg_hold(alg_add(alg_literal("    (void)cells; (void)args; (void)count;"), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2207;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Functions"), "Append", (Value[]){v_orderdeclaration}, 1)));
    alg_hold_top = rh_2207;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Functions"), "Append", (Value[]){v_written}, 1)));
    alg_hold_top = rh_2207;
    (void)(alg_hold((q_15 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_15, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_char_value(125), alg_char_value(10))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2207;
    Value v_capturedcells = v_inherited;
    (void)v_capturedcells;
    alg_root(&v_capturedcells, 1);
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "FrameRoots", v_enclosingframeroots));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Depth", v_enclosingdepth));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "AtTopLevel", v_enclosingtop));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Locals", v_enclosinglocals));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Volatiles", v_enclosingvolatiles));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Boxed", v_enclosingboxed));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Captured", v_enclosingcaptured));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "Cells", v_enclosingcells));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "TryDepth", v_enclosingtrydepth));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "LoopTryDepth", v_enclosinglooptry));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "TryEndings", alg_cast_kind(v_enclosingendings, ALG_KIND_LIST, "List")));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "TryFramed", alg_cast_kind(v_enclosingframed, ALG_KIND_LIST, "List")));
    alg_hold_top = rh_2207;
    (void)(alg_set_property(v_this, "InsideNested", v_enclosingnested));
    alg_hold_top = rh_2207;
    Value v_name = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))));
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_2207;
    if (alg_truthy(v_nested)) {
        {
            int32_t rh_2228 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Boxed"), "Contains", (Value[]){v_name}, 1)))) {
                (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("(void)"), alg_hold((q_16 = alg_hold(v_name), alg_invoke(v_this, "Assigned", (Value[]){q_16, alg_hold(alg_invoke(v_this, "ClosureOf", (Value[]){v_thestmt, v_capturedcells}, 2))}, 2))))), alg_char_value(59)))}, 1)));
            } else {
                {
                    int32_t rh_2229 = alg_hold_top;
                    (void)(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Add", (Value[]){v_name}, 1)));
                    alg_hold_top = rh_2229;
                    (void)(alg_hold((q_17 = alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_name}, 1)), alg_invoke(v_this, "DeclareLocal", (Value[]){q_17, alg_hold(alg_invoke(v_this, "ClosureOf", (Value[]){v_thestmt, v_capturedcells}, 2))}, 2))));
                    alg_hold_top = rh_2229;
                }
            }
            alg_hold_top = rh_2228;
        }
    } else {
        if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Overloaded"), "Contains", (Value[]){v_name}, 1)))) {
            {
                int32_t rh_2230 = alg_hold_top;
                if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "SetsBuilt"), "Contains", (Value[]){v_name}, 1)))))) {
                    {
                        int32_t rh_2231 = alg_hold_top;
                        (void)(alg_hold(alg_invoke(alg_property(v_this, "SetsBuilt"), "Add", (Value[]){v_name}, 1)));
                        alg_hold_top = rh_2231;
                        (void)(alg_hold((q_18 = alg_hold(alg_invoke(v_this, "SetName", (Value[]){v_name}, 1)), alg_invoke(v_this, "DeclareValue", (Value[]){q_18, v_name}, 2))));
                        alg_hold_top = rh_2231;
                        (void)(alg_hold((q_20 = alg_hold(alg_property(v_this, "Setup")), alg_invoke(q_20, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_19 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    "), alg_hold(alg_invoke(v_this, "SetName", (Value[]){v_name}, 1)))), alg_literal(" = alg_overloads("))), alg_add(q_19, alg_hold(f_quotec(NULL, (Value[]){v_name}, 1))))), alg_literal(");"))), alg_char_value(10)))}, 1))));
                        alg_hold_top = rh_2231;
                    }
                }
                alg_hold_top = rh_2230;
                (void)(alg_hold((q_25 = alg_hold(alg_property(v_this, "Setup")), alg_invoke(q_25, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_24 = alg_hold(alg_add(alg_hold((q_22 = alg_hold(alg_add(alg_hold((q_21 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    alg_overload("), alg_hold(alg_invoke(v_this, "SetName", (Value[]){v_name}, 1)))), alg_literal(", "))), alg_add(q_21, alg_hold(alg_invoke(v_this, "FunctionSymbol", (Value[]){v_thestmt}, 1))))), alg_literal(", "))), alg_add(q_22, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Params")), "Length"))))))), alg_literal(", "))), alg_add(q_24, alg_hold((q_23 = alg_hold(alg_invoke(v_this, "FunctionSymbol", (Value[]){v_thestmt}, 1)), alg_invoke(v_this, "TypeTable", (Value[]){q_23, alg_hold(alg_invoke(v_this, "ParameterTable", (Value[]){v_thestmt}, 1))}, 2)))))), alg_literal(");"))), alg_char_value(10)))}, 1))));
                alg_hold_top = rh_2230;
            }
        } else {
            {
                int32_t rh_2232 = alg_hold_top;
                (void)(alg_hold((q_26 = alg_hold(alg_invoke(v_this, "HandleName", (Value[]){v_name}, 1)), alg_invoke(v_this, "DeclareValue", (Value[]){q_26, v_name}, 2))));
                alg_hold_top = rh_2232;
                (void)(alg_hold((q_29 = alg_hold(alg_property(v_this, "Setup")), alg_invoke(q_29, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_28 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    "), alg_hold(alg_invoke(v_this, "HandleName", (Value[]){v_name}, 1)))), alg_literal(" = "))), alg_add(q_28, alg_hold((q_27 = alg_hold(v_thestmt), alg_invoke(v_this, "ClosureOf", (Value[]){q_27, alg_hold(alg_list())}, 2)))))), alg_char_value(59))), alg_char_value(10)))}, 1))));
                alg_hold_top = rh_2232;
            }
        }
    }
    alg_hold_top = rh_2207;
    Value ret_311 = alg_nil();
    alg_root_top = rt_base;
    return ret_311;
}

static Value m_cemitter_typetable_2_string_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_symbol = alg_widen(args[0], "String");
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    Value v_types = alg_widen(args[1], "List");
    (void)v_types;
    alg_root(&v_types, 1);
    int32_t rh_2233 = alg_hold_top;
    Value v_table = alg_nil();
    (void)v_table;
    alg_root(&v_table, 1);
    alg_hold_top = rh_2233;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_types, "Length")), alg_int(0))))) {
        Value ret_312 = alg_literal("NULL");
        alg_root_top = rt_base;
        return ret_312;
    }
    alg_hold_top = rh_2233;
    (void)((v_table = alg_hold(alg_add(alg_literal("t_"), v_symbol))));
    alg_hold_top = rh_2233;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Tables"), "Contains", (Value[]){v_table}, 1)))) {
        Value ret_313 = v_table;
        alg_root_top = rt_base;
        return ret_313;
    }
    alg_hold_top = rh_2233;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Tables"), "Add", (Value[]){v_table}, 1)));
    alg_hold_top = rh_2233;
    Value v_quoted = alg_literal("");
    (void)v_quoted;
    alg_root(&v_quoted, 1);
    alg_hold_top = rh_2233;
    {
        int32_t rt_2234 = alg_root_top;
        int32_t rh_2235 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2235;
        {
            int32_t rh_2236 = alg_hold_top;
            for (; (alg_hold_top = rh_2236, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_types, "Length"))))))); (alg_hold_top = rh_2236, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_2237 = alg_hold_top;
                    if (alg_truthy(alg_hold(alg_greater(v_i, alg_int(0))))) {
                        (void)((v_quoted = alg_hold(alg_add(v_quoted, alg_literal(", ")))));
                    }
                    alg_hold_top = rh_2237;
                    (void)((v_quoted = alg_hold((q_1 = alg_hold(v_quoted), alg_add(q_1, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_types, v_i))))}, 1)))))));
                    alg_hold_top = rh_2237;
                }
            }
        }
        alg_hold_top = rh_2235;
        alg_root_top = rt_2234;
    }
    alg_hold_top = rh_2233;
    (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Declarations")), alg_invoke(q_3, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("static const char *"), v_table)), alg_literal("[] = { "))), alg_add(q_2, v_quoted))), alg_literal(" };"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2233;
    Value ret_314 = v_table;
    alg_root_top = rt_base;
    return ret_314;
    alg_hold_top = rh_2233;
    Value ret_315 = alg_nil();
    alg_root_top = rt_base;
    return ret_315;
}

static Value m_cemitter_visitliteral_1_literalexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "LiteralExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2238 = alg_hold_top;
    Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_2238;
    (void)((v_value = alg_hold(alg_property(v_theexpr, "Value"))));
    alg_hold_top = rh_2238;
    if (alg_truthy(alg_hold(alg_equal(v_value, alg_nil())))) {
        Value ret_316 = alg_literal("alg_nil()");
        alg_root_top = rt_base;
        return ret_316;
    }
    alg_hold_top = rh_2238;
    if (alg_truthy(alg_hold(alg_equal(v_value, alg_bool(true))))) {
        Value ret_317 = alg_literal("alg_bool(true)");
        alg_root_top = rt_base;
        return ret_317;
    }
    alg_hold_top = rh_2238;
    if (alg_truthy(alg_hold(alg_equal(v_value, alg_bool(false))))) {
        Value ret_318 = alg_literal("alg_bool(false)");
        alg_root_top = rt_base;
        return ret_318;
    }
    alg_hold_top = rh_2238;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_INTEGER))) {
        {
            int32_t rh_2239 = alg_hold_top;
            if (alg_truthy(alg_hold((or_slots[76] = alg_hold(alg_greater(v_value, alg_int(9223372036854775807))), alg_truthy(or_slots[76]) ? or_slots[76] : alg_hold((q_0 = alg_hold(v_value), alg_less(q_0, alg_hold(alg_negate(alg_int(9223372036854775807)))))))))) {
                Value ret_319 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_integer("), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(v_value))}, 1)))), alg_char_value(41)));
                alg_root_top = rt_base;
                return ret_319;
            }
            alg_hold_top = rh_2239;
            Value ret_320 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_int("), alg_hold(alg_str(v_value)))), alg_char_value(41)));
            alg_root_top = rt_base;
            return ret_320;
            alg_hold_top = rh_2239;
        }
    }
    alg_hold_top = rh_2238;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_DOUBLE))) {
        Value ret_321 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_double("), alg_hold(alg_str(v_value)))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_321;
    }
    alg_hold_top = rh_2238;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_STRING))) {
        Value ret_322 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_literal("), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(v_value))}, 1)))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_322;
    }
    alg_hold_top = rh_2238;
    if (alg_truthy(alg_is_kind(v_value, ALG_KIND_CHAR))) {
        Value ret_323 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_char_value("), alg_hold(alg_str(alg_hold(alg_ord(v_value)))))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_323;
    }
    alg_hold_top = rh_2238;
    (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_hold(alg_add(alg_literal("A literal of type "), alg_hold(f_typenameof(NULL, (Value[]){v_value}, 1))))}, 1)));
    alg_hold_top = rh_2238;
    Value ret_324 = alg_nil();
    alg_root_top = rt_base;
    return ret_324;
}

static Value m_cemitter_visitvariableexpr_1_variableexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "VariableExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2240 = alg_hold_top;
    Value v_name = alg_nil();
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_2240;
    (void)((v_name = alg_hold(alg_invoke(v_this, "Spelled", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_2240;
    if (alg_truthy(alg_hold((or_slots[77] = alg_hold(alg_invoke(alg_property(v_this, "Captured"), "Contains", (Value[]){v_name}, 1)), alg_truthy(or_slots[77]) ? or_slots[77] : alg_hold(alg_invoke(alg_property(v_this, "Boxed"), "Contains", (Value[]){v_name}, 1)))))) {
        Value ret_325 = alg_hold(alg_invoke(v_this, "Read", (Value[]){v_name}, 1));
        alg_root_top = rt_base;
        return ret_325;
    }
    alg_hold_top = rh_2240;
    if (alg_truthy(alg_hold((or_slots[80] = alg_hold((or_slots[79] = alg_hold((or_slots[78] = alg_hold(alg_not_equal(alg_property(v_this, "CurrentClass"), alg_literal(""))), !alg_truthy(or_slots[78]) ? or_slots[78] : alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Contains", (Value[]){v_name}, 1)))))), !alg_truthy(or_slots[79]) ? or_slots[79] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "VisibleGlobal", (Value[]){v_name}, 1)))))), !alg_truthy(or_slots[80]) ? or_slots[80] : alg_hold((q_0 = alg_hold(alg_property(v_this, "VisibleFields")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))))) {
        Value ret_326 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_property("), alg_hold(alg_invoke(v_this, "ThisRef", NULL, 0)))), alg_literal(", "))), alg_add(q_1, alg_hold(f_quotec(NULL, (Value[]){v_name}, 1))))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_326;
    }
    alg_hold_top = rh_2240;
    if (alg_truthy(alg_hold((or_slots[81] = alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Contains", (Value[]){v_name}, 1)))), !alg_truthy(or_slots[81]) ? or_slots[81] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "OwnGlobal", (Value[]){v_name}, 1)))))))) {
        {
            int32_t rh_2241 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "AmbiguousMembers"), "Contains", (Value[]){v_name}, 1)))) {
                Value ret_327 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(alg_error("), alg_hold(f_quotec(NULL, (Value[]){alg_hold((q_2 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))), alg_invoke(v_this, "AmbiguousMessage", (Value[]){q_2, alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "AmbiguousMembers"), "Get", (Value[]){v_name}, 1))))}, 2)))}, 1)))), alg_literal("), alg_nil())")));
                alg_root_top = rt_base;
                return ret_327;
            }
            alg_hold_top = rh_2241;
            if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "AmbiguousImports"), "Contains", (Value[]){v_name}, 1)))) {
                Value ret_328 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(alg_error("), alg_hold(f_quotec(NULL, (Value[]){alg_hold((q_3 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme")))), alg_invoke(v_this, "AmbiguousMessage", (Value[]){q_3, alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "AmbiguousImports"), "Get", (Value[]){v_name}, 1))))}, 2)))}, 1)))), alg_literal("), alg_nil())")));
                alg_root_top = rt_base;
                return ret_328;
            }
            alg_hold_top = rh_2241;
            if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "EnumMembers"), "Contains", (Value[]){v_name}, 1)))) {
                Value ret_329 = alg_hold((q_4 = alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "EnumMembers"), "Get", (Value[]){v_name}, 1)))), alg_invoke(v_this, "EnumMemberName", (Value[]){q_4, v_name}, 2)));
                alg_root_top = rt_base;
                return ret_329;
            }
            alg_hold_top = rh_2241;
            if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "EnumTypes"), "Contains", (Value[]){v_name}, 1)))) {
                Value ret_330 = alg_hold(alg_invoke(v_this, "EnumTypeName", (Value[]){v_name}, 1));
                alg_root_top = rt_base;
                return ret_330;
            }
            alg_hold_top = rh_2241;
            if (alg_truthy(alg_hold((q_5 = alg_hold(alg_property(v_this, "Objects")), alg_invoke(q_5, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))) {
                Value ret_331 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_singleton("), alg_hold(alg_invoke(v_this, "ClassHandle", (Value[]){v_name}, 1)))), alg_char_value(41)));
                alg_root_top = rt_base;
                return ret_331;
            }
            alg_hold_top = rh_2241;
            if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Declared"), "Contains", (Value[]){v_name}, 1)))) {
                Value ret_332 = alg_hold(alg_invoke(v_this, "SubprogramValue", (Value[]){v_name}, 1));
                alg_root_top = rt_base;
                return ret_332;
            }
            alg_hold_top = rh_2241;
        }
    }
    alg_hold_top = rh_2240;
    (void)(alg_hold(alg_invoke(v_this, "Unreachable", (Value[]){v_name}, 1)));
    alg_hold_top = rh_2240;
    if (alg_truthy(alg_hold((or_slots[84] = alg_hold((or_slots[83] = alg_hold((or_slots[82] = alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Contains", (Value[]){v_name}, 1)))), !alg_truthy(or_slots[82]) ? or_slots[82] : alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Globals"), "Contains", (Value[]){v_name}, 1)))))), !alg_truthy(or_slots[83]) ? or_slots[83] : alg_hold(alg_not(alg_hold((q_6 = alg_hold(alg_property(v_this, "Classes")), alg_invoke(q_6, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))))), !alg_truthy(or_slots[84]) ? or_slots[84] : alg_hold(alg_not(alg_hold((q_7 = alg_hold(alg_property(v_this, "Objects")), alg_invoke(q_7, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))))))) {
        {
            int32_t rh_2242 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "ShadowNames"), "Contains", (Value[]){v_name}, 1)))))) {
                {
                    int32_t rt_2243 = alg_root_top;
                    int32_t rh_2244 = alg_hold_top;
                    Value v_held = alg_hold(alg_invoke(v_this, "BuiltinHandle", (Value[]){v_name}, 1));
                    (void)v_held;
                    alg_root(&v_held, 1);
                    alg_hold_top = rh_2244;
                    if (alg_truthy(alg_hold(alg_not_equal(v_held, alg_literal(""))))) {
                        Value ret_333 = v_held;
                        alg_root_top = rt_base;
                        return ret_333;
                    }
                    alg_hold_top = rh_2244;
                    alg_root_top = rt_2243;
                }
            }
            alg_hold_top = rh_2242;
            Value ret_334 = alg_hold((q_8 = alg_hold(v_name), alg_invoke(v_this, "Missing", (Value[]){q_8, alg_hold(alg_property(v_theexpr, "Name"))}, 2)));
            alg_root_top = rt_base;
            return ret_334;
            alg_hold_top = rh_2242;
        }
    }
    alg_hold_top = rh_2240;
    if (alg_truthy(alg_hold((or_slots[86] = alg_hold((or_slots[85] = alg_hold((q_9 = alg_hold(alg_property(v_this, "Classes")), alg_invoke(q_9, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))), !alg_truthy(or_slots[85]) ? or_slots[85] : alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Contains", (Value[]){v_name}, 1)))))), !alg_truthy(or_slots[86]) ? or_slots[86] : alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Globals"), "Contains", (Value[]){v_name}, 1)))))))) {
        {
            int32_t rh_2245 = alg_hold_top;
            if (alg_truthy(alg_hold((q_10 = alg_hold(alg_property(v_this, "VisibleClasses")), alg_invoke(q_10, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))) {
                Value ret_335 = alg_hold(alg_invoke(v_this, "ClassHandle", (Value[]){v_name}, 1));
                alg_root_top = rt_base;
                return ret_335;
            }
            alg_hold_top = rh_2245;
            (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_literal("A class held as a value where its handle is out of scope")}, 1)));
            alg_hold_top = rh_2245;
        }
    }
    alg_hold_top = rh_2240;
    Value ret_336 = alg_hold((q_11 = alg_hold(v_name), alg_invoke(v_this, "Guarded", (Value[]){q_11, alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_name}, 1))}, 2)));
    alg_root_top = rt_base;
    return ret_336;
    alg_hold_top = rh_2240;
    Value ret_337 = alg_nil();
    alg_root_top = rt_base;
    return ret_337;
}

static Value m_cemitter_guarded_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_text = alg_widen(args[1], "String");
    (void)v_text;
    alg_root(&v_text, 1);
    int32_t rh_2246 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_338 = v_text;
        alg_root_top = rt_base;
        return ret_338;
    }
    alg_hold_top = rh_2246;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Globals"), "Contains", (Value[]){v_name}, 1)))))) {
        Value ret_339 = v_text;
        alg_root_top = rt_base;
        return ret_339;
    }
    alg_hold_top = rh_2246;
    Value ret_340 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(alg_declared("), alg_hold(alg_invoke(v_this, "DeclaredFlag", (Value[]){v_name}, 1)))), alg_literal(", "))), alg_add(q_0, alg_hold(f_quotec(NULL, (Value[]){v_name}, 1))))), alg_literal("), "))), alg_add(q_1, v_text))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_340;
    alg_hold_top = rh_2246;
    Value ret_341 = alg_nil();
    alg_root_top = rt_base;
    return ret_341;
}

static Value m_cemitter_ownglobal_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2247 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "GlobalsIn"), "Contains", (Value[]){alg_property(v_this, "UnitName")}, 1)))))) {
        Value ret_342 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_342;
    }
    alg_hold_top = rh_2247;
    Value ret_343 = alg_hold((q_0 = alg_hold((alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "GlobalsIn"), "Get", (Value[]){alg_property(v_this, "UnitName")}, 1), ALG_KIND_SET, "Set")))), alg_invoke(q_0, "Contains", (Value[]){v_name}, 1)));
    alg_root_top = rt_base;
    return ret_343;
    alg_hold_top = rh_2247;
    Value ret_344 = alg_nil();
    alg_root_top = rt_base;
    return ret_344;
}

static Value m_cemitter_visibleglobal_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2248 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "OwnGlobal", (Value[]){v_name}, 1)))) {
        Value ret_345 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_345;
    }
    alg_hold_top = rh_2248;
    Value ret_346 = alg_hold((or_slots[87] = alg_hold(alg_invoke(alg_property(v_this, "Globals"), "Contains", (Value[]){v_name}, 1)), !alg_truthy(or_slots[87]) ? or_slots[87] : alg_hold(alg_invoke(alg_property(v_this, "ShadowNames"), "Contains", (Value[]){v_name}, 1))));
    alg_root_top = rt_base;
    return ret_346;
    alg_hold_top = rh_2248;
    Value ret_347 = alg_nil();
    alg_root_top = rt_base;
    return ret_347;
}

static Value m_cemitter_visiblesubprogram_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2249 = alg_hold_top;
    Value ret_348 = alg_hold(alg_invoke(alg_property(v_this, "VisibleDeclared"), "Contains", (Value[]){v_name}, 1));
    alg_root_top = rt_base;
    return ret_348;
    alg_hold_top = rh_2249;
    Value ret_349 = alg_nil();
    alg_root_top = rt_base;
    return ret_349;
}

static Value m_cemitter_classdeclaredin_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_unit = alg_widen(args[0], "String");
    (void)v_unit;
    alg_root(&v_unit, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2250 = alg_hold_top;
    Value ret_350 = alg_hold(alg_invoke(v_this, "NamedIn", (Value[]){alg_property(v_this, "ClassesIn"), v_unit, v_name}, 3));
    alg_root_top = rt_base;
    return ret_350;
    alg_hold_top = rh_2250;
    Value ret_351 = alg_nil();
    alg_root_top = rt_base;
    return ret_351;
}

static Value m_cemitter_singletondeclaredin_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_unit = alg_widen(args[0], "String");
    (void)v_unit;
    alg_root(&v_unit, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2251 = alg_hold_top;
    Value ret_352 = alg_hold(alg_invoke(v_this, "NamedIn", (Value[]){alg_property(v_this, "ObjectsIn"), v_unit, v_name}, 3));
    alg_root_top = rt_base;
    return ret_352;
    alg_hold_top = rh_2251;
    Value ret_353 = alg_nil();
    alg_root_top = rt_base;
    return ret_353;
}

static Value m_cemitter_namedin_3_map_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_where = alg_widen(args[0], "Map");
    (void)v_where;
    alg_root(&v_where, 1);
    Value v_unit = alg_widen(args[1], "String");
    (void)v_unit;
    alg_root(&v_unit, 1);
    Value v_name = alg_widen(args[2], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2252 = alg_hold_top;
    Value v_mine = alg_nil();
    (void)v_mine;
    alg_root(&v_mine, 1);
    alg_hold_top = rh_2252;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_where, "Contains", (Value[]){v_unit}, 1)))))) {
        Value ret_354 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_354;
    }
    alg_hold_top = rh_2252;
    (void)((v_mine = alg_hold(alg_invoke((alg_hold(alg_cast_kind(alg_invoke(v_where, "Get", (Value[]){v_unit}, 1), ALG_KIND_SET, "Set"))), "ToList", NULL, 0))));
    alg_hold_top = rh_2252;
    {
        int32_t rt_2253 = alg_root_top;
        int32_t rh_2254 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2254;
        {
            int32_t rh_2255 = alg_hold_top;
            for (; (alg_hold_top = rh_2255, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_mine, "Length"))))))); (alg_hold_top = rh_2255, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_1 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_mine, v_i))))}, 1)), alg_equal(q_1, alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))))))) {
                    Value ret_355 = alg_bool(true);
                    alg_root_top = rt_base;
                    return ret_355;
                }
            }
        }
        alg_hold_top = rh_2254;
        alg_root_top = rt_2253;
    }
    alg_hold_top = rh_2252;
    Value ret_356 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_356;
    alg_hold_top = rh_2252;
    Value ret_357 = alg_nil();
    alg_root_top = rt_base;
    return ret_357;
}

static Value m_cemitter_missing_2_string_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_where = alg_widen(args[1], "Token");
    (void)v_where;
    alg_root(&v_where, 1);
    int32_t rh_2256 = alg_hold_top;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_2256;
    if (alg_truthy(alg_hold((or_slots[88] = alg_hold(alg_not(alg_property(v_this, "EmitTests"))), !alg_truthy(or_slots[88]) ? or_slots[88] : alg_hold(alg_invoke(v_this, "IsAssertion", (Value[]){v_name}, 1)))))) {
        Value ret_358 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(alg_error("), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_invoke(v_this, "MissingName", (Value[]){v_name}, 1))}, 1)))), alg_literal("), alg_nil())")));
        alg_root_top = rt_base;
        return ret_358;
    }
    alg_hold_top = rh_2256;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("missing:"), alg_hold(alg_str(alg_hold(alg_property(v_where, "LineNumber")))))), alg_char_value(58))), alg_add(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1)))))));
    alg_hold_top = rh_2256;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Contains", (Value[]){v_key}, 1)))))) {
        {
            int32_t rh_2257 = alg_hold_top;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Warned"), "Add", (Value[]){v_key}, 1)));
            alg_hold_top = rh_2257;
            (void)(alg_hold((q_4 = alg_hold(alg_singleton(k_console)), alg_invoke(q_4, "Warn", (Value[]){alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_singleton(k_sourcecode)), alg_invoke(q_1, "Named", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_where, "File"))))}, 1))), alg_char_value(58))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_property(v_where, "LineNumber"))))))), alg_literal(": "))), alg_add(q_3, alg_hold(alg_invoke(v_this, "MissingName", (Value[]){v_name}, 1)))))}, 1))));
            alg_hold_top = rh_2257;
        }
    }
    alg_hold_top = rh_2256;
    Value ret_359 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(alg_error("), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_invoke(v_this, "MissingName", (Value[]){v_name}, 1))}, 1)))), alg_literal("), alg_nil())")));
    alg_root_top = rt_base;
    return ret_359;
    alg_hold_top = rh_2256;
    Value ret_360 = alg_nil();
    alg_root_top = rt_base;
    return ret_360;
}

static Value m_cemitter_missingname_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2258 = alg_hold_top;
    Value v_units = alg_nil();
    (void)v_units;
    alg_root(&v_units, 1);
    alg_hold_top = rh_2258;
    (void)((v_units = alg_hold(alg_invoke(alg_property(v_this, "UnitExports"), "Keys", NULL, 0))));
    alg_hold_top = rh_2258;
    {
        int32_t rt_2259 = alg_root_top;
        Value loop_361 = alg_iterable(v_units);
        (void)loop_361;
        alg_root(&loop_361, 1);
        for (int32_t at_361 = 0; alg_iterable_more(loop_361, at_361); at_361++) {
            alg_safe_point();
            int32_t rt_2260 = alg_root_top;
            Value v_theunit = alg_iterable_at(loop_361, at_361);
            (void)v_theunit;
            alg_root(&v_theunit, 1);
            if (alg_truthy(alg_hold((q_0 = alg_hold((alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "UnitExports"), "Get", (Value[]){v_theunit}, 1), ALG_KIND_SET, "Set")))), alg_invoke(q_0, "Contains", (Value[]){v_name}, 1))))) {
                Value ret_362 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined variable '"), v_name)), alg_literal("'. Unit '"))), alg_add(q_1, alg_hold(alg_str(v_theunit))))), alg_literal("' exports it; this file has no 'uses' for it.")));
                alg_root_top = rt_base;
                return ret_362;
            }
            alg_root_top = rt_2260;
        }
        alg_root_top = rt_2259;
    }
    alg_hold_top = rh_2258;
    Value ret_363 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined variable '"), v_name)), alg_literal("'.")));
    alg_root_top = rt_base;
    return ret_363;
    alg_hold_top = rh_2258;
    Value ret_364 = alg_nil();
    alg_root_top = rt_base;
    return ret_364;
}

static Value m_cemitter_spelled_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2261 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_365 = alg_hold(alg_str(v_name));
        alg_root_top = rt_base;
        return ret_365;
    }
    alg_hold_top = rh_2261;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(v_this, "Canonical")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))) {
        Value ret_366 = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(v_this, "Canonical")), alg_invoke(q_1, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1)))));
        alg_root_top = rt_base;
        return ret_366;
    }
    alg_hold_top = rh_2261;
    Value ret_367 = alg_hold(alg_str(v_name));
    alg_root_top = rt_base;
    return ret_367;
    alg_hold_top = rh_2261;
    Value ret_368 = alg_nil();
    alg_root_top = rt_base;
    return ret_368;
}

static Value m_cemitter_unreachable_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2262 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_property(v_this, "InsideNested"))))) {
        Value ret_369 = alg_nil();
        alg_root_top = rt_base;
        return ret_369;
    }
    alg_hold_top = rh_2262;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_370 = alg_nil();
        alg_root_top = rt_base;
        return ret_370;
    }
    alg_hold_top = rh_2262;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Globals"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_371 = alg_nil();
        alg_root_top = rt_base;
        return ret_371;
    }
    alg_hold_top = rh_2262;
    (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("Reading '"), v_name)), alg_literal("' from a nested function")))}, 1)));
    alg_hold_top = rh_2262;
    Value ret_372 = alg_nil();
    alg_root_top = rt_base;
    return ret_372;
}

static Value m_cemitter_boundvalue_3_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_declared = args[0];
    (void)v_declared;
    alg_root(&v_declared, 1);
    Value v_value = alg_widen(args[1], "String");
    (void)v_value;
    alg_root(&v_value, 1);
    Value v_actual = args[2];
    (void)v_actual;
    alg_root(&v_actual, 1);
    int32_t rh_2263 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[89] = alg_hold(alg_equal(alg_hold(alg_str(v_declared)), alg_literal(""))), alg_truthy(or_slots[89]) ? or_slots[89] : alg_hold(alg_equal(alg_hold(alg_str(v_declared)), alg_literal("Any"))))))) {
        Value ret_373 = alg_hold(alg_str(v_value));
        alg_root_top = rt_base;
        return ret_373;
    }
    alg_hold_top = rh_2263;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Elidable", (Value[]){v_declared, v_actual}, 2)))) {
        Value ret_374 = alg_hold(alg_str(v_value));
        alg_root_top = rt_base;
        return ret_374;
    }
    alg_hold_top = rh_2263;
    Value ret_375 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_widen("), alg_hold(alg_str(v_value)))), alg_literal(", "))), alg_add(q_0, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(v_declared))}, 1))))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_375;
    alg_hold_top = rh_2263;
    Value ret_376 = alg_nil();
    alg_root_top = rt_base;
    return ret_376;
}

static Value m_cemitter_elidable_2(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_declared = args[0];
    (void)v_declared;
    alg_root(&v_declared, 1);
    Value v_actual = args[1];
    (void)v_actual;
    alg_root(&v_actual, 1);
    int32_t rh_2264 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[90] = alg_hold(alg_equal(alg_hold(alg_str(v_actual)), alg_literal(""))), alg_truthy(or_slots[90]) ? or_slots[90] : alg_hold(alg_equal(alg_hold(alg_str(v_actual)), alg_literal("Any"))))))) {
        Value ret_377 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_377;
    }
    alg_hold_top = rh_2264;
    if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){v_declared}, 1)), alg_not_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_actual}, 1))))))) {
        Value ret_378 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_378;
    }
    alg_hold_top = rh_2264;
    Value ret_379 = alg_hold(alg_not(alg_hold(f_issubrange(NULL, (Value[]){v_declared}, 1))));
    alg_root_top = rt_base;
    return ret_379;
    alg_hold_top = rh_2264;
    Value ret_380 = alg_nil();
    alg_root_top = rt_base;
    return ret_380;
}

static Value m_cemitter_visitassignexpr_1_assignexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "AssignExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2265 = alg_hold_top;
    Value v_name = alg_nil();
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_2265;
    (void)((v_name = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))));
    alg_hold_top = rh_2265;
    Value v_written = alg_hold((q_0 = alg_hold(alg_property(v_theexpr, "Declared")), q_1 = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1)), alg_invoke(v_this, "BoundValue", (Value[]){q_0, q_1, alg_hold(alg_property(v_theexpr, "Actual"))}, 3)));
    (void)v_written;
    alg_root(&v_written, 1);
    alg_hold_top = rh_2265;
    if (alg_truthy(alg_hold((or_slots[91] = alg_hold(alg_invoke(alg_property(v_this, "Captured"), "Contains", (Value[]){v_name}, 1)), alg_truthy(or_slots[91]) ? or_slots[91] : alg_hold(alg_invoke(alg_property(v_this, "Boxed"), "Contains", (Value[]){v_name}, 1)))))) {
        Value ret_381 = alg_hold(alg_invoke(v_this, "Assigned", (Value[]){v_name, v_written}, 2));
        alg_root_top = rt_base;
        return ret_381;
    }
    alg_hold_top = rh_2265;
    if (alg_truthy(alg_hold((or_slots[94] = alg_hold((or_slots[93] = alg_hold((or_slots[92] = alg_hold(alg_not_equal(alg_property(v_this, "CurrentClass"), alg_literal(""))), !alg_truthy(or_slots[92]) ? or_slots[92] : alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Contains", (Value[]){v_name}, 1)))))), !alg_truthy(or_slots[93]) ? or_slots[93] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "VisibleGlobal", (Value[]){v_name}, 1)))))), !alg_truthy(or_slots[94]) ? or_slots[94] : alg_hold((q_2 = alg_hold(alg_property(v_this, "VisibleFields")), alg_invoke(q_2, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))))) {
        Value ret_382 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_set_property("), alg_hold(alg_invoke(v_this, "ThisRef", NULL, 0)))), alg_literal(", "))), alg_add(q_3, alg_hold(f_quotec(NULL, (Value[]){v_name}, 1))))), alg_literal(", "))), alg_add(q_4, v_written))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_382;
    }
    alg_hold_top = rh_2265;
    (void)(alg_hold(alg_invoke(v_this, "Unreachable", (Value[]){v_name}, 1)));
    alg_hold_top = rh_2265;
    Value ret_383 = alg_hold((q_6 = alg_hold(v_name), alg_invoke(v_this, "Guarded", (Value[]){q_6, alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(40), alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_name}, 1)))), alg_literal(" = "))), alg_add(q_5, v_written))), alg_char_value(41)))}, 2)));
    alg_root_top = rt_base;
    return ret_383;
    alg_hold_top = rh_2265;
    Value ret_384 = alg_nil();
    alg_root_top = rt_base;
    return ret_384;
}

static Value m_cemitter_visitgrouping_1_groupingexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "GroupingExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2266 = alg_hold_top;
    Value ret_385 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(40), alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1)))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_385;
    alg_hold_top = rh_2266;
    Value ret_386 = alg_nil();
    alg_root_top = rt_base;
    return ret_386;
}

static Value m_cemitter_visitguard_1_guardexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "GuardExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2267 = alg_hold_top;
    Value v_text = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1));
    (void)v_text;
    alg_root(&v_text, 1);
    alg_hold_top = rh_2267;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "NeedsHold", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1)))))) {
        (void)((v_text = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_hold("), v_text)), alg_char_value(41)))));
    }
    alg_hold_top = rh_2267;
    Value v_temp = alg_hold(alg_invoke(v_this, "OrderTemp", NULL, 0));
    (void)v_temp;
    alg_root(&v_temp, 1);
    alg_hold_top = rh_2267;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "ChainGuards")), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_list_keep(alg_list_keep(alg_hold(alg_list()), v_temp), v_text))}, 1))));
    alg_hold_top = rh_2267;
    Value ret_387 = v_temp;
    alg_root_top = rt_base;
    return ret_387;
    alg_hold_top = rh_2267;
    Value ret_388 = alg_nil();
    alg_root_top = rt_base;
    return ret_388;
}

static Value m_cemitter_visitchain_1_chainexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "ChainExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2268 = alg_hold_top;
    Value v_outer = alg_property(v_this, "ChainGuards");
    (void)v_outer;
    alg_root(&v_outer, 1);
    alg_hold_top = rh_2268;
    (void)(alg_set_property(v_this, "ChainGuards", alg_hold(alg_list())));
    alg_hold_top = rh_2268;
    Value v_text = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Expression"))}, 1));
    (void)v_text;
    alg_root(&v_text, 1);
    alg_hold_top = rh_2268;
    {
        int32_t rt_2269 = alg_root_top;
        int32_t rh_2270 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "ChainGuards"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2270;
        {
            int32_t rh_2271 = alg_hold_top;
            for (; (alg_hold_top = rh_2271, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_2271, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_2272 = alg_root_top;
                    int32_t rh_2273 = alg_hold_top;
                    Value v_temp = alg_hold(alg_str(alg_hold(alg_subscript_get(alg_hold(alg_subscript_get(alg_property(v_this, "ChainGuards"), v_i)), alg_int(0)))));
                    (void)v_temp;
                    alg_root(&v_temp, 1);
                    alg_hold_top = rh_2273;
                    (void)((v_text = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(40), v_temp)), alg_literal(" = "))), alg_add(q_0, alg_hold(alg_str(alg_hold(alg_subscript_get(alg_hold(alg_subscript_get(alg_property(v_this, "ChainGuards"), v_i)), alg_int(1)))))))), alg_literal(", "))), alg_add(q_1, v_temp))), alg_literal(".type == VAL_NIL ? alg_nil() : "))), alg_add(q_2, v_text))), alg_char_value(41)))));
                    alg_hold_top = rh_2273;
                    alg_root_top = rt_2272;
                }
            }
        }
        alg_hold_top = rh_2270;
        alg_root_top = rt_2269;
    }
    alg_hold_top = rh_2268;
    (void)(alg_set_property(v_this, "ChainGuards", v_outer));
    alg_hold_top = rh_2268;
    Value ret_389 = v_text;
    alg_root_top = rt_base;
    return ret_389;
    alg_hold_top = rh_2268;
    Value ret_390 = alg_nil();
    alg_root_top = rt_base;
    return ret_390;
}

static Value m_cemitter_declarestype_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2274 = alg_hold_top;
    Value v_key = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1));
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_2274;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Classes"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_391 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_391;
    }
    alg_hold_top = rh_2274;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Objects"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_392 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_392;
    }
    alg_hold_top = rh_2274;
    if (alg_truthy(alg_hold(alg_greater_equal(alg_hold(f_subrangeindex(NULL, (Value[]){v_name}, 1)), alg_int(0))))) {
        Value ret_393 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_393;
    }
    alg_hold_top = rh_2274;
    {
        int32_t rt_2275 = alg_root_top;
        Value loop_394 = alg_iterable(alg_property(v_this, "EnumTypes"));
        (void)loop_394;
        alg_root(&loop_394, 1);
        for (int32_t at_394 = 0; alg_iterable_more(loop_394, at_394); at_394++) {
            alg_safe_point();
            int32_t rt_2276 = alg_root_top;
            Value v_declared = alg_iterable_at(loop_394, at_394);
            (void)v_declared;
            alg_root(&v_declared, 1);
            if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){v_declared}, 1)), alg_equal(q_0, v_key))))) {
                Value ret_395 = alg_bool(true);
                alg_root_top = rt_base;
                return ret_395;
            }
            alg_root_top = rt_2276;
        }
        alg_root_top = rt_2275;
    }
    alg_hold_top = rh_2274;
    Value ret_396 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_396;
    alg_hold_top = rh_2274;
    Value ret_397 = alg_nil();
    alg_root_top = rt_base;
    return ret_397;
}

static Value m_cemitter_resolvedkind_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2277 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "DeclaresType", (Value[]){v_name}, 1)))) {
        Value ret_398 = alg_literal("");
        alg_root_top = rt_base;
        return ret_398;
    }
    alg_hold_top = rh_2277;
    Value ret_399 = alg_hold(alg_invoke(v_this, "BuiltinTypeName", (Value[]){v_name}, 1));
    alg_root_top = rt_base;
    return ret_399;
    alg_hold_top = rh_2277;
    Value ret_400 = alg_nil();
    alg_root_top = rt_base;
    return ret_400;
}

static Value m_cemitter_builtintypename_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2278 = alg_hold_top;
    Value v_key = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1));
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_2278;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("boolean"))))) {
        Value ret_401 = alg_literal("ALG_KIND_BOOLEAN");
        alg_root_top = rt_base;
        return ret_401;
    }
    alg_hold_top = rh_2278;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("integer"))))) {
        Value ret_402 = alg_literal("ALG_KIND_INTEGER");
        alg_root_top = rt_base;
        return ret_402;
    }
    alg_hold_top = rh_2278;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("double"))))) {
        Value ret_403 = alg_literal("ALG_KIND_DOUBLE");
        alg_root_top = rt_base;
        return ret_403;
    }
    alg_hold_top = rh_2278;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("string"))))) {
        Value ret_404 = alg_literal("ALG_KIND_STRING");
        alg_root_top = rt_base;
        return ret_404;
    }
    alg_hold_top = rh_2278;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("char"))))) {
        Value ret_405 = alg_literal("ALG_KIND_CHAR");
        alg_root_top = rt_base;
        return ret_405;
    }
    alg_hold_top = rh_2278;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("pointer"))))) {
        Value ret_406 = alg_literal("ALG_KIND_POINTER");
        alg_root_top = rt_base;
        return ret_406;
    }
    alg_hold_top = rh_2278;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("list"))))) {
        Value ret_407 = alg_literal("ALG_KIND_LIST");
        alg_root_top = rt_base;
        return ret_407;
    }
    alg_hold_top = rh_2278;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("set"))))) {
        Value ret_408 = alg_literal("ALG_KIND_SET");
        alg_root_top = rt_base;
        return ret_408;
    }
    alg_hold_top = rh_2278;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("stack"))))) {
        Value ret_409 = alg_literal("ALG_KIND_STACK");
        alg_root_top = rt_base;
        return ret_409;
    }
    alg_hold_top = rh_2278;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("array"))))) {
        Value ret_410 = alg_literal("ALG_KIND_ARRAY");
        alg_root_top = rt_base;
        return ret_410;
    }
    alg_hold_top = rh_2278;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("map"))))) {
        Value ret_411 = alg_literal("ALG_KIND_MAP");
        alg_root_top = rt_base;
        return ret_411;
    }
    alg_hold_top = rh_2278;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("textfile"))))) {
        Value ret_412 = alg_literal("ALG_KIND_TEXTFILE");
        alg_root_top = rt_base;
        return ret_412;
    }
    alg_hold_top = rh_2278;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("buffer"))))) {
        Value ret_413 = alg_literal("ALG_KIND_BUFFER");
        alg_root_top = rt_base;
        return ret_413;
    }
    alg_hold_top = rh_2278;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("coroutine"))))) {
        Value ret_414 = alg_literal("ALG_KIND_COROUTINE");
        alg_root_top = rt_base;
        return ret_414;
    }
    alg_hold_top = rh_2278;
    Value ret_415 = alg_literal("");
    alg_root_top = rt_base;
    return ret_415;
    alg_hold_top = rh_2278;
    Value ret_416 = alg_nil();
    alg_root_top = rt_base;
    return ret_416;
}

static Value m_cemitter_resolvedclass_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2279 = alg_hold_top;
    Value v_key = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1));
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_2279;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Classes"), "Contains", (Value[]){v_key}, 1)))))) {
        Value ret_417 = alg_literal("");
        alg_root_top = rt_base;
        return ret_417;
    }
    alg_hold_top = rh_2279;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "VisibleClasses"), "Contains", (Value[]){v_key}, 1)))))) {
        Value ret_418 = alg_literal("");
        alg_root_top = rt_base;
        return ret_418;
    }
    alg_hold_top = rh_2279;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "BuiltinTypeName", (Value[]){v_name}, 1)), alg_literal(""))))) {
        Value ret_419 = alg_literal("");
        alg_root_top = rt_base;
        return ret_419;
    }
    alg_hold_top = rh_2279;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "ClassCounts"), "Contains", (Value[]){v_key}, 1)))))) {
        Value ret_420 = alg_literal("");
        alg_root_top = rt_base;
        return ret_420;
    }
    alg_hold_top = rh_2279;
    if (alg_truthy(alg_hold(alg_not_equal((alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "ClassCounts"), "Get", (Value[]){v_key}, 1), ALG_KIND_INTEGER, "Integer"))), alg_int(1))))) {
        Value ret_421 = alg_literal("");
        alg_root_top = rt_base;
        return ret_421;
    }
    alg_hold_top = rh_2279;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Objects"), "Contains", (Value[]){v_key}, 1)))) {
        Value ret_422 = alg_literal("");
        alg_root_top = rt_base;
        return ret_422;
    }
    alg_hold_top = rh_2279;
    if (alg_truthy(alg_hold(alg_greater_equal(alg_hold(f_subrangeindex(NULL, (Value[]){v_name}, 1)), alg_int(0))))) {
        Value ret_423 = alg_literal("");
        alg_root_top = rt_base;
        return ret_423;
    }
    alg_hold_top = rh_2279;
    {
        int32_t rt_2280 = alg_root_top;
        Value loop_424 = alg_iterable(alg_property(v_this, "EnumTypes"));
        (void)loop_424;
        alg_root(&loop_424, 1);
        for (int32_t at_424 = 0; alg_iterable_more(loop_424, at_424); at_424++) {
            alg_safe_point();
            int32_t rt_2281 = alg_root_top;
            Value v_declared = alg_iterable_at(loop_424, at_424);
            (void)v_declared;
            alg_root(&v_declared, 1);
            if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){v_declared}, 1)), alg_equal(q_0, v_key))))) {
                Value ret_425 = alg_literal("");
                alg_root_top = rt_base;
                return ret_425;
            }
            alg_root_top = rt_2281;
        }
        alg_root_top = rt_2280;
    }
    alg_hold_top = rh_2279;
    Value ret_426 = alg_hold(alg_invoke(v_this, "ClassHandle", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_invoke(alg_property(v_this, "Classes"), "Get", (Value[]){v_key}, 1)), "Name")), "Lexeme"))))}, 1));
    alg_root_top = rt_base;
    return ret_426;
    alg_hold_top = rh_2279;
    Value ret_427 = alg_nil();
    alg_root_top = rt_base;
    return ret_427;
}

static Value m_cemitter_visitisexpr_1_isexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "IsExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2282 = alg_hold_top;
    Value v_written = alg_nil();
    (void)v_written;
    alg_root(&v_written, 1);
    alg_hold_top = rh_2282;
    Value v_kind = alg_nil();
    (void)v_kind;
    alg_root(&v_kind, 1);
    alg_hold_top = rh_2282;
    Value v_handle = alg_nil();
    (void)v_handle;
    alg_root(&v_handle, 1);
    alg_hold_top = rh_2282;
    (void)((v_written = alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "TypeName")), "Lexeme"))}, 1))));
    alg_hold_top = rh_2282;
    (void)((v_kind = alg_hold(alg_invoke(v_this, "ResolvedKind", (Value[]){v_written}, 1))));
    alg_hold_top = rh_2282;
    if (alg_truthy(alg_hold(alg_not_equal(v_kind, alg_literal(""))))) {
        Value ret_428 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_is_kind("), alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)))), alg_literal(", "))), alg_add(q_0, v_kind))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_428;
    }
    alg_hold_top = rh_2282;
    (void)((v_handle = alg_hold(alg_invoke(v_this, "ResolvedClass", (Value[]){v_written}, 1))));
    alg_hold_top = rh_2282;
    if (alg_truthy(alg_hold(alg_not_equal(v_handle, alg_literal(""))))) {
        Value ret_429 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_is_class("), alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)))), alg_literal(", "))), alg_add(q_1, v_handle))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_429;
    }
    alg_hold_top = rh_2282;
    Value ret_430 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_is("), alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)))), alg_literal(", "))), alg_add(q_2, alg_hold(f_quotec(NULL, (Value[]){v_written}, 1))))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_430;
    alg_hold_top = rh_2282;
    Value ret_431 = alg_nil();
    alg_root_top = rt_base;
    return ret_431;
}

static Value m_cemitter_visitunary_1_unaryexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "UnaryExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2283 = alg_hold_top;
    Value v_operand = alg_nil();
    (void)v_operand;
    alg_root(&v_operand, 1);
    alg_hold_top = rh_2283;
    (void)((v_operand = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))));
    alg_hold_top = rh_2283;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_0, e_tokentype_tokenVminus))))) {
        Value ret_432 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_negate("), v_operand)), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_432;
    } else {
        if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_1, e_tokentype_tokenVnot))))) {
            Value ret_433 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_not("), v_operand)), alg_char_value(41)));
            alg_root_top = rt_base;
            return ret_433;
        } else {
            if (alg_truthy(alg_hold((q_2 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_2, e_tokentype_tokenVtilde))))) {
                Value ret_434 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_bit_not("), v_operand)), alg_char_value(41)));
                alg_root_top = rt_base;
                return ret_434;
            }
        }
    }
    alg_hold_top = rh_2283;
    (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("Unary '"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "Lexeme")))))), alg_char_value(39)))}, 1)));
    alg_hold_top = rh_2283;
    Value ret_435 = alg_nil();
    alg_root_top = rt_base;
    return ret_435;
}

static Value m_cemitter_visitbinary_1_binaryexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "BinaryExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2284 = alg_hold_top;
    Value v_left = alg_nil();
    (void)v_left;
    alg_root(&v_left, 1);
    alg_hold_top = rh_2284;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_2284;
    Value v_call = alg_nil();
    (void)v_call;
    alg_root(&v_call, 1);
    alg_hold_top = rh_2284;
    (void)((v_left = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1))));
    alg_hold_top = rh_2284;
    (void)((v_right = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1))));
    alg_hold_top = rh_2284;
    (void)((v_call = alg_literal("")));
    alg_hold_top = rh_2284;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_0, e_tokentype_tokenVplus))))) {
        (void)((v_call = alg_literal("alg_add")));
    } else {
        if (alg_truthy(alg_hold((q_1 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_1, e_tokentype_tokenVminus))))) {
            (void)((v_call = alg_literal("alg_subtract")));
        } else {
            if (alg_truthy(alg_hold((q_2 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_2, e_tokentype_tokenVstar))))) {
                (void)((v_call = alg_literal("alg_multiply")));
            } else {
                if (alg_truthy(alg_hold((q_3 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_3, e_tokentype_tokenVslash))))) {
                    (void)((v_call = alg_literal("alg_divide")));
                } else {
                    if (alg_truthy(alg_hold((q_4 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_4, e_tokentype_tokenVdiv))))) {
                        (void)((v_call = alg_literal("alg_div_int")));
                    } else {
                        if (alg_truthy(alg_hold((q_5 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_5, e_tokentype_tokenVmod))))) {
                            (void)((v_call = alg_literal("alg_mod")));
                        } else {
                            if (alg_truthy(alg_hold((q_6 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_6, e_tokentype_tokenVgreater))))) {
                                (void)((v_call = alg_literal("alg_greater")));
                            } else {
                                if (alg_truthy(alg_hold((q_7 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_7, e_tokentype_tokenVgreaterVequal))))) {
                                    (void)((v_call = alg_literal("alg_greater_equal")));
                                } else {
                                    if (alg_truthy(alg_hold((q_8 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_8, e_tokentype_tokenVless))))) {
                                        (void)((v_call = alg_literal("alg_less")));
                                    } else {
                                        if (alg_truthy(alg_hold((q_9 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_9, e_tokentype_tokenVlessVequal))))) {
                                            (void)((v_call = alg_literal("alg_less_equal")));
                                        } else {
                                            if (alg_truthy(alg_hold((q_10 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_10, e_tokentype_tokenVequal))))) {
                                                (void)((v_call = alg_literal("alg_equal")));
                                            } else {
                                                if (alg_truthy(alg_hold((q_11 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_11, e_tokentype_tokenVnotVequal))))) {
                                                    (void)((v_call = alg_literal("alg_not_equal")));
                                                } else {
                                                    if (alg_truthy(alg_hold((q_12 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_12, e_tokentype_tokenVin))))) {
                                                        (void)((v_call = alg_literal("alg_in")));
                                                    } else {
                                                        if (alg_truthy(alg_hold((q_13 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_13, e_tokentype_tokenVampersand))))) {
                                                            (void)((v_call = alg_literal("alg_bit_and")));
                                                        } else {
                                                            if (alg_truthy(alg_hold((q_14 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_14, e_tokentype_tokenVpipe))))) {
                                                                (void)((v_call = alg_literal("alg_bit_or")));
                                                            } else {
                                                                if (alg_truthy(alg_hold((q_15 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_15, e_tokentype_tokenVcaret))))) {
                                                                    (void)((v_call = alg_literal("alg_bit_xor")));
                                                                } else {
                                                                    if (alg_truthy(alg_hold((q_16 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_16, e_tokentype_tokenVshiftVleft))))) {
                                                                        (void)((v_call = alg_literal("alg_shift_left")));
                                                                    } else {
                                                                        if (alg_truthy(alg_hold((q_17 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_17, e_tokentype_tokenVshiftVright))))) {
                                                                            (void)((v_call = alg_literal("alg_shift_right")));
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
    alg_hold_top = rh_2284;
    if (alg_truthy(alg_hold(alg_equal(v_call, alg_literal(""))))) {
        (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("Binary '"), alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "Lexeme")))))), alg_char_value(39)))}, 1)));
    }
    alg_hold_top = rh_2284;
    Value v_order = alg_hold((q_19 = alg_hold((q_18 = alg_hold(alg_property(v_theexpr, "Left")), alg_list_keep(alg_list_keep(alg_hold(alg_list()), q_18), alg_hold(alg_property(v_theexpr, "Right"))))), alg_invoke(v_this, "InOrder", (Value[]){q_19, alg_hold(alg_list_keep(alg_list_keep(alg_hold(alg_list()), v_left), v_right))}, 2)));
    (void)v_order;
    alg_root(&v_order, 1);
    alg_hold_top = rh_2284;
    Value ret_436 = alg_hold((q_22 = alg_hold(v_order), alg_invoke(v_this, "Sequenced", (Value[]){q_22, alg_hold(alg_add(alg_hold((q_21 = alg_hold(alg_add(alg_hold((q_20 = alg_hold(alg_add(v_call, alg_char_value(40))), alg_add(q_20, alg_hold(alg_str(alg_hold(alg_subscript_get(v_order, alg_int(1)))))))), alg_literal(", "))), alg_add(q_21, alg_hold(alg_str(alg_hold(alg_subscript_get(v_order, alg_int(2)))))))), alg_char_value(41)))}, 2)));
    alg_root_top = rt_base;
    return ret_436;
    alg_hold_top = rh_2284;
    Value ret_437 = alg_nil();
    alg_root_top = rt_base;
    return ret_437;
}

static Value m_cemitter_builtincounts_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2285 = alg_hold_top;
    Value v_counts = alg_nil();
    (void)v_counts;
    alg_root(&v_counts, 1);
    alg_hold_top = rh_2285;
    (void)((v_counts = alg_hold(alg_list())));
    alg_hold_top = rh_2285;
    {
        int32_t rt_2286 = alg_root_top;
        int32_t rh_2287 = alg_hold_top;
        Value v_k = alg_int(0);
        (void)v_k;
        alg_root(&v_k, 1);
        alg_hold_top = rh_2287;
        {
            int32_t rh_2288 = alg_hold_top;
            for (; (alg_hold_top = rh_2288, alg_truthy(alg_hold(alg_less_equal(v_k, alg_int(3))))); (alg_hold_top = rh_2288, (v_k = alg_hold(alg_add(v_k, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_2289 = alg_root_top;
                    int32_t rh_2290 = alg_hold_top;
                    Value v_probe = alg_hold(alg_list());
                    (void)v_probe;
                    alg_root(&v_probe, 1);
                    alg_hold_top = rh_2290;
                    {
                        int32_t rt_2291 = alg_root_top;
                        int32_t rh_2292 = alg_hold_top;
                        Value v_i = alg_int(0);
                        (void)v_i;
                        alg_root(&v_i, 1);
                        alg_hold_top = rh_2292;
                        {
                            int32_t rh_2293 = alg_hold_top;
                            for (; (alg_hold_top = rh_2293, alg_truthy(alg_hold(alg_less(v_i, v_k)))); (alg_hold_top = rh_2293, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                                alg_safe_point();
                                (void)(alg_hold(alg_invoke(v_probe, "Add", (Value[]){alg_char_value(48)}, 1)));
                            }
                        }
                        alg_hold_top = rh_2292;
                        alg_root_top = rt_2291;
                    }
                    alg_hold_top = rh_2290;
                    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "Builtin", (Value[]){v_name, v_k}, 2)), alg_literal(""))))) {
                        (void)(alg_hold(alg_invoke(v_counts, "Add", (Value[]){v_k}, 1)));
                    } else {
                        if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_invoke(v_this, "ConstructorFor", (Value[]){v_name, v_probe, alg_char_value(48)}, 3)), alg_literal(""))))) {
                            (void)(alg_hold(alg_invoke(v_counts, "Add", (Value[]){v_k}, 1)));
                        }
                    }
                    alg_hold_top = rh_2290;
                    alg_root_top = rt_2289;
                }
            }
        }
        alg_hold_top = rh_2287;
        alg_root_top = rt_2286;
    }
    alg_hold_top = rh_2285;
    Value ret_438 = v_counts;
    alg_root_top = rt_base;
    return ret_438;
    alg_hold_top = rh_2285;
    Value ret_439 = alg_nil();
    alg_root_top = rt_base;
    return ret_439;
}

static Value m_cemitter_countsmessage_2_list_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_counts = alg_widen(args[0], "List");
    (void)v_counts;
    alg_root(&v_counts, 1);
    Value v_got = alg_widen(args[1], "Integer");
    (void)v_got;
    alg_root(&v_got, 1);
    int32_t rh_2294 = alg_hold_top;
    Value v_expected = alg_nil();
    (void)v_expected;
    alg_root(&v_expected, 1);
    alg_hold_top = rh_2294;
    (void)((v_expected = alg_literal("")));
    alg_hold_top = rh_2294;
    {
        int32_t rt_2295 = alg_root_top;
        int32_t rh_2296 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2296;
        {
            int32_t rh_2297 = alg_hold_top;
            for (; (alg_hold_top = rh_2297, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_counts, "Length"))))))); (alg_hold_top = rh_2297, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_2298 = alg_hold_top;
                    if (alg_truthy(alg_hold(alg_greater(v_i, alg_int(0))))) {
                        {
                            int32_t rh_2299 = alg_hold_top;
                            if (alg_truthy(alg_hold((q_1 = alg_hold(v_i), alg_equal(q_1, alg_hold(alg_subtract(alg_hold(alg_property(v_counts, "Length")), alg_int(1)))))))) {
                                (void)((v_expected = alg_hold(alg_add(v_expected, alg_literal(" or ")))));
                            } else {
                                (void)((v_expected = alg_hold(alg_add(v_expected, alg_literal(", ")))));
                            }
                            alg_hold_top = rh_2299;
                        }
                    }
                    alg_hold_top = rh_2298;
                    (void)((v_expected = alg_hold((q_2 = alg_hold(v_expected), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_subscript_get(v_counts, v_i)))))))));
                    alg_hold_top = rh_2298;
                }
            }
        }
        alg_hold_top = rh_2296;
        alg_root_top = rt_2295;
    }
    alg_hold_top = rh_2294;
    Value ret_440 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expected "), v_expected)), alg_literal(" arguments but got "))), alg_add(q_3, alg_hold(alg_str(v_got))))), alg_char_value(46)));
    alg_root_top = rt_base;
    return ret_440;
    alg_hold_top = rh_2294;
    Value ret_441 = alg_nil();
    alg_root_top = rt_base;
    return ret_441;
}

static Value m_cemitter_countsphrase_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_counts = alg_widen(args[0], "List");
    (void)v_counts;
    alg_root(&v_counts, 1);
    int32_t rh_2300 = alg_hold_top;
    Value v_expected = alg_nil();
    (void)v_expected;
    alg_root(&v_expected, 1);
    alg_hold_top = rh_2300;
    (void)((v_expected = alg_literal("")));
    alg_hold_top = rh_2300;
    {
        int32_t rt_2301 = alg_root_top;
        int32_t rh_2302 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2302;
        {
            int32_t rh_2303 = alg_hold_top;
            for (; (alg_hold_top = rh_2303, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_counts, "Length"))))))); (alg_hold_top = rh_2303, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_2304 = alg_hold_top;
                    if (alg_truthy(alg_hold(alg_greater(v_i, alg_int(0))))) {
                        {
                            int32_t rh_2305 = alg_hold_top;
                            if (alg_truthy(alg_hold((q_1 = alg_hold(v_i), alg_equal(q_1, alg_hold(alg_subtract(alg_hold(alg_property(v_counts, "Length")), alg_int(1)))))))) {
                                (void)((v_expected = alg_hold(alg_add(v_expected, alg_literal(" or ")))));
                            } else {
                                (void)((v_expected = alg_hold(alg_add(v_expected, alg_literal(", ")))));
                            }
                            alg_hold_top = rh_2305;
                        }
                    }
                    alg_hold_top = rh_2304;
                    (void)((v_expected = alg_hold((q_2 = alg_hold(v_expected), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_subscript_get(v_counts, v_i)))))))));
                    alg_hold_top = rh_2304;
                }
            }
        }
        alg_hold_top = rh_2302;
        alg_root_top = rt_2301;
    }
    alg_hold_top = rh_2300;
    Value ret_442 = v_expected;
    alg_root_top = rt_base;
    return ret_442;
    alg_hold_top = rh_2300;
    Value ret_443 = alg_nil();
    alg_root_top = rt_base;
    return ret_443;
}

static Value m_cemitter_renamesof_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_unit = alg_widen(args[0], "String");
    (void)v_unit;
    alg_root(&v_unit, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2306 = alg_hold_top;
    Value v_only = alg_nil();
    (void)v_only;
    alg_root(&v_only, 1);
    alg_hold_top = rh_2306;
    (void)((v_only = alg_hold(alg_map())));
    alg_hold_top = rh_2306;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Renamed"), "Contains", (Value[]){v_name}, 1)))) {
        (void)(alg_hold(alg_invoke(v_only, "Put", (Value[]){v_name, v_unit}, 2)));
    }
    alg_hold_top = rh_2306;
    Value ret_444 = v_only;
    alg_root_top = rt_base;
    return ret_444;
    alg_hold_top = rh_2306;
    Value ret_445 = alg_nil();
    alg_root_top = rt_base;
    return ret_445;
}

static Value m_cemitter_markambiguousimport_3_string_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_first = alg_widen(args[1], "String");
    (void)v_first;
    alg_root(&v_first, 1);
    Value v_second = alg_widen(args[2], "String");
    (void)v_second;
    alg_root(&v_second, 1);
    int32_t rh_2307 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "AmbiguousImports"), "Contains", (Value[]){v_name}, 1)))))) {
        {
            int32_t rh_2308 = alg_hold_top;
            (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "AmbiguousImports")), q_2 = alg_hold(v_name), alg_invoke(q_1, "Put", (Value[]){q_2, alg_hold((q_0 = alg_hold(alg_add(v_first, alg_literal(" or "))), alg_add(q_0, v_second)))}, 2))));
            alg_hold_top = rh_2308;
            Value ret_446 = alg_nil();
            alg_root_top = rt_base;
            return ret_446;
            alg_hold_top = rh_2308;
        }
    }
    alg_hold_top = rh_2307;
    (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "AmbiguousImports")), q_5 = alg_hold(v_name), alg_invoke(q_4, "Put", (Value[]){q_5, alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "AmbiguousImports"), "Get", (Value[]){v_name}, 1)))), alg_literal(" or "))), alg_add(q_3, v_second)))}, 2))));
    alg_hold_top = rh_2307;
    Value ret_447 = alg_nil();
    alg_root_top = rt_base;
    return ret_447;
}

static Value m_cemitter_markambiguousmember_3_string_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_member = alg_widen(args[0], "String");
    (void)v_member;
    alg_root(&v_member, 1);
    Value v_first = alg_widen(args[1], "String");
    (void)v_first;
    alg_root(&v_first, 1);
    Value v_second = alg_widen(args[2], "String");
    (void)v_second;
    alg_root(&v_second, 1);
    int32_t rh_2309 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "AmbiguousMembers"), "Contains", (Value[]){v_member}, 1)))))) {
        {
            int32_t rh_2310 = alg_hold_top;
            (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "AmbiguousMembers")), q_2 = alg_hold(v_member), alg_invoke(q_1, "Put", (Value[]){q_2, alg_hold((q_0 = alg_hold(alg_add(v_first, alg_literal(" or "))), alg_add(q_0, v_second)))}, 2))));
            alg_hold_top = rh_2310;
            Value ret_448 = alg_nil();
            alg_root_top = rt_base;
            return ret_448;
            alg_hold_top = rh_2310;
        }
    }
    alg_hold_top = rh_2309;
    (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "AmbiguousMembers")), q_5 = alg_hold(v_member), alg_invoke(q_4, "Put", (Value[]){q_5, alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "AmbiguousMembers"), "Get", (Value[]){v_member}, 1)))), alg_literal(" or "))), alg_add(q_3, v_second)))}, 2))));
    alg_hold_top = rh_2309;
    Value ret_449 = alg_nil();
    alg_root_top = rt_base;
    return ret_449;
}

static Value m_cemitter_ambiguousmessage_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_written = alg_widen(args[0], "String");
    (void)v_written;
    alg_root(&v_written, 1);
    Value v_owners = alg_widen(args[1], "String");
    (void)v_owners;
    alg_root(&v_owners, 1);
    int32_t rh_2311 = alg_hold_top;
    Value ret_450 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_written)), alg_literal("' is ambiguous: "))), alg_add(q_0, v_owners))), alg_char_value(46)));
    alg_root_top = rt_base;
    return ret_450;
    alg_hold_top = rh_2311;
    Value ret_451 = alg_nil();
    alg_root_top = rt_base;
    return ret_451;
}

static Value m_cemitter_isassertion_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2312 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_2312;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))));
    alg_hold_top = rh_2312;
    Value ret_452 = alg_hold((or_slots[96] = alg_hold((or_slots[95] = alg_hold(alg_equal(v_folded, alg_literal("asserttrue"))), alg_truthy(or_slots[95]) ? or_slots[95] : alg_hold(alg_equal(v_folded, alg_literal("assertequal"))))), alg_truthy(or_slots[96]) ? or_slots[96] : alg_hold(alg_equal(v_folded, alg_literal("fail")))));
    alg_root_top = rt_base;
    return ret_452;
    alg_hold_top = rh_2312;
    Value ret_453 = alg_nil();
    alg_root_top = rt_base;
    return ret_453;
}

static Value m_cemitter_builtinhandle_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2313 = alg_hold_top;
    Value v_counts = alg_nil();
    (void)v_counts;
    alg_root(&v_counts, 1);
    alg_hold_top = rh_2313;
    Value v_symbol = alg_nil();
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    alg_hold_top = rh_2313;
    (void)((v_counts = alg_hold(alg_invoke(v_this, "BuiltinCounts", (Value[]){v_name}, 1))));
    alg_hold_top = rh_2313;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_counts, "Length")), alg_int(0))))) {
        Value ret_454 = alg_literal("");
        alg_root_top = rt_base;
        return ret_454;
    }
    alg_hold_top = rh_2313;
    (void)((v_symbol = alg_hold(alg_invoke(v_this, "Mangle", (Value[]){alg_literal("bq_"), v_name}, 2))));
    alg_hold_top = rh_2313;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "BuiltinThunks"), "Contains", (Value[]){v_symbol}, 1)))))) {
        {
            int32_t rh_2314 = alg_hold_top;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "BuiltinThunks"), "Add", (Value[]){v_symbol}, 1)));
            alg_hold_top = rh_2314;
            (void)(alg_hold(alg_invoke(v_this, "EmitBuiltinThunk", (Value[]){v_symbol, v_name, v_counts}, 3)));
            alg_hold_top = rh_2314;
        }
    }
    alg_hold_top = rh_2313;
    Value ret_455 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_builtin("), alg_hold(f_quotec(NULL, (Value[]){v_name}, 1)))), alg_literal(", "))), alg_add(q_0, v_symbol))), alg_literal(", ALG_ANY_ARITY, NULL)")));
    alg_root_top = rt_base;
    return ret_455;
    alg_hold_top = rh_2313;
    Value ret_456 = alg_nil();
    alg_root_top = rt_base;
    return ret_456;
}

static Value m_cemitter_emitbuiltinthunk_3_string_string_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_symbol = alg_widen(args[0], "String");
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_counts = alg_widen(args[2], "List");
    (void)v_counts;
    alg_root(&v_counts, 1);
    int32_t rh_2315 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_2315;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))));
    alg_hold_top = rh_2315;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_0, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("static Value "), v_symbol)), alg_literal("(Value *cells, Value *args, int32_t count) {"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2315;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_1, "Append", (Value[]){alg_hold(alg_add(alg_literal("    (void)cells;"), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2315;
    if (alg_truthy(alg_hold((or_slots[98] = alg_hold((or_slots[97] = alg_hold(alg_equal(v_folded, alg_literal("write"))), alg_truthy(or_slots[97]) ? or_slots[97] : alg_hold(alg_equal(v_folded, alg_literal("writeln"))))), alg_truthy(or_slots[98]) ? or_slots[98] : alg_hold(alg_equal(v_folded, alg_literal("errorln"))))))) {
        {
            int32_t rh_2316 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(v_folded, alg_literal("writeln"))))) {
                (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_2, "Append", (Value[]){alg_hold(alg_add(alg_literal("    if (count == 0) { alg_writeln_blank(); return alg_nil(); }"), alg_char_value(10)))}, 1))));
            } else {
                if (alg_truthy(alg_hold(alg_equal(v_folded, alg_literal("errorln"))))) {
                    (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_3, "Append", (Value[]){alg_hold(alg_add(alg_literal("    if (count == 0) { alg_stderr_line(alg_literal(\"\")); return alg_nil(); }"), alg_char_value(10)))}, 1))));
                } else {
                    (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_4, "Append", (Value[]){alg_hold(alg_add(alg_literal("    if (count == 0) return alg_nil();"), alg_char_value(10)))}, 1))));
                }
            }
            alg_hold_top = rh_2316;
            (void)(alg_hold((q_5 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_5, "Append", (Value[]){alg_hold(alg_add(alg_literal("    Value joined = alg_str(args[0]);"), alg_char_value(10)))}, 1))));
            alg_hold_top = rh_2316;
            (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_6, "Append", (Value[]){alg_hold(alg_add(alg_literal("    for (int32_t i = 1; i < count; i++)"), alg_char_value(10)))}, 1))));
            alg_hold_top = rh_2316;
            (void)(alg_hold((q_7 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_7, "Append", (Value[]){alg_hold(alg_add(alg_literal("        joined = alg_add(joined, alg_str(args[i]));"), alg_char_value(10)))}, 1))));
            alg_hold_top = rh_2316;
            (void)(alg_hold((q_8 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_8, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("    "), alg_hold(alg_invoke(v_this, "Builtin", (Value[]){v_name, alg_int(1)}, 2)))), alg_literal("(joined);"))), alg_char_value(10)))}, 1))));
            alg_hold_top = rh_2316;
            (void)(alg_hold((q_9 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_9, "Append", (Value[]){alg_hold(alg_add(alg_literal("    return alg_nil();"), alg_char_value(10)))}, 1))));
            alg_hold_top = rh_2316;
            (void)(alg_hold((q_10 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_10, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_char_value(125), alg_char_value(10))), alg_char_value(10)))}, 1))));
            alg_hold_top = rh_2316;
            Value ret_457 = alg_nil();
            alg_root_top = rt_base;
            return ret_457;
            alg_hold_top = rh_2316;
        }
    }
    alg_hold_top = rh_2315;
    {
        int32_t rt_2317 = alg_root_top;
        int32_t rh_2318 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2318;
        {
            int32_t rh_2319 = alg_hold_top;
            for (; (alg_hold_top = rh_2319, alg_truthy(alg_hold((q_11 = alg_hold(v_i), alg_less(q_11, alg_hold(alg_property(v_counts, "Length"))))))); (alg_hold_top = rh_2319, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_2320 = alg_root_top;
                    int32_t rh_2321 = alg_hold_top;
                    Value v_count = alg_hold(alg_cast_kind(alg_subscript_get(v_counts, v_i), ALG_KIND_INTEGER, "Integer"));
                    (void)v_count;
                    alg_root(&v_count, 1);
                    alg_hold_top = rh_2321;
                    Value v_passed = alg_literal("");
                    (void)v_passed;
                    alg_root(&v_passed, 1);
                    alg_hold_top = rh_2321;
                    {
                        int32_t rt_2322 = alg_root_top;
                        int32_t rh_2323 = alg_hold_top;
                        Value v_a = alg_int(0);
                        (void)v_a;
                        alg_root(&v_a, 1);
                        alg_hold_top = rh_2323;
                        {
                            int32_t rh_2324 = alg_hold_top;
                            for (; (alg_hold_top = rh_2324, alg_truthy(alg_hold(alg_less(v_a, v_count)))); (alg_hold_top = rh_2324, (v_a = alg_hold(alg_add(v_a, alg_int(1)))))) {
                                alg_safe_point();
                                {
                                    int32_t rh_2325 = alg_hold_top;
                                    if (alg_truthy(alg_hold(alg_greater(v_a, alg_int(0))))) {
                                        (void)((v_passed = alg_hold(alg_add(v_passed, alg_literal(", ")))));
                                    }
                                    alg_hold_top = rh_2325;
                                    (void)((v_passed = alg_hold(alg_add(alg_hold((q_12 = alg_hold(alg_add(v_passed, alg_literal("args["))), alg_add(q_12, alg_hold(alg_str(v_a))))), alg_char_value(93)))));
                                    alg_hold_top = rh_2325;
                                }
                            }
                        }
                        alg_hold_top = rh_2323;
                        alg_root_top = rt_2322;
                    }
                    alg_hold_top = rh_2321;
                    if (alg_truthy(alg_hold(alg_invoke(v_this, "VoidBuiltin", (Value[]){v_name}, 1)))) {
                        (void)(alg_hold((q_15 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_15, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_14 = alg_hold(alg_add(alg_hold((q_13 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    if (count == "), alg_hold(alg_str(v_count)))), alg_literal(") { "))), alg_add(q_13, alg_hold(alg_invoke(v_this, "Builtin", (Value[]){v_name, v_count}, 2))))), alg_char_value(40))), alg_add(q_14, v_passed))), alg_literal("); return alg_nil(); }"))), alg_char_value(10)))}, 1))));
                    } else {
                        (void)(alg_hold((q_18 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_18, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_17 = alg_hold(alg_add(alg_hold((q_16 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    if (count == "), alg_hold(alg_str(v_count)))), alg_literal(") return "))), alg_add(q_16, alg_hold(alg_invoke(v_this, "Builtin", (Value[]){v_name, v_count}, 2))))), alg_char_value(40))), alg_add(q_17, v_passed))), alg_literal(");"))), alg_char_value(10)))}, 1))));
                    }
                    alg_hold_top = rh_2321;
                    alg_root_top = rt_2320;
                }
            }
        }
        alg_hold_top = rh_2318;
        alg_root_top = rt_2317;
    }
    alg_hold_top = rh_2315;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_counts, "Length")), alg_int(1))))) {
        (void)(alg_hold((q_19 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_19, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("    alg_arity(count, "), alg_hold(alg_str(alg_hold(alg_subscript_get(v_counts, alg_int(0))))))), alg_literal(");"))), alg_char_value(10)))}, 1))));
    } else {
        (void)(alg_hold((q_20 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_20, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("    alg_arity_counts(count, "), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_invoke(v_this, "CountsPhrase", (Value[]){v_counts}, 1))}, 1)))), alg_literal(");"))), alg_char_value(10)))}, 1))));
    }
    alg_hold_top = rh_2315;
    (void)(alg_hold((q_21 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_21, "Append", (Value[]){alg_hold(alg_add(alg_literal("    return alg_nil();"), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2315;
    (void)(alg_hold((q_22 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_22, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_char_value(125), alg_char_value(10))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2315;
    Value ret_458 = alg_nil();
    alg_root_top = rt_base;
    return ret_458;
}

static Value m_cemitter_voidbuiltin_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2326 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_2326;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))));
    alg_hold_top = rh_2326;
    Value ret_459 = alg_hold((or_slots[101] = alg_hold((or_slots[100] = alg_hold((or_slots[99] = alg_hold(alg_equal(v_folded, alg_literal("write"))), alg_truthy(or_slots[99]) ? or_slots[99] : alg_hold(alg_equal(v_folded, alg_literal("writeln"))))), alg_truthy(or_slots[100]) ? or_slots[100] : alg_hold(alg_equal(v_folded, alg_literal("errorln"))))), alg_truthy(or_slots[101]) ? or_slots[101] : alg_hold(alg_equal(v_folded, alg_literal("halt")))));
    alg_root_top = rt_base;
    return ret_459;
    alg_hold_top = rh_2326;
    Value ret_460 = alg_nil();
    alg_root_top = rt_base;
    return ret_460;
}

static Value m_cemitter_builtin_2_string_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_count = alg_widen(args[1], "Integer");
    (void)v_count;
    alg_root(&v_count, 1);
    int32_t rh_2327 = alg_hold_top;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_2327;
    (void)((v_key = alg_hold((q_0 = alg_hold(alg_add(alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1)), alg_char_value(47))), alg_add(q_0, alg_hold(alg_str(v_count)))))));
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("errorln/1"))))) {
        Value ret_461 = alg_literal("alg_stderr_line");
        alg_root_top = rt_base;
        return ret_461;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("writeln/1"))))) {
        Value ret_462 = alg_literal("alg_writeln");
        alg_root_top = rt_base;
        return ret_462;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("writeln/0"))))) {
        Value ret_463 = alg_literal("alg_writeln_blank");
        alg_root_top = rt_base;
        return ret_463;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("write/1"))))) {
        Value ret_464 = alg_literal("alg_write");
        alg_root_top = rt_base;
        return ret_464;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("str/1"))))) {
        Value ret_465 = alg_literal("alg_str");
        alg_root_top = rt_base;
        return ret_465;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("str/2"))))) {
        Value ret_466 = alg_literal("alg_str_fixed");
        alg_root_top = rt_base;
        return ret_466;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("str/3"))))) {
        Value ret_467 = alg_literal("alg_str_padded");
        alg_root_top = rt_base;
        return ret_467;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("fields/1"))))) {
        Value ret_468 = alg_literal("alg_fields");
        alg_root_top = rt_base;
        return ret_468;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("typeof/1"))))) {
        Value ret_469 = alg_literal("alg_type_of");
        alg_root_top = rt_base;
        return ret_469;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("member/2"))))) {
        Value ret_470 = alg_literal("alg_member");
        alg_root_top = rt_base;
        return ret_470;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("invoke/3"))))) {
        Value ret_471 = alg_literal("alg_invoke_by_name");
        alg_root_top = rt_base;
        return ret_471;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("new/2"))))) {
        Value ret_472 = alg_literal("alg_construct");
        alg_root_top = rt_base;
        return ret_472;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("setmember/3"))))) {
        Value ret_473 = alg_literal("alg_set_member");
        alg_root_top = rt_base;
        return ret_473;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("length/1"))))) {
        Value ret_474 = alg_literal("alg_text_length");
        alg_root_top = rt_base;
        return ret_474;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("copy/3"))))) {
        Value ret_475 = alg_literal("alg_copy");
        alg_root_top = rt_base;
        return ret_475;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("pos/2"))))) {
        Value ret_476 = alg_literal("alg_pos");
        alg_root_top = rt_base;
        return ret_476;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("pos/3"))))) {
        Value ret_477 = alg_literal("alg_pos_from");
        alg_root_top = rt_base;
        return ret_477;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("toupper/1"))))) {
        Value ret_478 = alg_literal("alg_to_upper");
        alg_root_top = rt_base;
        return ret_478;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("tolower/1"))))) {
        Value ret_479 = alg_literal("alg_to_lower");
        alg_root_top = rt_base;
        return ret_479;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("char/1"))))) {
        Value ret_480 = alg_literal("alg_char");
        alg_root_top = rt_base;
        return ret_480;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("ord/1"))))) {
        Value ret_481 = alg_literal("alg_ord");
        alg_root_top = rt_base;
        return ret_481;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("val/1"))))) {
        Value ret_482 = alg_literal("alg_val");
        alg_root_top = rt_base;
        return ret_482;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("succ/1"))))) {
        Value ret_483 = alg_literal("alg_succ");
        alg_root_top = rt_base;
        return ret_483;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("pred/1"))))) {
        Value ret_484 = alg_literal("alg_pred");
        alg_root_top = rt_base;
        return ret_484;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("foreign/5"))))) {
        Value ret_485 = alg_literal("alg_foreign_call");
        alg_root_top = rt_base;
        return ret_485;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("clock/0"))))) {
        Value ret_486 = alg_literal("alg_clock");
        alg_root_top = rt_base;
        return ret_486;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("collect/0"))))) {
        Value ret_487 = alg_literal("alg_collected");
        alg_root_top = rt_base;
        return ret_487;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("handoff/1"))))) {
        Value ret_488 = alg_literal("alg_handoff");
        alg_root_top = rt_base;
        return ret_488;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("halt/1"))))) {
        Value ret_489 = alg_literal("alg_halt");
        alg_root_top = rt_base;
        return ret_489;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("coroutine/1"))))) {
        Value ret_490 = alg_literal("alg_coroutine");
        alg_root_top = rt_base;
        return ret_490;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("yield/0"))))) {
        Value ret_491 = alg_literal("alg_yielded");
        alg_root_top = rt_base;
        return ret_491;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("yield/1"))))) {
        Value ret_492 = alg_literal("alg_yield");
        alg_root_top = rt_base;
        return ret_492;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_property(v_this, "EmitTests"))) {
        {
            int32_t rh_2328 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("asserttrue/1"))))) {
                Value ret_493 = alg_literal("alg_assert_true");
                alg_root_top = rt_base;
                return ret_493;
            }
            alg_hold_top = rh_2328;
            if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("assertequal/2"))))) {
                Value ret_494 = alg_literal("alg_assert_equal");
                alg_root_top = rt_base;
                return ret_494;
            }
            alg_hold_top = rh_2328;
            if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("fail/1"))))) {
                Value ret_495 = alg_literal("alg_assert_fail");
                alg_root_top = rt_base;
                return ret_495;
            }
            alg_hold_top = rh_2328;
        }
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("fileexists/1"))))) {
        Value ret_496 = alg_literal("alg_file_exists");
        alg_root_top = rt_base;
        return ret_496;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("mkdir/1"))))) {
        Value ret_497 = alg_literal("alg_mkdir");
        alg_root_top = rt_base;
        return ret_497;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("rmdir/1"))))) {
        Value ret_498 = alg_literal("alg_rmdir");
        alg_root_top = rt_base;
        return ret_498;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("chdir/1"))))) {
        Value ret_499 = alg_literal("alg_chdir");
        alg_root_top = rt_base;
        return ret_499;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("getdir/0"))))) {
        Value ret_500 = alg_literal("alg_getdir");
        alg_root_top = rt_base;
        return ret_500;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("entries/1"))))) {
        Value ret_501 = alg_literal("alg_entries");
        alg_root_top = rt_base;
        return ret_501;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("paramcount/0"))))) {
        Value ret_502 = alg_literal("alg_param_count");
        alg_root_top = rt_base;
        return ret_502;
    }
    alg_hold_top = rh_2327;
    if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("paramstr/1"))))) {
        Value ret_503 = alg_literal("alg_param_str");
        alg_root_top = rt_base;
        return ret_503;
    }
    alg_hold_top = rh_2327;
    Value ret_504 = alg_literal("");
    alg_root_top = rt_base;
    return ret_504;
    alg_hold_top = rh_2327;
    Value ret_505 = alg_nil();
    alg_root_top = rt_base;
    return ret_505;
}

static Value m_cemitter_joiningbuiltin_2_string_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_arguments = alg_widen(args[1], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_2329 = alg_hold_top;
    Value v_one = alg_nil();
    (void)v_one;
    alg_root(&v_one, 1);
    alg_hold_top = rh_2329;
    (void)((v_one = alg_hold(alg_invoke(v_this, "Builtin", (Value[]){v_name, alg_int(1)}, 2))));
    alg_hold_top = rh_2329;
    if (alg_truthy(alg_hold((or_slots[103] = alg_hold((or_slots[102] = alg_hold(alg_not_equal(v_one, alg_literal("alg_writeln"))), !alg_truthy(or_slots[102]) ? or_slots[102] : alg_hold(alg_not_equal(v_one, alg_literal("alg_write"))))), !alg_truthy(or_slots[103]) ? or_slots[103] : alg_hold(alg_not_equal(v_one, alg_literal("alg_stderr_line"))))))) {
        Value ret_506 = alg_literal("");
        alg_root_top = rt_base;
        return ret_506;
    }
    alg_hold_top = rh_2329;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(v_arguments, "Length")), alg_int(1))))) {
        Value ret_507 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(v_one, alg_char_value(40))), alg_add(q_0, alg_hold(alg_invoke(v_this, "RunTogether", (Value[]){v_arguments}, 1))))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_507;
    }
    alg_hold_top = rh_2329;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(0))))) {
        {
            int32_t rh_2330 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(v_one, alg_literal("alg_writeln"))))) {
                Value ret_508 = alg_literal("alg_writeln_blank()");
                alg_root_top = rt_base;
                return ret_508;
            }
            alg_hold_top = rh_2330;
            Value ret_509 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(v_one, alg_literal("(alg_literal("))), alg_add(q_1, alg_hold(f_quotec(NULL, (Value[]){alg_literal("")}, 1))))), alg_literal("))")));
            alg_root_top = rt_base;
            return ret_509;
            alg_hold_top = rh_2330;
        }
    }
    alg_hold_top = rh_2329;
    Value ret_510 = alg_literal("");
    alg_root_top = rt_base;
    return ret_510;
    alg_hold_top = rh_2329;
    Value ret_511 = alg_nil();
    alg_root_top = rt_base;
    return ret_511;
}

static Value m_cemitter_runtogether_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_arguments = alg_widen(args[0], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_2331 = alg_hold_top;
    Value v_result = alg_nil();
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_2331;
    (void)((v_result = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_str("), alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, alg_int(0))))))), alg_char_value(41)))));
    alg_hold_top = rh_2331;
    {
        int32_t rt_2332 = alg_root_top;
        int32_t rh_2333 = alg_hold_top;
        Value v_i = alg_int(1);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2333;
        {
            int32_t rh_2334 = alg_hold_top;
            for (; (alg_hold_top = rh_2334, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_arguments, "Length"))))))); (alg_hold_top = rh_2334, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                (void)((v_result = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_add("), v_result)), alg_literal(", alg_str("))), alg_add(q_1, alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, v_i))))))), alg_literal("))")))));
            }
        }
        alg_hold_top = rh_2333;
        alg_root_top = rt_2332;
    }
    alg_hold_top = rh_2331;
    Value ret_512 = v_result;
    alg_root_top = rt_base;
    return ret_512;
    alg_hold_top = rh_2331;
    Value ret_513 = alg_nil();
    alg_root_top = rt_base;
    return ret_513;
}

static Value m_cemitter_namearray_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_names = alg_widen(args[0], "List");
    (void)v_names;
    alg_root(&v_names, 1);
    int32_t rh_2335 = alg_hold_top;
    Value v_joined = alg_literal("");
    (void)v_joined;
    alg_root(&v_joined, 1);
    alg_hold_top = rh_2335;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_names, "Length")), alg_int(0))))) {
        Value ret_514 = alg_literal("NULL");
        alg_root_top = rt_base;
        return ret_514;
    }
    alg_hold_top = rh_2335;
    {
        int32_t rt_2336 = alg_root_top;
        int32_t rh_2337 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2337;
        {
            int32_t rh_2338 = alg_hold_top;
            for (; (alg_hold_top = rh_2338, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_names, "Length"))))))); (alg_hold_top = rh_2338, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_2339 = alg_hold_top;
                    if (alg_truthy(alg_hold(alg_greater(v_i, alg_int(0))))) {
                        (void)((v_joined = alg_hold(alg_add(v_joined, alg_literal(", ")))));
                    }
                    alg_hold_top = rh_2339;
                    (void)((v_joined = alg_hold((q_1 = alg_hold(v_joined), alg_add(q_1, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_names, v_i))))}, 1)))))));
                    alg_hold_top = rh_2339;
                }
            }
        }
        alg_hold_top = rh_2337;
        alg_root_top = rt_2336;
    }
    alg_hold_top = rh_2335;
    Value ret_515 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(const char*[]){"), v_joined)), alg_char_value(125)));
    alg_root_top = rt_base;
    return ret_515;
    alg_hold_top = rh_2335;
    Value ret_516 = alg_nil();
    alg_root_top = rt_base;
    return ret_516;
}

static Value m_cemitter_calling_3_string_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_callee = alg_widen(args[0], "String");
    (void)v_callee;
    alg_root(&v_callee, 1);
    Value v_emitted = alg_widen(args[1], "List");
    (void)v_emitted;
    alg_root(&v_emitted, 1);
    Value v_names = alg_widen(args[2], "List");
    (void)v_names;
    alg_root(&v_names, 1);
    int32_t rh_2340 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(f_anynamed(NULL, (Value[]){v_names}, 1)))))) {
        Value ret_517 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_call("), v_callee)), alg_literal(", "))), alg_add(q_0, alg_hold(alg_invoke(v_this, "ArgumentArray", (Value[]){v_emitted}, 1))))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_517;
    }
    alg_hold_top = rh_2340;
    Value ret_518 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_call_named("), v_callee)), alg_literal(", "))), alg_add(q_1, alg_hold(alg_invoke(v_this, "ArgumentArray", (Value[]){v_emitted}, 1))))), alg_literal(", "))), alg_add(q_2, alg_hold(alg_invoke(v_this, "NameArray", (Value[]){v_names}, 1))))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_518;
    alg_hold_top = rh_2340;
    Value ret_519 = alg_nil();
    alg_root_top = rt_base;
    return ret_519;
}

static Value m_cemitter_constructing_3_string_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_handle = alg_widen(args[0], "String");
    (void)v_handle;
    alg_root(&v_handle, 1);
    Value v_emitted = alg_widen(args[1], "List");
    (void)v_emitted;
    alg_root(&v_emitted, 1);
    Value v_names = alg_widen(args[2], "List");
    (void)v_names;
    alg_root(&v_names, 1);
    int32_t rh_2341 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(f_anynamed(NULL, (Value[]){v_names}, 1)))))) {
        Value ret_520 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_new("), v_handle)), alg_literal(", "))), alg_add(q_0, alg_hold(alg_invoke(v_this, "ArgumentArray", (Value[]){v_emitted}, 1))))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_520;
    }
    alg_hold_top = rh_2341;
    Value ret_521 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_new_named("), v_handle)), alg_literal(", "))), alg_add(q_1, alg_hold(alg_invoke(v_this, "ArgumentArray", (Value[]){v_emitted}, 1))))), alg_literal(", "))), alg_add(q_2, alg_hold(alg_invoke(v_this, "NameArray", (Value[]){v_names}, 1))))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_521;
    alg_hold_top = rh_2341;
    Value ret_522 = alg_nil();
    alg_root_top = rt_base;
    return ret_522;
}

static Value m_cemitter_invoking_4_string_string_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_receiver = alg_widen(args[0], "String");
    (void)v_receiver;
    alg_root(&v_receiver, 1);
    Value v_thename = alg_widen(args[1], "String");
    (void)v_thename;
    alg_root(&v_thename, 1);
    Value v_emitted = alg_widen(args[2], "List");
    (void)v_emitted;
    alg_root(&v_emitted, 1);
    Value v_names = alg_widen(args[3], "List");
    (void)v_names;
    alg_root(&v_names, 1);
    int32_t rh_2342 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(f_anynamed(NULL, (Value[]){v_names}, 1)))))) {
        Value ret_523 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_invoke("), v_receiver)), alg_literal(", "))), alg_add(q_0, alg_hold(f_quotec(NULL, (Value[]){v_thename}, 1))))), alg_literal(", "))), alg_add(q_1, alg_hold(alg_invoke(v_this, "ArgumentArray", (Value[]){v_emitted}, 1))))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_523;
    }
    alg_hold_top = rh_2342;
    Value ret_524 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_invoke_named("), v_receiver)), alg_literal(", "))), alg_add(q_2, alg_hold(f_quotec(NULL, (Value[]){v_thename}, 1))))), alg_literal(", "))), alg_add(q_3, alg_hold(alg_invoke(v_this, "ArgumentArray", (Value[]){v_emitted}, 1))))), alg_literal(", "))), alg_add(q_4, alg_hold(alg_invoke(v_this, "NameArray", (Value[]){v_names}, 1))))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_524;
    alg_hold_top = rh_2342;
    Value ret_525 = alg_nil();
    alg_root_top = rt_base;
    return ret_525;
}

static Value m_cemitter_invokingor_5_string_string_list_list_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_receiver = alg_widen(args[0], "String");
    (void)v_receiver;
    alg_root(&v_receiver, 1);
    Value v_thename = alg_widen(args[1], "String");
    (void)v_thename;
    alg_root(&v_thename, 1);
    Value v_emitted = alg_widen(args[2], "List");
    (void)v_emitted;
    alg_root(&v_emitted, 1);
    Value v_names = alg_widen(args[3], "List");
    (void)v_names;
    alg_root(&v_names, 1);
    Value v_extension = alg_widen(args[4], "String");
    (void)v_extension;
    alg_root(&v_extension, 1);
    int32_t rh_2343 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(f_anynamed(NULL, (Value[]){v_names}, 1)))))) {
        Value ret_526 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_invoke_or("), v_receiver)), alg_literal(", "))), alg_add(q_0, alg_hold(f_quotec(NULL, (Value[]){v_thename}, 1))))), alg_literal(", "))), alg_add(q_1, alg_hold(alg_invoke(v_this, "ArgumentArray", (Value[]){v_emitted}, 1))))), alg_literal(", "))), alg_add(q_2, v_extension))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_526;
    }
    alg_hold_top = rh_2343;
    Value ret_527 = alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_invoke_or_named("), v_receiver)), alg_literal(", "))), alg_add(q_3, alg_hold(f_quotec(NULL, (Value[]){v_thename}, 1))))), alg_literal(", "))), alg_add(q_4, alg_hold(alg_invoke(v_this, "ArgumentArray", (Value[]){v_emitted}, 1))))), alg_literal(", "))), alg_add(q_5, alg_hold(alg_invoke(v_this, "NameArray", (Value[]){v_names}, 1))))), alg_literal(", "))), alg_add(q_6, v_extension))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_527;
    alg_hold_top = rh_2343;
    Value ret_528 = alg_nil();
    alg_root_top = rt_base;
    return ret_528;
}

static Value m_cemitter_overloadedelsewhere_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_unit = alg_widen(args[0], "String");
    (void)v_unit;
    alg_root(&v_unit, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2344 = alg_hold_top;
    Value v_theirs = alg_nil();
    (void)v_theirs;
    alg_root(&v_theirs, 1);
    alg_hold_top = rh_2344;
    {
        int32_t rt_2345 = alg_root_top;
        Value loop_529 = alg_iterable(alg_hold(alg_invoke(alg_property(v_this, "OverloadsIn"), "Keys", NULL, 0)));
        (void)loop_529;
        alg_root(&loop_529, 1);
        for (int32_t at_529 = 0; alg_iterable_more(loop_529, at_529); at_529++) {
            alg_safe_point();
            int32_t rt_2346 = alg_root_top;
            Value v_key = alg_iterable_at(loop_529, at_529);
            (void)v_key;
            alg_root(&v_key, 1);
            {
                int32_t rh_2347 = alg_hold_top;
                if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_key))}, 1)), alg_not_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_unit}, 1))))))) {
                    continue;
                }
                alg_hold_top = rh_2347;
                (void)((v_theirs = alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "OverloadsIn"), "Get", (Value[]){v_key}, 1), ALG_KIND_SET, "Set"))));
                alg_hold_top = rh_2347;
                {
                    int32_t rt_2348 = alg_root_top;
                    Value loop_530 = alg_iterable(alg_hold(alg_invoke(v_theirs, "ToList", NULL, 0)));
                    (void)loop_530;
                    alg_root(&loop_530, 1);
                    for (int32_t at_530 = 0; alg_iterable_more(loop_530, at_530); at_530++) {
                        alg_safe_point();
                        int32_t rt_2349 = alg_root_top;
                        Value v_each = alg_iterable_at(loop_530, at_530);
                        (void)v_each;
                        alg_root(&v_each, 1);
                        if (alg_truthy(alg_hold((q_1 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_each))}, 1)), alg_equal(q_1, alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))))))) {
                            Value ret_531 = alg_bool(true);
                            alg_root_top = rt_base;
                            return ret_531;
                        }
                        alg_root_top = rt_2349;
                    }
                    alg_root_top = rt_2348;
                }
                alg_hold_top = rh_2347;
            }
            alg_root_top = rt_2346;
        }
        alg_root_top = rt_2345;
    }
    alg_hold_top = rh_2344;
    Value ret_532 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_532;
    alg_hold_top = rh_2344;
    Value ret_533 = alg_nil();
    alg_root_top = rt_base;
    return ret_533;
}

static Value m_cemitter_extensionvalue_1_getexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "GetExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2350 = alg_hold_top;
    Value v_name = alg_nil();
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_2350;
    Value v_unit = alg_nil();
    (void)v_unit;
    alg_root(&v_unit, 1);
    alg_hold_top = rh_2350;
    (void)((v_name = alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Extension"))))));
    alg_hold_top = rh_2350;
    (void)((v_unit = alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "ExtensionUnit"))))));
    alg_hold_top = rh_2350;
    if (alg_truthy(alg_hold(alg_equal(v_unit, alg_literal(""))))) {
        Value ret_534 = alg_hold(alg_invoke(v_this, "SubprogramValue", (Value[]){v_name}, 1));
        alg_root_top = rt_base;
        return ret_534;
    }
    alg_hold_top = rh_2350;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "OverloadedElsewhere", (Value[]){v_unit, v_name}, 2)))) {
        Value ret_535 = alg_hold(alg_invoke(v_this, "SetName", (Value[]){v_name}, 1));
        alg_root_top = rt_base;
        return ret_535;
    }
    alg_hold_top = rh_2350;
    Value ret_536 = alg_hold(alg_invoke(v_this, "HandleName", (Value[]){v_name}, 1));
    alg_root_top = rt_base;
    return ret_536;
    alg_hold_top = rh_2350;
    Value ret_537 = alg_nil();
    alg_root_top = rt_base;
    return ret_537;
}

static Value m_cemitter_argumentarray_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_arguments = alg_widen(args[0], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    int32_t rh_2351 = alg_hold_top;
    Value v_joined = alg_literal("");
    (void)v_joined;
    alg_root(&v_joined, 1);
    alg_hold_top = rh_2351;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(0))))) {
        Value ret_538 = alg_literal("NULL, 0");
        alg_root_top = rt_base;
        return ret_538;
    }
    alg_hold_top = rh_2351;
    {
        int32_t rt_2352 = alg_root_top;
        int32_t rh_2353 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2353;
        {
            int32_t rh_2354 = alg_hold_top;
            for (; (alg_hold_top = rh_2354, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(v_arguments, "Length"))))))); (alg_hold_top = rh_2354, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_2355 = alg_hold_top;
                    if (alg_truthy(alg_hold(alg_greater(v_i, alg_int(0))))) {
                        (void)((v_joined = alg_hold(alg_add(v_joined, alg_literal(", ")))));
                    }
                    alg_hold_top = rh_2355;
                    (void)((v_joined = alg_hold((q_1 = alg_hold(v_joined), alg_add(q_1, alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, v_i)))))))));
                    alg_hold_top = rh_2355;
                }
            }
        }
        alg_hold_top = rh_2353;
        alg_root_top = rt_2352;
    }
    alg_hold_top = rh_2351;
    Value ret_539 = alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(Value[]){"), v_joined)), alg_literal("}, "))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_property(v_arguments, "Length")))))));
    alg_root_top = rt_base;
    return ret_539;
    alg_hold_top = rh_2351;
    Value ret_540 = alg_nil();
    alg_root_top = rt_base;
    return ret_540;
}

static Value m_cemitter_exportednames_1_emitunit(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_unit = alg_widen(args[0], "EmitUnit");
    (void)v_unit;
    alg_root(&v_unit, 1);
    int32_t rh_2356 = alg_hold_top;
    Value v_names = alg_nil();
    (void)v_names;
    alg_root(&v_names, 1);
    alg_hold_top = rh_2356;
    (void)((v_names = alg_hold(alg_list())));
    alg_hold_top = rh_2356;
    {
        int32_t rt_2357 = alg_root_top;
        Value loop_541 = alg_iterable(alg_hold(alg_property(v_unit, "Statements")));
        (void)loop_541;
        alg_root(&loop_541, 1);
        for (int32_t at_541 = 0; alg_iterable_more(loop_541, at_541); at_541++) {
            alg_safe_point();
            int32_t rt_2358 = alg_root_top;
            Value v_thestmt = alg_iterable_at(loop_541, at_541);
            (void)v_thestmt;
            alg_root(&v_thestmt, 1);
            {
                int32_t rh_2359 = alg_hold_top;
                if (alg_truthy(alg_hold((or_slots[104] = alg_is_class(v_thestmt, k_functionstmt), !alg_truthy(or_slots[104]) ? or_slots[104] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsTest", (Value[]){v_thestmt}, 1)))))))) {
                    (void)(alg_hold((q_0 = alg_hold(v_names), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                }
                alg_hold_top = rh_2359;
                if (alg_truthy(alg_is_class(v_thestmt, k_classstmt))) {
                    (void)(alg_hold((q_1 = alg_hold(v_names), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                }
                alg_hold_top = rh_2359;
                if (alg_truthy(alg_is_class(v_thestmt, k_objectstmt))) {
                    (void)(alg_hold((q_2 = alg_hold(v_names), alg_invoke(q_2, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                }
                alg_hold_top = rh_2359;
                if (alg_truthy(alg_is_class(v_thestmt, k_varstmt))) {
                    (void)(alg_hold((q_3 = alg_hold(v_names), alg_invoke(q_3, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                }
                alg_hold_top = rh_2359;
                if (alg_truthy(alg_is_class(v_thestmt, k_enumstmt))) {
                    {
                        int32_t rh_2360 = alg_hold_top;
                        (void)(alg_hold((q_4 = alg_hold(v_names), alg_invoke(q_4, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
                        alg_hold_top = rh_2360;
                        {
                            int32_t rt_2361 = alg_root_top;
                            Value loop_542 = alg_iterable(alg_hold(alg_property(v_thestmt, "Members")));
                            (void)loop_542;
                            alg_root(&loop_542, 1);
                            for (int32_t at_542 = 0; alg_iterable_more(loop_542, at_542); at_542++) {
                                alg_safe_point();
                                int32_t rt_2362 = alg_root_top;
                                Value v_member = alg_iterable_at(loop_542, at_542);
                                (void)v_member;
                                alg_root(&v_member, 1);
                                (void)(alg_hold((q_5 = alg_hold(v_names), alg_invoke(q_5, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_member, "Lexeme"))))}, 1))));
                                alg_root_top = rt_2362;
                            }
                            alg_root_top = rt_2361;
                        }
                        alg_hold_top = rh_2360;
                    }
                }
                alg_hold_top = rh_2359;
                if (alg_truthy(alg_is_class(v_thestmt, k_vargroupstmt))) {
                    {
                        int32_t rt_2363 = alg_root_top;
                        Value loop_543 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
                        (void)loop_543;
                        alg_root(&loop_543, 1);
                        for (int32_t at_543 = 0; alg_iterable_more(loop_543, at_543); at_543++) {
                            alg_safe_point();
                            int32_t rt_2364 = alg_root_top;
                            Value v_thename = alg_iterable_at(loop_543, at_543);
                            (void)v_thename;
                            alg_root(&v_thename, 1);
                            (void)(alg_hold((q_6 = alg_hold(v_names), alg_invoke(q_6, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme"))))}, 1))));
                            alg_root_top = rt_2364;
                        }
                        alg_root_top = rt_2363;
                    }
                }
                alg_hold_top = rh_2359;
            }
            alg_root_top = rt_2358;
        }
        alg_root_top = rt_2357;
    }
    alg_hold_top = rh_2356;
    Value ret_544 = v_names;
    alg_root_top = rt_base;
    return ret_544;
    alg_hold_top = rh_2356;
    Value ret_545 = alg_nil();
    alg_root_top = rt_base;
    return ret_545;
}

static Value m_cemitter_constructorfor_3_string_list_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_arguments = alg_widen(args[1], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    Value v_joined = alg_widen(args[2], "String");
    (void)v_joined;
    alg_root(&v_joined, 1);
    int32_t rh_2365 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[105] = alg_hold(alg_equal(v_name, alg_literal("List"))), !alg_truthy(or_slots[105]) ? or_slots[105] : alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(0))))))) {
        Value ret_546 = alg_literal("alg_list()");
        alg_root_top = rt_base;
        return ret_546;
    }
    alg_hold_top = rh_2365;
    if (alg_truthy(alg_hold((or_slots[106] = alg_hold(alg_equal(v_name, alg_literal("Map"))), !alg_truthy(or_slots[106]) ? or_slots[106] : alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(0))))))) {
        Value ret_547 = alg_literal("alg_map()");
        alg_root_top = rt_base;
        return ret_547;
    }
    alg_hold_top = rh_2365;
    if (alg_truthy(alg_hold((or_slots[107] = alg_hold(alg_equal(v_name, alg_literal("Stack"))), !alg_truthy(or_slots[107]) ? or_slots[107] : alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(0))))))) {
        Value ret_548 = alg_literal("alg_stack()");
        alg_root_top = rt_base;
        return ret_548;
    }
    alg_hold_top = rh_2365;
    if (alg_truthy(alg_hold((or_slots[108] = alg_hold(alg_equal(v_name, alg_literal("Set"))), !alg_truthy(or_slots[108]) ? or_slots[108] : alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(0))))))) {
        Value ret_549 = alg_literal("alg_set()");
        alg_root_top = rt_base;
        return ret_549;
    }
    alg_hold_top = rh_2365;
    if (alg_truthy(alg_hold((or_slots[109] = alg_hold(alg_equal(v_name, alg_literal("Set"))), !alg_truthy(or_slots[109]) ? or_slots[109] : alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(1))))))) {
        Value ret_550 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_set_of("), v_joined)), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_550;
    }
    alg_hold_top = rh_2365;
    if (alg_truthy(alg_hold((or_slots[110] = alg_hold(alg_equal(v_name, alg_literal("Array"))), !alg_truthy(or_slots[110]) ? or_slots[110] : alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(1))))))) {
        Value ret_551 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_array("), v_joined)), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_551;
    }
    alg_hold_top = rh_2365;
    if (alg_truthy(alg_hold((or_slots[111] = alg_hold(alg_equal(v_name, alg_literal("TextFile"))), !alg_truthy(or_slots[111]) ? or_slots[111] : alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(0))))))) {
        Value ret_552 = alg_literal("alg_text_file()");
        alg_root_top = rt_base;
        return ret_552;
    }
    alg_hold_top = rh_2365;
    if (alg_truthy(alg_hold((or_slots[112] = alg_hold(alg_equal(v_name, alg_literal("Buffer"))), !alg_truthy(or_slots[112]) ? or_slots[112] : alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(0))))))) {
        Value ret_553 = alg_literal("alg_buffer(alg_int(0))");
        alg_root_top = rt_base;
        return ret_553;
    }
    alg_hold_top = rh_2365;
    if (alg_truthy(alg_hold((or_slots[113] = alg_hold(alg_equal(v_name, alg_literal("Buffer"))), !alg_truthy(or_slots[113]) ? or_slots[113] : alg_hold(alg_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(1))))))) {
        Value ret_554 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_buffer("), v_joined)), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_554;
    }
    alg_hold_top = rh_2365;
    Value ret_555 = alg_literal("");
    alg_root_top = rt_base;
    return ret_555;
    alg_hold_top = rh_2365;
    Value ret_556 = alg_nil();
    alg_root_top = rt_base;
    return ret_556;
}

static Value m_cemitter_unitspelled_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_unit = alg_widen(args[0], "String");
    (void)v_unit;
    alg_root(&v_unit, 1);
    int32_t rh_2366 = alg_hold_top;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(v_this, "UnitCanonical")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_unit}, 1))}, 1))))) {
        Value ret_557 = alg_hold(alg_str(alg_hold((q_1 = alg_hold(alg_property(v_this, "UnitCanonical")), alg_invoke(q_1, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_unit}, 1))}, 1)))));
        alg_root_top = rt_base;
        return ret_557;
    }
    alg_hold_top = rh_2366;
    Value ret_558 = alg_hold(alg_str(v_unit));
    alg_root_top = rt_base;
    return ret_558;
    alg_hold_top = rh_2366;
    Value ret_559 = alg_nil();
    alg_root_top = rt_base;
    return ret_559;
}

static Value m_cemitter_unitcall_5_string_string_list_string_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_written = alg_widen(args[0], "String");
    (void)v_written;
    alg_root(&v_written, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_arguments = alg_widen(args[2], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    Value v_joined = alg_widen(args[3], "String");
    (void)v_joined;
    alg_root(&v_joined, 1);
    Value v_names = alg_widen(args[4], "List");
    (void)v_names;
    alg_root(&v_names, 1);
    int32_t rh_2367 = alg_hold_top;
    Value v_unit = alg_nil();
    (void)v_unit;
    alg_root(&v_unit, 1);
    alg_hold_top = rh_2367;
    (void)((v_unit = alg_hold(alg_invoke(v_this, "UnitSpelled", (Value[]){v_written}, 1))));
    alg_hold_top = rh_2367;
    if (alg_truthy(alg_hold((or_slots[114] = alg_hold(alg_invoke(alg_property(v_this, "UnitExports"), "Contains", (Value[]){v_unit}, 1)), !alg_truthy(or_slots[114]) ? or_slots[114] : alg_hold(alg_not(alg_hold((q_0 = alg_hold((alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "UnitExports"), "Get", (Value[]){v_unit}, 1), ALG_KIND_SET, "Set")))), alg_invoke(q_0, "Contains", (Value[]){v_name}, 1))))))))) {
        Value ret_560 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(alg_error("), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined name '"), v_name)), alg_literal("' in unit '"))), alg_add(q_1, v_written))), alg_literal("'.")))}, 1)))), alg_literal("), alg_nil())")));
        alg_root_top = rt_base;
        return ret_560;
    }
    alg_hold_top = rh_2367;
    if (alg_truthy(alg_hold(alg_equal(v_unit, alg_literal("System"))))) {
        {
            int32_t rt_2368 = alg_root_top;
            int32_t rh_2369 = alg_hold_top;
            Value v_joining = alg_hold(alg_invoke(v_this, "JoiningBuiltin", (Value[]){v_name, v_arguments}, 2));
            (void)v_joining;
            alg_root(&v_joining, 1);
            alg_hold_top = rh_2369;
            if (alg_truthy(alg_hold(alg_not_equal(v_joining, alg_literal(""))))) {
                Value ret_561 = v_joining;
                alg_root_top = rt_base;
                return ret_561;
            }
            alg_hold_top = rh_2369;
            Value v_thebuiltin = alg_hold((q_2 = alg_hold(v_name), alg_invoke(v_this, "Builtin", (Value[]){q_2, alg_hold(alg_property(v_arguments, "Length"))}, 2)));
            (void)v_thebuiltin;
            alg_root(&v_thebuiltin, 1);
            alg_hold_top = rh_2369;
            if (alg_truthy(alg_hold(alg_not_equal(v_thebuiltin, alg_literal(""))))) {
                Value ret_562 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(v_thebuiltin, alg_char_value(40))), alg_add(q_3, v_joined))), alg_char_value(41)));
                alg_root_top = rt_base;
                return ret_562;
            }
            alg_hold_top = rh_2369;
            Value v_theconstructor = alg_hold(alg_invoke(v_this, "ConstructorFor", (Value[]){v_name, v_arguments, v_joined}, 3));
            (void)v_theconstructor;
            alg_root(&v_theconstructor, 1);
            alg_hold_top = rh_2369;
            if (alg_truthy(alg_hold(alg_not_equal(v_theconstructor, alg_literal(""))))) {
                Value ret_563 = v_theconstructor;
                alg_root_top = rt_base;
                return ret_563;
            }
            alg_hold_top = rh_2369;
            (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("A call to '"), v_written)), alg_char_value(46))), alg_add(q_4, v_name))), alg_char_value(39)))}, 1)));
            alg_hold_top = rh_2369;
            alg_root_top = rt_2368;
        }
    }
    alg_hold_top = rh_2367;
    Value v_saved = alg_property(v_this, "Renames");
    (void)v_saved;
    alg_root(&v_saved, 1);
    alg_hold_top = rh_2367;
    (void)(alg_set_property(v_this, "Renames", alg_hold(alg_invoke(v_this, "RenamesOf", (Value[]){v_unit, v_name}, 2))));
    alg_hold_top = rh_2367;
    Value v_built = alg_literal("");
    (void)v_built;
    alg_root(&v_built, 1);
    alg_hold_top = rh_2367;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "ClassDeclaredIn", (Value[]){v_unit, v_name}, 2)))) {
        (void)((v_built = alg_hold((q_5 = alg_hold(alg_invoke(v_this, "ClassHandle", (Value[]){v_name}, 1)), q_6 = alg_hold(v_arguments), alg_invoke(v_this, "Constructing", (Value[]){q_5, q_6, v_names}, 3)))));
    } else {
        if (alg_truthy(alg_hold((or_slots[115] = alg_hold(alg_invoke(alg_property(v_this, "Declared"), "Contains", (Value[]){v_name}, 1)), !alg_truthy(or_slots[115]) ? or_slots[115] : alg_hold(alg_invoke(alg_property(v_this, "Overloaded"), "Contains", (Value[]){v_name}, 1)))))) {
            (void)((v_built = alg_hold((q_7 = alg_hold(alg_invoke(v_this, "SetName", (Value[]){v_name}, 1)), q_8 = alg_hold(v_arguments), alg_invoke(v_this, "Calling", (Value[]){q_7, q_8, v_names}, 3)))));
        } else {
            if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Declared"), "Contains", (Value[]){v_name}, 1)))) {
                if (alg_truthy(alg_hold(f_anynamed(NULL, (Value[]){v_names}, 1)))) {
                    (void)((v_built = alg_hold((q_9 = alg_hold(alg_invoke(v_this, "HandleName", (Value[]){v_name}, 1)), q_10 = alg_hold(v_arguments), alg_invoke(v_this, "Calling", (Value[]){q_9, q_10, v_names}, 3)))));
                } else {
                    (void)((v_built = alg_hold(alg_add(alg_hold((q_11 = alg_hold(alg_add(alg_hold(alg_invoke(v_this, "FunctionName", (Value[]){v_name}, 1)), alg_literal("(NULL, "))), alg_add(q_11, alg_hold(alg_invoke(v_this, "ArgumentArray", (Value[]){v_arguments}, 1))))), alg_char_value(41)))));
                }
            } else {
                if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Globals"), "Contains", (Value[]){v_name}, 1)))) {
                    (void)((v_built = alg_hold((q_12 = alg_hold(alg_invoke(v_this, "Read", (Value[]){v_name}, 1)), q_13 = alg_hold(v_arguments), alg_invoke(v_this, "Calling", (Value[]){q_12, q_13, v_names}, 3)))));
                }
            }
        }
    }
    alg_hold_top = rh_2367;
    (void)(alg_set_property(v_this, "Renames", v_saved));
    alg_hold_top = rh_2367;
    if (alg_truthy(alg_hold(alg_not_equal(v_built, alg_literal(""))))) {
        Value ret_564 = v_built;
        alg_root_top = rt_base;
        return ret_564;
    }
    alg_hold_top = rh_2367;
    (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_hold(alg_add(alg_hold((q_14 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("A call to '"), v_written)), alg_char_value(46))), alg_add(q_14, v_name))), alg_char_value(39)))}, 1)));
    alg_hold_top = rh_2367;
    Value ret_565 = alg_literal("");
    alg_root_top = rt_base;
    return ret_565;
    alg_hold_top = rh_2367;
    Value ret_566 = alg_nil();
    alg_root_top = rt_base;
    return ret_566;
}

static Value m_cemitter_visitcall_1_callexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "CallExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2370 = alg_hold_top;
    Value v_enclosing = alg_property(v_this, "CallPrefix");
    (void)v_enclosing;
    alg_root(&v_enclosing, 1);
    alg_hold_top = rh_2370;
    (void)(alg_set_property(v_this, "CallPrefix", alg_literal("")));
    alg_hold_top = rh_2370;
    Value v_text = alg_hold(alg_invoke(v_this, "CallText", (Value[]){v_theexpr}, 1));
    (void)v_text;
    alg_root(&v_text, 1);
    alg_hold_top = rh_2370;
    Value v_prefix = alg_property(v_this, "CallPrefix");
    (void)v_prefix;
    alg_root(&v_prefix, 1);
    alg_hold_top = rh_2370;
    (void)(alg_set_property(v_this, "CallPrefix", v_enclosing));
    alg_hold_top = rh_2370;
    if (alg_truthy(alg_hold(alg_equal(v_prefix, alg_literal(""))))) {
        Value ret_567 = v_text;
        alg_root_top = rt_base;
        return ret_567;
    }
    alg_hold_top = rh_2370;
    Value v_wrapped = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_char_value(40), v_prefix)), alg_add(q_0, v_text))), alg_char_value(41)));
    (void)v_wrapped;
    alg_root(&v_wrapped, 1);
    alg_hold_top = rh_2370;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "VoidCall", (Value[]){v_text}, 1)))) {
        (void)(alg_set_property(v_this, "VoidSequenced", v_wrapped));
    }
    alg_hold_top = rh_2370;
    Value ret_568 = v_wrapped;
    alg_root_top = rt_base;
    return ret_568;
    alg_hold_top = rh_2370;
    Value ret_569 = alg_nil();
    alg_root_top = rt_base;
    return ret_569;
}

static Value m_cemitter_orderedcall_2_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_operands = alg_widen(args[0], "List");
    (void)v_operands;
    alg_root(&v_operands, 1);
    Value v_texts = alg_widen(args[1], "List");
    (void)v_texts;
    alg_root(&v_texts, 1);
    int32_t rh_2371 = alg_hold_top;
    Value v_order = alg_hold(alg_invoke(v_this, "InOrder", (Value[]){v_operands, v_texts}, 2));
    (void)v_order;
    alg_root(&v_order, 1);
    alg_hold_top = rh_2371;
    (void)(alg_set_property(v_this, "CallPrefix", alg_hold(alg_str(alg_hold(alg_subscript_get(v_order, alg_int(0)))))));
    alg_hold_top = rh_2371;
    Value ret_570 = alg_hold(alg_invoke(v_this, "OrderedTexts", (Value[]){v_order}, 1));
    alg_root_top = rt_base;
    return ret_570;
    alg_hold_top = rh_2371;
    Value ret_571 = alg_nil();
    alg_root_top = rt_base;
    return ret_571;
}

static Value m_cemitter_calltext_1_callexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22, q_23, q_24, q_25, q_26, q_27, q_28, q_29, q_30, q_31, q_32, q_33, q_34, q_35, q_36, q_37, q_38, q_39, q_40, q_41, q_42, q_43, q_44, q_45, q_46, q_47, q_48, q_49, q_50, q_51, q_52, q_53, q_54, q_55, q_56, q_57, q_58, q_59, q_60, q_61, q_62, q_63, q_64, q_65, q_66, q_67, q_68;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "CallExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2372 = alg_hold_top;
    Value v_arguments = alg_nil();
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    alg_hold_top = rh_2372;
    Value v_joined = alg_nil();
    (void)v_joined;
    alg_root(&v_joined, 1);
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_is_class(alg_hold(alg_property(v_theexpr, "Callee")), k_superexpr))) {
        {
            int32_t rt_2373 = alg_root_top;
            int32_t rh_2374 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "CurrentClass"), alg_literal(""))))) {
                (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_literal("'super' outside a class")}, 1)));
            }
            alg_hold_top = rh_2374;
            Value v_raw = alg_hold(alg_list());
            (void)v_raw;
            alg_root(&v_raw, 1);
            alg_hold_top = rh_2374;
            {
                int32_t rt_2375 = alg_root_top;
                Value loop_572 = alg_iterable(alg_hold(alg_property(v_theexpr, "Arguments")));
                (void)loop_572;
                alg_root(&loop_572, 1);
                for (int32_t at_572 = 0; alg_iterable_more(loop_572, at_572); at_572++) {
                    alg_safe_point();
                    int32_t rt_2376 = alg_root_top;
                    Value v_argument = alg_iterable_at(loop_572, at_572);
                    (void)v_argument;
                    alg_root(&v_argument, 1);
                    (void)(alg_hold((q_0 = alg_hold(v_raw), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){v_argument}, 1))}, 1))));
                    alg_root_top = rt_2376;
                }
                alg_root_top = rt_2375;
            }
            alg_hold_top = rh_2374;
            Value v_emitted = alg_hold((q_1 = alg_hold(alg_property(v_theexpr, "Arguments")), alg_invoke(v_this, "OrderedCall", (Value[]){q_1, v_raw}, 2)));
            (void)v_emitted;
            alg_root(&v_emitted, 1);
            alg_hold_top = rh_2374;
            Value ret_573 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_invoke_from("), alg_hold(alg_invoke(v_this, "ClassHandle", (Value[]){alg_property(v_this, "CurrentClass")}, 1)))), alg_literal(", "))), alg_add(q_2, alg_hold(alg_invoke(v_this, "ThisRef", NULL, 0))))), alg_literal(", "))), alg_add(q_3, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Method")), "Lexeme"))))}, 1))))), alg_literal(", "))), alg_add(q_4, alg_hold(alg_invoke(v_this, "ArgumentArray", (Value[]){v_emitted}, 1))))), alg_char_value(41)));
            alg_root_top = rt_base;
            return ret_573;
            alg_hold_top = rh_2374;
            alg_root_top = rt_2373;
        }
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold((or_slots[116] = alg_is_class(alg_hold(alg_property(v_theexpr, "Callee")), k_getexpr), !alg_truthy(or_slots[116]) ? or_slots[116] : alg_hold(alg_not_equal(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Unit")), alg_literal(""))))))) {
        {
            int32_t rt_2377 = alg_root_top;
            int32_t rh_2378 = alg_hold_top;
            Value v_raw = alg_hold(alg_list());
            (void)v_raw;
            alg_root(&v_raw, 1);
            alg_hold_top = rh_2378;
            {
                int32_t rt_2379 = alg_root_top;
                Value loop_574 = alg_iterable(alg_hold(alg_property(v_theexpr, "Arguments")));
                (void)loop_574;
                alg_root(&loop_574, 1);
                for (int32_t at_574 = 0; alg_iterable_more(loop_574, at_574); at_574++) {
                    alg_safe_point();
                    int32_t rt_2380 = alg_root_top;
                    Value v_theargument = alg_iterable_at(loop_574, at_574);
                    (void)v_theargument;
                    alg_root(&v_theargument, 1);
                    (void)(alg_hold((q_5 = alg_hold(v_raw), alg_invoke(q_5, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){v_theargument}, 1))}, 1))));
                    alg_root_top = rt_2380;
                }
                alg_root_top = rt_2379;
            }
            alg_hold_top = rh_2378;
            Value v_emitted = alg_hold((q_6 = alg_hold(alg_property(v_theexpr, "Arguments")), alg_invoke(v_this, "OrderedCall", (Value[]){q_6, v_raw}, 2)));
            (void)v_emitted;
            alg_root(&v_emitted, 1);
            alg_hold_top = rh_2378;
            Value v_text = alg_literal("");
            (void)v_text;
            alg_root(&v_text, 1);
            alg_hold_top = rh_2378;
            {
                int32_t rt_2381 = alg_root_top;
                int32_t rh_2382 = alg_hold_top;
                Value v_i = alg_int(0);
                (void)v_i;
                alg_root(&v_i, 1);
                alg_hold_top = rh_2382;
                {
                    int32_t rh_2383 = alg_hold_top;
                    for (; (alg_hold_top = rh_2383, alg_truthy(alg_hold((q_7 = alg_hold(v_i), alg_less(q_7, alg_hold(alg_property(v_emitted, "Length"))))))); (alg_hold_top = rh_2383, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                        alg_safe_point();
                        {
                            int32_t rh_2384 = alg_hold_top;
                            if (alg_truthy(alg_hold(alg_greater(v_i, alg_int(0))))) {
                                (void)((v_text = alg_hold(alg_add(v_text, alg_literal(", ")))));
                            }
                            alg_hold_top = rh_2384;
                            (void)((v_text = alg_hold((q_8 = alg_hold(v_text), alg_add(q_8, alg_hold(alg_str(alg_hold(alg_subscript_get(v_emitted, v_i)))))))));
                            alg_hold_top = rh_2384;
                        }
                    }
                }
                alg_hold_top = rh_2382;
                alg_root_top = rt_2381;
            }
            alg_hold_top = rh_2378;
            Value ret_575 = alg_hold((q_9 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Unit")))), q_10 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme")))), q_11 = alg_hold(v_emitted), q_12 = alg_hold(v_text), alg_invoke(v_this, "UnitCall", (Value[]){q_9, q_10, q_11, q_12, alg_hold(alg_property(v_theexpr, "ArgumentNames"))}, 5)));
            alg_root_top = rt_base;
            return ret_575;
            alg_hold_top = rh_2378;
            alg_root_top = rt_2377;
        }
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_is_class(alg_hold(alg_property(v_theexpr, "Callee")), k_getexpr))) {
        {
            int32_t rt_2385 = alg_root_top;
            int32_t rh_2386 = alg_hold_top;
            Value v_operands = alg_hold(alg_list());
            (void)v_operands;
            alg_root(&v_operands, 1);
            alg_hold_top = rh_2386;
            Value v_raw = alg_hold(alg_list());
            (void)v_raw;
            alg_root(&v_raw, 1);
            alg_hold_top = rh_2386;
            (void)(alg_hold((q_13 = alg_hold(v_operands), alg_invoke(q_13, "Add", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Obj"))}, 1))));
            alg_hold_top = rh_2386;
            (void)(alg_hold((q_14 = alg_hold(v_raw), alg_invoke(q_14, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Obj"))}, 1))}, 1))));
            alg_hold_top = rh_2386;
            {
                int32_t rt_2387 = alg_root_top;
                Value loop_576 = alg_iterable(alg_hold(alg_property(v_theexpr, "Arguments")));
                (void)loop_576;
                alg_root(&loop_576, 1);
                for (int32_t at_576 = 0; alg_iterable_more(loop_576, at_576); at_576++) {
                    alg_safe_point();
                    int32_t rt_2388 = alg_root_top;
                    Value v_eachargument = alg_iterable_at(loop_576, at_576);
                    (void)v_eachargument;
                    alg_root(&v_eachargument, 1);
                    {
                        int32_t rh_2389 = alg_hold_top;
                        (void)(alg_hold(alg_invoke(v_operands, "Add", (Value[]){v_eachargument}, 1)));
                        alg_hold_top = rh_2389;
                        (void)(alg_hold((q_15 = alg_hold(v_raw), alg_invoke(q_15, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){v_eachargument}, 1))}, 1))));
                        alg_hold_top = rh_2389;
                    }
                    alg_root_top = rt_2388;
                }
                alg_root_top = rt_2387;
            }
            alg_hold_top = rh_2386;
            Value v_ordered = alg_hold(alg_invoke(v_this, "OrderedCall", (Value[]){v_operands, v_raw}, 2));
            (void)v_ordered;
            alg_root(&v_ordered, 1);
            alg_hold_top = rh_2386;
            Value v_receiver = alg_hold(alg_str(alg_hold(alg_subscript_get(v_ordered, alg_int(0)))));
            (void)v_receiver;
            alg_root(&v_receiver, 1);
            alg_hold_top = rh_2386;
            Value v_emitted = alg_hold(alg_list());
            (void)v_emitted;
            alg_root(&v_emitted, 1);
            alg_hold_top = rh_2386;
            {
                int32_t rt_2390 = alg_root_top;
                int32_t rh_2391 = alg_hold_top;
                Value v_i = alg_int(1);
                (void)v_i;
                alg_root(&v_i, 1);
                alg_hold_top = rh_2391;
                {
                    int32_t rh_2392 = alg_hold_top;
                    for (; (alg_hold_top = rh_2392, alg_truthy(alg_hold((q_16 = alg_hold(v_i), alg_less(q_16, alg_hold(alg_property(v_ordered, "Length"))))))); (alg_hold_top = rh_2392, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                        alg_safe_point();
                        (void)(alg_hold((q_17 = alg_hold(v_emitted), alg_invoke(q_17, "Add", (Value[]){alg_hold(alg_subscript_get(v_ordered, v_i))}, 1))));
                    }
                }
                alg_hold_top = rh_2391;
                alg_root_top = rt_2390;
            }
            alg_hold_top = rh_2386;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Extension")))), alg_literal(""))))) {
                Value ret_577 = alg_hold((q_18 = alg_hold(v_receiver), q_19 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme")))), q_20 = alg_hold(v_emitted), q_21 = alg_hold(alg_property(v_theexpr, "ArgumentNames")), alg_invoke(v_this, "InvokingOr", (Value[]){q_18, q_19, q_20, q_21, alg_hold(alg_invoke(v_this, "ExtensionValue", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1))}, 5)));
                alg_root_top = rt_base;
                return ret_577;
            }
            alg_hold_top = rh_2386;
            Value ret_578 = alg_hold((q_22 = alg_hold(v_receiver), q_23 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme")))), q_24 = alg_hold(v_emitted), alg_invoke(v_this, "Invoking", (Value[]){q_22, q_23, q_24, alg_hold(alg_property(v_theexpr, "ArgumentNames"))}, 4)));
            alg_root_top = rt_base;
            return ret_578;
            alg_hold_top = rh_2386;
            alg_root_top = rt_2385;
        }
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold(alg_not((alg_is_class(alg_hold(alg_property(v_theexpr, "Callee")), k_variableexpr)))))) {
        {
            int32_t rt_2393 = alg_root_top;
            int32_t rh_2394 = alg_hold_top;
            Value v_operands = alg_hold(alg_list());
            (void)v_operands;
            alg_root(&v_operands, 1);
            alg_hold_top = rh_2394;
            Value v_raw = alg_hold(alg_list());
            (void)v_raw;
            alg_root(&v_raw, 1);
            alg_hold_top = rh_2394;
            (void)(alg_hold((q_25 = alg_hold(v_operands), alg_invoke(q_25, "Add", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1))));
            alg_hold_top = rh_2394;
            (void)(alg_hold((q_26 = alg_hold(v_raw), alg_invoke(q_26, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Callee"))}, 1))}, 1))));
            alg_hold_top = rh_2394;
            {
                int32_t rt_2395 = alg_root_top;
                Value loop_579 = alg_iterable(alg_hold(alg_property(v_theexpr, "Arguments")));
                (void)loop_579;
                alg_root(&loop_579, 1);
                for (int32_t at_579 = 0; alg_iterable_more(loop_579, at_579); at_579++) {
                    alg_safe_point();
                    int32_t rt_2396 = alg_root_top;
                    Value v_item = alg_iterable_at(loop_579, at_579);
                    (void)v_item;
                    alg_root(&v_item, 1);
                    {
                        int32_t rh_2397 = alg_hold_top;
                        (void)(alg_hold(alg_invoke(v_operands, "Add", (Value[]){v_item}, 1)));
                        alg_hold_top = rh_2397;
                        (void)(alg_hold((q_27 = alg_hold(v_raw), alg_invoke(q_27, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){v_item}, 1))}, 1))));
                        alg_hold_top = rh_2397;
                    }
                    alg_root_top = rt_2396;
                }
                alg_root_top = rt_2395;
            }
            alg_hold_top = rh_2394;
            Value v_ordered = alg_hold(alg_invoke(v_this, "OrderedCall", (Value[]){v_operands, v_raw}, 2));
            (void)v_ordered;
            alg_root(&v_ordered, 1);
            alg_hold_top = rh_2394;
            Value v_emitted = alg_hold(alg_list());
            (void)v_emitted;
            alg_root(&v_emitted, 1);
            alg_hold_top = rh_2394;
            {
                int32_t rt_2398 = alg_root_top;
                int32_t rh_2399 = alg_hold_top;
                Value v_i = alg_int(1);
                (void)v_i;
                alg_root(&v_i, 1);
                alg_hold_top = rh_2399;
                {
                    int32_t rh_2400 = alg_hold_top;
                    for (; (alg_hold_top = rh_2400, alg_truthy(alg_hold((q_28 = alg_hold(v_i), alg_less(q_28, alg_hold(alg_property(v_ordered, "Length"))))))); (alg_hold_top = rh_2400, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                        alg_safe_point();
                        (void)(alg_hold((q_29 = alg_hold(v_emitted), alg_invoke(q_29, "Add", (Value[]){alg_hold(alg_subscript_get(v_ordered, v_i))}, 1))));
                    }
                }
                alg_hold_top = rh_2399;
                alg_root_top = rt_2398;
            }
            alg_hold_top = rh_2394;
            Value ret_580 = alg_hold((q_30 = alg_hold(alg_str(alg_hold(alg_subscript_get(v_ordered, alg_int(0))))), q_31 = alg_hold(v_emitted), alg_invoke(v_this, "Calling", (Value[]){q_30, q_31, alg_hold(alg_property(v_theexpr, "ArgumentNames"))}, 3)));
            alg_root_top = rt_base;
            return ret_580;
            alg_hold_top = rh_2394;
            alg_root_top = rt_2393;
        }
    }
    alg_hold_top = rh_2372;
    Value v_raw = alg_hold(alg_list());
    (void)v_raw;
    alg_root(&v_raw, 1);
    alg_hold_top = rh_2372;
    {
        int32_t rt_2401 = alg_root_top;
        int32_t rh_2402 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2402;
        {
            int32_t rh_2403 = alg_hold_top;
            for (; (alg_hold_top = rh_2403, alg_truthy(alg_hold((q_32 = alg_hold(v_i), alg_less(q_32, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Arguments")), "Length"))))))); (alg_hold_top = rh_2403, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                (void)(alg_hold((q_34 = alg_hold(v_raw), alg_invoke(q_34, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold((q_33 = alg_hold(alg_property(v_theexpr, "Arguments")), alg_subscript_get(q_33, v_i)))}, 1))}, 1))));
            }
        }
        alg_hold_top = rh_2402;
        alg_root_top = rt_2401;
    }
    alg_hold_top = rh_2372;
    (void)((v_arguments = alg_hold((q_35 = alg_hold(alg_property(v_theexpr, "Arguments")), alg_invoke(v_this, "OrderedCall", (Value[]){q_35, v_raw}, 2)))));
    alg_hold_top = rh_2372;
    (void)((v_joined = alg_literal("")));
    alg_hold_top = rh_2372;
    {
        int32_t rt_2404 = alg_root_top;
        int32_t rh_2405 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2405;
        {
            int32_t rh_2406 = alg_hold_top;
            for (; (alg_hold_top = rh_2406, alg_truthy(alg_hold((q_36 = alg_hold(v_i), alg_less(q_36, alg_hold(alg_property(v_arguments, "Length"))))))); (alg_hold_top = rh_2406, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_2407 = alg_hold_top;
                    if (alg_truthy(alg_hold(alg_greater(v_i, alg_int(0))))) {
                        (void)((v_joined = alg_hold(alg_add(v_joined, alg_literal(", ")))));
                    }
                    alg_hold_top = rh_2407;
                    (void)((v_joined = alg_hold((q_37 = alg_hold(v_joined), alg_add(q_37, alg_hold(alg_str(alg_hold(alg_subscript_get(v_arguments, v_i)))))))));
                    alg_hold_top = rh_2407;
                }
            }
        }
        alg_hold_top = rh_2405;
        alg_root_top = rt_2404;
    }
    alg_hold_top = rh_2372;
    Value v_name = alg_hold(alg_invoke(v_this, "Spelled", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme"))))}, 1));
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold((or_slots[118] = alg_hold((or_slots[117] = alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Contains", (Value[]){v_name}, 1)), alg_truthy(or_slots[117]) ? or_slots[117] : alg_hold(alg_invoke(alg_property(v_this, "Captured"), "Contains", (Value[]){v_name}, 1)))), alg_truthy(or_slots[118]) ? or_slots[118] : alg_hold(alg_invoke(alg_property(v_this, "Boxed"), "Contains", (Value[]){v_name}, 1)))))) {
        Value ret_581 = alg_hold((q_38 = alg_hold(alg_invoke(v_this, "Read", (Value[]){v_name}, 1)), q_39 = alg_hold(v_arguments), alg_invoke(v_this, "Calling", (Value[]){q_38, q_39, alg_hold(alg_property(v_theexpr, "ArgumentNames"))}, 3)));
        alg_root_top = rt_base;
        return ret_581;
    }
    alg_hold_top = rh_2372;
    Value v_shadowed = alg_hold((q_40 = alg_hold(v_name), alg_invoke(v_this, "TakesOver", (Value[]){q_40, alg_hold(alg_property(v_arguments, "Length"))}, 2)));
    (void)v_shadowed;
    alg_root(&v_shadowed, 1);
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold((or_slots[120] = alg_hold((or_slots[119] = alg_hold(alg_not(v_shadowed)), !alg_truthy(or_slots[119]) ? or_slots[119] : alg_hold(f_anynamed(NULL, (Value[]){alg_hold(alg_property(v_theexpr, "ArgumentNames"))}, 1)))), !alg_truthy(or_slots[120]) ? or_slots[120] : alg_hold(alg_greater(alg_hold(alg_property(alg_hold(alg_invoke(v_this, "BuiltinCounts", (Value[]){v_name}, 1)), "Length")), alg_int(0))))))) {
        Value ret_582 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(alg_error("), alg_hold(f_quotec(NULL, (Value[]){alg_literal("A built-in has no named parameters.")}, 1)))), alg_literal("), alg_nil())")));
        alg_root_top = rt_base;
        return ret_582;
    }
    alg_hold_top = rh_2372;
    Value v_member = alg_hold((or_slots[123] = alg_hold((or_slots[121] = alg_hold(alg_not_equal(alg_property(v_this, "CurrentClass"), alg_literal(""))), !alg_truthy(or_slots[121]) ? or_slots[121] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "VisibleSubprogram", (Value[]){v_name}, 1)))))), !alg_truthy(or_slots[123]) ? or_slots[123] : (alg_hold((or_slots[122] = alg_hold((q_41 = alg_hold(alg_property(v_this, "VisibleMethods")), alg_invoke(q_41, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))), alg_truthy(or_slots[122]) ? or_slots[122] : alg_hold((q_42 = alg_hold(alg_property(v_this, "VisibleFields")), alg_invoke(q_42, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))))));
    (void)v_member;
    alg_root(&v_member, 1);
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold((or_slots[124] = alg_hold(alg_not(v_shadowed)), !alg_truthy(or_slots[124]) ? or_slots[124] : alg_hold(alg_not(v_member)))))) {
        {
            int32_t rt_2408 = alg_root_top;
            int32_t rh_2409 = alg_hold_top;
            Value v_joining = alg_hold(alg_invoke(v_this, "JoiningBuiltin", (Value[]){v_name, v_arguments}, 2));
            (void)v_joining;
            alg_root(&v_joining, 1);
            alg_hold_top = rh_2409;
            if (alg_truthy(alg_hold(alg_not_equal(v_joining, alg_literal(""))))) {
                Value ret_583 = v_joining;
                alg_root_top = rt_base;
                return ret_583;
            }
            alg_hold_top = rh_2409;
            alg_root_top = rt_2408;
        }
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold((or_slots[125] = alg_hold(alg_not(v_shadowed)), !alg_truthy(or_slots[125]) ? or_slots[125] : alg_hold(alg_not(v_member)))))) {
        {
            int32_t rt_2410 = alg_root_top;
            int32_t rh_2411 = alg_hold_top;
            Value v_thebuiltin = alg_hold((q_43 = alg_hold(v_name), alg_invoke(v_this, "Builtin", (Value[]){q_43, alg_hold(alg_property(v_arguments, "Length"))}, 2)));
            (void)v_thebuiltin;
            alg_root(&v_thebuiltin, 1);
            alg_hold_top = rh_2411;
            if (alg_truthy(alg_hold(alg_not_equal(v_thebuiltin, alg_literal(""))))) {
                Value ret_584 = alg_hold(alg_add(alg_hold((q_44 = alg_hold(alg_add(v_thebuiltin, alg_char_value(40))), alg_add(q_44, v_joined))), alg_char_value(41)));
                alg_root_top = rt_base;
                return ret_584;
            }
            alg_hold_top = rh_2411;
            alg_root_top = rt_2410;
        }
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold((or_slots[126] = alg_hold(alg_not(v_shadowed)), !alg_truthy(or_slots[126]) ? or_slots[126] : alg_hold(alg_not(v_member)))))) {
        {
            int32_t rt_2412 = alg_root_top;
            int32_t rh_2413 = alg_hold_top;
            Value v_theconstructor = alg_hold(alg_invoke(v_this, "ConstructorFor", (Value[]){v_name, v_arguments, v_joined}, 3));
            (void)v_theconstructor;
            alg_root(&v_theconstructor, 1);
            alg_hold_top = rh_2413;
            if (alg_truthy(alg_hold(alg_not_equal(v_theconstructor, alg_literal(""))))) {
                Value ret_585 = v_theconstructor;
                alg_root_top = rt_base;
                return ret_585;
            }
            alg_hold_top = rh_2413;
            alg_root_top = rt_2412;
        }
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold((or_slots[129] = alg_hold((or_slots[128] = alg_hold((or_slots[127] = alg_hold(alg_invoke(alg_property(v_this, "Declared"), "Contains", (Value[]){v_name}, 1)), !alg_truthy(or_slots[127]) ? or_slots[127] : alg_hold(alg_not(v_shadowed)))), !alg_truthy(or_slots[128]) ? or_slots[128] : alg_hold(alg_not(v_member)))), !alg_truthy(or_slots[129]) ? or_slots[129] : alg_hold(alg_greater(alg_hold(alg_property(alg_hold(alg_invoke(v_this, "BuiltinCounts", (Value[]){v_name}, 1)), "Length")), alg_int(0))))))) {
        Value ret_586 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(alg_error("), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("No matching signature for "), v_name)), alg_char_value(46)))}, 1)))), alg_literal("), alg_nil())")));
        alg_root_top = rt_base;
        return ret_586;
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold((q_45 = alg_hold(alg_property(v_this, "VisibleClasses")), alg_invoke(q_45, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))) {
        Value ret_587 = alg_hold((q_46 = alg_hold(alg_invoke(v_this, "ClassHandle", (Value[]){v_name}, 1)), q_47 = alg_hold(v_arguments), alg_invoke(v_this, "Constructing", (Value[]){q_46, q_47, alg_hold(alg_property(v_theexpr, "ArgumentNames"))}, 3)));
        alg_root_top = rt_base;
        return ret_587;
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold((q_48 = alg_hold(alg_property(v_this, "VisibleObjects")), alg_invoke(q_48, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))) {
        Value ret_588 = alg_hold((q_49 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_singleton("), alg_hold(alg_invoke(v_this, "ClassHandle", (Value[]){v_name}, 1)))), alg_char_value(41))), q_50 = alg_hold(v_arguments), alg_invoke(v_this, "Calling", (Value[]){q_49, q_50, alg_hold(alg_property(v_theexpr, "ArgumentNames"))}, 3)));
        alg_root_top = rt_base;
        return ret_588;
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "AmbiguousImports"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_589 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(alg_error("), alg_hold(f_quotec(NULL, (Value[]){alg_hold((q_51 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name")), "Lexeme")))), alg_invoke(v_this, "AmbiguousMessage", (Value[]){q_51, alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "AmbiguousImports"), "Get", (Value[]){v_name}, 1))))}, 2)))}, 1)))), alg_literal("), alg_nil())")));
        alg_root_top = rt_base;
        return ret_589;
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(v_member)) {
        Value ret_590 = alg_hold((q_52 = alg_hold(alg_invoke(v_this, "ThisRef", NULL, 0)), q_53 = alg_hold(v_name), q_54 = alg_hold(v_arguments), alg_invoke(v_this, "Invoking", (Value[]){q_52, q_53, q_54, alg_hold(alg_property(v_theexpr, "ArgumentNames"))}, 4)));
        alg_root_top = rt_base;
        return ret_590;
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold((or_slots[132] = (alg_hold((or_slots[131] = alg_hold((or_slots[130] = alg_hold(alg_invoke(alg_property(v_this, "Declared"), "Contains", (Value[]){v_name}, 1)), alg_truthy(or_slots[130]) ? or_slots[130] : alg_hold((q_55 = alg_hold(alg_property(v_this, "Classes")), alg_invoke(q_55, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))), alg_truthy(or_slots[131]) ? or_slots[131] : alg_hold((q_56 = alg_hold(alg_property(v_this, "Objects")), alg_invoke(q_56, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1)))))), !alg_truthy(or_slots[132]) ? or_slots[132] : alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "ShadowNames"), "Contains", (Value[]){v_name}, 1)))))))) {
        Value ret_591 = alg_hold((q_57 = alg_hold(v_name), alg_invoke(v_this, "Missing", (Value[]){q_57, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name"))}, 2)));
        alg_root_top = rt_base;
        return ret_591;
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold((or_slots[133] = alg_hold(alg_invoke(alg_property(v_this, "Declared"), "Contains", (Value[]){v_name}, 1)), !alg_truthy(or_slots[133]) ? or_slots[133] : alg_hold(alg_invoke(v_this, "IsOverloadSet", (Value[]){v_name}, 1)))))) {
        Value ret_592 = alg_hold((q_58 = alg_hold(alg_invoke(v_this, "SetName", (Value[]){v_name}, 1)), q_59 = alg_hold(v_arguments), alg_invoke(v_this, "Calling", (Value[]){q_58, q_59, alg_hold(alg_property(v_theexpr, "ArgumentNames"))}, 3)));
        alg_root_top = rt_base;
        return ret_592;
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Declared"), "Contains", (Value[]){v_name}, 1)))) {
        {
            int32_t rh_2414 = alg_hold_top;
            if (alg_truthy(alg_hold(f_anynamed(NULL, (Value[]){alg_hold(alg_property(v_theexpr, "ArgumentNames"))}, 1)))) {
                Value ret_593 = alg_hold((q_60 = alg_hold(alg_invoke(v_this, "HandleName", (Value[]){v_name}, 1)), q_61 = alg_hold(v_arguments), alg_invoke(v_this, "Calling", (Value[]){q_60, q_61, alg_hold(alg_property(v_theexpr, "ArgumentNames"))}, 3)));
                alg_root_top = rt_base;
                return ret_593;
            }
            alg_hold_top = rh_2414;
            Value ret_594 = alg_hold(alg_add(alg_hold((q_62 = alg_hold(alg_add(alg_hold(alg_invoke(v_this, "FunctionName", (Value[]){v_name}, 1)), alg_literal("(NULL, "))), alg_add(q_62, alg_hold(alg_invoke(v_this, "ArgumentArray", (Value[]){v_arguments}, 1))))), alg_char_value(41)));
            alg_root_top = rt_base;
            return ret_594;
            alg_hold_top = rh_2414;
        }
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Globals"), "Contains", (Value[]){v_name}, 1)))) {
        Value ret_595 = alg_hold((q_63 = alg_hold(alg_invoke(v_this, "Read", (Value[]){v_name}, 1)), q_64 = alg_hold(v_arguments), alg_invoke(v_this, "Calling", (Value[]){q_63, q_64, alg_hold(alg_property(v_theexpr, "ArgumentNames"))}, 3)));
        alg_root_top = rt_base;
        return ret_595;
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold((or_slots[134] = alg_hold(alg_not(alg_property(v_this, "EmitTests"))), !alg_truthy(or_slots[134]) ? or_slots[134] : alg_hold(alg_invoke(v_this, "IsAssertion", (Value[]){v_name}, 1)))))) {
        Value ret_596 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(alg_error("), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_invoke(v_this, "MissingName", (Value[]){v_name}, 1))}, 1)))), alg_literal("), alg_nil())")));
        alg_root_top = rt_base;
        return ret_596;
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold(alg_not(v_shadowed)))) {
        {
            int32_t rt_2415 = alg_root_top;
            int32_t rh_2416 = alg_hold_top;
            Value v_counts = alg_hold(alg_invoke(v_this, "BuiltinCounts", (Value[]){v_name}, 1));
            (void)v_counts;
            alg_root(&v_counts, 1);
            alg_hold_top = rh_2416;
            if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(v_counts, "Length")), alg_int(0))))) {
                Value ret_597 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(alg_error("), alg_hold(f_quotec(NULL, (Value[]){alg_hold((q_65 = alg_hold(v_counts), alg_invoke(v_this, "CountsMessage", (Value[]){q_65, alg_hold(alg_property(v_arguments, "Length"))}, 2)))}, 1)))), alg_literal("), alg_nil())")));
                alg_root_top = rt_base;
                return ret_597;
            }
            alg_hold_top = rh_2416;
            alg_root_top = rt_2415;
        }
    }
    alg_hold_top = rh_2372;
    if (alg_truthy(alg_hold((or_slots[141] = alg_hold((or_slots[140] = alg_hold((or_slots[139] = alg_hold((or_slots[138] = alg_hold((or_slots[137] = alg_hold((or_slots[136] = alg_hold((or_slots[135] = alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Contains", (Value[]){v_name}, 1)))), !alg_truthy(or_slots[135]) ? or_slots[135] : alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Globals"), "Contains", (Value[]){v_name}, 1)))))), !alg_truthy(or_slots[136]) ? or_slots[136] : alg_hold(alg_not(alg_hold((q_66 = alg_hold(alg_property(v_this, "Classes")), alg_invoke(q_66, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))))), !alg_truthy(or_slots[137]) ? or_slots[137] : alg_hold(alg_not(alg_hold((q_67 = alg_hold(alg_property(v_this, "Objects")), alg_invoke(q_67, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))))), !alg_truthy(or_slots[138]) ? or_slots[138] : alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "Declared"), "Contains", (Value[]){v_name}, 1)))))), !alg_truthy(or_slots[139]) ? or_slots[139] : alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "EnumTypes"), "Contains", (Value[]){v_name}, 1)))))), !alg_truthy(or_slots[140]) ? or_slots[140] : alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "EnumMembers"), "Contains", (Value[]){v_name}, 1)))))), !alg_truthy(or_slots[141]) ? or_slots[141] : alg_hold(alg_not(alg_hold(alg_invoke(alg_property(v_this, "AmbiguousMembers"), "Contains", (Value[]){v_name}, 1)))))))) {
        Value ret_598 = alg_hold((q_68 = alg_hold(v_name), alg_invoke(v_this, "Missing", (Value[]){q_68, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Callee")), "Name"))}, 2)));
        alg_root_top = rt_base;
        return ret_598;
    }
    alg_hold_top = rh_2372;
    (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("A call to '"), v_name)), alg_char_value(39)))}, 1)));
    alg_hold_top = rh_2372;
    Value ret_599 = alg_nil();
    alg_root_top = rt_base;
    return ret_599;
}

static Value m_cemitter_visitlogical_1_logicalexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "LogicalExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2417 = alg_hold_top;
    Value v_slot = alg_nil();
    (void)v_slot;
    alg_root(&v_slot, 1);
    alg_hold_top = rh_2417;
    Value v_test = alg_nil();
    (void)v_test;
    alg_root(&v_test, 1);
    alg_hold_top = rh_2417;
    Value v_left = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Left"))}, 1));
    (void)v_left;
    alg_root(&v_left, 1);
    alg_hold_top = rh_2417;
    Value v_right = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Right"))}, 1));
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_2417;
    (void)((v_slot = alg_hold(alg_add(alg_hold(alg_add(alg_literal("or_slots["), alg_hold(alg_str(alg_property(v_this, "Logicals"))))), alg_char_value(93)))));
    alg_hold_top = rh_2417;
    (void)(alg_set_property(v_this, "Logicals", alg_hold(alg_add(alg_property(v_this, "Logicals"), alg_int(1)))));
    alg_hold_top = rh_2417;
    (void)((v_test = alg_literal("!alg_truthy(")));
    alg_hold_top = rh_2417;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Op")), "TypeOfToken")), alg_equal(q_0, e_tokentype_tokenVor))))) {
        (void)((v_test = alg_literal("alg_truthy(")));
    }
    alg_hold_top = rh_2417;
    Value ret_600 = alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(40), v_slot)), alg_literal(" = "))), alg_add(q_1, v_left))), alg_literal(", "))), alg_add(q_2, v_test))), alg_add(q_3, v_slot))), alg_literal(") ? "))), alg_add(q_4, v_slot))), alg_literal(" : "))), alg_add(q_5, v_right))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_600;
    alg_hold_top = rh_2417;
    Value ret_601 = alg_nil();
    alg_root_top = rt_base;
    return ret_601;
}

static Value m_cemitter_boundargument_3_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_called = args[0];
    (void)v_called;
    alg_root(&v_called, 1);
    Value v_types = args[1];
    (void)v_types;
    alg_root(&v_types, 1);
    Value v_i = alg_widen(args[2], "Integer");
    (void)v_i;
    alg_root(&v_i, 1);
    int32_t rh_2418 = alg_hold_top;
    Value v_slot = alg_hold(alg_add(alg_hold(alg_add(alg_literal("args["), alg_hold(alg_str(v_i)))), alg_char_value(93)));
    (void)v_slot;
    alg_root(&v_slot, 1);
    alg_hold_top = rh_2418;
    if (alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_greater_equal(q_0, alg_hold(alg_property(v_types, "Length"))))))) {
        Value ret_602 = v_slot;
        alg_root_top = rt_base;
        return ret_602;
    }
    alg_hold_top = rh_2418;
    Value v_declared = alg_hold(alg_str(alg_hold(alg_subscript_get(v_types, v_i))));
    (void)v_declared;
    alg_root(&v_declared, 1);
    alg_hold_top = rh_2418;
    if (alg_truthy(alg_hold((or_slots[142] = alg_hold(alg_equal(v_declared, alg_literal(""))), alg_truthy(or_slots[142]) ? or_slots[142] : alg_hold(alg_equal(v_declared, alg_literal("Any"))))))) {
        Value ret_603 = v_slot;
        alg_root_top = rt_base;
        return ret_603;
    }
    alg_hold_top = rh_2418;
    Value ret_604 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_param_of("), v_slot)), alg_literal(", "))), alg_add(q_1, alg_hold(f_quotec(NULL, (Value[]){v_declared}, 1))))), alg_literal(", "))), alg_add(q_2, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(v_called))}, 1))))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_604;
    alg_hold_top = rh_2418;
    Value ret_605 = alg_nil();
    alg_root_top = rt_base;
    return ret_605;
}

static Value m_cemitter_reportedname_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = args[0];
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2419 = alg_hold_top;
    Value v_written = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))));
    (void)v_written;
    alg_root(&v_written, 1);
    alg_hold_top = rh_2419;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "CurrentClass"), alg_literal(""))))) {
        Value ret_606 = alg_hold((q_0 = alg_hold(alg_add(alg_property(v_this, "CurrentClass"), alg_char_value(46))), alg_add(q_0, v_written)));
        alg_root_top = rt_base;
        return ret_606;
    }
    alg_hold_top = rh_2419;
    Value ret_607 = v_written;
    alg_root_top = rt_base;
    return ret_607;
    alg_hold_top = rh_2419;
    Value ret_608 = alg_nil();
    alg_root_top = rt_base;
    return ret_608;
}

static Value m_cemitter_allliterals_1_collectionexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "CollectionExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2420 = alg_hold_top;
    {
        int32_t rt_2421 = alg_root_top;
        Value loop_609 = alg_iterable(alg_hold(alg_property(v_theexpr, "Values")));
        (void)loop_609;
        alg_root(&loop_609, 1);
        for (int32_t at_609 = 0; alg_iterable_more(loop_609, at_609); at_609++) {
            alg_safe_point();
            int32_t rt_2422 = alg_root_top;
            Value v_value = alg_iterable_at(loop_609, at_609);
            (void)v_value;
            alg_root(&v_value, 1);
            if (alg_truthy(alg_hold(alg_not((alg_is_class(v_value, k_literalexpr)))))) {
                Value ret_610 = alg_bool(false);
                alg_root_top = rt_base;
                return ret_610;
            }
            alg_root_top = rt_2422;
        }
        alg_root_top = rt_2421;
    }
    alg_hold_top = rh_2420;
    if (alg_truthy(alg_hold(alg_property(v_theexpr, "IsMap")))) {
        {
            int32_t rt_2423 = alg_root_top;
            Value loop_611 = alg_iterable(alg_hold(alg_property(v_theexpr, "Keys")));
            (void)loop_611;
            alg_root(&loop_611, 1);
            for (int32_t at_611 = 0; alg_iterable_more(loop_611, at_611); at_611++) {
                alg_safe_point();
                int32_t rt_2424 = alg_root_top;
                Value v_key = alg_iterable_at(loop_611, at_611);
                (void)v_key;
                alg_root(&v_key, 1);
                if (alg_truthy(alg_hold(alg_not((alg_is_class(v_key, k_literalexpr)))))) {
                    Value ret_612 = alg_bool(false);
                    alg_root_top = rt_base;
                    return ret_612;
                }
                alg_root_top = rt_2424;
            }
            alg_root_top = rt_2423;
        }
    }
    alg_hold_top = rh_2420;
    Value ret_613 = alg_bool(true);
    alg_root_top = rt_base;
    return ret_613;
    alg_hold_top = rh_2420;
    Value ret_614 = alg_nil();
    alg_root_top = rt_base;
    return ret_614;
}

static Value m_cemitter_visitcollectionexpr_1_collectionexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "CollectionExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2425 = alg_hold_top;
    Value v_built = alg_nil();
    (void)v_built;
    alg_root(&v_built, 1);
    alg_hold_top = rh_2425;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Values")), "Length")), alg_greater(q_0, (alg_declared(d_hoistVabove, "HOIST_ABOVE"), v_hoistVabove)))))) {
        {
            int32_t rh_2426 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_invoke(v_this, "AllLiterals", (Value[]){v_theexpr}, 1)))) {
                Value ret_615 = alg_hold(alg_invoke(v_this, "HoistedCollection", (Value[]){v_theexpr}, 1));
                alg_root_top = rt_base;
                return ret_615;
            }
            alg_hold_top = rh_2426;
            Value ret_616 = alg_hold(alg_invoke(v_this, "ComputedCollection", (Value[]){v_theexpr}, 1));
            alg_root_top = rt_base;
            return ret_616;
            alg_hold_top = rh_2426;
        }
    }
    alg_hold_top = rh_2425;
    Value v_operands = alg_hold(alg_list());
    (void)v_operands;
    alg_root(&v_operands, 1);
    alg_hold_top = rh_2425;
    Value v_texts = alg_hold(alg_list());
    (void)v_texts;
    alg_root(&v_texts, 1);
    alg_hold_top = rh_2425;
    {
        int32_t rt_2427 = alg_root_top;
        int32_t rh_2428 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2428;
        {
            int32_t rh_2429 = alg_hold_top;
            for (; (alg_hold_top = rh_2429, alg_truthy(alg_hold((q_1 = alg_hold(v_i), alg_less(q_1, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Values")), "Length"))))))); (alg_hold_top = rh_2429, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rt_2430 = alg_root_top;
                    int32_t rh_2431 = alg_hold_top;
                    if (alg_truthy(alg_hold(alg_property(v_theexpr, "IsMap")))) {
                        {
                            int32_t rt_2432 = alg_root_top;
                            int32_t rh_2433 = alg_hold_top;
                            Value v_key = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold((q_2 = alg_hold(alg_property(v_theexpr, "Keys")), alg_subscript_get(q_2, v_i)))}, 1));
                            (void)v_key;
                            alg_root(&v_key, 1);
                            alg_hold_top = rh_2433;
                            (void)(alg_hold((q_4 = alg_hold(v_operands), alg_invoke(q_4, "Add", (Value[]){alg_hold((q_3 = alg_hold(alg_property(v_theexpr, "Keys")), alg_subscript_get(q_3, v_i)))}, 1))));
                            alg_hold_top = rh_2433;
                            (void)(alg_hold(alg_invoke(v_texts, "Add", (Value[]){v_key}, 1)));
                            alg_hold_top = rh_2433;
                            alg_root_top = rt_2432;
                        }
                    }
                    alg_hold_top = rh_2431;
                    Value v_element = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold((q_5 = alg_hold(alg_property(v_theexpr, "Values")), alg_subscript_get(q_5, v_i)))}, 1));
                    (void)v_element;
                    alg_root(&v_element, 1);
                    alg_hold_top = rh_2431;
                    (void)(alg_hold((q_7 = alg_hold(v_operands), alg_invoke(q_7, "Add", (Value[]){alg_hold((q_6 = alg_hold(alg_property(v_theexpr, "Values")), alg_subscript_get(q_6, v_i)))}, 1))));
                    alg_hold_top = rh_2431;
                    (void)(alg_hold(alg_invoke(v_texts, "Add", (Value[]){v_element}, 1)));
                    alg_hold_top = rh_2431;
                    alg_root_top = rt_2430;
                }
            }
        }
        alg_hold_top = rh_2428;
        alg_root_top = rt_2427;
    }
    alg_hold_top = rh_2425;
    Value v_order = alg_hold(alg_invoke(v_this, "InOrder", (Value[]){v_operands, v_texts}, 2));
    (void)v_order;
    alg_root(&v_order, 1);
    alg_hold_top = rh_2425;
    if (alg_truthy(alg_hold(alg_property(v_theexpr, "IsMap")))) {
        {
            int32_t rh_2434 = alg_hold_top;
            (void)((v_built = alg_literal("alg_hold(alg_map())")));
            alg_hold_top = rh_2434;
            {
                int32_t rt_2435 = alg_root_top;
                int32_t rh_2436 = alg_hold_top;
                Value v_i = alg_int(0);
                (void)v_i;
                alg_root(&v_i, 1);
                alg_hold_top = rh_2436;
                {
                    int32_t rh_2437 = alg_hold_top;
                    for (; (alg_hold_top = rh_2437, alg_truthy(alg_hold((q_8 = alg_hold(v_i), alg_less(q_8, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Keys")), "Length"))))))); (alg_hold_top = rh_2437, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                        alg_safe_point();
                        (void)((v_built = alg_hold(alg_add(alg_hold((q_12 = alg_hold(alg_add(alg_hold((q_10 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_map_keep("), v_built)), alg_literal(", "))), alg_add(q_10, alg_hold(alg_str(alg_hold((q_9 = alg_hold(v_order), alg_subscript_get(q_9, alg_hold(alg_add(alg_hold(alg_multiply(v_i, alg_int(2))), alg_int(1))))))))))), alg_literal(", "))), alg_add(q_12, alg_hold(alg_str(alg_hold((q_11 = alg_hold(v_order), alg_subscript_get(q_11, alg_hold(alg_add(alg_hold(alg_multiply(v_i, alg_int(2))), alg_int(2))))))))))), alg_char_value(41)))));
                    }
                }
                alg_hold_top = rh_2436;
                alg_root_top = rt_2435;
            }
            alg_hold_top = rh_2434;
            Value ret_617 = alg_hold(alg_invoke(v_this, "Sequenced", (Value[]){v_order, v_built}, 2));
            alg_root_top = rt_base;
            return ret_617;
            alg_hold_top = rh_2434;
        }
    }
    alg_hold_top = rh_2425;
    (void)((v_built = alg_literal("alg_hold(alg_list())")));
    alg_hold_top = rh_2425;
    {
        int32_t rt_2438 = alg_root_top;
        int32_t rh_2439 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2439;
        {
            int32_t rh_2440 = alg_hold_top;
            for (; (alg_hold_top = rh_2440, alg_truthy(alg_hold((q_13 = alg_hold(v_i), alg_less(q_13, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Values")), "Length"))))))); (alg_hold_top = rh_2440, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                (void)((v_built = alg_hold(alg_add(alg_hold((q_15 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_list_keep("), v_built)), alg_literal(", "))), alg_add(q_15, alg_hold(alg_str(alg_hold((q_14 = alg_hold(v_order), alg_subscript_get(q_14, alg_hold(alg_add(v_i, alg_int(1))))))))))), alg_char_value(41)))));
            }
        }
        alg_hold_top = rh_2439;
        alg_root_top = rt_2438;
    }
    alg_hold_top = rh_2425;
    Value ret_618 = alg_hold(alg_invoke(v_this, "Sequenced", (Value[]){v_order, v_built}, 2));
    alg_root_top = rt_base;
    return ret_618;
    alg_hold_top = rh_2425;
    Value ret_619 = alg_nil();
    alg_root_top = rt_base;
    return ret_619;
}

static Value m_cemitter_hoistedcollection_1_collectionexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "CollectionExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2441 = alg_hold_top;
    Value v_symbol = alg_nil();
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    alg_hold_top = rh_2441;
    (void)((v_symbol = alg_hold(alg_add(alg_literal("lit_"), alg_hold(alg_str(alg_property(v_this, "Loops")))))));
    alg_hold_top = rh_2441;
    (void)(alg_set_property(v_this, "Loops", alg_hold(alg_add(alg_property(v_this, "Loops"), alg_int(1)))));
    alg_hold_top = rh_2441;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Declarations")), alg_invoke(q_0, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("static Value "), v_symbol)), alg_literal("(void);"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2441;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_1, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("static Value "), v_symbol)), alg_literal("(void) {"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2441;
    if (alg_truthy(alg_hold(alg_property(v_theexpr, "IsMap")))) {
        {
            int32_t rh_2442 = alg_hold_top;
            (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_2, "Append", (Value[]){alg_hold(alg_add(alg_literal("    Value it = alg_map();"), alg_char_value(10)))}, 1))));
            alg_hold_top = rh_2442;
            {
                int32_t rt_2443 = alg_root_top;
                int32_t rh_2444 = alg_hold_top;
                Value v_i = alg_int(0);
                (void)v_i;
                alg_root(&v_i, 1);
                alg_hold_top = rh_2444;
                {
                    int32_t rh_2445 = alg_hold_top;
                    for (; (alg_hold_top = rh_2445, alg_truthy(alg_hold((q_3 = alg_hold(v_i), alg_less(q_3, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Keys")), "Length"))))))); (alg_hold_top = rh_2445, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                        alg_safe_point();
                        (void)(alg_hold((q_7 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_7, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    it = alg_map_keep(it, "), alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold((q_4 = alg_hold(alg_property(v_theexpr, "Keys")), alg_subscript_get(q_4, v_i)))}, 1)))), alg_literal(", "))), alg_add(q_6, alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold((q_5 = alg_hold(alg_property(v_theexpr, "Values")), alg_subscript_get(q_5, v_i)))}, 1))))), alg_literal(");"))), alg_char_value(10)))}, 1))));
                    }
                }
                alg_hold_top = rh_2444;
                alg_root_top = rt_2443;
            }
            alg_hold_top = rh_2442;
        }
    } else {
        {
            int32_t rh_2446 = alg_hold_top;
            (void)(alg_hold((q_8 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_8, "Append", (Value[]){alg_hold(alg_add(alg_literal("    Value it = alg_list();"), alg_char_value(10)))}, 1))));
            alg_hold_top = rh_2446;
            {
                int32_t rt_2447 = alg_root_top;
                Value loop_620 = alg_iterable(alg_hold(alg_property(v_theexpr, "Values")));
                (void)loop_620;
                alg_root(&loop_620, 1);
                for (int32_t at_620 = 0; alg_iterable_more(loop_620, at_620); at_620++) {
                    alg_safe_point();
                    int32_t rt_2448 = alg_root_top;
                    Value v_thevalue = alg_iterable_at(loop_620, at_620);
                    (void)v_thevalue;
                    alg_root(&v_thevalue, 1);
                    (void)(alg_hold((q_9 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_9, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("    it = alg_list_keep(it, "), alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){v_thevalue}, 1)))), alg_literal(");"))), alg_char_value(10)))}, 1))));
                    alg_root_top = rt_2448;
                }
                alg_root_top = rt_2447;
            }
            alg_hold_top = rh_2446;
        }
    }
    alg_hold_top = rh_2441;
    (void)(alg_hold((q_10 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_10, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("    return it;"), alg_char_value(10))), alg_char_value(125))), alg_char_value(10))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2441;
    Value ret_621 = alg_hold(alg_add(v_symbol, alg_literal("()")));
    alg_root_top = rt_base;
    return ret_621;
    alg_hold_top = rh_2441;
    Value ret_622 = alg_nil();
    alg_root_top = rt_base;
    return ret_622;
}

static Value m_cemitter_computedcollection_1_collectionexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20, q_21, q_22;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "CollectionExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2449 = alg_hold_top;
    Value v_symbol = alg_nil();
    (void)v_symbol;
    alg_root(&v_symbol, 1);
    alg_hold_top = rh_2449;
    Value v_joined = alg_nil();
    (void)v_joined;
    alg_root(&v_joined, 1);
    alg_hold_top = rh_2449;
    (void)((v_symbol = alg_hold(alg_add(alg_literal("lit_"), alg_hold(alg_str(alg_property(v_this, "Loops")))))));
    alg_hold_top = rh_2449;
    (void)(alg_set_property(v_this, "Loops", alg_hold(alg_add(alg_property(v_this, "Loops"), alg_int(1)))));
    alg_hold_top = rh_2449;
    (void)((v_joined = alg_literal("")));
    alg_hold_top = rh_2449;
    Value v_raw = alg_hold(alg_list());
    (void)v_raw;
    alg_root(&v_raw, 1);
    alg_hold_top = rh_2449;
    Value v_operands = alg_hold(alg_list());
    (void)v_operands;
    alg_root(&v_operands, 1);
    alg_hold_top = rh_2449;
    {
        int32_t rt_2450 = alg_root_top;
        int32_t rh_2451 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2451;
        {
            int32_t rh_2452 = alg_hold_top;
            for (; (alg_hold_top = rh_2452, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Values")), "Length"))))))); (alg_hold_top = rh_2452, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_2453 = alg_hold_top;
                    if (alg_truthy(alg_hold(alg_property(v_theexpr, "IsMap")))) {
                        {
                            int32_t rh_2454 = alg_hold_top;
                            (void)(alg_hold((q_2 = alg_hold(v_raw), alg_invoke(q_2, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold((q_1 = alg_hold(alg_property(v_theexpr, "Keys")), alg_subscript_get(q_1, v_i)))}, 1))}, 1))));
                            alg_hold_top = rh_2454;
                            (void)(alg_hold((q_4 = alg_hold(v_operands), alg_invoke(q_4, "Add", (Value[]){alg_hold((q_3 = alg_hold(alg_property(v_theexpr, "Keys")), alg_subscript_get(q_3, v_i)))}, 1))));
                            alg_hold_top = rh_2454;
                        }
                    }
                    alg_hold_top = rh_2453;
                    (void)(alg_hold((q_6 = alg_hold(v_raw), alg_invoke(q_6, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold((q_5 = alg_hold(alg_property(v_theexpr, "Values")), alg_subscript_get(q_5, v_i)))}, 1))}, 1))));
                    alg_hold_top = rh_2453;
                    (void)(alg_hold((q_8 = alg_hold(v_operands), alg_invoke(q_8, "Add", (Value[]){alg_hold((q_7 = alg_hold(alg_property(v_theexpr, "Values")), alg_subscript_get(q_7, v_i)))}, 1))));
                    alg_hold_top = rh_2453;
                }
            }
        }
        alg_hold_top = rh_2451;
        alg_root_top = rt_2450;
    }
    alg_hold_top = rh_2449;
    Value v_order = alg_hold(alg_invoke(v_this, "InOrder", (Value[]){v_operands, v_raw}, 2));
    (void)v_order;
    alg_root(&v_order, 1);
    alg_hold_top = rh_2449;
    Value v_emitted = alg_hold(alg_invoke(v_this, "OrderedTexts", (Value[]){v_order}, 1));
    (void)v_emitted;
    alg_root(&v_emitted, 1);
    alg_hold_top = rh_2449;
    {
        int32_t rt_2455 = alg_root_top;
        int32_t rh_2456 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2456;
        {
            int32_t rh_2457 = alg_hold_top;
            for (; (alg_hold_top = rh_2457, alg_truthy(alg_hold((q_9 = alg_hold(v_i), alg_less(q_9, alg_hold(alg_property(v_emitted, "Length"))))))); (alg_hold_top = rh_2457, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_2458 = alg_hold_top;
                    if (alg_truthy(alg_hold(alg_greater(v_i, alg_int(0))))) {
                        (void)((v_joined = alg_hold(alg_add(v_joined, alg_literal(", ")))));
                    }
                    alg_hold_top = rh_2458;
                    (void)((v_joined = alg_hold((q_10 = alg_hold(v_joined), alg_add(q_10, alg_hold(alg_str(alg_hold(alg_subscript_get(v_emitted, v_i)))))))));
                    alg_hold_top = rh_2458;
                }
            }
        }
        alg_hold_top = rh_2456;
        alg_root_top = rt_2455;
    }
    alg_hold_top = rh_2449;
    (void)(alg_hold((q_11 = alg_hold(alg_property(v_this, "Declarations")), alg_invoke(q_11, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("static Value "), v_symbol)), alg_literal("(Value *e);"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2449;
    (void)(alg_hold((q_12 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_12, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("static Value "), v_symbol)), alg_literal("(Value *e) {"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2449;
    if (alg_truthy(alg_hold(alg_property(v_theexpr, "IsMap")))) {
        {
            int32_t rh_2459 = alg_hold_top;
            (void)(alg_hold((q_13 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_13, "Append", (Value[]){alg_hold(alg_add(alg_literal("    Value it = alg_map();"), alg_char_value(10)))}, 1))));
            alg_hold_top = rh_2459;
            {
                int32_t rt_2460 = alg_root_top;
                int32_t rh_2461 = alg_hold_top;
                Value v_i = alg_int(0);
                (void)v_i;
                alg_root(&v_i, 1);
                alg_hold_top = rh_2461;
                {
                    int32_t rh_2462 = alg_hold_top;
                    for (; (alg_hold_top = rh_2462, alg_truthy(alg_hold((q_14 = alg_hold(v_i), alg_less(q_14, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Values")), "Length"))))))); (alg_hold_top = rh_2462, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                        alg_safe_point();
                        (void)(alg_hold((q_16 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_16, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_15 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    it = alg_map_keep(it, e["), alg_hold(alg_str(alg_hold(alg_multiply(v_i, alg_int(2))))))), alg_literal("], e["))), alg_add(q_15, alg_hold(alg_str(alg_hold(alg_add(alg_hold(alg_multiply(v_i, alg_int(2))), alg_int(1)))))))), alg_literal("]);"))), alg_char_value(10)))}, 1))));
                    }
                }
                alg_hold_top = rh_2461;
                alg_root_top = rt_2460;
            }
            alg_hold_top = rh_2459;
        }
    } else {
        {
            int32_t rh_2463 = alg_hold_top;
            (void)(alg_hold((q_17 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_17, "Append", (Value[]){alg_hold(alg_add(alg_literal("    Value it = alg_list();"), alg_char_value(10)))}, 1))));
            alg_hold_top = rh_2463;
            {
                int32_t rt_2464 = alg_root_top;
                int32_t rh_2465 = alg_hold_top;
                Value v_i = alg_int(0);
                (void)v_i;
                alg_root(&v_i, 1);
                alg_hold_top = rh_2465;
                {
                    int32_t rh_2466 = alg_hold_top;
                    for (; (alg_hold_top = rh_2466, alg_truthy(alg_hold((q_18 = alg_hold(v_i), alg_less(q_18, alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Values")), "Length"))))))); (alg_hold_top = rh_2466, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                        alg_safe_point();
                        (void)(alg_hold((q_19 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_19, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("    it = alg_list_keep(it, e["), alg_hold(alg_str(v_i)))), alg_literal("]);"))), alg_char_value(10)))}, 1))));
                    }
                }
                alg_hold_top = rh_2465;
                alg_root_top = rt_2464;
            }
            alg_hold_top = rh_2463;
        }
    }
    alg_hold_top = rh_2449;
    (void)(alg_hold((q_20 = alg_hold(alg_property(v_this, "Functions")), alg_invoke(q_20, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("    return it;"), alg_char_value(10))), alg_char_value(125))), alg_char_value(10))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2449;
    Value ret_623 = alg_hold((q_22 = alg_hold(v_order), alg_invoke(v_this, "Sequenced", (Value[]){q_22, alg_hold(alg_add(alg_hold((q_21 = alg_hold(alg_add(v_symbol, alg_literal("((Value[]){"))), alg_add(q_21, v_joined))), alg_literal("})")))}, 2)));
    alg_root_top = rt_base;
    return ret_623;
    alg_hold_top = rh_2449;
    Value ret_624 = alg_nil();
    alg_root_top = rt_base;
    return ret_624;
}

static Value m_cemitter_visitsubscriptexpr_1_subscriptexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "SubscriptExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2467 = alg_hold_top;
    Value v_obj = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
    (void)v_obj;
    alg_root(&v_obj, 1);
    alg_hold_top = rh_2467;
    Value v_index = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1));
    (void)v_index;
    alg_root(&v_index, 1);
    alg_hold_top = rh_2467;
    Value v_order = alg_hold((q_1 = alg_hold((q_0 = alg_hold(alg_property(v_theexpr, "Obj")), alg_list_keep(alg_list_keep(alg_hold(alg_list()), q_0), alg_hold(alg_property(v_theexpr, "Index"))))), alg_invoke(v_this, "InOrder", (Value[]){q_1, alg_hold(alg_list_keep(alg_list_keep(alg_hold(alg_list()), v_obj), v_index))}, 2)));
    (void)v_order;
    alg_root(&v_order, 1);
    alg_hold_top = rh_2467;
    Value ret_625 = alg_hold((q_3 = alg_hold(v_order), alg_invoke(v_this, "Sequenced", (Value[]){q_3, alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_subscript_get("), alg_hold(alg_str(alg_hold(alg_subscript_get(v_order, alg_int(1))))))), alg_literal(", "))), alg_add(q_2, alg_hold(alg_str(alg_hold(alg_subscript_get(v_order, alg_int(2)))))))), alg_char_value(41)))}, 2)));
    alg_root_top = rt_base;
    return ret_625;
    alg_hold_top = rh_2467;
    Value ret_626 = alg_nil();
    alg_root_top = rt_base;
    return ret_626;
}

static Value m_cemitter_visitsetsubscriptexpr_1_setsubscriptexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "SetSubscriptExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2468 = alg_hold_top;
    Value v_obj = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
    (void)v_obj;
    alg_root(&v_obj, 1);
    alg_hold_top = rh_2468;
    Value v_index = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Index"))}, 1));
    (void)v_index;
    alg_root(&v_index, 1);
    alg_hold_top = rh_2468;
    Value v_value = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_2468;
    Value v_order = alg_hold((q_2 = alg_hold((q_0 = alg_hold(alg_property(v_theexpr, "Obj")), q_1 = alg_hold(alg_property(v_theexpr, "Index")), alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), q_0), q_1), alg_hold(alg_property(v_theexpr, "Value"))))), alg_invoke(v_this, "InOrder", (Value[]){q_2, alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), v_obj), v_index), v_value))}, 2)));
    (void)v_order;
    alg_root(&v_order, 1);
    alg_hold_top = rh_2468;
    Value ret_627 = alg_hold((q_5 = alg_hold(v_order), alg_invoke(v_this, "Sequenced", (Value[]){q_5, alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_subscript_set("), alg_hold(alg_str(alg_hold(alg_subscript_get(v_order, alg_int(1))))))), alg_literal(", "))), alg_add(q_3, alg_hold(alg_str(alg_hold(alg_subscript_get(v_order, alg_int(2)))))))), alg_literal(", "))), alg_add(q_4, alg_hold(alg_str(alg_hold(alg_subscript_get(v_order, alg_int(3)))))))), alg_char_value(41)))}, 2)));
    alg_root_top = rt_base;
    return ret_627;
    alg_hold_top = rh_2468;
    Value ret_628 = alg_nil();
    alg_root_top = rt_base;
    return ret_628;
}

static Value m_cemitter_unitvalue_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_written = alg_widen(args[0], "String");
    (void)v_written;
    alg_root(&v_written, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_2469 = alg_hold_top;
    Value v_unit = alg_nil();
    (void)v_unit;
    alg_root(&v_unit, 1);
    alg_hold_top = rh_2469;
    (void)((v_unit = alg_hold(alg_invoke(v_this, "UnitSpelled", (Value[]){v_written}, 1))));
    alg_hold_top = rh_2469;
    if (alg_truthy(alg_hold((or_slots[143] = alg_hold(alg_invoke(alg_property(v_this, "UnitExports"), "Contains", (Value[]){v_unit}, 1)), !alg_truthy(or_slots[143]) ? or_slots[143] : alg_hold(alg_not(alg_hold((q_0 = alg_hold((alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "UnitExports"), "Get", (Value[]){v_unit}, 1), ALG_KIND_SET, "Set")))), alg_invoke(q_0, "Contains", (Value[]){v_name}, 1))))))))) {
        Value ret_629 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(alg_error("), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined name '"), v_name)), alg_literal("' in unit '"))), alg_add(q_1, v_written))), alg_literal("'.")))}, 1)))), alg_literal("), alg_nil())")));
        alg_root_top = rt_base;
        return ret_629;
    }
    alg_hold_top = rh_2469;
    if (alg_truthy(alg_hold(alg_equal(v_unit, alg_literal("System"))))) {
        (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_written)), alg_char_value(46))), alg_add(q_2, v_name))), alg_literal("' as a value")))}, 1)));
    }
    alg_hold_top = rh_2469;
    Value v_saved = alg_property(v_this, "Renames");
    (void)v_saved;
    alg_root(&v_saved, 1);
    alg_hold_top = rh_2469;
    (void)(alg_set_property(v_this, "Renames", alg_hold(alg_invoke(v_this, "RenamesOf", (Value[]){v_unit, v_name}, 2))));
    alg_hold_top = rh_2469;
    Value v_built = alg_literal("");
    (void)v_built;
    alg_root(&v_built, 1);
    alg_hold_top = rh_2469;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "EnumMembers"), "Contains", (Value[]){v_name}, 1)))) {
        (void)((v_built = alg_hold((q_3 = alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "EnumMembers"), "Get", (Value[]){v_name}, 1)))), alg_invoke(v_this, "EnumMemberName", (Value[]){q_3, v_name}, 2)))));
    } else {
        if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "EnumTypes"), "Contains", (Value[]){v_name}, 1)))) {
            (void)((v_built = alg_hold(alg_invoke(v_this, "EnumTypeName", (Value[]){v_name}, 1))));
        } else {
            if (alg_truthy(alg_hold(alg_invoke(v_this, "SingletonDeclaredIn", (Value[]){v_unit, v_name}, 2)))) {
                (void)((v_built = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_singleton("), alg_hold(alg_invoke(v_this, "ClassHandle", (Value[]){v_name}, 1)))), alg_char_value(41)))));
            } else {
                if (alg_truthy(alg_hold(alg_invoke(v_this, "ClassDeclaredIn", (Value[]){v_unit, v_name}, 2)))) {
                    (void)((v_built = alg_hold(alg_invoke(v_this, "ClassHandle", (Value[]){v_name}, 1))));
                } else {
                    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Declared"), "Contains", (Value[]){v_name}, 1)))) {
                        (void)((v_built = alg_hold(alg_invoke(v_this, "SubprogramValue", (Value[]){v_name}, 1))));
                    } else {
                        if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Globals"), "Contains", (Value[]){v_name}, 1)))) {
                            (void)((v_built = alg_hold((q_4 = alg_hold(v_name), alg_invoke(v_this, "Guarded", (Value[]){q_4, alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_name}, 1))}, 2)))));
                        }
                    }
                }
            }
        }
    }
    alg_hold_top = rh_2469;
    (void)(alg_set_property(v_this, "Renames", v_saved));
    alg_hold_top = rh_2469;
    if (alg_truthy(alg_hold(alg_not_equal(v_built, alg_literal(""))))) {
        Value ret_630 = v_built;
        alg_root_top = rt_base;
        return ret_630;
    }
    alg_hold_top = rh_2469;
    (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_written)), alg_char_value(46))), alg_add(q_5, v_name))), alg_literal("' as a value")))}, 1)));
    alg_hold_top = rh_2469;
    Value ret_631 = alg_literal("");
    alg_root_top = rt_base;
    return ret_631;
    alg_hold_top = rh_2469;
    Value ret_632 = alg_nil();
    alg_root_top = rt_base;
    return ret_632;
}

static Value m_cemitter_visitgetexpr_1_getexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "GetExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2470 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal(""))))) {
        Value ret_633 = alg_hold((q_0 = alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Unit")))), alg_invoke(v_this, "UnitValue", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 2)));
        alg_root_top = rt_base;
        return ret_633;
    }
    alg_hold_top = rh_2470;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Extension")))), alg_literal(""))))) {
        Value ret_634 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_property_or("), alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)))), alg_literal(", "))), alg_add(q_1, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1))))), alg_literal(", "))), alg_add(q_2, alg_hold(alg_invoke(v_this, "ExtensionValue", (Value[]){v_theexpr}, 1))))), alg_char_value(41)));
        alg_root_top = rt_base;
        return ret_634;
    }
    alg_hold_top = rh_2470;
    Value ret_635 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_property("), alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1)))), alg_literal(", "))), alg_add(q_3, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1))))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_635;
    alg_hold_top = rh_2470;
    Value ret_636 = alg_nil();
    alg_root_top = rt_base;
    return ret_636;
}

static Value m_cemitter_visitsetexpr_1_setexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "SetExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2471 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_theexpr, "Unit")), alg_literal(""))))) {
        {
            int32_t rt_2472 = alg_root_top;
            int32_t rh_2473 = alg_hold_top;
            Value v_written = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
            (void)v_written;
            alg_root(&v_written, 1);
            alg_hold_top = rh_2473;
            Value v_spelt = alg_hold(alg_str(alg_hold(alg_property(v_theexpr, "Unit"))));
            (void)v_spelt;
            alg_root(&v_spelt, 1);
            alg_hold_top = rh_2473;
            Value v_unit = alg_hold(alg_invoke(v_this, "UnitSpelled", (Value[]){v_spelt}, 1));
            (void)v_unit;
            alg_root(&v_unit, 1);
            alg_hold_top = rh_2473;
            Value v_name = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))));
            (void)v_name;
            alg_root(&v_name, 1);
            alg_hold_top = rh_2473;
            if (alg_truthy(alg_hold((or_slots[144] = alg_hold(alg_invoke(alg_property(v_this, "UnitExports"), "Contains", (Value[]){v_unit}, 1)), !alg_truthy(or_slots[144]) ? or_slots[144] : alg_hold(alg_not(alg_hold((q_0 = alg_hold((alg_hold(alg_cast_kind(alg_invoke(alg_property(v_this, "UnitExports"), "Get", (Value[]){v_unit}, 1), ALG_KIND_SET, "Set")))), alg_invoke(q_0, "Contains", (Value[]){v_name}, 1))))))))) {
                Value ret_637 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("(alg_error("), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined name '"), v_name)), alg_literal("' in unit '"))), alg_add(q_1, v_spelt))), alg_literal("'.")))}, 1)))), alg_literal("), alg_nil())")));
                alg_root_top = rt_base;
                return ret_637;
            }
            alg_hold_top = rh_2473;
            if (alg_truthy(alg_hold((or_slots[145] = alg_hold(alg_not_equal(v_unit, alg_literal("System"))), !alg_truthy(or_slots[145]) ? or_slots[145] : alg_hold(alg_invoke(alg_property(v_this, "Globals"), "Contains", (Value[]){v_name}, 1)))))) {
                Value ret_638 = alg_hold((q_3 = alg_hold(v_name), alg_invoke(v_this, "Guarded", (Value[]){q_3, alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(40), alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_name}, 1)))), alg_literal(" = "))), alg_add(q_2, v_written))), alg_char_value(41)))}, 2)));
                alg_root_top = rt_base;
                return ret_638;
            }
            alg_hold_top = rh_2473;
            (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("An assignment to '"), v_spelt)), alg_char_value(46))), alg_add(q_4, v_name))), alg_char_value(39)))}, 1)));
            alg_hold_top = rh_2473;
            alg_root_top = rt_2472;
        }
    }
    alg_hold_top = rh_2471;
    Value v_obj = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Obj"))}, 1));
    (void)v_obj;
    alg_root(&v_obj, 1);
    alg_hold_top = rh_2471;
    Value v_value = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_theexpr, "Value"))}, 1));
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_2471;
    Value v_order = alg_hold((q_6 = alg_hold((q_5 = alg_hold(alg_property(v_theexpr, "Obj")), alg_list_keep(alg_list_keep(alg_hold(alg_list()), q_5), alg_hold(alg_property(v_theexpr, "Value"))))), alg_invoke(v_this, "InOrder", (Value[]){q_6, alg_hold(alg_list_keep(alg_list_keep(alg_hold(alg_list()), v_obj), v_value))}, 2)));
    (void)v_order;
    alg_root(&v_order, 1);
    alg_hold_top = rh_2471;
    Value ret_639 = alg_hold((q_11 = alg_hold(v_order), alg_invoke(v_this, "Sequenced", (Value[]){q_11, alg_hold(alg_add(alg_hold((q_10 = alg_hold(alg_add(alg_hold((q_7 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_set_property("), alg_hold(alg_str(alg_hold(alg_subscript_get(v_order, alg_int(1))))))), alg_literal(", "))), alg_add(q_7, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Name")), "Lexeme"))))}, 1))))), alg_literal(", "))), alg_add(q_10, alg_hold((q_8 = alg_hold(alg_property(v_theexpr, "Declared")), q_9 = alg_hold(alg_str(alg_hold(alg_subscript_get(v_order, alg_int(2))))), alg_invoke(v_this, "BoundValue", (Value[]){q_8, q_9, alg_hold(alg_property(v_theexpr, "Actual"))}, 3)))))), alg_char_value(41)))}, 2)));
    alg_root_top = rt_base;
    return ret_639;
    alg_hold_top = rh_2471;
    Value ret_640 = alg_nil();
    alg_root_top = rt_base;
    return ret_640;
}

static Value m_cemitter_visitsuperexpr_1_superexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "SuperExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2474 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "CurrentClass"), alg_literal(""))))) {
        (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_literal("'super' outside a class")}, 1)));
    }
    alg_hold_top = rh_2474;
    Value ret_641 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_bound_from("), alg_hold(alg_invoke(v_this, "ClassHandle", (Value[]){alg_property(v_this, "CurrentClass")}, 1)))), alg_literal(", "))), alg_add(q_0, alg_hold(alg_invoke(v_this, "ThisRef", NULL, 0))))), alg_literal(", "))), alg_add(q_1, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_theexpr, "Method")), "Lexeme"))))}, 1))))), alg_char_value(41)));
    alg_root_top = rt_base;
    return ret_641;
    alg_hold_top = rh_2474;
    Value ret_642 = alg_nil();
    alg_root_top = rt_base;
    return ret_642;
}

static Value m_cemitter_visitthisexpr_1_thisexpr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_theexpr = alg_widen(args[0], "ThisExpr");
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    int32_t rh_2475 = alg_hold_top;
    Value ret_643 = alg_hold(alg_invoke(v_this, "ThisRef", NULL, 0));
    alg_root_top = rt_base;
    return ret_643;
    alg_hold_top = rh_2475;
    Value ret_644 = alg_nil();
    alg_root_top = rt_base;
    return ret_644;
}

static Value m_cemitter_visitclassstmt_1_classstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "ClassStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2476 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), q_1 = alg_hold(alg_property(v_thestmt, "Superclass")), q_2 = alg_hold(alg_property(v_thestmt, "Fields")), alg_invoke(v_this, "EmitClass", (Value[]){q_0, q_1, q_2, alg_hold(alg_property(v_thestmt, "Methods")), alg_bool(false)}, 5))));
    alg_hold_top = rh_2476;
    Value ret_645 = alg_nil();
    alg_root_top = rt_base;
    return ret_645;
}

static Value m_cemitter_visitobjectstmt_1_objectstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "ObjectStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2477 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), q_1 = alg_hold(alg_property(v_thestmt, "Superclass")), q_2 = alg_hold(alg_property(v_thestmt, "Fields")), alg_invoke(v_this, "EmitClass", (Value[]){q_0, q_1, q_2, alg_hold(alg_property(v_thestmt, "Methods")), alg_bool(true)}, 5))));
    alg_hold_top = rh_2477;
    Value ret_646 = alg_nil();
    alg_root_top = rt_base;
    return ret_646;
}

static Value m_cemitter_visitsubrangestmt_1_subrangestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "SubrangeStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2478 = alg_hold_top;
    Value ret_647 = alg_nil();
    alg_root_top = rt_base;
    return ret_647;
}

static Value m_cemitter_emitsubranges_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_2479 = alg_hold_top;
    {
        int32_t rt_2480 = alg_root_top;
        int32_t rh_2481 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2481;
        {
            int32_t rh_2482 = alg_hold_top;
            for (; (alg_hold_top = rh_2482, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_property((alg_declared(d_subrangeVnames, "SUBRANGE_NAMES"), v_subrangeVnames), "Length"))))))); (alg_hold_top = rh_2482, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "Shells")), alg_invoke(q_3, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    alg_subrange("), alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get((alg_declared(d_subrangeVnames, "SUBRANGE_NAMES"), v_subrangeVnames), v_i))))}, 1)))), alg_literal(", "))), alg_add(q_1, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get((alg_declared(d_subrangeVlows, "SUBRANGE_LOWS"), v_subrangeVlows), v_i))))}, 1))))), alg_literal(", "))), alg_add(q_2, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get((alg_declared(d_subrangeVhighs, "SUBRANGE_HIGHS"), v_subrangeVhighs), v_i))))}, 1))))), alg_literal(");"))), alg_char_value(10)))}, 1))));
            }
        }
        alg_hold_top = rh_2481;
        alg_root_top = rt_2480;
    }
    alg_hold_top = rh_2479;
    Value ret_648 = alg_nil();
    alg_root_top = rt_base;
    return ret_648;
}

static Value m_cemitter_visitenumstmt_1_enumstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "EnumStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2483 = alg_hold_top;
    Value v_thetype = alg_nil();
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    alg_hold_top = rh_2483;
    (void)((v_thetype = alg_hold(alg_invoke(v_this, "EnumTypeName", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_2483;
    (void)(alg_hold((q_0 = alg_hold(v_thetype), alg_invoke(v_this, "DeclareValue", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 2))));
    alg_hold_top = rh_2483;
    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Setup")), alg_invoke(q_2, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    "), v_thetype)), alg_literal(" = alg_enum_type("))), alg_add(q_1, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))))), alg_literal(");"))), alg_char_value(10)))}, 1))));
    alg_hold_top = rh_2483;
    {
        int32_t rt_2484 = alg_root_top;
        Value loop_649 = alg_iterable(alg_hold(alg_property(v_thestmt, "Members")));
        (void)loop_649;
        alg_root(&loop_649, 1);
        for (int32_t at_649 = 0; alg_iterable_more(loop_649, at_649); at_649++) {
            alg_safe_point();
            int32_t rt_2485 = alg_root_top;
            Value v_member = alg_iterable_at(loop_649, at_649);
            (void)v_member;
            alg_root(&v_member, 1);
            {
                int32_t rt_2486 = alg_root_top;
                int32_t rh_2487 = alg_hold_top;
                Value v_symbol = alg_hold((q_4 = alg_hold(alg_str(alg_hold((q_3 = alg_hold(alg_property(v_this, "EnumMembers")), alg_invoke(q_3, "Get", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_member, "Lexeme"))))}, 1))))), alg_invoke(v_this, "EnumMemberName", (Value[]){q_4, alg_hold(alg_str(alg_hold(alg_property(v_member, "Lexeme"))))}, 2)));
                (void)v_symbol;
                alg_root(&v_symbol, 1);
                alg_hold_top = rh_2487;
                (void)(alg_hold((q_5 = alg_hold(v_symbol), alg_invoke(v_this, "DeclareValue", (Value[]){q_5, alg_hold(alg_str(alg_hold(alg_property(v_member, "Lexeme"))))}, 2))));
                alg_hold_top = rh_2487;
                (void)(alg_hold((q_8 = alg_hold(alg_property(v_this, "Setup")), alg_invoke(q_8, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_7 = alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("    "), v_symbol)), alg_literal(" = alg_enum_member("))), alg_add(q_6, v_thetype))), alg_literal(", "))), alg_add(q_7, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_member, "Lexeme"))))}, 1))))), alg_literal(");"))), alg_char_value(10)))}, 1))));
                alg_hold_top = rh_2487;
                alg_root_top = rt_2486;
            }
            alg_root_top = rt_2485;
        }
        alg_root_top = rt_2484;
    }
    alg_hold_top = rh_2483;
    Value ret_650 = alg_nil();
    alg_root_top = rt_base;
    return ret_650;
}

static Value m_cemitter_visittrystmt_1_trystmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14, q_15, q_16, q_17, q_18, q_19, q_20;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "TryStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2488 = alg_hold_top;
    Value v_id = alg_nil();
    (void)v_id;
    alg_root(&v_id, 1);
    alg_hold_top = rh_2488;
    Value v_frame = alg_nil();
    (void)v_frame;
    alg_root(&v_frame, 1);
    alg_hold_top = rh_2488;
    Value v_handlers = alg_nil();
    (void)v_handlers;
    alg_root(&v_handlers, 1);
    alg_hold_top = rh_2488;
    Value v_catchall = alg_nil();
    (void)v_catchall;
    alg_root(&v_catchall, 1);
    alg_hold_top = rh_2488;
    Value v_keys = alg_nil();
    (void)v_keys;
    alg_root(&v_keys, 1);
    alg_hold_top = rh_2488;
    (void)((v_id = alg_property(v_this, "Loops")));
    alg_hold_top = rh_2488;
    (void)(alg_set_property(v_this, "Loops", alg_hold(alg_add(alg_property(v_this, "Loops"), alg_int(1)))));
    alg_hold_top = rh_2488;
    (void)((v_frame = alg_hold(alg_add(alg_literal("frame_"), alg_hold(alg_str(v_id))))));
    alg_hold_top = rh_2488;
    (void)((v_handlers = alg_hold(alg_list())));
    alg_hold_top = rh_2488;
    (void)((v_catchall = alg_nil()));
    alg_hold_top = rh_2488;
    (void)((v_keys = alg_hold(alg_invoke(alg_hold(alg_property(v_thestmt, "Handlers")), "Keys", NULL, 0))));
    alg_hold_top = rh_2488;
    {
        int32_t rt_2489 = alg_root_top;
        Value loop_651 = alg_iterable(v_keys);
        (void)loop_651;
        alg_root(&loop_651, 1);
        for (int32_t at_651 = 0; alg_iterable_more(loop_651, at_651); at_651++) {
            alg_safe_point();
            int32_t rt_2490 = alg_root_top;
            Value v_key = alg_iterable_at(loop_651, at_651);
            (void)v_key;
            alg_root(&v_key, 1);
            {
                int32_t rh_2491 = alg_hold_top;
                if (alg_truthy(alg_hold(alg_equal(v_key, alg_literal("default"))))) {
                    (void)((v_catchall = alg_hold((q_0 = alg_hold(alg_property(v_thestmt, "Handlers")), alg_invoke(q_0, "Get", (Value[]){v_key}, 1)))));
                } else {
                    (void)(alg_hold(alg_invoke(v_handlers, "Add", (Value[]){v_key}, 1)));
                }
                alg_hold_top = rh_2491;
            }
            alg_root_top = rt_2490;
        }
        alg_root_top = rt_2489;
    }
    alg_hold_top = rh_2488;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(123)}, 1)));
    alg_hold_top = rh_2488;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2488;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("AlgFrame "), v_frame)), alg_char_value(59)))}, 1)));
    alg_hold_top = rh_2488;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Ending")), alg_nil())))) {
        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("int32_t reraise_"), alg_hold(alg_str(v_id)))), alg_literal(" = 0;")))}, 1)));
    }
    alg_hold_top = rh_2488;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_push_frame(&"), v_frame)), alg_literal(");")))}, 1)));
    alg_hold_top = rh_2488;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("if (ALG_SETJMP("), v_frame)), alg_literal(".jump) == 0) {")))}, 1)));
    alg_hold_top = rh_2488;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2488;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "TryEndings")), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_property(v_thestmt, "Ending"))}, 1))));
    alg_hold_top = rh_2488;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "TryFramed"), "Add", (Value[]){alg_bool(true)}, 1)));
    alg_hold_top = rh_2488;
    (void)(alg_set_property(v_this, "TryDepth", alg_hold(alg_add(alg_property(v_this, "TryDepth"), alg_int(1)))));
    alg_hold_top = rh_2488;
    (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_thestmt, "TryBlock"))}, 1)));
    alg_hold_top = rh_2488;
    (void)(alg_set_property(v_this, "TryDepth", alg_hold(alg_subtract(alg_property(v_this, "TryDepth"), alg_int(1)))));
    alg_hold_top = rh_2488;
    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "TryEndings")), alg_invoke(q_2, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "TryEndings"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_2488;
    (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "TryFramed")), alg_invoke(q_3, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "TryFramed"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_2488;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_literal("alg_pop_frame();")}, 1)));
    alg_hold_top = rh_2488;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2488;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(125)}, 1)));
    alg_hold_top = rh_2488;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_literal("else {")}, 1)));
    alg_hold_top = rh_2488;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2488;
    if (alg_truthy(alg_hold((or_slots[146] = alg_hold(alg_greater(alg_hold(alg_property(v_handlers, "Length")), alg_int(0))), alg_truthy(or_slots[146]) ? or_slots[146] : alg_hold(alg_not_equal(v_catchall, alg_nil())))))) {
        {
            int32_t rh_2492 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("if (alg_closing("), v_frame)), alg_literal(".raised)) {")))}, 1)));
            alg_hold_top = rh_2492;
            (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
            alg_hold_top = rh_2492;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Ending")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("reraise_"), alg_hold(alg_str(v_id)))), alg_literal(" = 1;")))}, 1)));
            } else {
                (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_raise("), v_frame)), alg_literal(".raised);")))}, 1)));
            }
            alg_hold_top = rh_2492;
            (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
            alg_hold_top = rh_2492;
            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(125)}, 1)));
            alg_hold_top = rh_2492;
            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_literal("else {")}, 1)));
            alg_hold_top = rh_2492;
            (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
            alg_hold_top = rh_2492;
        }
    }
    alg_hold_top = rh_2488;
    if (alg_truthy(alg_hold((or_slots[147] = alg_hold(alg_equal(alg_hold(alg_property(v_handlers, "Length")), alg_int(0))), !alg_truthy(or_slots[147]) ? or_slots[147] : alg_hold(alg_equal(v_catchall, alg_nil())))))) {
        {
            int32_t rh_2493 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Ending")), alg_nil())))) {
                (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("reraise_"), alg_hold(alg_str(v_id)))), alg_literal(" = 1;")))}, 1)));
            } else {
                (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_raise("), v_frame)), alg_literal(".raised);")))}, 1)));
            }
            alg_hold_top = rh_2493;
        }
    } else {
        if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_handlers, "Length")), alg_int(0))))) {
            (void)(alg_hold((q_4 = alg_hold(v_catchall), q_5 = alg_hold(v_frame), alg_invoke(v_this, "EmitHandlerBody", (Value[]){q_4, q_5, alg_hold(alg_property(v_thestmt, "Ending"))}, 3))));
        } else {
            {
                int32_t rt_2494 = alg_root_top;
                int32_t rh_2495 = alg_hold_top;
                Value v_names = alg_literal("");
                (void)v_names;
                alg_root(&v_names, 1);
                alg_hold_top = rh_2495;
                {
                    int32_t rt_2496 = alg_root_top;
                    int32_t rh_2497 = alg_hold_top;
                    Value v_i = alg_int(0);
                    (void)v_i;
                    alg_root(&v_i, 1);
                    alg_hold_top = rh_2497;
                    {
                        int32_t rh_2498 = alg_hold_top;
                        for (; (alg_hold_top = rh_2498, alg_truthy(alg_hold((q_6 = alg_hold(v_i), alg_less(q_6, alg_hold(alg_property(v_handlers, "Length"))))))); (alg_hold_top = rh_2498, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                            alg_safe_point();
                            {
                                int32_t rh_2499 = alg_hold_top;
                                if (alg_truthy(alg_hold(alg_greater(v_i, alg_int(0))))) {
                                    (void)((v_names = alg_hold(alg_add(v_names, alg_literal(", ")))));
                                }
                                alg_hold_top = rh_2499;
                                (void)((v_names = alg_hold((q_7 = alg_hold(v_names), alg_add(q_7, alg_hold(f_quotec(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(v_handlers, v_i))))}, 1)))))));
                                alg_hold_top = rh_2499;
                            }
                        }
                    }
                    alg_hold_top = rh_2497;
                    alg_root_top = rt_2496;
                }
                alg_hold_top = rh_2495;
                Value v_table = alg_hold(alg_add(alg_literal("names_"), alg_hold(alg_str(v_id))));
                (void)v_table;
                alg_root(&v_table, 1);
                alg_hold_top = rh_2495;
                (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_8 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("static const char *"), v_table)), alg_literal("[] = {"))), alg_add(q_8, v_names))), alg_literal("};")))}, 1)));
                alg_hold_top = rh_2495;
                (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_11 = alg_hold(alg_add(alg_hold((q_10 = alg_hold(alg_add(alg_hold((q_9 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("int32_t which_"), alg_hold(alg_str(v_id)))), alg_literal(" = alg_handler("))), alg_add(q_9, v_frame))), alg_literal(".raised, "))), alg_add(q_10, v_table))), alg_literal(", "))), alg_add(q_11, alg_hold(alg_str(alg_hold(alg_property(v_handlers, "Length"))))))), alg_literal(");")))}, 1)));
                alg_hold_top = rh_2495;
                {
                    int32_t rt_2500 = alg_root_top;
                    int32_t rh_2501 = alg_hold_top;
                    Value v_i = alg_int(0);
                    (void)v_i;
                    alg_root(&v_i, 1);
                    alg_hold_top = rh_2501;
                    {
                        int32_t rh_2502 = alg_hold_top;
                        for (; (alg_hold_top = rh_2502, alg_truthy(alg_hold((q_12 = alg_hold(v_i), alg_less(q_12, alg_hold(alg_property(v_handlers, "Length"))))))); (alg_hold_top = rh_2502, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                            alg_safe_point();
                            {
                                int32_t rt_2503 = alg_root_top;
                                int32_t rh_2504 = alg_hold_top;
                                Value v_lead = alg_literal("else if");
                                (void)v_lead;
                                alg_root(&v_lead, 1);
                                alg_hold_top = rh_2504;
                                if (alg_truthy(alg_hold(alg_equal(v_i, alg_int(0))))) {
                                    (void)((v_lead = alg_literal("if")));
                                }
                                alg_hold_top = rh_2504;
                                (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_14 = alg_hold(alg_add(alg_hold((q_13 = alg_hold(alg_add(v_lead, alg_literal(" (which_"))), alg_add(q_13, alg_hold(alg_str(v_id))))), alg_literal(" == "))), alg_add(q_14, alg_hold(alg_str(v_i))))), alg_literal(") {")))}, 1)));
                                alg_hold_top = rh_2504;
                                (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
                                alg_hold_top = rh_2504;
                                (void)(alg_hold((q_16 = alg_hold((q_15 = alg_hold(alg_property(v_thestmt, "Handlers")), alg_invoke(q_15, "Get", (Value[]){alg_hold(alg_subscript_get(v_handlers, v_i))}, 1))), q_17 = alg_hold(v_frame), alg_invoke(v_this, "EmitHandlerBody", (Value[]){q_16, q_17, alg_hold(alg_property(v_thestmt, "Ending"))}, 3))));
                                alg_hold_top = rh_2504;
                                (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
                                alg_hold_top = rh_2504;
                                (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(125)}, 1)));
                                alg_hold_top = rh_2504;
                                alg_root_top = rt_2503;
                            }
                        }
                    }
                    alg_hold_top = rh_2501;
                    alg_root_top = rt_2500;
                }
                alg_hold_top = rh_2495;
                (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_literal("else {")}, 1)));
                alg_hold_top = rh_2495;
                (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
                alg_hold_top = rh_2495;
                if (alg_truthy(alg_hold(alg_not_equal(v_catchall, alg_nil())))) {
                    (void)(alg_hold((q_18 = alg_hold(v_catchall), q_19 = alg_hold(v_frame), alg_invoke(v_this, "EmitHandlerBody", (Value[]){q_18, q_19, alg_hold(alg_property(v_thestmt, "Ending"))}, 3))));
                } else {
                    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Ending")), alg_nil())))) {
                        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("reraise_"), alg_hold(alg_str(v_id)))), alg_literal(" = 1;")))}, 1)));
                    } else {
                        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_raise("), v_frame)), alg_literal(".raised);")))}, 1)));
                    }
                }
                alg_hold_top = rh_2495;
                (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
                alg_hold_top = rh_2495;
                (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(125)}, 1)));
                alg_hold_top = rh_2495;
                alg_root_top = rt_2494;
            }
        }
    }
    alg_hold_top = rh_2488;
    if (alg_truthy(alg_hold((or_slots[148] = alg_hold(alg_greater(alg_hold(alg_property(v_handlers, "Length")), alg_int(0))), alg_truthy(or_slots[148]) ? or_slots[148] : alg_hold(alg_not_equal(v_catchall, alg_nil())))))) {
        {
            int32_t rh_2505 = alg_hold_top;
            (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
            alg_hold_top = rh_2505;
            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(125)}, 1)));
            alg_hold_top = rh_2505;
        }
    }
    alg_hold_top = rh_2488;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2488;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(125)}, 1)));
    alg_hold_top = rh_2488;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Ending")), alg_nil())))) {
        {
            int32_t rh_2506 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_thestmt, "Ending"))}, 1)));
            alg_hold_top = rh_2506;
            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_20 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("if (reraise_"), alg_hold(alg_str(v_id)))), alg_literal(") alg_raise("))), alg_add(q_20, v_frame))), alg_literal(".raised);")))}, 1)));
            alg_hold_top = rh_2506;
        }
    }
    alg_hold_top = rh_2488;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2488;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(125)}, 1)));
    alg_hold_top = rh_2488;
    Value ret_652 = alg_nil();
    alg_root_top = rt_base;
    return ret_652;
}

static Value m_cemitter_visitraisestmt_1_raisestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "RaiseStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2507 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "Value")), alg_nil())))) {
        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_literal("alg_raise(alg_nil());")}, 1)));
    } else {
        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_raise("), alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_thestmt, "Value"))}, 1)))), alg_literal(");")))}, 1)));
    }
    alg_hold_top = rh_2507;
    Value ret_653 = alg_nil();
    alg_root_top = rt_base;
    return ret_653;
}

static Value m_cemitter_visitforinstmt_1_forinstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "ForInStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2508 = alg_hold_top;
    Value v_id = alg_nil();
    (void)v_id;
    alg_root(&v_id, 1);
    alg_hold_top = rh_2508;
    Value v_snapshot = alg_nil();
    (void)v_snapshot;
    alg_root(&v_snapshot, 1);
    alg_hold_top = rh_2508;
    Value v_index = alg_nil();
    (void)v_index;
    alg_root(&v_index, 1);
    alg_hold_top = rh_2508;
    Value v_counter = alg_nil();
    (void)v_counter;
    alg_root(&v_counter, 1);
    alg_hold_top = rh_2508;
    (void)(alg_hold(alg_invoke(v_this, "RefuseBareBinding", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
    alg_hold_top = rh_2508;
    (void)((v_id = alg_property(v_this, "Loops")));
    alg_hold_top = rh_2508;
    (void)(alg_set_property(v_this, "Loops", alg_hold(alg_add(alg_property(v_this, "Loops"), alg_int(1)))));
    alg_hold_top = rh_2508;
    (void)((v_snapshot = alg_hold(alg_add(alg_literal("loop_"), alg_hold(alg_str(v_id))))));
    alg_hold_top = rh_2508;
    (void)((v_index = alg_hold(alg_add(alg_literal("at_"), alg_hold(alg_str(v_id))))));
    alg_hold_top = rh_2508;
    Value v_mark = alg_hold(alg_invoke(v_this, "OpenScope", NULL, 0));
    (void)v_mark;
    alg_root(&v_mark, 1);
    alg_hold_top = rh_2508;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(123)}, 1)));
    alg_hold_top = rh_2508;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2508;
    Value v_outerroots = alg_hold(alg_invoke(v_this, "OpenRoots", (Value[]){alg_bool(true)}, 1));
    (void)v_outerroots;
    alg_root(&v_outerroots, 1);
    alg_hold_top = rh_2508;
    (void)(alg_hold((q_0 = alg_hold(v_snapshot), alg_invoke(v_this, "DeclareLocal", (Value[]){q_0, alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_iterable("), alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_thestmt, "Iterable"))}, 1)))), alg_char_value(41)))}, 2))));
    alg_hold_top = rh_2508;
    (void)((v_counter = alg_literal("int32_t ")));
    alg_hold_top = rh_2508;
    if (alg_truthy(alg_property(v_this, "Volatiles"))) {
        (void)((v_counter = alg_literal("volatile int32_t ")));
    }
    alg_hold_top = rh_2508;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_literal("for ("), v_counter)), alg_add(q_1, v_index))), alg_literal(" = 0; alg_iterable_more("))), alg_add(q_2, v_snapshot))), alg_literal(", "))), alg_add(q_3, v_index))), alg_literal("); "))), alg_add(q_4, v_index))), alg_literal("++) {")))}, 1)));
    alg_hold_top = rh_2508;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_add(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2508;
    (void)(alg_hold(alg_invoke(v_this, "EmitSafePoint", NULL, 0)));
    alg_hold_top = rh_2508;
    Value v_iterroots = alg_hold(alg_invoke(v_this, "OpenRoots", (Value[]){alg_bool(true)}, 1));
    (void)v_iterroots;
    alg_root(&v_iterroots, 1);
    alg_hold_top = rh_2508;
    (void)(alg_hold((q_5 = alg_hold(alg_property(v_this, "Locals")), alg_invoke(q_5, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))));
    alg_hold_top = rh_2508;
    Value v_element = alg_hold(alg_add(alg_hold((q_6 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_iterable_at("), v_snapshot)), alg_literal(", "))), alg_add(q_6, v_index))), alg_char_value(41)));
    (void)v_element;
    alg_root(&v_element, 1);
    alg_hold_top = rh_2508;
    if (alg_truthy(alg_hold((q_7 = alg_hold(alg_property(v_this, "Boxed")), alg_invoke(q_7, "Contains", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1))))) {
        (void)(alg_hold((q_8 = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme")))), alg_invoke(v_this, "DeclareCell", (Value[]){q_8, v_element}, 2))));
    } else {
        {
            int32_t rh_2509 = alg_hold_top;
            (void)(alg_hold((q_9 = alg_hold(alg_invoke(v_this, "VariableName", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)), alg_invoke(v_this, "DeclareLocal", (Value[]){q_9, v_element}, 2))));
            alg_hold_top = rh_2509;
        }
    }
    alg_hold_top = rh_2508;
    Value v_enclosingloopdepth = alg_property(v_this, "LoopTryDepth");
    (void)v_enclosingloopdepth;
    alg_root(&v_enclosingloopdepth, 1);
    alg_hold_top = rh_2508;
    (void)(alg_set_property(v_this, "LoopTryDepth", alg_property(v_this, "TryDepth")));
    alg_hold_top = rh_2508;
    (void)(alg_hold((q_10 = alg_hold(alg_property(v_this, "LoopLabels")), alg_invoke(q_10, "Add", (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1))));
    alg_hold_top = rh_2508;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "LoopDepths"), "Add", (Value[]){alg_property(v_this, "TryDepth")}, 1)));
    alg_hold_top = rh_2508;
    (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_thestmt, "Body"))}, 1)));
    alg_hold_top = rh_2508;
    (void)(alg_hold((q_11 = alg_hold(alg_property(v_this, "LoopLabels")), alg_invoke(q_11, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LoopLabels"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_2508;
    (void)(alg_hold((q_12 = alg_hold(alg_property(v_this, "LoopDepths")), alg_invoke(q_12, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LoopDepths"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_2508;
    (void)(alg_set_property(v_this, "LoopTryDepth", v_enclosingloopdepth));
    alg_hold_top = rh_2508;
    (void)(alg_hold(alg_invoke(v_this, "EmitContinueTarget", (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1)));
    alg_hold_top = rh_2508;
    (void)(alg_hold(alg_invoke(v_this, "CloseRoots", (Value[]){v_iterroots}, 1)));
    alg_hold_top = rh_2508;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2508;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(125)}, 1)));
    alg_hold_top = rh_2508;
    (void)(alg_hold(alg_invoke(v_this, "EmitBreakTarget", (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1)));
    alg_hold_top = rh_2508;
    (void)(alg_hold(alg_invoke(v_this, "CloseRoots", (Value[]){v_outerroots}, 1)));
    alg_hold_top = rh_2508;
    (void)(alg_set_property(v_this, "Depth", alg_hold(alg_subtract(alg_property(v_this, "Depth"), alg_int(1)))));
    alg_hold_top = rh_2508;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_char_value(125)}, 1)));
    alg_hold_top = rh_2508;
    (void)(alg_hold(alg_invoke(v_this, "CloseScope", (Value[]){v_mark}, 1)));
    alg_hold_top = rh_2508;
    Value ret_654 = alg_nil();
    alg_root_top = rt_base;
    return ret_654;
}

static Value m_cemitter_breaktarget_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thelabel = alg_widen(args[0], "String");
    (void)v_thelabel;
    alg_root(&v_thelabel, 1);
    int32_t rh_2510 = alg_hold_top;
    Value ret_655 = alg_hold(alg_add(alg_literal("lb_"), alg_hold(alg_invoke(v_this, "Escaped", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_thelabel}, 1))}, 1))));
    alg_root_top = rt_base;
    return ret_655;
    alg_hold_top = rh_2510;
    Value ret_656 = alg_nil();
    alg_root_top = rt_base;
    return ret_656;
}

static Value m_cemitter_continuetarget_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thelabel = alg_widen(args[0], "String");
    (void)v_thelabel;
    alg_root(&v_thelabel, 1);
    int32_t rh_2511 = alg_hold_top;
    Value ret_657 = alg_hold(alg_add(alg_literal("lc_"), alg_hold(alg_invoke(v_this, "Escaped", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_thelabel}, 1))}, 1))));
    alg_root_top = rt_base;
    return ret_657;
    alg_hold_top = rh_2511;
    Value ret_658 = alg_nil();
    alg_root_top = rt_base;
    return ret_658;
}

static Value m_cemitter_depthofloop_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thelabel = alg_widen(args[0], "String");
    (void)v_thelabel;
    alg_root(&v_thelabel, 1);
    int32_t rh_2512 = alg_hold_top;
    {
        int32_t rt_2513 = alg_root_top;
        int32_t rh_2514 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LoopLabels"), "Length")), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2514;
        {
            int32_t rh_2515 = alg_hold_top;
            for (; (alg_hold_top = rh_2515, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_2515, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(alg_hold(alg_subscript_get(alg_property(v_this, "LoopLabels"), v_i))))}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_thelabel}, 1))))))) {
                    Value ret_659 = alg_hold(alg_cast_kind(alg_subscript_get(alg_property(v_this, "LoopDepths"), v_i), ALG_KIND_INTEGER, "Integer"));
                    alg_root_top = rt_base;
                    return ret_659;
                }
            }
        }
        alg_hold_top = rh_2514;
        alg_root_top = rt_2513;
    }
    alg_hold_top = rh_2512;
    Value ret_660 = alg_property(v_this, "LoopTryDepth");
    alg_root_top = rt_base;
    return ret_660;
    alg_hold_top = rh_2512;
    Value ret_661 = alg_nil();
    alg_root_top = rt_base;
    return ret_661;
}

static Value m_cemitter_popframesto_1_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_from = alg_widen(args[0], "Integer");
    (void)v_from;
    alg_root(&v_from, 1);
    int32_t rh_2516 = alg_hold_top;
    {
        int32_t rt_2517 = alg_root_top;
        int32_t rh_2518 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_property(v_this, "TryDepth"), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_2518;
        {
            int32_t rh_2519 = alg_hold_top;
            for (; (alg_hold_top = rh_2519, alg_truthy(alg_hold(alg_greater_equal(v_i, v_from)))); (alg_hold_top = rh_2519, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_2520 = alg_hold_top;
                    if (alg_truthy(alg_hold(alg_cast_kind(alg_subscript_get(alg_property(v_this, "TryFramed"), v_i), ALG_KIND_BOOLEAN, "Boolean")))) {
                        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_literal("alg_pop_frame();")}, 1)));
                    }
                    alg_hold_top = rh_2520;
                    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_subscript_get(alg_property(v_this, "TryEndings"), v_i)), alg_nil())))) {
                        (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_subscript_get(alg_property(v_this, "TryEndings"), v_i))}, 1)));
                    }
                    alg_hold_top = rh_2520;
                }
            }
        }
        alg_hold_top = rh_2518;
        alg_root_top = rt_2517;
    }
    alg_hold_top = rh_2516;
    Value ret_662 = alg_nil();
    alg_root_top = rt_base;
    return ret_662;
}

static Value m_cemitter_visitbreakstmt_1_breakstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "BreakStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2521 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "Label")), alg_literal(""))))) {
        {
            int32_t rh_2522 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "PopFramesTo", (Value[]){alg_property(v_this, "LoopTryDepth")}, 1)));
            alg_hold_top = rh_2522;
            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_literal("break;")}, 1)));
            alg_hold_top = rh_2522;
            Value ret_663 = alg_nil();
            alg_root_top = rt_base;
            return ret_663;
            alg_hold_top = rh_2522;
        }
    }
    alg_hold_top = rh_2521;
    (void)(alg_hold(alg_invoke(v_this, "PopFramesTo", (Value[]){alg_hold(alg_invoke(v_this, "DepthOfLoop", (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1))}, 1)));
    alg_hold_top = rh_2521;
    Value v_target = alg_hold(alg_invoke(v_this, "BreakTarget", (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1));
    (void)v_target;
    alg_root(&v_target, 1);
    alg_hold_top = rh_2521;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Jumped"), "Add", (Value[]){v_target}, 1)));
    alg_hold_top = rh_2521;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("goto "), v_target)), alg_char_value(59)))}, 1)));
    alg_hold_top = rh_2521;
    Value ret_664 = alg_nil();
    alg_root_top = rt_base;
    return ret_664;
}

static Value m_cemitter_visitcontinuestmt_1_continuestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "ContinueStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2523 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_thestmt, "Label")), alg_literal(""))))) {
        {
            int32_t rh_2524 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "PopFramesTo", (Value[]){alg_property(v_this, "LoopTryDepth")}, 1)));
            alg_hold_top = rh_2524;
            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_literal("continue;")}, 1)));
            alg_hold_top = rh_2524;
            Value ret_665 = alg_nil();
            alg_root_top = rt_base;
            return ret_665;
            alg_hold_top = rh_2524;
        }
    }
    alg_hold_top = rh_2523;
    (void)(alg_hold(alg_invoke(v_this, "PopFramesTo", (Value[]){alg_hold(alg_invoke(v_this, "DepthOfLoop", (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1))}, 1)));
    alg_hold_top = rh_2523;
    Value v_target = alg_hold(alg_invoke(v_this, "ContinueTarget", (Value[]){alg_hold(alg_property(v_thestmt, "Label"))}, 1));
    (void)v_target;
    alg_root(&v_target, 1);
    alg_hold_top = rh_2523;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Jumped"), "Add", (Value[]){v_target}, 1)));
    alg_hold_top = rh_2523;
    (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("goto "), v_target)), alg_char_value(59)))}, 1)));
    alg_hold_top = rh_2523;
    Value ret_666 = alg_nil();
    alg_root_top = rt_base;
    return ret_666;
}

static Value m_cemitter_visitlabelstmt_1_labelstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "LabelStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2525 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_property(v_thestmt, "Targeted")))) {
        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_invoke(v_this, "GotoTarget", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_thestmt, "Name")), "Lexeme"))))}, 1)), alg_literal(": ;")))}, 1)));
    }
    alg_hold_top = rh_2525;
    (void)(alg_hold(alg_invoke(v_this, "Execute", (Value[]){alg_hold(alg_property(v_thestmt, "Inner"))}, 1)));
    alg_hold_top = rh_2525;
    Value ret_667 = alg_nil();
    alg_root_top = rt_base;
    return ret_667;
}

static Value m_cemitter_visitvargroupstmt_1_vargroupstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "VarGroupStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2526 = alg_hold_top;
    Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_2526;
    Value v_shared = alg_nil();
    (void)v_shared;
    alg_root(&v_shared, 1);
    alg_hold_top = rh_2526;
    (void)((v_value = alg_literal("alg_nil()")));
    alg_hold_top = rh_2526;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Initializer")), alg_nil())))) {
        (void)((v_value = alg_hold(alg_invoke(v_this, "Evaluate", (Value[]){alg_hold(alg_property(v_thestmt, "Initializer"))}, 1))));
    }
    alg_hold_top = rh_2526;
    (void)((v_shared = alg_hold(alg_add(alg_literal("shared_"), alg_hold(alg_str(alg_property(v_this, "Loops")))))));
    alg_hold_top = rh_2526;
    (void)(alg_set_property(v_this, "Loops", alg_hold(alg_add(alg_property(v_this, "Loops"), alg_int(1)))));
    alg_hold_top = rh_2526;
    if (alg_truthy(alg_property(v_this, "AtTopLevel"))) {
        {
            int32_t rh_2527 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Declarations")), alg_invoke(q_0, "Append", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_literal("static Value "), v_shared)), alg_char_value(59))), alg_char_value(10)))}, 1))));
            alg_hold_top = rh_2527;
            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(v_shared, alg_literal(" = "))), alg_add(q_1, v_value))), alg_char_value(59)))}, 1)));
            alg_hold_top = rh_2527;
        }
    } else {
        (void)(alg_hold(alg_invoke(v_this, "DeclareLocal", (Value[]){v_shared, v_value}, 2)));
    }
    alg_hold_top = rh_2526;
    {
        int32_t rt_2528 = alg_root_top;
        Value loop_668 = alg_iterable(alg_hold(alg_property(v_thestmt, "Names")));
        (void)loop_668;
        alg_root(&loop_668, 1);
        for (int32_t at_668 = 0; alg_iterable_more(loop_668, at_668); at_668++) {
            alg_safe_point();
            int32_t rt_2529 = alg_root_top;
            Value v_thename = alg_iterable_at(loop_668, at_668);
            (void)v_thename;
            alg_root(&v_thename, 1);
            {
                int32_t rt_2530 = alg_root_top;
                int32_t rh_2531 = alg_hold_top;
                Value v_name = alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme"))));
                (void)v_name;
                alg_root(&v_name, 1);
                alg_hold_top = rh_2531;
                if (alg_truthy(alg_property(v_this, "AtTopLevel"))) {
                    {
                        int32_t rh_2532 = alg_hold_top;
                        (void)(alg_hold((q_2 = alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_name}, 1)), q_3 = alg_hold(v_name), alg_invoke(v_this, "DeclareVariable", (Value[]){q_2, q_3, alg_hold(alg_property(v_thestmt, "PerCarrier"))}, 3))));
                        alg_hold_top = rh_2532;
                        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_name}, 1)), alg_literal(" = "))), alg_add(q_4, v_shared))), alg_char_value(59)))}, 1)));
                        alg_hold_top = rh_2532;
                        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_invoke(v_this, "DeclaredFlag", (Value[]){v_name}, 1)), alg_literal(" = true;")))}, 1)));
                        alg_hold_top = rh_2532;
                    }
                } else {
                    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Boxed"), "Contains", (Value[]){v_name}, 1)))) {
                        {
                            int32_t rh_2533 = alg_hold_top;
                            (void)(alg_hold(alg_invoke(v_this, "RequireCell", (Value[]){v_name}, 1)));
                            alg_hold_top = rh_2533;
                            (void)(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Add", (Value[]){v_name}, 1)));
                            alg_hold_top = rh_2533;
                            (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("alg_cell_set("), alg_hold(alg_invoke(v_this, "Cell", (Value[]){v_name}, 1)))), alg_literal(", "))), alg_add(q_5, v_shared))), alg_literal(");")))}, 1)));
                            alg_hold_top = rh_2533;
                        }
                    } else {
                        {
                            int32_t rh_2534 = alg_hold_top;
                            (void)(alg_hold(alg_invoke(alg_property(v_this, "Locals"), "Add", (Value[]){v_name}, 1)));
                            alg_hold_top = rh_2534;
                            (void)(alg_hold((q_6 = alg_hold(alg_invoke(v_this, "VariableName", (Value[]){v_name}, 1)), alg_invoke(v_this, "DeclareLocal", (Value[]){q_6, v_shared}, 2))));
                            alg_hold_top = rh_2534;
                        }
                    }
                }
                alg_hold_top = rh_2531;
                alg_root_top = rt_2530;
            }
            alg_root_top = rt_2529;
        }
        alg_root_top = rt_2528;
    }
    alg_hold_top = rh_2526;
    Value ret_669 = alg_nil();
    alg_root_top = rt_base;
    return ret_669;
}

static Value m_cemitter_visitmodulestmt_1_modulestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thestmt = alg_widen(args[0], "ModuleStmt");
    (void)v_thestmt;
    alg_root(&v_thestmt, 1);
    int32_t rh_2535 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_property(v_this, "AtTopLevel"))))) {
        (void)(alg_hold(alg_invoke(v_this, "Unsupported", (Value[]){alg_literal("A nested 'uses'")}, 1)));
    }
    alg_hold_top = rh_2535;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(v_thestmt, "Statements")), alg_nil())))) {
        (void)(alg_hold(alg_invoke(v_this, "Line", (Value[]){alg_hold(alg_add(alg_hold(alg_add(alg_literal("init_"), alg_hold(alg_invoke(v_this, "UnitNameOf", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thestmt, "FileName"))))}, 1)))), alg_literal("();")))}, 1)));
    }
    alg_hold_top = rh_2535;
    Value ret_670 = alg_nil();
    alg_root_top = rt_base;
    return ret_670;
}

static Value *roots_CEmitter[] = {
    &v_hoistVabove,
    &fn_indentation,
    &fn_quotec,
    &k_emitunit,
    &k_cemitter,
};

void init_CEmitter(void) {
    alg_roots(roots_CEmitter, 5);
    k_emitunit = alg_class("EmitUnit", alg_nil());
    k_cemitter = alg_class("CEmitter", alg_nil());
    fn_indentation = alg_closure("Indentation", f_indentation, NULL, 0, 1, t_f_indentation);
    fn_quotec = alg_closure("QuoteC", f_quotec, NULL, 0, 1, t_f_quotec);
    alg_class_field(k_emitunit, "Name", "String");
    alg_class_field(k_emitunit, "Statements", "List");
    alg_class_field(k_emitunit, "Imports", "List");
    alg_class_field(k_emitunit, "PrivateNames", "List");
    alg_class_field(k_emitunit, "FileName", "String");
    alg_class_initializer(k_emitunit, i_emitunit);
    alg_class_method(k_emitunit, "Init", m_emitunit_init_5_string_list_list_list_string, 5, t_emitunit_init_5_string_list_list_list_string);
    alg_class_field(k_cemitter, "Declarations", "Buffer");
    alg_class_field(k_cemitter, "RootSymbols", "List");
    alg_class_field(k_cemitter, "CarrierSymbols", "List");
    alg_class_field(k_cemitter, "RootMarks", "Integer");
    alg_class_field(k_cemitter, "FrameRoots", "String");
    alg_class_field(k_cemitter, "OrderTemps", "Integer");
    alg_class_field(k_cemitter, "MainOrderTemps", "Integer");
    alg_class_field(k_cemitter, "ChainGuards", "List");
    alg_class_field(k_cemitter, "CallPrefix", "String");
    alg_class_field(k_cemitter, "VoidSequenced", "String");
    alg_class_field(k_cemitter, "Functions", "Buffer");
    alg_class_field(k_cemitter, "MainBody", "Buffer");
    alg_class_field(k_cemitter, "Setup", "Buffer");
    alg_class_field(k_cemitter, "Shells", "Buffer");
    alg_class_field(k_cemitter, "Body", "Buffer");
    alg_class_field(k_cemitter, "TestSymbols", "List");
    alg_class_field(k_cemitter, "Header", "String");
    alg_class_field(k_cemitter, "UnitName", "String");
    alg_class_field(k_cemitter, "PrivateNames", "List");
    alg_class_field(k_cemitter, "RootUnit", "Boolean");
    alg_class_field(k_cemitter, "UnitTests", "Integer");
    alg_class_field(k_cemitter, "Target", "String");
    alg_class_field(k_cemitter, "Depth", "Integer");
    alg_class_field(k_cemitter, "AtTopLevel", "Boolean");
    alg_class_field(k_cemitter, "Locals", "List");
    alg_class_field(k_cemitter, "Declared", "Set");
    alg_class_field(k_cemitter, "CollectingInto", "Set");
    alg_class_field(k_cemitter, "DeclaredIn", "Map");
    alg_class_field(k_cemitter, "VisibleDeclared", "Set");
    alg_class_field(k_cemitter, "ClassesIn", "Map");
    alg_class_field(k_cemitter, "ClassCounts", "Map");
    alg_class_field(k_cemitter, "VisibleClasses", "Set");
    alg_class_field(k_cemitter, "ObjectsIn", "Map");
    alg_class_field(k_cemitter, "VisibleObjects", "Set");
    alg_class_field(k_cemitter, "Logicals", "Integer");
    alg_class_field(k_cemitter, "Loops", "Integer");
    alg_class_field(k_cemitter, "TryDepth", "Integer");
    alg_class_field(k_cemitter, "TryEndings", "List");
    alg_class_field(k_cemitter, "TryFramed", "List");
    alg_class_field(k_cemitter, "LoopTryDepth", "Integer");
    alg_class_field(k_cemitter, "LoopLabels", "List");
    alg_class_field(k_cemitter, "LoopDepths", "List");
    alg_class_field(k_cemitter, "Jumped", "Set");
    alg_class_field(k_cemitter, "LabelDepths", "List");
    alg_class_field(k_cemitter, "Volatiles", "Boolean");
    alg_class_field(k_cemitter, "Renames", "Map");
    alg_class_field(k_cemitter, "Overloaded", "Set");
    alg_class_field(k_cemitter, "OverloadsIn", "Map");
    alg_class_field(k_cemitter, "Tables", "Set");
    alg_class_field(k_cemitter, "SetsBuilt", "Set");
    alg_class_field(k_cemitter, "Renamed", "Set");
    alg_class_field(k_cemitter, "ImportedFrom", "Map");
    alg_class_field(k_cemitter, "AmbiguousImports", "Map");
    alg_class_field(k_cemitter, "AmbiguousMembers", "Map");
    alg_class_field(k_cemitter, "Boxed", "List");
    alg_class_field(k_cemitter, "Cells", "List");
    alg_class_field(k_cemitter, "Captured", "Map");
    alg_class_field(k_cemitter, "Globals", "Set");
    alg_class_field(k_cemitter, "TopLevel", "Set");
    alg_class_field(k_cemitter, "GlobalsIn", "Map");
    alg_class_field(k_cemitter, "UnitExports", "Map");
    alg_class_field(k_cemitter, "UnitCanonical", "Map");
    alg_class_field(k_cemitter, "UnitAll", "Map");
    alg_class_field(k_cemitter, "ShadowNames", "Set");
    alg_class_field(k_cemitter, "ShadowArities", "Set");
    alg_class_field(k_cemitter, "ShadowWhole", "Set");
    alg_class_field(k_cemitter, "Warned", "Set");
    alg_class_field(k_cemitter, "BuiltinThunks", "Set");
    alg_class_field(k_cemitter, "Canonical", "Map");
    alg_class_field(k_cemitter, "InsideNested", "Boolean");
    alg_class_field(k_cemitter, "NestedIn", "String");
    alg_class_field(k_cemitter, "EmitTests", "Boolean");
    alg_class_field(k_cemitter, "Tests", "List");
    alg_class_field(k_cemitter, "TestFiles", "List");
    alg_class_field(k_cemitter, "CurrentFile", "String");
    alg_class_field(k_cemitter, "SourceFile", "String");
    alg_class_field(k_cemitter, "Classes", "Map");
    alg_class_field(k_cemitter, "OwnClasses", "Set");
    alg_class_field(k_cemitter, "Objects", "Set");
    alg_class_field(k_cemitter, "EnumTypes", "Set");
    alg_class_field(k_cemitter, "EnumMembers", "Map");
    alg_class_field(k_cemitter, "CurrentClass", "String");
    alg_class_field(k_cemitter, "VisibleFields", "Set");
    alg_class_field(k_cemitter, "VisibleMethods", "Set");
    alg_class_initializer(k_cemitter, i_cemitter);
    alg_class_method(k_cemitter, "Init", m_cemitter_init_0, 0, NULL);
    alg_class_method(k_cemitter, "Unsupported", m_cemitter_unsupported_1, 1, t_cemitter_unsupported_1);
    alg_class_method(k_cemitter, "Line", m_cemitter_line_1, 1, t_cemitter_line_1);
    alg_class_method(k_cemitter, "Mangle", m_cemitter_mangle_2_string_string, 2, t_cemitter_mangle_2_string_string);
    alg_class_method(k_cemitter, "SymbolOf", m_cemitter_symbolof_2_string_string, 2, t_cemitter_symbolof_2_string_string);
    alg_class_method(k_cemitter, "ClassHandle", m_cemitter_classhandle_1_string, 1, t_cemitter_classhandle_1_string);
    alg_class_method(k_cemitter, "InitName", m_cemitter_initname_1_string, 1, t_cemitter_initname_1_string);
    alg_class_method(k_cemitter, "EnumTypeName", m_cemitter_enumtypename_1_string, 1, t_cemitter_enumtypename_1_string);
    alg_class_method(k_cemitter, "EnumMemberName", m_cemitter_enummembername_2_string_string, 2, t_cemitter_enummembername_2_string_string);
    alg_class_method(k_cemitter, "HexOf", m_cemitter_hexof_1_integer, 1, t_cemitter_hexof_1_integer);
    alg_class_method(k_cemitter, "Escaped", m_cemitter_escaped_1_string, 1, t_cemitter_escaped_1_string);
    alg_class_method(k_cemitter, "Sanitize", m_cemitter_sanitize_1_string, 1, t_cemitter_sanitize_1_string);
    alg_class_method(k_cemitter, "CollectUnits", m_cemitter_collectunits_5_list_string_list_list_string, 5, t_cemitter_collectunits_5_list_string_list_list_string);
    alg_class_method(k_cemitter, "UnitNameOf", m_cemitter_unitnameof_1_string, 1, t_cemitter_unitnameof_1_string);
    alg_class_method(k_cemitter, "VariableName", m_cemitter_variablename_1_string, 1, t_cemitter_variablename_1_string);
    alg_class_method(k_cemitter, "DeclaredFlag", m_cemitter_declaredflag_1_string, 1, t_cemitter_declaredflag_1_string);
    alg_class_method(k_cemitter, "FunctionName", m_cemitter_functionname_1_string, 1, t_cemitter_functionname_1_string);
    alg_class_method(k_cemitter, "HandleName", m_cemitter_handlename_1_string, 1, t_cemitter_handlename_1_string);
    alg_class_method(k_cemitter, "SetName", m_cemitter_setname_1_string, 1, t_cemitter_setname_1_string);
    alg_class_method(k_cemitter, "IsOverloadSet", m_cemitter_isoverloadset_1_string, 1, t_cemitter_isoverloadset_1_string);
    alg_class_method(k_cemitter, "SubprogramValue", m_cemitter_subprogramvalue_1_string, 1, t_cemitter_subprogramvalue_1_string);
    alg_class_method(k_cemitter, "FunctionSymbol", m_cemitter_functionsymbol_1, 1, t_cemitter_functionsymbol_1);
    alg_class_method(k_cemitter, "Prototype", m_cemitter_prototype_1, 1, t_cemitter_prototype_1);
    alg_class_method(k_cemitter, "RunsWhenTesting", m_cemitter_runswhentesting_1_stmt, 1, t_cemitter_runswhentesting_1_stmt);
    alg_class_method(k_cemitter, "Exported", m_cemitter_exported_1_string, 1, t_cemitter_exported_1_string);
    alg_class_method(k_cemitter, "DeclareValue", m_cemitter_declarevalue_2_string_string, 2, t_cemitter_declarevalue_2_string_string);
    alg_class_method(k_cemitter, "DeclareValue", m_cemitter_declarevalue_3_string_string_boolean, 3, t_cemitter_declarevalue_3_string_string_boolean);
    alg_class_method(k_cemitter, "DeclareVariable", m_cemitter_declarevariable_2_string_string, 2, t_cemitter_declarevariable_2_string_string);
    alg_class_method(k_cemitter, "DeclareVariable", m_cemitter_declarevariable_3_string_string_boolean, 3, t_cemitter_declarevariable_3_string_string_boolean);
    alg_class_method(k_cemitter, "IsTest", m_cemitter_istest_1, 1, t_cemitter_istest_1);
    alg_class_method(k_cemitter, "CollectFunctions", m_cemitter_collectfunctions_2_list_boolean, 2, t_cemitter_collectfunctions_2_list_boolean);
    alg_class_method(k_cemitter, "CollectGlobals", m_cemitter_collectglobals_1_list, 1, t_cemitter_collectglobals_1_list);
    alg_class_method(k_cemitter, "CompilingFile", m_cemitter_compilingfile_1_string, 1, t_cemitter_compilingfile_1_string);
    alg_class_method(k_cemitter, "WithTests", m_cemitter_withtests_0, 0, NULL);
    alg_class_method(k_cemitter, "Emit", m_cemitter_emit_2_list_string, 2, t_cemitter_emit_2_list_string);
    alg_class_method(k_cemitter, "UnitHeader", m_cemitter_unitheader_1, 1, t_cemitter_unitheader_1);
    alg_class_method(k_cemitter, "UnitSource", m_cemitter_unitsource_4_list_boolean_string, 4, t_cemitter_unitsource_4_list_boolean_string);
    alg_class_method(k_cemitter, "Upper", m_cemitter_upper_1_string, 1, t_cemitter_upper_1_string);
    alg_class_method(k_cemitter, "EmitTestRunner", m_cemitter_emittestrunner_0, 0, NULL);
    alg_class_method(k_cemitter, "Execute", m_cemitter_execute_1, 1, t_cemitter_execute_1);
    alg_class_method(k_cemitter, "Evaluate", m_cemitter_evaluate_1, 1, t_cemitter_evaluate_1);
    alg_class_method(k_cemitter, "EmitTest", m_cemitter_emittest_1, 1, t_cemitter_emittest_1);
    alg_class_method(k_cemitter, "RefuseBareBinding", m_cemitter_refusebarebinding_1, 1, t_cemitter_refusebarebinding_1);
    alg_class_method(k_cemitter, "DeclaresNested", m_cemitter_declaresnested_1_list, 1, t_cemitter_declaresnested_1_list);
    alg_class_method(k_cemitter, "AddOnce", m_cemitter_addonce_2_list_string, 2, t_cemitter_addonce_2_list_string);
    alg_class_method(k_cemitter, "CollectBindings", m_cemitter_collectbindings_2_list_list, 2, t_cemitter_collectbindings_2_list_list);
    alg_class_method(k_cemitter, "CollectDeclaredTypes", m_cemitter_collectdeclaredtypes_3_list_list_list, 3, t_cemitter_collectdeclaredtypes_3_list_list_list);
    alg_class_method(k_cemitter, "OpensAScope", m_cemitter_opensascope_1, 1, t_cemitter_opensascope_1);
    alg_class_method(k_cemitter, "BoundNames", m_cemitter_boundnames_1, 1, t_cemitter_boundnames_1);
    alg_class_method(k_cemitter, "BoxesFor", m_cemitter_boxesfor_1_list, 1, t_cemitter_boxesfor_1_list);
    alg_class_method(k_cemitter, "Cell", m_cemitter_cell_1_string, 1, t_cemitter_cell_1_string);
    alg_class_method(k_cemitter, "ThisRef", m_cemitter_thisref_0, 0, NULL);
    alg_class_method(k_cemitter, "CellPointer", m_cemitter_cellpointer_1_string, 1, t_cemitter_cellpointer_1_string);
    alg_class_method(k_cemitter, "VisibleCells", m_cemitter_visiblecells_2_map_list, 2, t_cemitter_visiblecells_2_map_list);
    alg_class_method(k_cemitter, "Read", m_cemitter_read_1_string, 1, t_cemitter_read_1_string);
    alg_class_method(k_cemitter, "Assigned", m_cemitter_assigned_2_string_string, 2, t_cemitter_assigned_2_string_string);
    alg_class_method(k_cemitter, "ClosureOf", m_cemitter_closureof_2_list, 2, t_cemitter_closureof_2_list);
    alg_class_method(k_cemitter, "ContainsTry", m_cemitter_containstry_1_list, 1, t_cemitter_containstry_1_list);
    alg_class_method(k_cemitter, "Local", m_cemitter_local_0, 0, NULL);
    alg_class_method(k_cemitter, "RequireCell", m_cemitter_requirecell_1_string, 1, t_cemitter_requirecell_1_string);
    alg_class_method(k_cemitter, "OpenScope", m_cemitter_openscope_0, 0, NULL);
    alg_class_method(k_cemitter, "CloseScope", m_cemitter_closescope_1_list, 1, t_cemitter_closescope_1_list);
    alg_class_method(k_cemitter, "Root", m_cemitter_root_2_string_string, 2, t_cemitter_root_2_string_string);
    alg_class_method(k_cemitter, "EmitSafePoint", m_cemitter_emitsafepoint_0, 0, NULL);
    alg_class_method(k_cemitter, "DeclareLocal", m_cemitter_declarelocal_2_string_string, 2, t_cemitter_declarelocal_2_string_string);
    alg_class_method(k_cemitter, "EmitReturn", m_cemitter_emitreturn_1_string, 1, t_cemitter_emitreturn_1_string);
    alg_class_method(k_cemitter, "OpenRoots", m_cemitter_openroots_1_boolean, 1, t_cemitter_openroots_1_boolean);
    alg_class_method(k_cemitter, "CloseRoots", m_cemitter_closeroots_1_string, 1, t_cemitter_closeroots_1_string);
    alg_class_method(k_cemitter, "OpenHolds", m_cemitter_openholds_0, 0, NULL);
    alg_class_method(k_cemitter, "ExecuteHeld", m_cemitter_executeheld_2_string, 2, t_cemitter_executeheld_2_string);
    alg_class_method(k_cemitter, "VoidCall", m_cemitter_voidcall_1_string, 1, t_cemitter_voidcall_1_string);
    alg_class_method(k_cemitter, "NeedsHold", m_cemitter_needshold_1, 1, t_cemitter_needshold_1);
    alg_class_method(k_cemitter, "OrderConstant", m_cemitter_orderconstant_1, 1, t_cemitter_orderconstant_1);
    alg_class_method(k_cemitter, "OrderPure", m_cemitter_orderpure_1, 1, t_cemitter_orderpure_1);
    alg_class_method(k_cemitter, "OrderTemp", m_cemitter_ordertemp_0, 0, NULL);
    alg_class_method(k_cemitter, "OrderTempDeclaration", m_cemitter_ordertempdeclaration_1_integer, 1, t_cemitter_ordertempdeclaration_1_integer);
    alg_class_method(k_cemitter, "InOrder", m_cemitter_inorder_2_list_list, 2, t_cemitter_inorder_2_list_list);
    alg_class_method(k_cemitter, "OrderedTexts", m_cemitter_orderedtexts_1_list, 1, t_cemitter_orderedtexts_1_list);
    alg_class_method(k_cemitter, "Sequenced", m_cemitter_sequenced_2_list_string, 2, t_cemitter_sequenced_2_list_string);
    alg_class_method(k_cemitter, "DeclaresLocal", m_cemitter_declareslocal_1_list, 1, t_cemitter_declareslocal_1_list);
    alg_class_method(k_cemitter, "DeclareCell", m_cemitter_declarecell_2_string_string, 2, t_cemitter_declarecell_2_string_string);
    alg_class_method(k_cemitter, "HoistCells", m_cemitter_hoistcells_1_list, 1, t_cemitter_hoistcells_1_list);
    alg_class_method(k_cemitter, "EmitHandlerBody", m_cemitter_emithandlerbody_3_string, 3, t_cemitter_emithandlerbody_3_string);
    alg_class_method(k_cemitter, "EmitHandlerBody", m_cemitter_emithandlerbody_2_string, 2, t_cemitter_emithandlerbody_2_string);
    alg_class_method(k_cemitter, "DeclaredTypes", m_cemitter_declaredtypes_1, 1, t_cemitter_declaredtypes_1);
    alg_class_method(k_cemitter, "ParameterTable", m_cemitter_parametertable_1, 1, t_cemitter_parametertable_1);
    alg_class_method(k_cemitter, "CollectShadowArities", m_cemitter_collectshadowarities_2_list_list, 2, t_cemitter_collectshadowarities_2_list_list);
    alg_class_method(k_cemitter, "TakesOver", m_cemitter_takesover_2_string_integer, 2, t_cemitter_takesover_2_string_integer);
    alg_class_method(k_cemitter, "Variadic", m_cemitter_variadic_1, 1, t_cemitter_variadic_1);
    alg_class_method(k_cemitter, "MethodSymbol", m_cemitter_methodsymbol_2_string, 2, t_cemitter_methodsymbol_2_string);
    alg_class_method(k_cemitter, "NamesVisible", m_cemitter_namesvisible_3_string_list_boolean, 3, t_cemitter_namesvisible_3_string_list_boolean);
    alg_class_method(k_cemitter, "EmitMethod", m_cemitter_emitmethod_2_string, 2, t_cemitter_emitmethod_2_string);
    alg_class_method(k_cemitter, "EmitClass", m_cemitter_emitclass_5_string_list_list_boolean, 5, t_cemitter_emitclass_5_string_list_list_boolean);
    alg_class_method(k_cemitter, "Built", m_cemitter_built_2_boolean_string, 2, t_cemitter_built_2_boolean_string);
    alg_class_method(k_cemitter, "VisitVarStmt", m_cemitter_visitvarstmt_1_varstmt, 1, t_cemitter_visitvarstmt_1_varstmt);
    alg_class_method(k_cemitter, "VisitExpressionStmt", m_cemitter_visitexpressionstmt_1_expressionstmt, 1, t_cemitter_visitexpressionstmt_1_expressionstmt);
    alg_class_method(k_cemitter, "PushLabels", m_cemitter_pushlabels_1_list, 1, t_cemitter_pushlabels_1_list);
    alg_class_method(k_cemitter, "PopLabels", m_cemitter_poplabels_0, 0, NULL);
    alg_class_method(k_cemitter, "DepthOfLabel", m_cemitter_depthoflabel_1_string, 1, t_cemitter_depthoflabel_1_string);
    alg_class_method(k_cemitter, "GotoTarget", m_cemitter_gototarget_1_string, 1, t_cemitter_gototarget_1_string);
    alg_class_method(k_cemitter, "VisitGotoStmt", m_cemitter_visitgotostmt_1_gotostmt, 1, t_cemitter_visitgotostmt_1_gotostmt);
    alg_class_method(k_cemitter, "VisitBlockStmt", m_cemitter_visitblockstmt_1_blockstmt, 1, t_cemitter_visitblockstmt_1_blockstmt);
    alg_class_method(k_cemitter, "VisitIfStmt", m_cemitter_visitifstmt_1_ifstmt, 1, t_cemitter_visitifstmt_1_ifstmt);
    alg_class_method(k_cemitter, "VisitWhileStmt", m_cemitter_visitwhilestmt_1_whilestmt, 1, t_cemitter_visitwhilestmt_1_whilestmt);
    alg_class_method(k_cemitter, "EmitContinueTarget", m_cemitter_emitcontinuetarget_1_string, 1, t_cemitter_emitcontinuetarget_1_string);
    alg_class_method(k_cemitter, "EmitBreakTarget", m_cemitter_emitbreaktarget_1_string, 1, t_cemitter_emitbreaktarget_1_string);
    alg_class_method(k_cemitter, "VisitReturnStmt", m_cemitter_visitreturnstmt_1_returnstmt, 1, t_cemitter_visitreturnstmt_1_returnstmt);
    alg_class_method(k_cemitter, "EmitForeign", m_cemitter_emitforeign_1_functionstmt, 1, t_cemitter_emitforeign_1_functionstmt);
    alg_class_method(k_cemitter, "VisitFunctionStmt", m_cemitter_visitfunctionstmt_1_functionstmt, 1, t_cemitter_visitfunctionstmt_1_functionstmt);
    alg_class_method(k_cemitter, "TypeTable", m_cemitter_typetable_2_string_list, 2, t_cemitter_typetable_2_string_list);
    alg_class_method(k_cemitter, "VisitLiteral", m_cemitter_visitliteral_1_literalexpr, 1, t_cemitter_visitliteral_1_literalexpr);
    alg_class_method(k_cemitter, "VisitVariableExpr", m_cemitter_visitvariableexpr_1_variableexpr, 1, t_cemitter_visitvariableexpr_1_variableexpr);
    alg_class_method(k_cemitter, "Guarded", m_cemitter_guarded_2_string_string, 2, t_cemitter_guarded_2_string_string);
    alg_class_method(k_cemitter, "OwnGlobal", m_cemitter_ownglobal_1_string, 1, t_cemitter_ownglobal_1_string);
    alg_class_method(k_cemitter, "VisibleGlobal", m_cemitter_visibleglobal_1_string, 1, t_cemitter_visibleglobal_1_string);
    alg_class_method(k_cemitter, "VisibleSubprogram", m_cemitter_visiblesubprogram_1_string, 1, t_cemitter_visiblesubprogram_1_string);
    alg_class_method(k_cemitter, "ClassDeclaredIn", m_cemitter_classdeclaredin_2_string_string, 2, t_cemitter_classdeclaredin_2_string_string);
    alg_class_method(k_cemitter, "SingletonDeclaredIn", m_cemitter_singletondeclaredin_2_string_string, 2, t_cemitter_singletondeclaredin_2_string_string);
    alg_class_method(k_cemitter, "NamedIn", m_cemitter_namedin_3_map_string_string, 3, t_cemitter_namedin_3_map_string_string);
    alg_class_method(k_cemitter, "Missing", m_cemitter_missing_2_string_token, 2, t_cemitter_missing_2_string_token);
    alg_class_method(k_cemitter, "MissingName", m_cemitter_missingname_1_string, 1, t_cemitter_missingname_1_string);
    alg_class_method(k_cemitter, "Spelled", m_cemitter_spelled_1_string, 1, t_cemitter_spelled_1_string);
    alg_class_method(k_cemitter, "Unreachable", m_cemitter_unreachable_1_string, 1, t_cemitter_unreachable_1_string);
    alg_class_method(k_cemitter, "BoundValue", m_cemitter_boundvalue_3_string, 3, t_cemitter_boundvalue_3_string);
    alg_class_method(k_cemitter, "Elidable", m_cemitter_elidable_2, 2, t_cemitter_elidable_2);
    alg_class_method(k_cemitter, "VisitAssignExpr", m_cemitter_visitassignexpr_1_assignexpr, 1, t_cemitter_visitassignexpr_1_assignexpr);
    alg_class_method(k_cemitter, "VisitGrouping", m_cemitter_visitgrouping_1_groupingexpr, 1, t_cemitter_visitgrouping_1_groupingexpr);
    alg_class_method(k_cemitter, "VisitGuard", m_cemitter_visitguard_1_guardexpr, 1, t_cemitter_visitguard_1_guardexpr);
    alg_class_method(k_cemitter, "VisitChain", m_cemitter_visitchain_1_chainexpr, 1, t_cemitter_visitchain_1_chainexpr);
    alg_class_method(k_cemitter, "DeclaresType", m_cemitter_declarestype_1_string, 1, t_cemitter_declarestype_1_string);
    alg_class_method(k_cemitter, "ResolvedKind", m_cemitter_resolvedkind_1_string, 1, t_cemitter_resolvedkind_1_string);
    alg_class_method(k_cemitter, "BuiltinTypeName", m_cemitter_builtintypename_1_string, 1, t_cemitter_builtintypename_1_string);
    alg_class_method(k_cemitter, "ResolvedClass", m_cemitter_resolvedclass_1_string, 1, t_cemitter_resolvedclass_1_string);
    alg_class_method(k_cemitter, "VisitIsExpr", m_cemitter_visitisexpr_1_isexpr, 1, t_cemitter_visitisexpr_1_isexpr);
    alg_class_method(k_cemitter, "VisitUnary", m_cemitter_visitunary_1_unaryexpr, 1, t_cemitter_visitunary_1_unaryexpr);
    alg_class_method(k_cemitter, "VisitBinary", m_cemitter_visitbinary_1_binaryexpr, 1, t_cemitter_visitbinary_1_binaryexpr);
    alg_class_method(k_cemitter, "BuiltinCounts", m_cemitter_builtincounts_1_string, 1, t_cemitter_builtincounts_1_string);
    alg_class_method(k_cemitter, "CountsMessage", m_cemitter_countsmessage_2_list_integer, 2, t_cemitter_countsmessage_2_list_integer);
    alg_class_method(k_cemitter, "CountsPhrase", m_cemitter_countsphrase_1_list, 1, t_cemitter_countsphrase_1_list);
    alg_class_method(k_cemitter, "RenamesOf", m_cemitter_renamesof_2_string_string, 2, t_cemitter_renamesof_2_string_string);
    alg_class_method(k_cemitter, "MarkAmbiguousImport", m_cemitter_markambiguousimport_3_string_string_string, 3, t_cemitter_markambiguousimport_3_string_string_string);
    alg_class_method(k_cemitter, "MarkAmbiguousMember", m_cemitter_markambiguousmember_3_string_string_string, 3, t_cemitter_markambiguousmember_3_string_string_string);
    alg_class_method(k_cemitter, "AmbiguousMessage", m_cemitter_ambiguousmessage_2_string_string, 2, t_cemitter_ambiguousmessage_2_string_string);
    alg_class_method(k_cemitter, "IsAssertion", m_cemitter_isassertion_1_string, 1, t_cemitter_isassertion_1_string);
    alg_class_method(k_cemitter, "BuiltinHandle", m_cemitter_builtinhandle_1_string, 1, t_cemitter_builtinhandle_1_string);
    alg_class_method(k_cemitter, "EmitBuiltinThunk", m_cemitter_emitbuiltinthunk_3_string_string_list, 3, t_cemitter_emitbuiltinthunk_3_string_string_list);
    alg_class_method(k_cemitter, "VoidBuiltin", m_cemitter_voidbuiltin_1_string, 1, t_cemitter_voidbuiltin_1_string);
    alg_class_method(k_cemitter, "Builtin", m_cemitter_builtin_2_string_integer, 2, t_cemitter_builtin_2_string_integer);
    alg_class_method(k_cemitter, "JoiningBuiltin", m_cemitter_joiningbuiltin_2_string_list, 2, t_cemitter_joiningbuiltin_2_string_list);
    alg_class_method(k_cemitter, "RunTogether", m_cemitter_runtogether_1_list, 1, t_cemitter_runtogether_1_list);
    alg_class_method(k_cemitter, "NameArray", m_cemitter_namearray_1_list, 1, t_cemitter_namearray_1_list);
    alg_class_method(k_cemitter, "Calling", m_cemitter_calling_3_string_list_list, 3, t_cemitter_calling_3_string_list_list);
    alg_class_method(k_cemitter, "Constructing", m_cemitter_constructing_3_string_list_list, 3, t_cemitter_constructing_3_string_list_list);
    alg_class_method(k_cemitter, "Invoking", m_cemitter_invoking_4_string_string_list_list, 4, t_cemitter_invoking_4_string_string_list_list);
    alg_class_method(k_cemitter, "InvokingOr", m_cemitter_invokingor_5_string_string_list_list_string, 5, t_cemitter_invokingor_5_string_string_list_list_string);
    alg_class_method(k_cemitter, "OverloadedElsewhere", m_cemitter_overloadedelsewhere_2_string_string, 2, t_cemitter_overloadedelsewhere_2_string_string);
    alg_class_method(k_cemitter, "ExtensionValue", m_cemitter_extensionvalue_1_getexpr, 1, t_cemitter_extensionvalue_1_getexpr);
    alg_class_method(k_cemitter, "ArgumentArray", m_cemitter_argumentarray_1_list, 1, t_cemitter_argumentarray_1_list);
    alg_class_method(k_cemitter, "ExportedNames", m_cemitter_exportednames_1_emitunit, 1, t_cemitter_exportednames_1_emitunit);
    alg_class_method(k_cemitter, "ConstructorFor", m_cemitter_constructorfor_3_string_list_string, 3, t_cemitter_constructorfor_3_string_list_string);
    alg_class_method(k_cemitter, "UnitSpelled", m_cemitter_unitspelled_1_string, 1, t_cemitter_unitspelled_1_string);
    alg_class_method(k_cemitter, "UnitCall", m_cemitter_unitcall_5_string_string_list_string_list, 5, t_cemitter_unitcall_5_string_string_list_string_list);
    alg_class_method(k_cemitter, "VisitCall", m_cemitter_visitcall_1_callexpr, 1, t_cemitter_visitcall_1_callexpr);
    alg_class_method(k_cemitter, "OrderedCall", m_cemitter_orderedcall_2_list_list, 2, t_cemitter_orderedcall_2_list_list);
    alg_class_method(k_cemitter, "CallText", m_cemitter_calltext_1_callexpr, 1, t_cemitter_calltext_1_callexpr);
    alg_class_method(k_cemitter, "VisitLogical", m_cemitter_visitlogical_1_logicalexpr, 1, t_cemitter_visitlogical_1_logicalexpr);
    alg_class_method(k_cemitter, "BoundArgument", m_cemitter_boundargument_3_integer, 3, t_cemitter_boundargument_3_integer);
    alg_class_method(k_cemitter, "ReportedName", m_cemitter_reportedname_1, 1, t_cemitter_reportedname_1);
    alg_class_method(k_cemitter, "AllLiterals", m_cemitter_allliterals_1_collectionexpr, 1, t_cemitter_allliterals_1_collectionexpr);
    alg_class_method(k_cemitter, "VisitCollectionExpr", m_cemitter_visitcollectionexpr_1_collectionexpr, 1, t_cemitter_visitcollectionexpr_1_collectionexpr);
    alg_class_method(k_cemitter, "HoistedCollection", m_cemitter_hoistedcollection_1_collectionexpr, 1, t_cemitter_hoistedcollection_1_collectionexpr);
    alg_class_method(k_cemitter, "ComputedCollection", m_cemitter_computedcollection_1_collectionexpr, 1, t_cemitter_computedcollection_1_collectionexpr);
    alg_class_method(k_cemitter, "VisitSubscriptExpr", m_cemitter_visitsubscriptexpr_1_subscriptexpr, 1, t_cemitter_visitsubscriptexpr_1_subscriptexpr);
    alg_class_method(k_cemitter, "VisitSetSubscriptExpr", m_cemitter_visitsetsubscriptexpr_1_setsubscriptexpr, 1, t_cemitter_visitsetsubscriptexpr_1_setsubscriptexpr);
    alg_class_method(k_cemitter, "UnitValue", m_cemitter_unitvalue_2_string_string, 2, t_cemitter_unitvalue_2_string_string);
    alg_class_method(k_cemitter, "VisitGetExpr", m_cemitter_visitgetexpr_1_getexpr, 1, t_cemitter_visitgetexpr_1_getexpr);
    alg_class_method(k_cemitter, "VisitSetExpr", m_cemitter_visitsetexpr_1_setexpr, 1, t_cemitter_visitsetexpr_1_setexpr);
    alg_class_method(k_cemitter, "VisitSuperExpr", m_cemitter_visitsuperexpr_1_superexpr, 1, t_cemitter_visitsuperexpr_1_superexpr);
    alg_class_method(k_cemitter, "VisitThisExpr", m_cemitter_visitthisexpr_1_thisexpr, 1, t_cemitter_visitthisexpr_1_thisexpr);
    alg_class_method(k_cemitter, "VisitClassStmt", m_cemitter_visitclassstmt_1_classstmt, 1, t_cemitter_visitclassstmt_1_classstmt);
    alg_class_method(k_cemitter, "VisitObjectStmt", m_cemitter_visitobjectstmt_1_objectstmt, 1, t_cemitter_visitobjectstmt_1_objectstmt);
    alg_class_method(k_cemitter, "VisitSubrangeStmt", m_cemitter_visitsubrangestmt_1_subrangestmt, 1, t_cemitter_visitsubrangestmt_1_subrangestmt);
    alg_class_method(k_cemitter, "EmitSubranges", m_cemitter_emitsubranges_0, 0, NULL);
    alg_class_method(k_cemitter, "VisitEnumStmt", m_cemitter_visitenumstmt_1_enumstmt, 1, t_cemitter_visitenumstmt_1_enumstmt);
    alg_class_method(k_cemitter, "VisitTryStmt", m_cemitter_visittrystmt_1_trystmt, 1, t_cemitter_visittrystmt_1_trystmt);
    alg_class_method(k_cemitter, "VisitRaiseStmt", m_cemitter_visitraisestmt_1_raisestmt, 1, t_cemitter_visitraisestmt_1_raisestmt);
    alg_class_method(k_cemitter, "VisitForInStmt", m_cemitter_visitforinstmt_1_forinstmt, 1, t_cemitter_visitforinstmt_1_forinstmt);
    alg_class_method(k_cemitter, "BreakTarget", m_cemitter_breaktarget_1_string, 1, t_cemitter_breaktarget_1_string);
    alg_class_method(k_cemitter, "ContinueTarget", m_cemitter_continuetarget_1_string, 1, t_cemitter_continuetarget_1_string);
    alg_class_method(k_cemitter, "DepthOfLoop", m_cemitter_depthofloop_1_string, 1, t_cemitter_depthofloop_1_string);
    alg_class_method(k_cemitter, "PopFramesTo", m_cemitter_popframesto_1_integer, 1, t_cemitter_popframesto_1_integer);
    alg_class_method(k_cemitter, "VisitBreakStmt", m_cemitter_visitbreakstmt_1_breakstmt, 1, t_cemitter_visitbreakstmt_1_breakstmt);
    alg_class_method(k_cemitter, "VisitContinueStmt", m_cemitter_visitcontinuestmt_1_continuestmt, 1, t_cemitter_visitcontinuestmt_1_continuestmt);
    alg_class_method(k_cemitter, "VisitLabelStmt", m_cemitter_visitlabelstmt_1_labelstmt, 1, t_cemitter_visitlabelstmt_1_labelstmt);
    alg_class_method(k_cemitter, "VisitVarGroupStmt", m_cemitter_visitvargroupstmt_1_vargroupstmt, 1, t_cemitter_visitvargroupstmt_1_vargroupstmt);
    alg_class_method(k_cemitter, "VisitModuleStmt", m_cemitter_visitmodulestmt_1_modulestmt, 1, t_cemitter_visitmodulestmt_1_modulestmt);
    int32_t rh_1679 = alg_hold_top;
    alg_hold_top = rh_1679;
    alg_hold_top = rh_1679;
    alg_hold_top = rh_1679;
    alg_hold_top = rh_1679;
    alg_hold_top = rh_1679;
    alg_hold_top = rh_1679;
    alg_hold_top = rh_1679;
    v_hoistVabove = alg_int(100);
    d_hoistVabove = true;
    alg_hold_top = rh_1679;
    alg_hold_top = rh_1679;
    alg_hold_top = rh_1679;
    alg_hold_top = rh_1679;
    alg_hold_top = rh_1679;
}
