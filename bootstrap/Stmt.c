/* Generated from Algol-24.  Do not edit. */
#include "Stmt.h"
#include "Expr.h"
#include "Token.h"

Value k_stmt;
Value k_blockstmt;
static const char *t_blockstmt_init_1_list[] = { "Statements : List" };
static const char *t_blockstmt_accept_1[] = { "Visitor : Any" };
Value k_expressionstmt;
static const char *t_expressionstmt_init_1_expr[] = { "Expression : Expr" };
static const char *t_expressionstmt_accept_1[] = { "Visitor : Any" };
Value k_varstmt;
static const char *t_varstmt_init_2_token_expr[] = { "Name : Token", "Initializer : Expr" };
static const char *t_varstmt_accept_1[] = { "Visitor : Any" };
Value k_vargroupstmt;
static const char *t_vargroupstmt_init_2_list_expr[] = { "Names : List", "Initializer : Expr" };
static const char *t_vargroupstmt_accept_1[] = { "Visitor : Any" };
Value k_ifstmt;
static const char *t_ifstmt_init_3_expr_stmt_stmt[] = { "Condition : Expr", "ThenBranch : Stmt", "ElseBranch : Stmt" };
static const char *t_ifstmt_accept_1[] = { "Visitor : Any" };
Value k_excepthandler;
static const char *t_excepthandler_init_3_string_token_stmt[] = { "Name : String", "NameToken : Token", "Body : Stmt" };
Value k_objectstmt;
static const char *t_objectstmt_init_4_token_variableexpr_list_list[] = { "Name : Token", "Superclass : VariableExpr", "Methods : List", "Fields : List" };
static const char *t_objectstmt_accept_1[] = { "Visitor : Any" };
Value k_modulestmt;
static const char *t_modulestmt_init_3_token_list_list[] = { "Name : Token", "Statements : List", "PrivateNames : List" };
static const char *t_modulestmt_accept_1[] = { "Visitor : Any" };
Value k_breakstmt;
static const char *t_breakstmt_init_1_token[] = { "Keyword : Token" };
static const char *t_breakstmt_accept_1[] = { "Visitor : Any" };
Value k_continuestmt;
static const char *t_continuestmt_init_1_token[] = { "Keyword : Token" };
static const char *t_continuestmt_accept_1[] = { "Visitor : Any" };
Value k_labelstmt;
static const char *t_labelstmt_init_2_token_stmt[] = { "Name : Token", "Inner : Stmt" };
static const char *t_labelstmt_accept_1[] = { "Visitor : Any" };
Value k_gotostmt;
static const char *t_gotostmt_init_2_token_string[] = { "Keyword : Token", "Label : String" };
static const char *t_gotostmt_accept_1[] = { "Visitor : Any" };
Value k_trystmt;
static const char *t_trystmt_init_2_stmt_map[] = { "TryBlock : Stmt", "Handlers : Map" };
static const char *t_trystmt_init_3_stmt_map_stmt[] = { "TryBlock : Stmt", "Handlers : Map", "Ending : Stmt" };
static const char *t_trystmt_accept_1[] = { "Visitor : Any" };
Value k_raisestmt;
static const char *t_raisestmt_init_2_token_expr[] = { "Keyword : Token", "Value : Expr" };
static const char *t_raisestmt_accept_1[] = { "Visitor : Any" };
Value k_forinstmt;
static const char *t_forinstmt_init_3_token_expr_stmt[] = { "Name : Token", "Iterable : Expr", "Body : Stmt" };
static const char *t_forinstmt_accept_1[] = { "Visitor : Any" };
Value k_whilestmt;
static const char *t_whilestmt_init_2_expr_stmt[] = { "Condition : Expr", "Body : Stmt" };
static const char *t_whilestmt_accept_1[] = { "Visitor : Any" };
Value k_functionstmt;
static const char *t_functionstmt_init_3_token_list_list[] = { "Name : Token", "Params : List", "Body : List" };
static const char *t_functionstmt_accept_1[] = { "Visitor : Any" };
Value k_returnstmt;
static const char *t_returnstmt_init_2_token_expr[] = { "Keyword : Token", "Value : Expr" };
static const char *t_returnstmt_accept_1[] = { "Visitor : Any" };
Value k_enumstmt;
static const char *t_enumstmt_init_2_token_list[] = { "Name : Token", "Members : List" };
static const char *t_enumstmt_accept_1[] = { "Visitor : Any" };
Value k_subrangestmt;
static const char *t_subrangestmt_init_3_token_integer_integer[] = { "Name : Token", "Low : Integer", "High : Integer" };
static const char *t_subrangestmt_accept_1[] = { "Visitor : Any" };
Value k_classstmt;
static const char *t_classstmt_init_4_token_variableexpr_list_list[] = { "Name : Token", "Superclass : VariableExpr", "Methods : List", "Fields : List" };
static const char *t_classstmt_accept_1[] = { "Visitor : Any" };

static Value i_stmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Line", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "File", alg_widen(alg_literal(""), "String"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value i_blockstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Statements", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_blockstmt_init_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_statements = alg_widen(args[0], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    int32_t rh_47 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Statements", v_statements)));
    alg_hold_top = rh_47;
    Value ret_0 = alg_nil();
    alg_root_top = rt_base;
    return ret_0;
}

static Value m_blockstmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_48 = alg_hold_top;
    Value ret_1 = alg_hold(alg_invoke(v_visitor, "VisitBlockStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_1;
    alg_hold_top = rh_48;
    Value ret_2 = alg_nil();
    alg_root_top = rt_base;
    return ret_2;
}

static Value i_expressionstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Expression", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_expressionstmt_init_1_expr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_expression = alg_widen(args[0], "Expr");
    (void)v_expression;
    alg_root(&v_expression, 1);
    int32_t rh_49 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Expression", v_expression)));
    alg_hold_top = rh_49;
    Value ret_3 = alg_nil();
    alg_root_top = rt_base;
    return ret_3;
}

static Value m_expressionstmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_50 = alg_hold_top;
    Value ret_4 = alg_hold(alg_invoke(v_visitor, "VisitExpressionStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_4;
    alg_hold_top = rh_50;
    Value ret_5 = alg_nil();
    alg_root_top = rt_base;
    return ret_5;
}

static Value i_varstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Name", alg_nil());
    alg_set_property(v_this, "Initializer", alg_nil());
    alg_set_property(v_this, "TypeName", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "Actual", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "IsConstant", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "PerCarrier", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "Generic", alg_widen(alg_literal(""), "String"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_varstmt_init_2_token_expr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_initializer = alg_widen(args[1], "Expr");
    (void)v_initializer;
    alg_root(&v_initializer, 1);
    int32_t rh_51 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_51;
    (void)(alg_hold(alg_set_property(v_this, "Initializer", v_initializer)));
    alg_hold_top = rh_51;
    Value ret_6 = alg_nil();
    alg_root_top = rt_base;
    return ret_6;
}

static Value m_varstmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_52 = alg_hold_top;
    Value ret_7 = alg_hold(alg_invoke(v_visitor, "VisitVarStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_7;
    alg_hold_top = rh_52;
    Value ret_8 = alg_nil();
    alg_root_top = rt_base;
    return ret_8;
}

static Value i_vargroupstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Names", alg_nil());
    alg_set_property(v_this, "Initializer", alg_nil());
    alg_set_property(v_this, "TypeName", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "Actual", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "Generic", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "IsConstant", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "PerCarrier", alg_widen(alg_bool(false), "Boolean"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_vargroupstmt_init_2_list_expr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_names = alg_widen(args[0], "List");
    (void)v_names;
    alg_root(&v_names, 1);
    Value v_initializer = alg_widen(args[1], "Expr");
    (void)v_initializer;
    alg_root(&v_initializer, 1);
    int32_t rh_53 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Names", v_names)));
    alg_hold_top = rh_53;
    (void)(alg_hold(alg_set_property(v_this, "Initializer", v_initializer)));
    alg_hold_top = rh_53;
    Value ret_9 = alg_nil();
    alg_root_top = rt_base;
    return ret_9;
}

static Value m_vargroupstmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_54 = alg_hold_top;
    Value ret_10 = alg_hold(alg_invoke(v_visitor, "VisitVarGroupStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_10;
    alg_hold_top = rh_54;
    Value ret_11 = alg_nil();
    alg_root_top = rt_base;
    return ret_11;
}

static Value i_ifstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Condition", alg_nil());
    alg_set_property(v_this, "ThenBranch", alg_nil());
    alg_set_property(v_this, "ElseBranch", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_ifstmt_init_3_expr_stmt_stmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_condition = alg_widen(args[0], "Expr");
    (void)v_condition;
    alg_root(&v_condition, 1);
    Value v_thenbranch = alg_widen(args[1], "Stmt");
    (void)v_thenbranch;
    alg_root(&v_thenbranch, 1);
    Value v_elsebranch = alg_widen(args[2], "Stmt");
    (void)v_elsebranch;
    alg_root(&v_elsebranch, 1);
    int32_t rh_55 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Condition", v_condition)));
    alg_hold_top = rh_55;
    (void)(alg_hold(alg_set_property(v_this, "ThenBranch", v_thenbranch)));
    alg_hold_top = rh_55;
    (void)(alg_hold(alg_set_property(v_this, "ElseBranch", v_elsebranch)));
    alg_hold_top = rh_55;
    Value ret_12 = alg_nil();
    alg_root_top = rt_base;
    return ret_12;
}

static Value m_ifstmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_56 = alg_hold_top;
    Value ret_13 = alg_hold(alg_invoke(v_visitor, "VisitIfStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_13;
    alg_hold_top = rh_56;
    Value ret_14 = alg_nil();
    alg_root_top = rt_base;
    return ret_14;
}

static Value i_excepthandler(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Name", alg_nil());
    alg_set_property(v_this, "NameToken", alg_nil());
    alg_set_property(v_this, "Body", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_excepthandler_init_3_string_token_stmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_nametoken = alg_widen(args[1], "Token");
    (void)v_nametoken;
    alg_root(&v_nametoken, 1);
    Value v_body = alg_widen(args[2], "Stmt");
    (void)v_body;
    alg_root(&v_body, 1);
    int32_t rh_57 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_57;
    (void)(alg_hold(alg_set_property(v_this, "NameToken", v_nametoken)));
    alg_hold_top = rh_57;
    (void)(alg_hold(alg_set_property(v_this, "Body", v_body)));
    alg_hold_top = rh_57;
    Value ret_15 = alg_nil();
    alg_root_top = rt_base;
    return ret_15;
}

static Value i_objectstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Name", alg_nil());
    alg_set_property(v_this, "Superclass", alg_nil());
    alg_set_property(v_this, "Methods", alg_nil());
    alg_set_property(v_this, "Fields", alg_nil());
    alg_set_property(v_this, "PrivateMembers", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_objectstmt_init_4_token_variableexpr_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_superclass = alg_widen(args[1], "VariableExpr");
    (void)v_superclass;
    alg_root(&v_superclass, 1);
    Value v_methods = alg_widen(args[2], "List");
    (void)v_methods;
    alg_root(&v_methods, 1);
    Value v_fields = alg_widen(args[3], "List");
    (void)v_fields;
    alg_root(&v_fields, 1);
    int32_t rh_58 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_58;
    (void)(alg_hold(alg_set_property(v_this, "Superclass", v_superclass)));
    alg_hold_top = rh_58;
    (void)(alg_hold(alg_set_property(v_this, "Methods", v_methods)));
    alg_hold_top = rh_58;
    (void)(alg_hold(alg_set_property(v_this, "Fields", v_fields)));
    alg_hold_top = rh_58;
    Value ret_16 = alg_nil();
    alg_root_top = rt_base;
    return ret_16;
}

static Value m_objectstmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_59 = alg_hold_top;
    Value ret_17 = alg_hold(alg_invoke(v_visitor, "VisitObjectStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_17;
    alg_hold_top = rh_59;
    Value ret_18 = alg_nil();
    alg_root_top = rt_base;
    return ret_18;
}

static Value i_modulestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Name", alg_nil());
    alg_set_property(v_this, "Statements", alg_nil());
    alg_set_property(v_this, "PrivateNames", alg_nil());
    alg_set_property(v_this, "FileName", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "UnitName", alg_widen(alg_literal(""), "String"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_modulestmt_init_3_token_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_statements = alg_widen(args[1], "List");
    (void)v_statements;
    alg_root(&v_statements, 1);
    Value v_privatenames = alg_widen(args[2], "List");
    (void)v_privatenames;
    alg_root(&v_privatenames, 1);
    int32_t rh_60 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_60;
    (void)(alg_hold(alg_set_property(v_this, "Statements", v_statements)));
    alg_hold_top = rh_60;
    (void)(alg_hold(alg_set_property(v_this, "PrivateNames", v_privatenames)));
    alg_hold_top = rh_60;
    Value ret_19 = alg_nil();
    alg_root_top = rt_base;
    return ret_19;
}

static Value m_modulestmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_61 = alg_hold_top;
    Value ret_20 = alg_hold(alg_invoke(v_visitor, "VisitModuleStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_20;
    alg_hold_top = rh_61;
    Value ret_21 = alg_nil();
    alg_root_top = rt_base;
    return ret_21;
}

static Value i_breakstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Keyword", alg_nil());
    alg_set_property(v_this, "Label", alg_widen(alg_literal(""), "String"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_breakstmt_init_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_keyword = alg_widen(args[0], "Token");
    (void)v_keyword;
    alg_root(&v_keyword, 1);
    int32_t rh_62 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Keyword", v_keyword)));
    alg_hold_top = rh_62;
    Value ret_22 = alg_nil();
    alg_root_top = rt_base;
    return ret_22;
}

static Value m_breakstmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_63 = alg_hold_top;
    Value ret_23 = alg_hold(alg_invoke(v_visitor, "VisitBreakStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_23;
    alg_hold_top = rh_63;
    Value ret_24 = alg_nil();
    alg_root_top = rt_base;
    return ret_24;
}

static Value i_continuestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Keyword", alg_nil());
    alg_set_property(v_this, "Label", alg_widen(alg_literal(""), "String"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_continuestmt_init_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_keyword = alg_widen(args[0], "Token");
    (void)v_keyword;
    alg_root(&v_keyword, 1);
    int32_t rh_64 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Keyword", v_keyword)));
    alg_hold_top = rh_64;
    Value ret_25 = alg_nil();
    alg_root_top = rt_base;
    return ret_25;
}

static Value m_continuestmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_65 = alg_hold_top;
    Value ret_26 = alg_hold(alg_invoke(v_visitor, "VisitContinueStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_26;
    alg_hold_top = rh_65;
    Value ret_27 = alg_nil();
    alg_root_top = rt_base;
    return ret_27;
}

static Value i_labelstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Name", alg_nil());
    alg_set_property(v_this, "Inner", alg_nil());
    alg_set_property(v_this, "Targeted", alg_widen(alg_bool(false), "Boolean"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_labelstmt_init_2_token_stmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_inner = alg_widen(args[1], "Stmt");
    (void)v_inner;
    alg_root(&v_inner, 1);
    int32_t rh_66 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_66;
    (void)(alg_hold(alg_set_property(v_this, "Inner", v_inner)));
    alg_hold_top = rh_66;
    Value ret_28 = alg_nil();
    alg_root_top = rt_base;
    return ret_28;
}

static Value m_labelstmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_67 = alg_hold_top;
    Value ret_29 = alg_hold(alg_invoke(v_visitor, "VisitLabelStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_29;
    alg_hold_top = rh_67;
    Value ret_30 = alg_nil();
    alg_root_top = rt_base;
    return ret_30;
}

static Value i_gotostmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Keyword", alg_nil());
    alg_set_property(v_this, "Label", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_gotostmt_init_2_token_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_keyword = alg_widen(args[0], "Token");
    (void)v_keyword;
    alg_root(&v_keyword, 1);
    Value v_label = alg_widen(args[1], "String");
    (void)v_label;
    alg_root(&v_label, 1);
    int32_t rh_68 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Keyword", v_keyword)));
    alg_hold_top = rh_68;
    (void)(alg_hold(alg_set_property(v_this, "Label", v_label)));
    alg_hold_top = rh_68;
    Value ret_31 = alg_nil();
    alg_root_top = rt_base;
    return ret_31;
}

static Value m_gotostmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_69 = alg_hold_top;
    Value ret_32 = alg_hold(alg_invoke(v_visitor, "VisitGotoStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_32;
    alg_hold_top = rh_69;
    Value ret_33 = alg_nil();
    alg_root_top = rt_base;
    return ret_33;
}

static Value i_trystmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "TryBlock", alg_nil());
    alg_set_property(v_this, "Handlers", alg_nil());
    alg_set_property(v_this, "Ending", alg_widen(alg_nil(), "Stmt"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_trystmt_init_2_stmt_map(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_tryblock = alg_widen(args[0], "Stmt");
    (void)v_tryblock;
    alg_root(&v_tryblock, 1);
    Value v_handlers = alg_widen(args[1], "Map");
    (void)v_handlers;
    alg_root(&v_handlers, 1);
    int32_t rh_70 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "TryBlock", v_tryblock)));
    alg_hold_top = rh_70;
    (void)(alg_hold(alg_set_property(v_this, "Handlers", v_handlers)));
    alg_hold_top = rh_70;
    (void)(alg_hold(alg_set_property(v_this, "Ending", alg_widen(alg_nil(), "Stmt"))));
    alg_hold_top = rh_70;
    Value ret_34 = alg_nil();
    alg_root_top = rt_base;
    return ret_34;
}

static Value m_trystmt_init_3_stmt_map_stmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_tryblock = alg_widen(args[0], "Stmt");
    (void)v_tryblock;
    alg_root(&v_tryblock, 1);
    Value v_handlers = alg_widen(args[1], "Map");
    (void)v_handlers;
    alg_root(&v_handlers, 1);
    Value v_ending = alg_widen(args[2], "Stmt");
    (void)v_ending;
    alg_root(&v_ending, 1);
    int32_t rh_71 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "TryBlock", v_tryblock)));
    alg_hold_top = rh_71;
    (void)(alg_hold(alg_set_property(v_this, "Handlers", v_handlers)));
    alg_hold_top = rh_71;
    (void)(alg_hold(alg_set_property(v_this, "Ending", v_ending)));
    alg_hold_top = rh_71;
    Value ret_35 = alg_nil();
    alg_root_top = rt_base;
    return ret_35;
}

static Value m_trystmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_72 = alg_hold_top;
    Value ret_36 = alg_hold(alg_invoke(v_visitor, "VisitTryStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_36;
    alg_hold_top = rh_72;
    Value ret_37 = alg_nil();
    alg_root_top = rt_base;
    return ret_37;
}

static Value i_raisestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Keyword", alg_nil());
    alg_set_property(v_this, "Value", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_raisestmt_init_2_token_expr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_keyword = alg_widen(args[0], "Token");
    (void)v_keyword;
    alg_root(&v_keyword, 1);
    Value v_value = alg_widen(args[1], "Expr");
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_73 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Keyword", v_keyword)));
    alg_hold_top = rh_73;
    (void)(alg_hold(alg_set_property(v_this, "Value", v_value)));
    alg_hold_top = rh_73;
    Value ret_38 = alg_nil();
    alg_root_top = rt_base;
    return ret_38;
}

static Value m_raisestmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_74 = alg_hold_top;
    Value ret_39 = alg_hold(alg_invoke(v_visitor, "VisitRaiseStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_39;
    alg_hold_top = rh_74;
    Value ret_40 = alg_nil();
    alg_root_top = rt_base;
    return ret_40;
}

static Value i_forinstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Name", alg_nil());
    alg_set_property(v_this, "Iterable", alg_nil());
    alg_set_property(v_this, "Body", alg_nil());
    alg_set_property(v_this, "Label", alg_widen(alg_literal(""), "String"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_forinstmt_init_3_token_expr_stmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_iterable = alg_widen(args[1], "Expr");
    (void)v_iterable;
    alg_root(&v_iterable, 1);
    Value v_body = alg_widen(args[2], "Stmt");
    (void)v_body;
    alg_root(&v_body, 1);
    int32_t rh_75 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_75;
    (void)(alg_hold(alg_set_property(v_this, "Iterable", v_iterable)));
    alg_hold_top = rh_75;
    (void)(alg_hold(alg_set_property(v_this, "Body", v_body)));
    alg_hold_top = rh_75;
    Value ret_41 = alg_nil();
    alg_root_top = rt_base;
    return ret_41;
}

static Value m_forinstmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_76 = alg_hold_top;
    Value ret_42 = alg_hold(alg_invoke(v_visitor, "VisitForInStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_42;
    alg_hold_top = rh_76;
    Value ret_43 = alg_nil();
    alg_root_top = rt_base;
    return ret_43;
}

static Value i_whilestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Condition", alg_nil());
    alg_set_property(v_this, "Body", alg_nil());
    alg_set_property(v_this, "Increment", alg_widen(alg_nil(), "Expr"));
    alg_set_property(v_this, "Label", alg_widen(alg_literal(""), "String"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_whilestmt_init_2_expr_stmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_condition = alg_widen(args[0], "Expr");
    (void)v_condition;
    alg_root(&v_condition, 1);
    Value v_body = alg_widen(args[1], "Stmt");
    (void)v_body;
    alg_root(&v_body, 1);
    int32_t rh_77 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Condition", v_condition)));
    alg_hold_top = rh_77;
    (void)(alg_hold(alg_set_property(v_this, "Body", v_body)));
    alg_hold_top = rh_77;
    Value ret_44 = alg_nil();
    alg_root_top = rt_base;
    return ret_44;
}

static Value m_whilestmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_78 = alg_hold_top;
    Value ret_45 = alg_hold(alg_invoke(v_visitor, "VisitWhileStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_45;
    alg_hold_top = rh_78;
    Value ret_46 = alg_nil();
    alg_root_top = rt_base;
    return ret_46;
}

static Value i_functionstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Name", alg_nil());
    alg_set_property(v_this, "Params", alg_nil());
    alg_set_property(v_this, "Body", alg_nil());
    alg_set_property(v_this, "ReturnType", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "ParamTypes", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_set_property(v_this, "ParamGenerics", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_set_property(v_this, "Symbol", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "Library", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "IsProperty", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "IsExtension", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "ReturnGeneric", alg_widen(alg_literal(""), "String"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_functionstmt_init_3_token_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_params = alg_widen(args[1], "List");
    (void)v_params;
    alg_root(&v_params, 1);
    Value v_body = alg_widen(args[2], "List");
    (void)v_body;
    alg_root(&v_body, 1);
    int32_t rh_79 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_79;
    (void)(alg_hold(alg_set_property(v_this, "Params", v_params)));
    alg_hold_top = rh_79;
    (void)(alg_hold(alg_set_property(v_this, "Body", v_body)));
    alg_hold_top = rh_79;
    Value ret_47 = alg_nil();
    alg_root_top = rt_base;
    return ret_47;
}

static Value m_functionstmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_80 = alg_hold_top;
    Value ret_48 = alg_hold(alg_invoke(v_visitor, "VisitFunctionStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_48;
    alg_hold_top = rh_80;
    Value ret_49 = alg_nil();
    alg_root_top = rt_base;
    return ret_49;
}

static Value i_returnstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Keyword", alg_nil());
    alg_set_property(v_this, "Value", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_returnstmt_init_2_token_expr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_keyword = alg_widen(args[0], "Token");
    (void)v_keyword;
    alg_root(&v_keyword, 1);
    Value v_value = alg_widen(args[1], "Expr");
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_81 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Keyword", v_keyword)));
    alg_hold_top = rh_81;
    (void)(alg_hold(alg_set_property(v_this, "Value", v_value)));
    alg_hold_top = rh_81;
    Value ret_50 = alg_nil();
    alg_root_top = rt_base;
    return ret_50;
}

static Value m_returnstmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_82 = alg_hold_top;
    Value ret_51 = alg_hold(alg_invoke(v_visitor, "VisitReturnStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_51;
    alg_hold_top = rh_82;
    Value ret_52 = alg_nil();
    alg_root_top = rt_base;
    return ret_52;
}

static Value i_enumstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Name", alg_nil());
    alg_set_property(v_this, "Members", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_enumstmt_init_2_token_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_members = alg_widen(args[1], "List");
    (void)v_members;
    alg_root(&v_members, 1);
    int32_t rh_83 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_83;
    (void)(alg_hold(alg_set_property(v_this, "Members", v_members)));
    alg_hold_top = rh_83;
    Value ret_53 = alg_nil();
    alg_root_top = rt_base;
    return ret_53;
}

static Value m_enumstmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_84 = alg_hold_top;
    Value ret_54 = alg_hold(alg_invoke(v_visitor, "VisitEnumStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_54;
    alg_hold_top = rh_84;
    Value ret_55 = alg_nil();
    alg_root_top = rt_base;
    return ret_55;
}

static Value i_subrangestmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Name", alg_nil());
    alg_set_property(v_this, "Low", alg_nil());
    alg_set_property(v_this, "High", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_subrangestmt_init_3_token_integer_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_low = alg_widen(args[1], "Integer");
    (void)v_low;
    alg_root(&v_low, 1);
    Value v_high = alg_widen(args[2], "Integer");
    (void)v_high;
    alg_root(&v_high, 1);
    int32_t rh_85 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_85;
    (void)(alg_hold(alg_set_property(v_this, "Low", v_low)));
    alg_hold_top = rh_85;
    (void)(alg_hold(alg_set_property(v_this, "High", v_high)));
    alg_hold_top = rh_85;
    Value ret_56 = alg_nil();
    alg_root_top = rt_base;
    return ret_56;
}

static Value m_subrangestmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_86 = alg_hold_top;
    Value ret_57 = alg_hold(alg_invoke(v_visitor, "VisitSubrangeStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_57;
    alg_hold_top = rh_86;
    Value ret_58 = alg_nil();
    alg_root_top = rt_base;
    return ret_58;
}

static Value i_classstmt(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Name", alg_nil());
    alg_set_property(v_this, "Superclass", alg_nil());
    alg_set_property(v_this, "Methods", alg_nil());
    alg_set_property(v_this, "Fields", alg_nil());
    alg_set_property(v_this, "PrivateMembers", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_classstmt_init_4_token_variableexpr_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_superclass = alg_widen(args[1], "VariableExpr");
    (void)v_superclass;
    alg_root(&v_superclass, 1);
    Value v_methods = alg_widen(args[2], "List");
    (void)v_methods;
    alg_root(&v_methods, 1);
    Value v_fields = alg_widen(args[3], "List");
    (void)v_fields;
    alg_root(&v_fields, 1);
    int32_t rh_87 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Name", v_name)));
    alg_hold_top = rh_87;
    (void)(alg_hold(alg_set_property(v_this, "Superclass", v_superclass)));
    alg_hold_top = rh_87;
    (void)(alg_hold(alg_set_property(v_this, "Methods", v_methods)));
    alg_hold_top = rh_87;
    (void)(alg_hold(alg_set_property(v_this, "Fields", v_fields)));
    alg_hold_top = rh_87;
    Value ret_59 = alg_nil();
    alg_root_top = rt_base;
    return ret_59;
}

static Value m_classstmt_accept_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_visitor = args[0];
    (void)v_visitor;
    alg_root(&v_visitor, 1);
    int32_t rh_88 = alg_hold_top;
    Value ret_60 = alg_hold(alg_invoke(v_visitor, "VisitClassStmt", (Value[]){v_this}, 1));
    alg_root_top = rt_base;
    return ret_60;
    alg_hold_top = rh_88;
    Value ret_61 = alg_nil();
    alg_root_top = rt_base;
    return ret_61;
}

static Value *roots_Stmt[] = {
    &k_stmt,
    &k_blockstmt,
    &k_expressionstmt,
    &k_varstmt,
    &k_vargroupstmt,
    &k_ifstmt,
    &k_excepthandler,
    &k_objectstmt,
    &k_modulestmt,
    &k_breakstmt,
    &k_continuestmt,
    &k_labelstmt,
    &k_gotostmt,
    &k_trystmt,
    &k_raisestmt,
    &k_forinstmt,
    &k_whilestmt,
    &k_functionstmt,
    &k_returnstmt,
    &k_enumstmt,
    &k_subrangestmt,
    &k_classstmt,
};

void init_Stmt(void) {
    alg_roots(roots_Stmt, 22);
    k_stmt = alg_class("Stmt", alg_nil());
    k_blockstmt = alg_class("BlockStmt", alg_nil());
    k_expressionstmt = alg_class("ExpressionStmt", alg_nil());
    k_varstmt = alg_class("VarStmt", alg_nil());
    k_vargroupstmt = alg_class("VarGroupStmt", alg_nil());
    k_ifstmt = alg_class("IfStmt", alg_nil());
    k_excepthandler = alg_class("ExceptHandler", alg_nil());
    k_objectstmt = alg_class("ObjectStmt", alg_nil());
    k_modulestmt = alg_class("ModuleStmt", alg_nil());
    k_breakstmt = alg_class("BreakStmt", alg_nil());
    k_continuestmt = alg_class("ContinueStmt", alg_nil());
    k_labelstmt = alg_class("LabelStmt", alg_nil());
    k_gotostmt = alg_class("GotoStmt", alg_nil());
    k_trystmt = alg_class("TryStmt", alg_nil());
    k_raisestmt = alg_class("RaiseStmt", alg_nil());
    k_forinstmt = alg_class("ForInStmt", alg_nil());
    k_whilestmt = alg_class("WhileStmt", alg_nil());
    k_functionstmt = alg_class("FunctionStmt", alg_nil());
    k_returnstmt = alg_class("ReturnStmt", alg_nil());
    k_enumstmt = alg_class("EnumStmt", alg_nil());
    k_subrangestmt = alg_class("SubrangeStmt", alg_nil());
    k_classstmt = alg_class("ClassStmt", alg_nil());
    alg_class_field(k_stmt, "Line", "Integer");
    alg_class_field(k_stmt, "File", "String");
    alg_class_initializer(k_stmt, i_stmt);
    alg_class_super(k_blockstmt, k_stmt);
    alg_class_field(k_blockstmt, "Statements", "List");
    alg_class_initializer(k_blockstmt, i_blockstmt);
    alg_class_method(k_blockstmt, "Init", m_blockstmt_init_1_list, 1, t_blockstmt_init_1_list);
    alg_class_method(k_blockstmt, "Accept", m_blockstmt_accept_1, 1, t_blockstmt_accept_1);
    alg_class_super(k_expressionstmt, k_stmt);
    alg_class_field(k_expressionstmt, "Expression", "Expr");
    alg_class_initializer(k_expressionstmt, i_expressionstmt);
    alg_class_method(k_expressionstmt, "Init", m_expressionstmt_init_1_expr, 1, t_expressionstmt_init_1_expr);
    alg_class_method(k_expressionstmt, "Accept", m_expressionstmt_accept_1, 1, t_expressionstmt_accept_1);
    alg_class_super(k_varstmt, k_stmt);
    alg_class_field(k_varstmt, "Name", "Token");
    alg_class_field(k_varstmt, "Initializer", "Expr");
    alg_class_field(k_varstmt, "TypeName", "String");
    alg_class_field(k_varstmt, "Actual", "String");
    alg_class_field(k_varstmt, "IsConstant", "Boolean");
    alg_class_field(k_varstmt, "PerCarrier", "Boolean");
    alg_class_field(k_varstmt, "Generic", "String");
    alg_class_initializer(k_varstmt, i_varstmt);
    alg_class_method(k_varstmt, "Init", m_varstmt_init_2_token_expr, 2, t_varstmt_init_2_token_expr);
    alg_class_method(k_varstmt, "Accept", m_varstmt_accept_1, 1, t_varstmt_accept_1);
    alg_class_super(k_vargroupstmt, k_stmt);
    alg_class_field(k_vargroupstmt, "Names", "List");
    alg_class_field(k_vargroupstmt, "Initializer", "Expr");
    alg_class_field(k_vargroupstmt, "TypeName", "String");
    alg_class_field(k_vargroupstmt, "Actual", "String");
    alg_class_field(k_vargroupstmt, "Generic", "String");
    alg_class_field(k_vargroupstmt, "IsConstant", "Boolean");
    alg_class_field(k_vargroupstmt, "PerCarrier", "Boolean");
    alg_class_initializer(k_vargroupstmt, i_vargroupstmt);
    alg_class_method(k_vargroupstmt, "Init", m_vargroupstmt_init_2_list_expr, 2, t_vargroupstmt_init_2_list_expr);
    alg_class_method(k_vargroupstmt, "Accept", m_vargroupstmt_accept_1, 1, t_vargroupstmt_accept_1);
    alg_class_super(k_ifstmt, k_stmt);
    alg_class_field(k_ifstmt, "Condition", "Expr");
    alg_class_field(k_ifstmt, "ThenBranch", "Stmt");
    alg_class_field(k_ifstmt, "ElseBranch", "Stmt");
    alg_class_initializer(k_ifstmt, i_ifstmt);
    alg_class_method(k_ifstmt, "Init", m_ifstmt_init_3_expr_stmt_stmt, 3, t_ifstmt_init_3_expr_stmt_stmt);
    alg_class_method(k_ifstmt, "Accept", m_ifstmt_accept_1, 1, t_ifstmt_accept_1);
    alg_class_field(k_excepthandler, "Name", "String");
    alg_class_field(k_excepthandler, "NameToken", "Token");
    alg_class_field(k_excepthandler, "Body", "Stmt");
    alg_class_initializer(k_excepthandler, i_excepthandler);
    alg_class_method(k_excepthandler, "Init", m_excepthandler_init_3_string_token_stmt, 3, t_excepthandler_init_3_string_token_stmt);
    alg_class_super(k_objectstmt, k_stmt);
    alg_class_field(k_objectstmt, "Name", "Token");
    alg_class_field(k_objectstmt, "Superclass", "VariableExpr");
    alg_class_field(k_objectstmt, "Methods", "List");
    alg_class_field(k_objectstmt, "Fields", "List");
    alg_class_field(k_objectstmt, "PrivateMembers", "List");
    alg_class_initializer(k_objectstmt, i_objectstmt);
    alg_class_method(k_objectstmt, "Init", m_objectstmt_init_4_token_variableexpr_list_list, 4, t_objectstmt_init_4_token_variableexpr_list_list);
    alg_class_method(k_objectstmt, "Accept", m_objectstmt_accept_1, 1, t_objectstmt_accept_1);
    alg_class_super(k_modulestmt, k_stmt);
    alg_class_field(k_modulestmt, "Name", "Token");
    alg_class_field(k_modulestmt, "Statements", "List");
    alg_class_field(k_modulestmt, "PrivateNames", "List");
    alg_class_field(k_modulestmt, "FileName", "String");
    alg_class_field(k_modulestmt, "UnitName", "String");
    alg_class_initializer(k_modulestmt, i_modulestmt);
    alg_class_method(k_modulestmt, "Init", m_modulestmt_init_3_token_list_list, 3, t_modulestmt_init_3_token_list_list);
    alg_class_method(k_modulestmt, "Accept", m_modulestmt_accept_1, 1, t_modulestmt_accept_1);
    alg_class_super(k_breakstmt, k_stmt);
    alg_class_field(k_breakstmt, "Keyword", "Token");
    alg_class_field(k_breakstmt, "Label", "String");
    alg_class_initializer(k_breakstmt, i_breakstmt);
    alg_class_method(k_breakstmt, "Init", m_breakstmt_init_1_token, 1, t_breakstmt_init_1_token);
    alg_class_method(k_breakstmt, "Accept", m_breakstmt_accept_1, 1, t_breakstmt_accept_1);
    alg_class_super(k_continuestmt, k_stmt);
    alg_class_field(k_continuestmt, "Keyword", "Token");
    alg_class_field(k_continuestmt, "Label", "String");
    alg_class_initializer(k_continuestmt, i_continuestmt);
    alg_class_method(k_continuestmt, "Init", m_continuestmt_init_1_token, 1, t_continuestmt_init_1_token);
    alg_class_method(k_continuestmt, "Accept", m_continuestmt_accept_1, 1, t_continuestmt_accept_1);
    alg_class_super(k_labelstmt, k_stmt);
    alg_class_field(k_labelstmt, "Name", "Token");
    alg_class_field(k_labelstmt, "Inner", "Stmt");
    alg_class_field(k_labelstmt, "Targeted", "Boolean");
    alg_class_initializer(k_labelstmt, i_labelstmt);
    alg_class_method(k_labelstmt, "Init", m_labelstmt_init_2_token_stmt, 2, t_labelstmt_init_2_token_stmt);
    alg_class_method(k_labelstmt, "Accept", m_labelstmt_accept_1, 1, t_labelstmt_accept_1);
    alg_class_super(k_gotostmt, k_stmt);
    alg_class_field(k_gotostmt, "Keyword", "Token");
    alg_class_field(k_gotostmt, "Label", "String");
    alg_class_initializer(k_gotostmt, i_gotostmt);
    alg_class_method(k_gotostmt, "Init", m_gotostmt_init_2_token_string, 2, t_gotostmt_init_2_token_string);
    alg_class_method(k_gotostmt, "Accept", m_gotostmt_accept_1, 1, t_gotostmt_accept_1);
    alg_class_super(k_trystmt, k_stmt);
    alg_class_field(k_trystmt, "TryBlock", "Stmt");
    alg_class_field(k_trystmt, "Handlers", "Map");
    alg_class_field(k_trystmt, "Ending", "Stmt");
    alg_class_initializer(k_trystmt, i_trystmt);
    alg_class_method(k_trystmt, "Init", m_trystmt_init_2_stmt_map, 2, t_trystmt_init_2_stmt_map);
    alg_class_method(k_trystmt, "Init", m_trystmt_init_3_stmt_map_stmt, 3, t_trystmt_init_3_stmt_map_stmt);
    alg_class_method(k_trystmt, "Accept", m_trystmt_accept_1, 1, t_trystmt_accept_1);
    alg_class_super(k_raisestmt, k_stmt);
    alg_class_field(k_raisestmt, "Keyword", "Token");
    alg_class_field(k_raisestmt, "Value", "Expr");
    alg_class_initializer(k_raisestmt, i_raisestmt);
    alg_class_method(k_raisestmt, "Init", m_raisestmt_init_2_token_expr, 2, t_raisestmt_init_2_token_expr);
    alg_class_method(k_raisestmt, "Accept", m_raisestmt_accept_1, 1, t_raisestmt_accept_1);
    alg_class_super(k_forinstmt, k_stmt);
    alg_class_field(k_forinstmt, "Name", "Token");
    alg_class_field(k_forinstmt, "Iterable", "Expr");
    alg_class_field(k_forinstmt, "Body", "Stmt");
    alg_class_field(k_forinstmt, "Label", "String");
    alg_class_initializer(k_forinstmt, i_forinstmt);
    alg_class_method(k_forinstmt, "Init", m_forinstmt_init_3_token_expr_stmt, 3, t_forinstmt_init_3_token_expr_stmt);
    alg_class_method(k_forinstmt, "Accept", m_forinstmt_accept_1, 1, t_forinstmt_accept_1);
    alg_class_super(k_whilestmt, k_stmt);
    alg_class_field(k_whilestmt, "Condition", "Expr");
    alg_class_field(k_whilestmt, "Body", "Stmt");
    alg_class_field(k_whilestmt, "Increment", "Expr");
    alg_class_field(k_whilestmt, "Label", "String");
    alg_class_initializer(k_whilestmt, i_whilestmt);
    alg_class_method(k_whilestmt, "Init", m_whilestmt_init_2_expr_stmt, 2, t_whilestmt_init_2_expr_stmt);
    alg_class_method(k_whilestmt, "Accept", m_whilestmt_accept_1, 1, t_whilestmt_accept_1);
    alg_class_super(k_functionstmt, k_stmt);
    alg_class_field(k_functionstmt, "Name", "Token");
    alg_class_field(k_functionstmt, "Params", "List");
    alg_class_field(k_functionstmt, "Body", "List");
    alg_class_field(k_functionstmt, "ReturnType", "String");
    alg_class_field(k_functionstmt, "ParamTypes", "List");
    alg_class_field(k_functionstmt, "ParamGenerics", "List");
    alg_class_field(k_functionstmt, "Symbol", "String");
    alg_class_field(k_functionstmt, "Library", "String");
    alg_class_field(k_functionstmt, "IsProperty", "Boolean");
    alg_class_field(k_functionstmt, "IsExtension", "Boolean");
    alg_class_field(k_functionstmt, "ReturnGeneric", "String");
    alg_class_initializer(k_functionstmt, i_functionstmt);
    alg_class_method(k_functionstmt, "Init", m_functionstmt_init_3_token_list_list, 3, t_functionstmt_init_3_token_list_list);
    alg_class_method(k_functionstmt, "Accept", m_functionstmt_accept_1, 1, t_functionstmt_accept_1);
    alg_class_super(k_returnstmt, k_stmt);
    alg_class_field(k_returnstmt, "Keyword", "Token");
    alg_class_field(k_returnstmt, "Value", "Expr");
    alg_class_initializer(k_returnstmt, i_returnstmt);
    alg_class_method(k_returnstmt, "Init", m_returnstmt_init_2_token_expr, 2, t_returnstmt_init_2_token_expr);
    alg_class_method(k_returnstmt, "Accept", m_returnstmt_accept_1, 1, t_returnstmt_accept_1);
    alg_class_super(k_enumstmt, k_stmt);
    alg_class_field(k_enumstmt, "Name", "Token");
    alg_class_field(k_enumstmt, "Members", "List");
    alg_class_initializer(k_enumstmt, i_enumstmt);
    alg_class_method(k_enumstmt, "Init", m_enumstmt_init_2_token_list, 2, t_enumstmt_init_2_token_list);
    alg_class_method(k_enumstmt, "Accept", m_enumstmt_accept_1, 1, t_enumstmt_accept_1);
    alg_class_super(k_subrangestmt, k_stmt);
    alg_class_field(k_subrangestmt, "Name", "Token");
    alg_class_field(k_subrangestmt, "Low", "Integer");
    alg_class_field(k_subrangestmt, "High", "Integer");
    alg_class_initializer(k_subrangestmt, i_subrangestmt);
    alg_class_method(k_subrangestmt, "Init", m_subrangestmt_init_3_token_integer_integer, 3, t_subrangestmt_init_3_token_integer_integer);
    alg_class_method(k_subrangestmt, "Accept", m_subrangestmt_accept_1, 1, t_subrangestmt_accept_1);
    alg_class_super(k_classstmt, k_stmt);
    alg_class_field(k_classstmt, "Name", "Token");
    alg_class_field(k_classstmt, "Superclass", "VariableExpr");
    alg_class_field(k_classstmt, "Methods", "List");
    alg_class_field(k_classstmt, "Fields", "List");
    alg_class_field(k_classstmt, "PrivateMembers", "List");
    alg_class_initializer(k_classstmt, i_classstmt);
    alg_class_method(k_classstmt, "Init", m_classstmt_init_4_token_variableexpr_list_list, 4, t_classstmt_init_4_token_variableexpr_list_list);
    alg_class_method(k_classstmt, "Accept", m_classstmt_accept_1, 1, t_classstmt_accept_1);
    int32_t rh_46 = alg_hold_top;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
    alg_hold_top = rh_46;
}
