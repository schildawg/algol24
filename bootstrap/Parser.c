/* Generated from Algol-24.  Do not edit. */
#include "Parser.h"
#include "Console.h"
#include "Expr.h"
#include "Interpreter.h"
#include "Scanner.h"
#include "Stmt.h"
#include "Token.h"
#include "TokenType.h"

static ALG_PER_CARRIER Value or_slots[78];

Value f_readwholefile(Value *cells, Value *args, int32_t count);
Value f_setmodulefolders(Value *cells, Value *args, int32_t count);
Value f_folderof(Value *cells, Value *args, int32_t count);
Value f_libraryfolders(Value *cells, Value *args, int32_t count);
Value fn_readwholefile;
static const char *t_f_readwholefile[] = { "Name : String" };
Value v_moduleVfolders;
bool d_moduleVfolders;
Value fn_setmodulefolders;
static const char *t_f_setmodulefolders[] = { "Folders : List" };
Value fn_folderof;
static const char *t_f_folderof[] = { "Path : String" };
Value fn_libraryfolders;
Value k_parser;
static const char *t_parser_init_1_list[] = { "Tokens : List" };
static const char *t_parser_claimunit_2_token_string[] = { "Where : Token", "Path : String" };
static const char *t_parser_unitstem_1_string[] = { "Key : String" };
static const char *t_parser_iscollectiontype_1_string[] = { "TypeName : String" };
static const char *t_parser_recordprivate_1[] = { "Decl : Any" };
static const char *t_parser_resolvemodule_2_token_string[] = { "Where : Token", "ModuleName : String" };
static const char *t_parser_declarationsection_1_boolean[] = { "IsConstant : Boolean" };
static const char *t_parser_readdeclarationsections_1_list[] = { "Body : List" };
static const char *t_parser_readdeclarationsections_2_list_boolean[] = { "Body : List", "AllowVisibility : Boolean" };
static const char *t_parser_forinstatement_1_token[] = { "Name : Token" };
static const char *t_parser_enclosingloop_1_string[] = { "TheLabel : String" };
static const char *t_parser_jumplabel_2_token_string[] = { "Keyword : Token", "Verb : String" };
static const char *t_parser_vardeclaration_1_token[] = { "Name : Token" };
static const char *t_parser_parsefunction_2_string_boolean[] = { "Kind : String", "IsExtension : Boolean" };
static const char *t_parser_refusedsingle_2_token_string[] = { "Where : Token", "Named : String" };
static const char *t_parser_writtentype_1_string[] = { "What : String" };
static const char *t_parser_refusesingles_3_token_list_string[] = { "Where : Token", "Written : List", "Returns : String" };
static const char *t_parser_subrangedeclaration_1_token[] = { "Name : Token" };
static const char *t_parser_classdeclaration_1_string[] = { "Kind : String" };
static const char *t_parser_finishcall_1_expr[] = { "Callee : Expr" };
static const char *t_parser_argument_2_list_list[] = { "Arguments : List", "Names : List" };
static const char *t_parser_match_1_tokentype[] = { "TheType : TokenType" };
static const char *t_parser_error_2_token_string[] = { "TheToken : Token", "Message : String" };
static const char *t_parser_consume_2_tokentype_string[] = { "TypeOfToken : TokenType", "Message : String" };
static const char *t_parser_check_1_tokentype[] = { "TheType : TokenType" };
static const char *t_parser_checkword_1_string[] = { "Word : String" };

Value f_readwholefile(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_name = alg_param_of(args[0], "String", "ReadWholeFile");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_370 = alg_hold_top;
    Value v_f = alg_hold(alg_text_file());
    (void)v_f;
    alg_root(&v_f, 1);
    alg_hold_top = rh_370;
    (void)(alg_hold(alg_invoke(v_f, "Assign", (Value[]){v_name}, 1)));
    alg_hold_top = rh_370;
    (void)(alg_hold(alg_invoke(v_f, "Reset", NULL, 0)));
    alg_hold_top = rh_370;
    Value v_result = alg_hold(alg_buffer(alg_int(0)));
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_370;
    {
        int32_t rh_371 = alg_hold_top;
        while ((alg_hold_top = rh_371, alg_truthy(alg_hold(alg_not(alg_hold(alg_property(v_f, "Eof"))))))) {
            alg_safe_point();
            {
                int32_t rh_372 = alg_hold_top;
                (void)(alg_hold((q_0 = alg_hold(v_result), alg_invoke(q_0, "Append", (Value[]){alg_hold(alg_invoke(v_f, "ReadLn", NULL, 0))}, 1))));
                alg_hold_top = rh_372;
                (void)(alg_hold(alg_invoke(v_result, "Append", (Value[]){alg_char_value(10)}, 1)));
                alg_hold_top = rh_372;
            }
        }
    }
    alg_hold_top = rh_370;
    (void)(alg_hold(alg_invoke(v_f, "Close", NULL, 0)));
    alg_hold_top = rh_370;
    Value ret_0 = alg_hold(alg_property(v_result, "Text"));
    alg_root_top = rt_base;
    return ret_0;
    alg_hold_top = rh_370;
    Value ret_1 = alg_nil();
    alg_root_top = rt_base;
    return ret_1;
}

Value f_setmodulefolders(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_folders = alg_param_of(args[0], "List", "SetModuleFolders");
    (void)v_folders;
    alg_root(&v_folders, 1);
    int32_t rh_373 = alg_hold_top;
    (void)((alg_declared(d_moduleVfolders, "MODULE_FOLDERS"), (v_moduleVfolders = v_folders)));
    alg_hold_top = rh_373;
    Value ret_2 = alg_nil();
    alg_root_top = rt_base;
    return ret_2;
}

Value f_folderof(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0, q_1;
    alg_arity(count, 1);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    Value v_path = alg_param_of(args[0], "String", "FolderOf");
    (void)v_path;
    alg_root(&v_path, 1);
    int32_t rh_374 = alg_hold_top;
    Value v_cut = alg_hold(alg_negate(alg_int(1)));
    (void)v_cut;
    alg_root(&v_cut, 1);
    alg_hold_top = rh_374;
    {
        int32_t rt_375 = alg_root_top;
        int32_t rh_376 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_376;
        {
            int32_t rh_377 = alg_hold_top;
            for (; (alg_hold_top = rh_377, alg_truthy(alg_hold((q_0 = alg_hold(v_i), alg_less(q_0, alg_hold(alg_text_length(v_path))))))); (alg_hold_top = rh_377, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((or_slots[0] = alg_hold(alg_equal(alg_hold(alg_subscript_get(v_path, v_i)), alg_char_value(47))), alg_truthy(or_slots[0]) ? or_slots[0] : alg_hold((q_1 = alg_hold(alg_subscript_get(v_path, v_i)), alg_equal(q_1, alg_hold(alg_char(alg_int(92)))))))))) {
                    (void)((v_cut = v_i));
                }
            }
        }
        alg_hold_top = rh_376;
        alg_root_top = rt_375;
    }
    alg_hold_top = rh_374;
    if (alg_truthy(alg_hold(alg_less(v_cut, alg_int(0))))) {
        Value ret_3 = alg_literal("");
        alg_root_top = rt_base;
        return ret_3;
    }
    alg_hold_top = rh_374;
    Value ret_4 = alg_hold(alg_copy(v_path, alg_int(0), v_cut));
    alg_root_top = rt_base;
    return ret_4;
    alg_hold_top = rh_374;
    Value ret_5 = alg_nil();
    alg_root_top = rt_base;
    return ret_5;
}

Value f_libraryfolders(Value *cells, Value *args, int32_t count) {
    (void)cells; (void)args; (void)count;
    Value q_0;
    alg_arity(count, 0);
    int32_t rt_base = alg_root_top;
    alg_root(args, count);
    int32_t rh_378 = alg_hold_top;
    Value v_own = alg_nil();
    (void)v_own;
    alg_root(&v_own, 1);
    alg_hold_top = rh_378;
    (void)((v_own = alg_hold(f_folderof(NULL, (Value[]){alg_hold(alg_param_str(alg_int(0)))}, 1))));
    alg_hold_top = rh_378;
    if (alg_truthy(alg_hold(alg_equal(v_own, alg_literal(""))))) {
        Value ret_6 = alg_hold(alg_hold(alg_list()));
        alg_root_top = rt_base;
        return ret_6;
    }
    alg_hold_top = rh_378;
    Value ret_7 = alg_hold((q_0 = alg_hold(alg_add(v_own, alg_literal("/lib"))), alg_list_keep(alg_list_keep(alg_hold(alg_list()), q_0), alg_hold(alg_add(v_own, alg_literal("/../share/algol24/lib"))))));
    alg_root_top = rt_base;
    return ret_7;
    alg_hold_top = rh_378;
    Value ret_8 = alg_nil();
    alg_root_top = rt_base;
    return ret_8;
}

static Value i_parser(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Tokens", alg_nil());
    alg_set_property(v_this, "Current", alg_nil());
    alg_set_property(v_this, "FileName", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "Loaded", alg_widen(alg_hold(alg_hold(alg_map())), "Map"));
    alg_set_property(v_this, "Claimed", alg_widen(alg_hold(alg_hold(alg_map())), "Map"));
    alg_set_property(v_this, "PrivateNames", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_set_property(v_this, "InPrivateSection", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "ClassPrivates", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_set_property(v_this, "LoopDepth", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "InProcedure", alg_widen(alg_bool(false), "Boolean"));
    alg_set_property(v_this, "SubprogramDepth", alg_widen(alg_int(0), "Integer"));
    alg_set_property(v_this, "LastGeneric", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "PendingLabel", alg_widen(alg_literal(""), "String"));
    alg_set_property(v_this, "LoopLabels", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_set_property(v_this, "OuterLoops", alg_widen(alg_hold(alg_hold(alg_list())), "List"));
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_parser_enterbody_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_379 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "OuterLoops")), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_list_keep(alg_list_keep(alg_list_keep(alg_hold(alg_list()), alg_property(v_this, "LoopDepth")), alg_property(v_this, "LoopLabels")), alg_property(v_this, "PendingLabel")))}, 1))));
    alg_hold_top = rh_379;
    (void)(alg_set_property(v_this, "LoopDepth", alg_int(0)));
    alg_hold_top = rh_379;
    (void)(alg_set_property(v_this, "LoopLabels", alg_hold(alg_hold(alg_list()))));
    alg_hold_top = rh_379;
    (void)(alg_set_property(v_this, "PendingLabel", alg_literal("")));
    alg_hold_top = rh_379;
    (void)(alg_set_property(v_this, "SubprogramDepth", alg_hold(alg_add(alg_property(v_this, "SubprogramDepth"), alg_int(1)))));
    alg_hold_top = rh_379;
    Value ret_9 = alg_nil();
    alg_root_top = rt_base;
    return ret_9;
}

static Value m_parser_leavebody_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_380 = alg_hold_top;
    Value v_outer = alg_hold(alg_cast_kind((q_0 = alg_hold(alg_property(v_this, "OuterLoops")), alg_subscript_get(q_0, alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "OuterLoops"), "Length")), alg_int(1))))), ALG_KIND_LIST, "List"));
    (void)v_outer;
    alg_root(&v_outer, 1);
    alg_hold_top = rh_380;
    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "OuterLoops")), alg_invoke(q_1, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "OuterLoops"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_380;
    (void)(alg_set_property(v_this, "LoopDepth", alg_hold(alg_cast_kind(alg_subscript_get(v_outer, alg_int(0)), ALG_KIND_INTEGER, "Integer"))));
    alg_hold_top = rh_380;
    (void)(alg_set_property(v_this, "LoopLabels", alg_hold(alg_cast_kind(alg_subscript_get(v_outer, alg_int(1)), ALG_KIND_LIST, "List"))));
    alg_hold_top = rh_380;
    (void)(alg_set_property(v_this, "PendingLabel", alg_hold(alg_cast_kind(alg_subscript_get(v_outer, alg_int(2)), ALG_KIND_STRING, "String"))));
    alg_hold_top = rh_380;
    (void)(alg_set_property(v_this, "SubprogramDepth", alg_hold(alg_subtract(alg_property(v_this, "SubprogramDepth"), alg_int(1)))));
    alg_hold_top = rh_380;
    Value ret_10 = alg_nil();
    alg_root_top = rt_base;
    return ret_10;
}

static Value m_parser_init_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_tokens = alg_widen(args[0], "List");
    (void)v_tokens;
    alg_root(&v_tokens, 1);
    int32_t rh_381 = alg_hold_top;
    (void)(alg_hold(alg_set_property(v_this, "Tokens", v_tokens)));
    alg_hold_top = rh_381;
    (void)(alg_hold(alg_set_property(v_this, "Current", alg_int(0))));
    alg_hold_top = rh_381;
    Value ret_11 = alg_nil();
    alg_root_top = rt_base;
    return ret_11;
}

static Value m_parser_unitheader_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_382 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVidentifier}, 1)))))) {
        Value ret_12 = alg_nil();
        alg_root_top = rt_base;
        return ret_12;
    }
    alg_hold_top = rh_382;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Peek", NULL, 0)), "Lexeme")), alg_literal("unit"))))) {
        Value ret_13 = alg_nil();
        alg_root_top = rt_base;
        return ret_13;
    }
    alg_hold_top = rh_382;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "PeekNext", NULL, 0)), "TypeOfToken")), alg_not_equal(q_0, e_tokentype_tokenVidentifier))))) {
        Value ret_14 = alg_nil();
        alg_root_top = rt_base;
        return ret_14;
    }
    alg_hold_top = rh_382;
    (void)(alg_hold(alg_invoke(v_this, "Advance", NULL, 0)));
    alg_hold_top = rh_382;
    Value v_name = alg_hold(alg_invoke(v_this, "Advance", NULL, 0));
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_382;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after unit name.")}, 2)));
    alg_hold_top = rh_382;
    Value v_expected = alg_hold(alg_invoke(v_this, "UnitStem", (Value[]){alg_property(v_this, "FileName")}, 1));
    (void)v_expected;
    alg_root(&v_expected, 1);
    alg_hold_top = rh_382;
    if (alg_truthy(alg_hold((or_slots[1] = alg_hold(alg_equal(v_expected, alg_literal(""))), alg_truthy(or_slots[1]) ? or_slots[1] : alg_hold(alg_equal(v_expected, alg_literal("REPL"))))))) {
        Value ret_15 = alg_nil();
        alg_root_top = rt_base;
        return ret_15;
    }
    alg_hold_top = rh_382;
    if (alg_truthy(alg_hold((q_1 = alg_hold(v_expected), alg_not_equal(q_1, alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme"))))))))) {
        alg_raise(alg_hold((q_3 = alg_hold(v_name), alg_invoke(v_this, "Error", (Value[]){q_3, alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Unit '"), alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme")))))), alg_literal("' must match its file name '"))), alg_add(q_2, v_expected))), alg_literal("'.")))}, 2))));
    }
    alg_hold_top = rh_382;
    Value ret_16 = alg_nil();
    alg_root_top = rt_base;
    return ret_16;
}

static Value m_parser_claimunit_2_token_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_where = alg_widen(args[0], "Token");
    (void)v_where;
    alg_root(&v_where, 1);
    Value v_path = alg_widen(args[1], "String");
    (void)v_path;
    alg_root(&v_path, 1);
    int32_t rh_383 = alg_hold_top;
    Value v_folded = alg_nil();
    (void)v_folded;
    alg_root(&v_folded, 1);
    alg_hold_top = rh_383;
    (void)((v_folded = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_invoke(v_this, "UnitStem", (Value[]){v_path}, 1))}, 1))));
    alg_hold_top = rh_383;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Claimed"), "Contains", (Value[]){v_folded}, 1)))) {
        {
            int32_t rh_384 = alg_hold_top;
            if (alg_truthy(alg_hold((q_0 = alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "Claimed"), "Get", (Value[]){v_folded}, 1)))), alg_not_equal(q_0, v_path))))) {
                alg_raise(alg_hold((q_2 = alg_hold(v_where), alg_invoke(v_this, "Error", (Value[]){q_2, alg_hold(alg_add(alg_hold(alg_add(alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Two units whose names differ only in case: '"), alg_hold(alg_str(alg_hold(alg_invoke(alg_property(v_this, "Claimed"), "Get", (Value[]){v_folded}, 1)))))), alg_literal("' and '"))), alg_add(q_1, v_path))), alg_literal("'. A unit name is matched without regard to "))), alg_literal("case.")))}, 2))));
            }
            alg_hold_top = rh_384;
        }
    }
    alg_hold_top = rh_383;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Claimed"), "Put", (Value[]){v_folded, v_path}, 2)));
    alg_hold_top = rh_383;
    Value ret_17 = alg_nil();
    alg_root_top = rt_base;
    return ret_17;
}

static Value m_parser_unitstem_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_key = alg_widen(args[0], "String");
    (void)v_key;
    alg_root(&v_key, 1);
    int32_t rh_385 = alg_hold_top;
    Value v_stem = alg_nil();
    (void)v_stem;
    alg_root(&v_stem, 1);
    alg_hold_top = rh_385;
    (void)((v_stem = v_key));
    alg_hold_top = rh_385;
    {
        int32_t rt_386 = alg_root_top;
        int32_t rh_387 = alg_hold_top;
        Value v_i = alg_hold(alg_subtract(alg_hold(alg_text_length(v_key)), alg_int(1)));
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_387;
        {
            int32_t rh_388 = alg_hold_top;
            for (; (alg_hold_top = rh_388, alg_truthy(alg_hold(alg_greater_equal(v_i, alg_int(0))))); (alg_hold_top = rh_388, (v_i = alg_hold(alg_subtract(v_i, alg_int(1)))))) {
                alg_safe_point();
                if (alg_truthy(alg_hold((or_slots[2] = alg_hold(alg_equal(alg_hold(alg_subscript_get(v_key, v_i)), alg_char_value(47))), alg_truthy(or_slots[2]) ? or_slots[2] : alg_hold(alg_equal(alg_hold(alg_subscript_get(v_key, v_i)), alg_char_value(92))))))) {
                    {
                        int32_t rh_389 = alg_hold_top;
                        (void)((v_stem = alg_hold((q_1 = alg_hold(v_key), q_2 = alg_hold(alg_add(v_i, alg_int(1))), alg_copy(q_1, q_2, alg_hold(alg_subtract(alg_hold((q_0 = alg_hold(alg_text_length(v_key)), alg_subtract(q_0, v_i))), alg_int(1))))))));
                        alg_hold_top = rh_389;
                        (void)((v_i = alg_hold(alg_negate(alg_int(1)))));
                        alg_hold_top = rh_389;
                    }
                }
            }
        }
        alg_hold_top = rh_387;
        alg_root_top = rt_386;
    }
    alg_hold_top = rh_385;
    if (alg_truthy(alg_hold((or_slots[3] = alg_hold(alg_greater(alg_hold(alg_text_length(v_stem)), alg_int(4))), !alg_truthy(or_slots[3]) ? or_slots[3] : alg_hold(alg_equal(alg_hold((q_3 = alg_hold(v_stem), alg_copy(q_3, alg_hold(alg_subtract(alg_hold(alg_text_length(v_stem)), alg_int(4))), alg_int(4)))), alg_literal(".a24"))))))) {
        Value ret_18 = alg_hold((q_4 = alg_hold(v_stem), alg_copy(q_4, alg_int(0), alg_hold(alg_subtract(alg_hold(alg_text_length(v_stem)), alg_int(4))))));
        alg_root_top = rt_base;
        return ret_18;
    }
    alg_hold_top = rh_385;
    Value ret_19 = v_stem;
    alg_root_top = rt_base;
    return ret_19;
    alg_hold_top = rh_385;
    Value ret_20 = alg_nil();
    alg_root_top = rt_base;
    return ret_20;
}

static Value m_parser_parse_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_390 = alg_hold_top;
    Value v_statements = alg_nil();
    (void)v_statements;
    alg_root(&v_statements, 1);
    alg_hold_top = rh_390;
    (void)((v_statements = alg_hold(alg_list())));
    alg_hold_top = rh_390;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "FileName"), alg_literal(""))))) {
        {
            int32_t rh_391 = alg_hold_top;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Loaded"), "Put", (Value[]){alg_property(v_this, "FileName"), alg_bool(true)}, 2)));
            alg_hold_top = rh_391;
            (void)(alg_hold((q_0 = alg_hold(alg_invoke(v_this, "Peek", NULL, 0)), alg_invoke(v_this, "ClaimUnit", (Value[]){q_0, alg_property(v_this, "FileName")}, 2))));
            alg_hold_top = rh_391;
        }
    }
    alg_hold_top = rh_390;
    (void)(alg_hold(alg_invoke(v_this, "UnitHeader", NULL, 0)));
    alg_hold_top = rh_390;
    {
        int32_t rh_392 = alg_hold_top;
        while ((alg_hold_top = rh_392, alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsAtEnd", NULL, 0))))))) {
            alg_safe_point();
            {
                int32_t rh_393 = alg_hold_top;
                if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVuses}, 1)))) {
                    {
                        int32_t rt_394 = alg_root_top;
                        int32_t rh_395 = alg_hold_top;
                        Value v_themodule = alg_hold(alg_invoke(v_this, "UsesStatement", NULL, 0));
                        (void)v_themodule;
                        alg_root(&v_themodule, 1);
                        alg_hold_top = rh_395;
                        if (alg_truthy(alg_hold(alg_not_equal(v_themodule, alg_nil())))) {
                            (void)(alg_hold(alg_invoke(v_statements, "Add", (Value[]){v_themodule}, 1)));
                        }
                        alg_hold_top = rh_395;
                        alg_root_top = rt_394;
                    }
                } else {
                    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVprivate}, 1)))) {
                        {
                            int32_t rt_396 = alg_root_top;
                            int32_t rh_397 = alg_hold_top;
                            Value v_decl = alg_hold(alg_invoke(v_this, "Declaration", NULL, 0));
                            (void)v_decl;
                            alg_root(&v_decl, 1);
                            alg_hold_top = rh_397;
                            (void)(alg_hold(alg_invoke(v_this, "RecordPrivate", (Value[]){v_decl}, 1)));
                            alg_hold_top = rh_397;
                            (void)(alg_hold(alg_invoke(v_statements, "Add", (Value[]){v_decl}, 1)));
                            alg_hold_top = rh_397;
                            alg_root_top = rt_396;
                        }
                    } else {
                        (void)(alg_hold((q_1 = alg_hold(v_statements), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Declaration", NULL, 0))}, 1))));
                    }
                }
                alg_hold_top = rh_393;
            }
        }
    }
    alg_hold_top = rh_390;
    Value ret_21 = v_statements;
    alg_root_top = rt_base;
    return ret_21;
    alg_hold_top = rh_390;
    Value ret_22 = alg_nil();
    alg_root_top = rt_base;
    return ret_22;
}

static Value m_parser_statement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_398 = alg_hold_top;
    Value v_where = alg_nil();
    (void)v_where;
    alg_root(&v_where, 1);
    alg_hold_top = rh_398;
    Value v_parsed = alg_nil();
    (void)v_parsed;
    alg_root(&v_parsed, 1);
    alg_hold_top = rh_398;
    (void)((v_where = alg_hold(alg_invoke(v_this, "Peek", NULL, 0))));
    alg_hold_top = rh_398;
    (void)((v_parsed = alg_hold(alg_invoke(v_this, "StatementBody", NULL, 0))));
    alg_hold_top = rh_398;
    if (alg_truthy(alg_hold(alg_not_equal(v_parsed, alg_nil())))) {
        {
            int32_t rh_399 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(v_parsed), alg_set_property(q_0, "Line", alg_hold(alg_property(v_where, "LineNumber"))))));
            alg_hold_top = rh_399;
            (void)(alg_hold((q_1 = alg_hold(v_parsed), alg_set_property(q_1, "File", alg_hold(alg_str(alg_hold(alg_property(v_where, "File"))))))));
            alg_hold_top = rh_399;
        }
    }
    alg_hold_top = rh_398;
    Value ret_23 = v_parsed;
    alg_root_top = rt_base;
    return ret_23;
    alg_hold_top = rh_398;
    Value ret_24 = alg_nil();
    alg_root_top = rt_base;
    return ret_24;
}

static Value m_parser_statementbody_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_400 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVtype}, 1)))) {
        Value ret_25 = alg_hold(alg_invoke(v_this, "EnumDeclaration", NULL, 0));
        alg_root_top = rt_base;
        return ret_25;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVclass}, 1)))) {
        Value ret_26 = alg_hold(alg_cast_class(alg_invoke(v_this, "ClassDeclaration", NULL, 0), k_stmt, "Stmt"));
        alg_root_top = rt_base;
        return ret_26;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVobject}, 1)))) {
        Value ret_27 = alg_hold(alg_cast_class(alg_invoke(v_this, "ClassDeclaration", (Value[]){alg_literal("object")}, 1), k_stmt, "Stmt"));
        alg_root_top = rt_base;
        return ret_27;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsCarrierDeclaration", NULL, 0)))) {
        Value ret_28 = alg_hold(alg_invoke(v_this, "CarrierDeclaration", NULL, 0));
        alg_root_top = rt_base;
        return ret_28;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsExtensionDeclaration", NULL, 0)))) {
        Value ret_29 = alg_hold(alg_invoke(v_this, "ExtensionDeclaration", NULL, 0));
        alg_root_top = rt_base;
        return ret_29;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVfunction}, 1)))) {
        Value ret_30 = alg_hold(alg_invoke(v_this, "ParseFunction", (Value[]){alg_literal("function"), alg_bool(false)}, 2));
        alg_root_top = rt_base;
        return ret_30;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVprocedure}, 1)))) {
        Value ret_31 = alg_hold(alg_invoke(v_this, "ParseFunction", (Value[]){alg_literal("procedure"), alg_bool(false)}, 2));
        alg_root_top = rt_base;
        return ret_31;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVvar}, 1)))) {
        Value ret_32 = alg_hold(alg_invoke(v_this, "VarDeclaration", NULL, 0));
        alg_root_top = rt_base;
        return ret_32;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVconst}, 1)))) {
        Value ret_33 = alg_hold(alg_invoke(v_this, "ConstDeclaration", NULL, 0));
        alg_root_top = rt_base;
        return ret_33;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold((or_slots[4] = alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVidentifier}, 1)), !alg_truthy(or_slots[4]) ? or_slots[4] : alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "PeekNext", NULL, 0)), "TypeOfToken")), alg_equal(q_0, e_tokentype_tokenVcolon))))))) {
        Value ret_34 = alg_hold(alg_invoke(v_this, "LabelStatement", NULL, 0));
        alg_root_top = rt_base;
        return ret_34;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcase}, 1)))) {
        Value ret_35 = alg_hold(alg_invoke(v_this, "CaseStatement", NULL, 0));
        alg_root_top = rt_base;
        return ret_35;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVif}, 1)))) {
        Value ret_36 = alg_hold(alg_invoke(v_this, "IfStatement", NULL, 0));
        alg_root_top = rt_base;
        return ret_36;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVwhile}, 1)))) {
        Value ret_37 = alg_hold(alg_invoke(v_this, "WhileStatement", NULL, 0));
        alg_root_top = rt_base;
        return ret_37;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVfor}, 1)))) {
        Value ret_38 = alg_hold(alg_invoke(v_this, "ForStatement", NULL, 0));
        alg_root_top = rt_base;
        return ret_38;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVexit}, 1)))) {
        Value ret_39 = alg_hold(alg_invoke(v_this, "ReturnStatement", NULL, 0));
        alg_root_top = rt_base;
        return ret_39;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVtry}, 1)))) {
        Value ret_40 = alg_hold(alg_invoke(v_this, "TryStatement", NULL, 0));
        alg_root_top = rt_base;
        return ret_40;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVbreak}, 1)))) {
        Value ret_41 = alg_hold(alg_invoke(v_this, "BreakStatement", NULL, 0));
        alg_root_top = rt_base;
        return ret_41;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcontinue}, 1)))) {
        Value ret_42 = alg_hold(alg_invoke(v_this, "ContinueStatement", NULL, 0));
        alg_root_top = rt_base;
        return ret_42;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVgoto}, 1)))) {
        Value ret_43 = alg_hold(alg_invoke(v_this, "GotoStatement", NULL, 0));
        alg_root_top = rt_base;
        return ret_43;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVraise}, 1)))) {
        Value ret_44 = alg_hold(alg_invoke(v_this, "RaiseStatement", NULL, 0));
        alg_root_top = rt_base;
        return ret_44;
    }
    alg_hold_top = rh_400;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVbegin}, 1)))) {
        Value ret_45 = alg_hold(alg_new(k_blockstmt, (Value[]){alg_hold(alg_invoke(v_this, "Block", NULL, 0))}, 1));
        alg_root_top = rt_base;
        return ret_45;
    }
    alg_hold_top = rh_400;
    Value ret_46 = alg_hold(alg_invoke(v_this, "ExpressionStatement", NULL, 0));
    alg_root_top = rt_base;
    return ret_46;
    alg_hold_top = rh_400;
    Value ret_47 = alg_nil();
    alg_root_top = rt_base;
    return ret_47;
}

static Value m_parser_casestatement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_401 = alg_hold_top;
    Value v_left = alg_nil();
    (void)v_left;
    alg_root(&v_left, 1);
    alg_hold_top = rh_401;
    Value v_top = alg_nil();
    (void)v_top;
    alg_root(&v_top, 1);
    alg_hold_top = rh_401;
    Value v_current = alg_nil();
    (void)v_current;
    alg_root(&v_current, 1);
    alg_hold_top = rh_401;
    Value v_condition = alg_nil();
    (void)v_condition;
    alg_root(&v_condition, 1);
    alg_hold_top = rh_401;
    Value v_branch = alg_nil();
    (void)v_branch;
    alg_root(&v_branch, 1);
    alg_hold_top = rh_401;
    (void)((v_left = alg_hold(alg_invoke(v_this, "Expression", NULL, 0))));
    alg_hold_top = rh_401;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVof, alg_literal("Expect 'of' after case condition.")}, 2)));
    alg_hold_top = rh_401;
    (void)((v_top = alg_cast_class(alg_nil(), k_ifstmt, "IfStmt")));
    alg_hold_top = rh_401;
    (void)((v_current = alg_cast_class(alg_nil(), k_ifstmt, "IfStmt")));
    alg_hold_top = rh_401;
    {
        int32_t rh_402 = alg_hold_top;
        while ((alg_hold_top = rh_402, alg_truthy(alg_bool(true)))) {
            alg_safe_point();
            {
                int32_t rh_403 = alg_hold_top;
                (void)((v_condition = alg_widen(alg_hold((q_0 = alg_hold(v_left), q_1 = alg_hold(alg_invoke(v_this, "Equals", NULL, 0)), alg_new(k_binaryexpr, (Value[]){q_0, q_1, alg_hold(alg_invoke(v_this, "Expression", NULL, 0))}, 3))), "Expr")));
                alg_hold_top = rh_403;
                {
                    int32_t rh_404 = alg_hold_top;
                    while ((alg_hold_top = rh_404, alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcomma}, 1))))) {
                        alg_safe_point();
                        (void)((v_condition = alg_widen(alg_hold((q_4 = alg_hold(v_condition), q_5 = alg_hold(alg_invoke(v_this, "Either", NULL, 0)), alg_new(k_logicalexpr, (Value[]){q_4, q_5, alg_hold((q_2 = alg_hold(v_left), q_3 = alg_hold(alg_invoke(v_this, "Equals", NULL, 0)), alg_new(k_binaryexpr, (Value[]){q_2, q_3, alg_hold(alg_invoke(v_this, "Expression", NULL, 0))}, 3)))}, 3))), "Expr")));
                    }
                }
                alg_hold_top = rh_403;
                (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVcolon, alg_literal("Expect ':' after condition.")}, 2)));
                alg_hold_top = rh_403;
                (void)((v_branch = alg_hold((q_6 = alg_hold(v_condition), alg_new(k_ifstmt, (Value[]){q_6, alg_hold(alg_invoke(v_this, "Statement", NULL, 0)), alg_nil()}, 3)))));
                alg_hold_top = rh_403;
                if (alg_truthy(alg_hold(alg_equal(v_top, alg_nil())))) {
                    (void)((v_top = v_branch));
                } else {
                    (void)(alg_hold(alg_set_property(v_current, "ElseBranch", alg_widen(v_branch, "Stmt"))));
                }
                alg_hold_top = rh_403;
                (void)((v_current = v_branch));
                alg_hold_top = rh_403;
                if (alg_truthy(alg_hold((or_slots[5] = alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVelse}, 1)), alg_truthy(or_slots[5]) ? or_slots[5] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVend}, 1)))))) {
                    break;
                }
                alg_hold_top = rh_403;
            }
        }
    }
    alg_hold_top = rh_401;
    if (alg_truthy(alg_hold((q_7 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Previous", NULL, 0)), "TypeOfToken")), alg_equal(q_7, e_tokentype_tokenVelse))))) {
        {
            int32_t rh_405 = alg_hold_top;
            (void)(alg_hold((q_8 = alg_hold(v_current), alg_set_property(q_8, "ElseBranch", alg_hold(alg_invoke(v_this, "BodyStatement", NULL, 0))))));
            alg_hold_top = rh_405;
            (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVend, alg_literal("Expected 'end'.")}, 2)));
            alg_hold_top = rh_405;
        }
    }
    alg_hold_top = rh_401;
    Value ret_48 = v_top;
    alg_root_top = rt_base;
    return ret_48;
    alg_hold_top = rh_401;
    Value ret_49 = alg_nil();
    alg_root_top = rt_base;
    return ret_49;
}

static Value m_parser_equals_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_406 = alg_hold_top;
    Value ret_50 = alg_hold((q_0 = alg_hold(e_tokentype_tokenVequal), alg_new(k_token, (Value[]){q_0, alg_char_value(61), alg_nil(), alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Previous", NULL, 0)), "LineNumber"))}, 4)));
    alg_root_top = rt_base;
    return ret_50;
    alg_hold_top = rh_406;
    Value ret_51 = alg_nil();
    alg_root_top = rt_base;
    return ret_51;
}

static Value m_parser_either_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_407 = alg_hold_top;
    Value ret_52 = alg_hold((q_0 = alg_hold(e_tokentype_tokenVor), alg_new(k_token, (Value[]){q_0, alg_literal("or"), alg_nil(), alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Previous", NULL, 0)), "LineNumber"))}, 4)));
    alg_root_top = rt_base;
    return ret_52;
    alg_hold_top = rh_407;
    Value ret_53 = alg_nil();
    alg_root_top = rt_base;
    return ret_53;
}

static Value m_parser_bodystatement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_408 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[11] = alg_hold((or_slots[10] = alg_hold((or_slots[9] = alg_hold((or_slots[8] = alg_hold((or_slots[7] = alg_hold((or_slots[6] = alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVvar}, 1)), alg_truthy(or_slots[6]) ? or_slots[6] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVconst}, 1)))), alg_truthy(or_slots[7]) ? or_slots[7] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVtype}, 1)))), alg_truthy(or_slots[8]) ? or_slots[8] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVclass}, 1)))), alg_truthy(or_slots[9]) ? or_slots[9] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVobject}, 1)))), alg_truthy(or_slots[10]) ? or_slots[10] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVfunction}, 1)))), alg_truthy(or_slots[11]) ? or_slots[11] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVprocedure}, 1)))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){alg_hold(alg_invoke(v_this, "Peek", NULL, 0)), alg_literal("A declaration cannot be a branch or loop body; use 'begin' ... 'end'.")}, 2)));
    }
    alg_hold_top = rh_408;
    Value ret_54 = alg_hold(alg_invoke(v_this, "Statement", NULL, 0));
    alg_root_top = rt_base;
    return ret_54;
    alg_hold_top = rh_408;
    Value ret_55 = alg_nil();
    alg_root_top = rt_base;
    return ret_55;
}

static Value m_parser_iscollectiontype_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_typename = alg_widen(args[0], "String");
    (void)v_typename;
    alg_root(&v_typename, 1);
    int32_t rh_409 = alg_hold_top;
    Value v_lowered = alg_hold(alg_to_lower(v_typename));
    (void)v_lowered;
    alg_root(&v_lowered, 1);
    alg_hold_top = rh_409;
    Value ret_56 = alg_hold((or_slots[15] = alg_hold((or_slots[14] = alg_hold((or_slots[13] = alg_hold((or_slots[12] = alg_hold(alg_equal(v_lowered, alg_literal("list"))), alg_truthy(or_slots[12]) ? or_slots[12] : alg_hold(alg_equal(v_lowered, alg_literal("map"))))), alg_truthy(or_slots[13]) ? or_slots[13] : alg_hold(alg_equal(v_lowered, alg_literal("set"))))), alg_truthy(or_slots[14]) ? or_slots[14] : alg_hold(alg_equal(v_lowered, alg_literal("stack"))))), alg_truthy(or_slots[15]) ? or_slots[15] : alg_hold(alg_equal(v_lowered, alg_literal("array")))));
    alg_root_top = rt_base;
    return ret_56;
    alg_hold_top = rh_409;
    Value ret_57 = alg_nil();
    alg_root_top = rt_base;
    return ret_57;
}

static Value m_parser_ifstatement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_410 = alg_hold_top;
    Value v_condition = alg_nil();
    (void)v_condition;
    alg_root(&v_condition, 1);
    alg_hold_top = rh_410;
    Value v_thenbranch = alg_nil();
    (void)v_thenbranch;
    alg_root(&v_thenbranch, 1);
    alg_hold_top = rh_410;
    Value v_elsebranch = alg_nil();
    (void)v_elsebranch;
    alg_root(&v_elsebranch, 1);
    alg_hold_top = rh_410;
    (void)((v_condition = alg_hold(alg_invoke(v_this, "Expression", NULL, 0))));
    alg_hold_top = rh_410;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVthen, alg_literal("Expect 'then' after if condition.")}, 2)));
    alg_hold_top = rh_410;
    (void)((v_thenbranch = alg_hold(alg_invoke(v_this, "BodyStatement", NULL, 0))));
    alg_hold_top = rh_410;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVelse}, 1)))) {
        {
            int32_t rh_411 = alg_hold_top;
            (void)((v_elsebranch = alg_hold(alg_invoke(v_this, "BodyStatement", NULL, 0))));
            alg_hold_top = rh_411;
        }
    }
    alg_hold_top = rh_410;
    Value ret_58 = alg_hold(alg_new(k_ifstmt, (Value[]){v_condition, v_thenbranch, v_elsebranch}, 3));
    alg_root_top = rt_base;
    return ret_58;
    alg_hold_top = rh_410;
    Value ret_59 = alg_nil();
    alg_root_top = rt_base;
    return ret_59;
}

static Value m_parser_forstatement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_412 = alg_hold_top;
    Value v_initializer = alg_nil();
    (void)v_initializer;
    alg_root(&v_initializer, 1);
    alg_hold_top = rh_412;
    Value v_increment = alg_nil();
    (void)v_increment;
    alg_root(&v_increment, 1);
    alg_hold_top = rh_412;
    Value v_condition = alg_nil();
    (void)v_condition;
    alg_root(&v_condition, 1);
    alg_hold_top = rh_412;
    Value v_body = alg_nil();
    (void)v_body;
    alg_root(&v_body, 1);
    alg_hold_top = rh_412;
    Value v_stmtlist = alg_nil();
    (void)v_stmtlist;
    alg_root(&v_stmtlist, 1);
    alg_hold_top = rh_412;
    Value v_whilelist = alg_nil();
    (void)v_whilelist;
    alg_root(&v_whilelist, 1);
    alg_hold_top = rh_412;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVsemicolon}, 1)))) {
        (void)((v_initializer = alg_widen(alg_nil(), "Stmt")));
    } else {
        if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVvar}, 1)))) {
            {
                int32_t rt_413 = alg_root_top;
                int32_t rh_414 = alg_hold_top;
                Value v_name = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect variable name.")}, 2));
                (void)v_name;
                alg_root(&v_name, 1);
                alg_hold_top = rh_414;
                if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVin}, 1)))) {
                    Value ret_60 = alg_hold(alg_invoke(v_this, "ForInStatement", (Value[]){v_name}, 1));
                    alg_root_top = rt_base;
                    return ret_60;
                }
                alg_hold_top = rh_414;
                (void)((v_initializer = alg_hold(alg_invoke(v_this, "VarDeclaration", (Value[]){v_name}, 1))));
                alg_hold_top = rh_414;
                alg_root_top = rt_413;
            }
        } else {
            (void)((v_initializer = alg_hold(alg_invoke(v_this, "ExpressionStatement", NULL, 0))));
        }
    }
    alg_hold_top = rh_412;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVsemicolon}, 1)))))) {
        {
            int32_t rh_415 = alg_hold_top;
            (void)((v_condition = alg_hold(alg_invoke(v_this, "Expression", NULL, 0))));
            alg_hold_top = rh_415;
        }
    }
    alg_hold_top = rh_412;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after loop condition")}, 2)));
    alg_hold_top = rh_412;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVdo}, 1)))))) {
        {
            int32_t rh_416 = alg_hold_top;
            (void)((v_increment = alg_hold(alg_invoke(v_this, "Expression", NULL, 0))));
            alg_hold_top = rh_416;
        }
    }
    alg_hold_top = rh_412;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVdo, alg_literal("Expect 'do' after for clauses.")}, 2)));
    alg_hold_top = rh_412;
    Value v_named = alg_hold(alg_invoke(v_this, "TakeLabel", NULL, 0));
    (void)v_named;
    alg_root(&v_named, 1);
    alg_hold_top = rh_412;
    (void)(alg_set_property(v_this, "LoopDepth", alg_hold(alg_add(alg_property(v_this, "LoopDepth"), alg_int(1)))));
    alg_hold_top = rh_412;
    (void)((v_body = alg_hold(alg_invoke(v_this, "BodyStatement", NULL, 0))));
    alg_hold_top = rh_412;
    (void)(alg_set_property(v_this, "LoopDepth", alg_hold(alg_subtract(alg_property(v_this, "LoopDepth"), alg_int(1)))));
    alg_hold_top = rh_412;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "LoopLabels")), alg_invoke(q_0, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LoopLabels"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_412;
    if (alg_truthy(alg_hold(alg_equal(v_condition, alg_nil())))) {
        (void)((v_condition = alg_widen(alg_hold(alg_new(k_literalexpr, (Value[]){alg_bool(true)}, 1)), "Expr")));
    }
    alg_hold_top = rh_412;
    Value v_loop = alg_hold(alg_new(k_whilestmt, (Value[]){v_condition, v_body}, 2));
    (void)v_loop;
    alg_root(&v_loop, 1);
    alg_hold_top = rh_412;
    (void)(alg_hold(alg_set_property(v_loop, "Increment", v_increment)));
    alg_hold_top = rh_412;
    (void)(alg_hold(alg_set_property(v_loop, "Label", v_named)));
    alg_hold_top = rh_412;
    (void)((v_body = alg_widen(v_loop, "Stmt")));
    alg_hold_top = rh_412;
    if (alg_truthy(alg_hold(alg_not_equal(v_initializer, alg_nil())))) {
        {
            int32_t rh_417 = alg_hold_top;
            (void)((v_whilelist = alg_hold(alg_list())));
            alg_hold_top = rh_417;
            (void)(alg_hold(alg_invoke(v_whilelist, "Add", (Value[]){v_initializer}, 1)));
            alg_hold_top = rh_417;
            (void)(alg_hold(alg_invoke(v_whilelist, "Add", (Value[]){v_body}, 1)));
            alg_hold_top = rh_417;
            (void)((v_body = alg_widen(alg_hold(alg_new(k_blockstmt, (Value[]){v_whilelist}, 1)), "Stmt")));
            alg_hold_top = rh_417;
        }
    }
    alg_hold_top = rh_412;
    Value ret_61 = v_body;
    alg_root_top = rt_base;
    return ret_61;
    alg_hold_top = rh_412;
    Value ret_62 = alg_nil();
    alg_root_top = rt_base;
    return ret_62;
}

static Value m_parser_whilestatement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_418 = alg_hold_top;
    Value v_condition = alg_nil();
    (void)v_condition;
    alg_root(&v_condition, 1);
    alg_hold_top = rh_418;
    Value v_body = alg_nil();
    (void)v_body;
    alg_root(&v_body, 1);
    alg_hold_top = rh_418;
    (void)((v_condition = alg_hold(alg_invoke(v_this, "Expression", NULL, 0))));
    alg_hold_top = rh_418;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVdo, alg_literal("Expect 'do' after condition.")}, 2)));
    alg_hold_top = rh_418;
    Value v_named = alg_hold(alg_invoke(v_this, "TakeLabel", NULL, 0));
    (void)v_named;
    alg_root(&v_named, 1);
    alg_hold_top = rh_418;
    (void)(alg_set_property(v_this, "LoopDepth", alg_hold(alg_add(alg_property(v_this, "LoopDepth"), alg_int(1)))));
    alg_hold_top = rh_418;
    (void)((v_body = alg_hold(alg_invoke(v_this, "BodyStatement", NULL, 0))));
    alg_hold_top = rh_418;
    (void)(alg_set_property(v_this, "LoopDepth", alg_hold(alg_subtract(alg_property(v_this, "LoopDepth"), alg_int(1)))));
    alg_hold_top = rh_418;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "LoopLabels")), alg_invoke(q_0, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LoopLabels"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_418;
    Value v_loop = alg_hold(alg_new(k_whilestmt, (Value[]){v_condition, v_body}, 2));
    (void)v_loop;
    alg_root(&v_loop, 1);
    alg_hold_top = rh_418;
    (void)(alg_hold(alg_set_property(v_loop, "Label", v_named)));
    alg_hold_top = rh_418;
    Value ret_63 = v_loop;
    alg_root_top = rt_base;
    return ret_63;
    alg_hold_top = rh_418;
    Value ret_64 = alg_nil();
    alg_root_top = rt_base;
    return ret_64;
}

static Value m_parser_returnstatement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_419 = alg_hold_top;
    Value v_keyword = alg_nil();
    (void)v_keyword;
    alg_root(&v_keyword, 1);
    alg_hold_top = rh_419;
    Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_419;
    (void)((v_keyword = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
    alg_hold_top = rh_419;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVsemicolon}, 1)))))) {
        {
            int32_t rh_420 = alg_hold_top;
            if (alg_truthy(alg_property(v_this, "InProcedure"))) {
                alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){v_keyword, alg_literal("A procedure cannot exit a value.")}, 2)));
            }
            alg_hold_top = rh_420;
            (void)((v_value = alg_hold(alg_invoke(v_this, "Expression", NULL, 0))));
            alg_hold_top = rh_420;
        }
    }
    alg_hold_top = rh_419;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after exit value.")}, 2)));
    alg_hold_top = rh_419;
    Value ret_65 = alg_hold(alg_new(k_returnstmt, (Value[]){v_keyword, v_value}, 2));
    alg_root_top = rt_base;
    return ret_65;
    alg_hold_top = rh_419;
    Value ret_66 = alg_nil();
    alg_root_top = rt_base;
    return ret_66;
}

static Value m_parser_recordprivate_1(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_decl = args[0];
    (void)v_decl;
    alg_root(&v_decl, 1);
    int32_t rh_421 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[18] = alg_hold((or_slots[17] = alg_hold((or_slots[16] = alg_is_class(v_decl, k_functionstmt), alg_truthy(or_slots[16]) ? or_slots[16] : alg_is_class(v_decl, k_classstmt))), alg_truthy(or_slots[17]) ? or_slots[17] : alg_is_class(v_decl, k_objectstmt))), alg_truthy(or_slots[18]) ? or_slots[18] : alg_is_class(v_decl, k_varstmt))))) {
        {
            int32_t rh_422 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "PrivateNames")), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_decl, "Name")), "Lexeme"))))}, 1))));
            alg_hold_top = rh_422;
            Value ret_67 = alg_nil();
            alg_root_top = rt_base;
            return ret_67;
            alg_hold_top = rh_422;
        }
    }
    alg_hold_top = rh_421;
    if (alg_truthy(alg_is_class(v_decl, k_vargroupstmt))) {
        {
            int32_t rh_423 = alg_hold_top;
            {
                int32_t rt_424 = alg_root_top;
                Value loop_68 = alg_iterable(alg_hold(alg_property(v_decl, "Names")));
                (void)loop_68;
                alg_root(&loop_68, 1);
                for (int32_t at_68 = 0; alg_iterable_more(loop_68, at_68); at_68++) {
                    alg_safe_point();
                    int32_t rt_425 = alg_root_top;
                    Value v_thename = alg_iterable_at(loop_68, at_68);
                    (void)v_thename;
                    alg_root(&v_thename, 1);
                    (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "PrivateNames")), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme"))))}, 1))));
                    alg_root_top = rt_425;
                }
                alg_root_top = rt_424;
            }
            alg_hold_top = rh_423;
            Value ret_69 = alg_nil();
            alg_root_top = rt_base;
            return ret_69;
            alg_hold_top = rh_423;
        }
    }
    alg_hold_top = rh_421;
    if (alg_truthy(alg_is_class(v_decl, k_enumstmt))) {
        {
            int32_t rh_426 = alg_hold_top;
            (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "PrivateNames")), alg_invoke(q_2, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_decl, "Name")), "Lexeme"))))}, 1))));
            alg_hold_top = rh_426;
            {
                int32_t rt_427 = alg_root_top;
                Value loop_70 = alg_iterable(alg_hold(alg_property(v_decl, "Members")));
                (void)loop_70;
                alg_root(&loop_70, 1);
                for (int32_t at_70 = 0; alg_iterable_more(loop_70, at_70); at_70++) {
                    alg_safe_point();
                    int32_t rt_428 = alg_root_top;
                    Value v_member = alg_iterable_at(loop_70, at_70);
                    (void)v_member;
                    alg_root(&v_member, 1);
                    (void)(alg_hold((q_3 = alg_hold(alg_property(v_this, "PrivateNames")), alg_invoke(q_3, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_member, "Lexeme"))))}, 1))));
                    alg_root_top = rt_428;
                }
                alg_root_top = rt_427;
            }
            alg_hold_top = rh_426;
            Value ret_71 = alg_nil();
            alg_root_top = rt_base;
            return ret_71;
            alg_hold_top = rh_426;
        }
    }
    alg_hold_top = rh_421;
    alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){alg_hold(alg_invoke(v_this, "Previous", NULL, 0)), alg_literal("'private' must precede a declaration.")}, 2)));
    alg_hold_top = rh_421;
    Value ret_72 = alg_nil();
    alg_root_top = rt_base;
    return ret_72;
}

static Value m_parser_resolvemodule_2_token_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_where = alg_widen(args[0], "Token");
    (void)v_where;
    alg_root(&v_where, 1);
    Value v_modulename = alg_widen(args[1], "String");
    (void)v_modulename;
    alg_root(&v_modulename, 1);
    int32_t rh_429 = alg_hold_top;
    Value v_thefile = alg_nil();
    (void)v_thefile;
    alg_root(&v_thefile, 1);
    alg_hold_top = rh_429;
    Value v_dir = alg_nil();
    (void)v_dir;
    alg_root(&v_dir, 1);
    alg_hold_top = rh_429;
    (void)((v_thefile = alg_hold(alg_add(v_modulename, alg_literal(".a24")))));
    alg_hold_top = rh_429;
    (void)((v_dir = alg_hold(f_folderof(NULL, (Value[]){alg_property(v_this, "FileName")}, 1))));
    alg_hold_top = rh_429;
    if (alg_truthy(alg_hold(alg_not_equal(v_dir, alg_literal(""))))) {
        {
            int32_t rt_430 = alg_root_top;
            int32_t rh_431 = alg_hold_top;
            Value v_beside = alg_hold((q_0 = alg_hold(alg_add(v_dir, alg_char_value(47))), alg_add(q_0, v_thefile)));
            (void)v_beside;
            alg_root(&v_beside, 1);
            alg_hold_top = rh_431;
            if (alg_truthy(alg_hold(alg_file_exists(v_beside)))) {
                Value ret_73 = v_beside;
                alg_root_top = rt_base;
                return ret_73;
            }
            alg_hold_top = rh_431;
            alg_root_top = rt_430;
        }
    }
    alg_hold_top = rh_429;
    if (alg_truthy(alg_hold(alg_file_exists(v_thefile)))) {
        Value ret_74 = v_thefile;
        alg_root_top = rt_base;
        return ret_74;
    }
    alg_hold_top = rh_429;
    {
        int32_t rt_432 = alg_root_top;
        Value loop_75 = alg_iterable((alg_declared(d_moduleVfolders, "MODULE_FOLDERS"), v_moduleVfolders));
        (void)loop_75;
        alg_root(&loop_75, 1);
        for (int32_t at_75 = 0; alg_iterable_more(loop_75, at_75); at_75++) {
            alg_safe_point();
            int32_t rt_433 = alg_root_top;
            Value v_folder = alg_iterable_at(loop_75, at_75);
            (void)v_folder;
            alg_root(&v_folder, 1);
            {
                int32_t rt_434 = alg_root_top;
                int32_t rh_435 = alg_hold_top;
                Value v_installed = alg_hold((q_1 = alg_hold(alg_add(alg_hold(alg_str(v_folder)), alg_char_value(47))), alg_add(q_1, v_thefile)));
                (void)v_installed;
                alg_root(&v_installed, 1);
                alg_hold_top = rh_435;
                if (alg_truthy(alg_hold(alg_file_exists(v_installed)))) {
                    Value ret_76 = v_installed;
                    alg_root_top = rt_base;
                    return ret_76;
                }
                alg_hold_top = rh_435;
                alg_root_top = rt_434;
            }
            alg_root_top = rt_433;
        }
        alg_root_top = rt_432;
    }
    alg_hold_top = rh_429;
    Value v_searched = alg_literal("the working directory");
    (void)v_searched;
    alg_root(&v_searched, 1);
    alg_hold_top = rh_429;
    if (alg_truthy(alg_hold(alg_not_equal(v_dir, alg_literal(""))))) {
        (void)((v_searched = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), v_dir)), alg_literal("' or the working directory")))));
    }
    alg_hold_top = rh_429;
    {
        int32_t rt_436 = alg_root_top;
        Value loop_77 = alg_iterable((alg_declared(d_moduleVfolders, "MODULE_FOLDERS"), v_moduleVfolders));
        (void)loop_77;
        alg_root(&loop_77, 1);
        for (int32_t at_77 = 0; alg_iterable_more(loop_77, at_77); at_77++) {
            alg_safe_point();
            int32_t rt_437 = alg_root_top;
            Value v_folder = alg_iterable_at(loop_77, at_77);
            (void)v_folder;
            alg_root(&v_folder, 1);
            (void)((v_searched = alg_hold(alg_add(alg_hold((q_2 = alg_hold(alg_add(v_searched, alg_literal(", or '"))), alg_add(q_2, alg_hold(alg_str(v_folder))))), alg_char_value(39)))));
            alg_root_top = rt_437;
        }
        alg_root_top = rt_436;
    }
    alg_hold_top = rh_429;
    alg_raise(alg_hold((q_5 = alg_hold(v_where), alg_invoke(v_this, "Error", (Value[]){q_5, alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold((q_3 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("Could not find module '"), v_modulename)), alg_literal("': no "))), alg_add(q_3, v_thefile))), alg_literal(" in "))), alg_add(q_4, v_searched))), alg_char_value(46)))}, 2))));
    alg_hold_top = rh_429;
    Value ret_78 = alg_nil();
    alg_root_top = rt_base;
    return ret_78;
}

static Value m_parser_usesstatement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_438 = alg_hold_top;
    Value v_modulename = alg_nil();
    (void)v_modulename;
    alg_root(&v_modulename, 1);
    alg_hold_top = rh_438;
    Value v_where = alg_nil();
    (void)v_where;
    alg_root(&v_where, 1);
    alg_hold_top = rh_438;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVstring}, 1)))) {
        (void)((v_modulename = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Previous", NULL, 0)), "Literal"))))));
    } else {
        (void)((v_modulename = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expected identifier.")}, 2)), "Lexeme"))))));
    }
    alg_hold_top = rh_438;
    (void)((v_where = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
    alg_hold_top = rh_438;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expected ';'")}, 2)));
    alg_hold_top = rh_438;
    Value v_path = alg_hold(alg_invoke(v_this, "ResolveModule", (Value[]){v_where, v_modulename}, 2));
    (void)v_path;
    alg_root(&v_path, 1);
    alg_hold_top = rh_438;
    if (alg_truthy(alg_hold(alg_invoke(alg_property(v_this, "Loaded"), "Contains", (Value[]){v_path}, 1)))) {
        {
            int32_t rt_439 = alg_root_top;
            int32_t rh_440 = alg_hold_top;
            Value v_seen = alg_hold((q_0 = alg_hold(v_where), alg_new(k_modulestmt, (Value[]){q_0, alg_nil(), alg_hold(alg_list())}, 3)));
            (void)v_seen;
            alg_root(&v_seen, 1);
            alg_hold_top = rh_440;
            (void)(alg_hold(alg_set_property(v_seen, "FileName", v_path)));
            alg_hold_top = rh_440;
            (void)(alg_hold((q_1 = alg_hold(v_seen), alg_set_property(q_1, "UnitName", alg_hold(alg_invoke(v_this, "UnitStem", (Value[]){v_path}, 1))))));
            alg_hold_top = rh_440;
            Value ret_79 = v_seen;
            alg_root_top = rt_base;
            return ret_79;
            alg_hold_top = rh_440;
            alg_root_top = rt_439;
        }
    }
    alg_hold_top = rh_438;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "Loaded"), "Put", (Value[]){v_path, alg_bool(true)}, 2)));
    alg_hold_top = rh_438;
    (void)(alg_hold(alg_invoke(v_this, "ClaimUnit", (Value[]){v_where, v_path}, 2)));
    alg_hold_top = rh_438;
    Value v_subscanner = alg_hold((q_2 = alg_hold(f_readwholefile(NULL, (Value[]){v_path}, 1)), alg_new(k_scanner, (Value[]){q_2, v_path}, 2)));
    (void)v_subscanner;
    alg_root(&v_subscanner, 1);
    alg_hold_top = rh_438;
    Value v_subparser = alg_hold(alg_new(k_parser, (Value[]){alg_hold(alg_invoke(v_subscanner, "ScanTokens", NULL, 0))}, 1));
    (void)v_subparser;
    alg_root(&v_subparser, 1);
    alg_hold_top = rh_438;
    (void)(alg_hold(alg_set_property(v_subparser, "FileName", v_path)));
    alg_hold_top = rh_438;
    (void)(alg_hold(alg_set_property(v_subparser, "Loaded", alg_property(v_this, "Loaded"))));
    alg_hold_top = rh_438;
    (void)(alg_hold(alg_set_property(v_subparser, "Claimed", alg_property(v_this, "Claimed"))));
    alg_hold_top = rh_438;
    Value v_result = alg_hold(alg_invoke(v_subparser, "Parse", NULL, 0));
    (void)v_result;
    alg_root(&v_result, 1);
    alg_hold_top = rh_438;
    Value v_themodule = alg_hold((q_3 = alg_hold(v_where), q_4 = alg_hold(v_result), alg_new(k_modulestmt, (Value[]){q_3, q_4, alg_hold(alg_property(v_subparser, "PrivateNames"))}, 3)));
    (void)v_themodule;
    alg_root(&v_themodule, 1);
    alg_hold_top = rh_438;
    (void)(alg_hold(alg_set_property(v_themodule, "FileName", v_path)));
    alg_hold_top = rh_438;
    (void)(alg_hold((q_5 = alg_hold(v_themodule), alg_set_property(q_5, "UnitName", alg_hold(alg_invoke(v_this, "UnitStem", (Value[]){v_path}, 1))))));
    alg_hold_top = rh_438;
    Value ret_80 = v_themodule;
    alg_root_top = rt_base;
    return ret_80;
    alg_hold_top = rh_438;
    Value ret_81 = alg_nil();
    alg_root_top = rt_base;
    return ret_81;
}

static Value m_parser_constdeclaration_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_441 = alg_hold_top;
    Value v_name = alg_nil();
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_441;
    (void)((v_name = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect constant name.")}, 2))));
    alg_hold_top = rh_441;
    Value v_typename = alg_literal("");
    (void)v_typename;
    alg_root(&v_typename, 1);
    alg_hold_top = rh_441;
    Value v_generic = alg_literal("");
    (void)v_generic;
    alg_root(&v_generic, 1);
    alg_hold_top = rh_441;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcolon}, 1)))) {
        {
            int32_t rh_442 = alg_hold_top;
            (void)((v_typename = alg_hold(alg_invoke(v_this, "WrittenType", (Value[]){alg_literal("Expect type name.")}, 1))));
            alg_hold_top = rh_442;
            if (alg_truthy(alg_hold((or_slots[19] = alg_hold(alg_invoke(v_this, "IsCollectionType", (Value[]){v_typename}, 1)), !alg_truthy(or_slots[19]) ? or_slots[19] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVof}, 1)))))) {
                (void)((v_generic = alg_hold(alg_invoke(v_this, "GenericType", NULL, 0))));
            }
            alg_hold_top = rh_442;
        }
    }
    alg_hold_top = rh_441;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVassign}, 1)))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){v_name, alg_literal("A constant must be given a value.")}, 2)));
    }
    alg_hold_top = rh_441;
    Value v_initializer = alg_hold(alg_invoke(v_this, "Expression", NULL, 0));
    (void)v_initializer;
    alg_root(&v_initializer, 1);
    alg_hold_top = rh_441;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after constant declaration.")}, 2)));
    alg_hold_top = rh_441;
    Value v_thevar = alg_hold(alg_new(k_varstmt, (Value[]){v_name, v_initializer}, 2));
    (void)v_thevar;
    alg_root(&v_thevar, 1);
    alg_hold_top = rh_441;
    (void)(alg_hold(alg_set_property(v_thevar, "TypeName", v_typename)));
    alg_hold_top = rh_441;
    (void)(alg_hold(alg_set_property(v_thevar, "Generic", v_generic)));
    alg_hold_top = rh_441;
    (void)(alg_hold(alg_set_property(v_thevar, "IsConstant", alg_bool(true))));
    alg_hold_top = rh_441;
    Value ret_82 = v_thevar;
    alg_root_top = rt_base;
    return ret_82;
    alg_hold_top = rh_441;
    Value ret_83 = alg_nil();
    alg_root_top = rt_base;
    return ret_83;
}

static Value m_parser_matchvisibility_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_443 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[20] = alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVprivate}, 1)), !alg_truthy(or_slots[20]) ? or_slots[20] : alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "PeekNext", NULL, 0)), "TypeOfToken")), alg_equal(q_0, e_tokentype_tokenVcolon))))))) {
        {
            int32_t rh_444 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Advance", NULL, 0)));
            alg_hold_top = rh_444;
            (void)(alg_hold(alg_invoke(v_this, "Advance", NULL, 0)));
            alg_hold_top = rh_444;
            (void)(alg_set_property(v_this, "InPrivateSection", alg_bool(true)));
            alg_hold_top = rh_444;
            Value ret_84 = alg_bool(true);
            alg_root_top = rt_base;
            return ret_84;
            alg_hold_top = rh_444;
        }
    }
    alg_hold_top = rh_443;
    if (alg_truthy(alg_hold((or_slots[21] = alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVpublic}, 1)), !alg_truthy(or_slots[21]) ? or_slots[21] : alg_hold((q_1 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "PeekNext", NULL, 0)), "TypeOfToken")), alg_equal(q_1, e_tokentype_tokenVcolon))))))) {
        {
            int32_t rh_445 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Advance", NULL, 0)));
            alg_hold_top = rh_445;
            (void)(alg_hold(alg_invoke(v_this, "Advance", NULL, 0)));
            alg_hold_top = rh_445;
            (void)(alg_set_property(v_this, "InPrivateSection", alg_bool(false)));
            alg_hold_top = rh_445;
            Value ret_85 = alg_bool(true);
            alg_root_top = rt_base;
            return ret_85;
            alg_hold_top = rh_445;
        }
    }
    alg_hold_top = rh_443;
    Value ret_86 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_86;
    alg_hold_top = rh_443;
    Value ret_87 = alg_nil();
    alg_root_top = rt_base;
    return ret_87;
}

static Value m_parser_isdeclarationsection_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_446 = alg_hold_top;
    Value ret_88 = alg_hold((or_slots[23] = alg_hold((or_slots[22] = alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVvar}, 1)), alg_truthy(or_slots[22]) ? or_slots[22] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVconst}, 1)))), alg_truthy(or_slots[23]) ? or_slots[23] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVtype}, 1))));
    alg_root_top = rt_base;
    return ret_88;
    alg_hold_top = rh_446;
    Value ret_89 = alg_nil();
    alg_root_top = rt_base;
    return ret_89;
}

static Value m_parser_isnextsection_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_447 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsAtEnd", NULL, 0)))) {
        Value ret_90 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_90;
    }
    alg_hold_top = rh_447;
    Value ret_91 = alg_hold((or_slots[30] = alg_hold((or_slots[29] = alg_hold((or_slots[28] = alg_hold((or_slots[27] = alg_hold((or_slots[26] = alg_hold((or_slots[25] = alg_hold((or_slots[24] = alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVend}, 1)), alg_truthy(or_slots[24]) ? or_slots[24] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVbegin}, 1)))), alg_truthy(or_slots[25]) ? or_slots[25] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVfunction}, 1)))), alg_truthy(or_slots[26]) ? or_slots[26] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVprocedure}, 1)))), alg_truthy(or_slots[27]) ? or_slots[27] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVconstructor}, 1)))), alg_truthy(or_slots[28]) ? or_slots[28] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVvar}, 1)))), alg_truthy(or_slots[29]) ? or_slots[29] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVconst}, 1)))), alg_truthy(or_slots[30]) ? or_slots[30] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVtype}, 1))));
    alg_root_top = rt_base;
    return ret_91;
    alg_hold_top = rh_447;
    Value ret_92 = alg_nil();
    alg_root_top = rt_base;
    return ret_92;
}

static Value m_parser_declarationsection_1_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_isconstant = alg_widen(args[0], "Boolean");
    (void)v_isconstant;
    alg_root(&v_isconstant, 1);
    int32_t rh_448 = alg_hold_top;
    Value v_stmts = alg_nil();
    (void)v_stmts;
    alg_root(&v_stmts, 1);
    alg_hold_top = rh_448;
    Value v_noun = alg_nil();
    (void)v_noun;
    alg_root(&v_noun, 1);
    alg_hold_top = rh_448;
    (void)((v_stmts = alg_hold(alg_list())));
    alg_hold_top = rh_448;
    (void)((v_noun = alg_literal("variable")));
    alg_hold_top = rh_448;
    if (alg_truthy(v_isconstant)) {
        (void)((v_noun = alg_literal("constant")));
    }
    alg_hold_top = rh_448;
    {
        int32_t rh_449 = alg_hold_top;
        while ((alg_hold_top = rh_449, alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsNextSection", NULL, 0))))))) {
            alg_safe_point();
            {
                int32_t rt_450 = alg_root_top;
                int32_t rh_451 = alg_hold_top;
                {
                    int32_t rh_452 = alg_hold_top;
                    while ((alg_hold_top = rh_452, alg_truthy(alg_hold(alg_invoke(v_this, "MatchVisibility", NULL, 0))))) {
                        alg_safe_point();
                        {
                            int32_t rh_453 = alg_hold_top;
                        }
                    }
                }
                alg_hold_top = rh_451;
                if (alg_truthy(alg_hold(alg_invoke(v_this, "IsNextSection", NULL, 0)))) {
                    break;
                }
                alg_hold_top = rh_451;
                Value v_names = alg_hold(alg_list());
                (void)v_names;
                alg_root(&v_names, 1);
                alg_hold_top = rh_451;
                (void)(alg_hold((q_1 = alg_hold(v_names), alg_invoke(q_1, "Add", (Value[]){alg_hold((q_0 = alg_hold(e_tokentype_tokenVidentifier), alg_invoke(v_this, "Consume", (Value[]){q_0, alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expect "), v_noun)), alg_literal(" name.")))}, 2)))}, 1))));
                alg_hold_top = rh_451;
                {
                    int32_t rh_454 = alg_hold_top;
                    while ((alg_hold_top = rh_454, alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcomma}, 1))))) {
                        alg_safe_point();
                        (void)(alg_hold((q_3 = alg_hold(v_names), alg_invoke(q_3, "Add", (Value[]){alg_hold((q_2 = alg_hold(e_tokentype_tokenVidentifier), alg_invoke(v_this, "Consume", (Value[]){q_2, alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expect "), v_noun)), alg_literal(" name.")))}, 2)))}, 1))));
                    }
                }
                alg_hold_top = rh_451;
                if (alg_truthy(alg_property(v_this, "InPrivateSection"))) {
                    {
                        int32_t rt_455 = alg_root_top;
                        Value loop_93 = alg_iterable(v_names);
                        (void)loop_93;
                        alg_root(&loop_93, 1);
                        for (int32_t at_93 = 0; alg_iterable_more(loop_93, at_93); at_93++) {
                            alg_safe_point();
                            int32_t rt_456 = alg_root_top;
                            Value v_thename = alg_iterable_at(loop_93, at_93);
                            (void)v_thename;
                            alg_root(&v_thename, 1);
                            (void)(alg_hold((q_4 = alg_hold(alg_property(v_this, "ClassPrivates")), alg_invoke(q_4, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(v_thename, "Lexeme"))))}, 1))));
                            alg_root_top = rt_456;
                        }
                        alg_root_top = rt_455;
                    }
                }
                alg_hold_top = rh_451;
                Value v_typename = alg_literal("");
                (void)v_typename;
                alg_root(&v_typename, 1);
                alg_hold_top = rh_451;
                Value v_generic = alg_literal("");
                (void)v_generic;
                alg_root(&v_generic, 1);
                alg_hold_top = rh_451;
                if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcolon}, 1)))) {
                    {
                        int32_t rh_457 = alg_hold_top;
                        (void)((v_typename = alg_hold(alg_invoke(v_this, "WrittenType", (Value[]){alg_literal("Expect type name.")}, 1))));
                        alg_hold_top = rh_457;
                        if (alg_truthy(alg_hold((or_slots[31] = alg_hold(alg_invoke(v_this, "IsCollectionType", (Value[]){v_typename}, 1)), !alg_truthy(or_slots[31]) ? or_slots[31] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVof}, 1)))))) {
                            (void)((v_generic = alg_hold(alg_invoke(v_this, "GenericType", NULL, 0))));
                        }
                        alg_hold_top = rh_457;
                    }
                }
                alg_hold_top = rh_451;
                Value v_initializer = alg_cast_class(alg_nil(), k_expr, "Expr");
                (void)v_initializer;
                alg_root(&v_initializer, 1);
                alg_hold_top = rh_451;
                if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVassign}, 1)))) {
                    (void)((v_initializer = alg_hold(alg_invoke(v_this, "Expression", NULL, 0))));
                } else {
                    if (alg_truthy(v_isconstant)) {
                        alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){alg_hold(alg_subscript_get(v_names, alg_int(0))), alg_literal("A constant must be given a value.")}, 2)));
                    }
                }
                alg_hold_top = rh_451;
                (void)(alg_hold((q_5 = alg_hold(e_tokentype_tokenVsemicolon), alg_invoke(v_this, "Consume", (Value[]){q_5, alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expect ';' after "), v_noun)), alg_literal(" declaration.")))}, 2))));
                alg_hold_top = rh_451;
                if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_names, "Length")), alg_int(1))))) {
                    {
                        int32_t rt_458 = alg_root_top;
                        int32_t rh_459 = alg_hold_top;
                        Value v_thevar = alg_hold((q_6 = alg_hold(alg_subscript_get(v_names, alg_int(0))), alg_new(k_varstmt, (Value[]){q_6, v_initializer}, 2)));
                        (void)v_thevar;
                        alg_root(&v_thevar, 1);
                        alg_hold_top = rh_459;
                        (void)(alg_hold(alg_set_property(v_thevar, "TypeName", v_typename)));
                        alg_hold_top = rh_459;
                        (void)(alg_hold(alg_set_property(v_thevar, "Generic", v_generic)));
                        alg_hold_top = rh_459;
                        (void)(alg_hold(alg_set_property(v_thevar, "IsConstant", v_isconstant)));
                        alg_hold_top = rh_459;
                        (void)(alg_hold(alg_invoke(v_stmts, "Add", (Value[]){v_thevar}, 1)));
                        alg_hold_top = rh_459;
                        alg_root_top = rt_458;
                    }
                } else {
                    {
                        int32_t rt_460 = alg_root_top;
                        int32_t rh_461 = alg_hold_top;
                        Value v_thegroup = alg_hold(alg_new(k_vargroupstmt, (Value[]){v_names, v_initializer}, 2));
                        (void)v_thegroup;
                        alg_root(&v_thegroup, 1);
                        alg_hold_top = rh_461;
                        (void)(alg_hold(alg_set_property(v_thegroup, "TypeName", v_typename)));
                        alg_hold_top = rh_461;
                        (void)(alg_hold(alg_set_property(v_thegroup, "Generic", v_generic)));
                        alg_hold_top = rh_461;
                        (void)(alg_hold(alg_set_property(v_thegroup, "IsConstant", v_isconstant)));
                        alg_hold_top = rh_461;
                        (void)(alg_hold(alg_invoke(v_stmts, "Add", (Value[]){v_thegroup}, 1)));
                        alg_hold_top = rh_461;
                        alg_root_top = rt_460;
                    }
                }
                alg_hold_top = rh_451;
                alg_root_top = rt_450;
            }
        }
    }
    alg_hold_top = rh_448;
    Value ret_94 = v_stmts;
    alg_root_top = rt_base;
    return ret_94;
    alg_hold_top = rh_448;
    Value ret_95 = alg_nil();
    alg_root_top = rt_base;
    return ret_95;
}

static Value m_parser_readdeclarationsections_1_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_body = alg_widen(args[0], "List");
    (void)v_body;
    alg_root(&v_body, 1);
    int32_t rh_462 = alg_hold_top;
    (void)(alg_hold(alg_invoke(v_this, "ReadDeclarationSections", (Value[]){v_body, alg_bool(false)}, 2)));
    alg_hold_top = rh_462;
    Value ret_96 = alg_nil();
    alg_root_top = rt_base;
    return ret_96;
}

static Value m_parser_readdeclarationsections_2_list_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_body = alg_widen(args[0], "List");
    (void)v_body;
    alg_root(&v_body, 1);
    Value v_allowvisibility = alg_widen(args[1], "Boolean");
    (void)v_allowvisibility;
    alg_root(&v_allowvisibility, 1);
    int32_t rh_463 = alg_hold_top;
    {
        int32_t rh_464 = alg_hold_top;
        while ((alg_hold_top = rh_464, alg_truthy(alg_bool(true)))) {
            alg_safe_point();
            {
                int32_t rh_465 = alg_hold_top;
                if (alg_truthy(v_allowvisibility)) {
                    {
                        int32_t rh_466 = alg_hold_top;
                        while ((alg_hold_top = rh_466, alg_truthy(alg_hold(alg_invoke(v_this, "MatchVisibility", NULL, 0))))) {
                            alg_safe_point();
                            {
                                int32_t rh_467 = alg_hold_top;
                            }
                        }
                    }
                }
                alg_hold_top = rh_465;
                if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsDeclarationSection", NULL, 0)))))) {
                    break;
                }
                alg_hold_top = rh_465;
                if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVvar}, 1)))) {
                    {
                        int32_t rt_468 = alg_root_top;
                        int32_t rh_469 = alg_hold_top;
                        Value v_section = alg_hold(alg_invoke(v_this, "DeclarationSection", (Value[]){alg_bool(false)}, 1));
                        (void)v_section;
                        alg_root(&v_section, 1);
                        alg_hold_top = rh_469;
                        {
                            int32_t rt_470 = alg_root_top;
                            Value loop_97 = alg_iterable(v_section);
                            (void)loop_97;
                            alg_root(&loop_97, 1);
                            for (int32_t at_97 = 0; alg_iterable_more(loop_97, at_97); at_97++) {
                                alg_safe_point();
                                int32_t rt_471 = alg_root_top;
                                Value v_declaration = alg_iterable_at(loop_97, at_97);
                                (void)v_declaration;
                                alg_root(&v_declaration, 1);
                                (void)(alg_hold(alg_invoke(v_body, "Add", (Value[]){v_declaration}, 1)));
                                alg_root_top = rt_471;
                            }
                            alg_root_top = rt_470;
                        }
                        alg_hold_top = rh_469;
                        alg_root_top = rt_468;
                    }
                } else {
                    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVconst}, 1)))) {
                        {
                            int32_t rt_472 = alg_root_top;
                            int32_t rh_473 = alg_hold_top;
                            Value v_section = alg_hold(alg_invoke(v_this, "DeclarationSection", (Value[]){alg_bool(true)}, 1));
                            (void)v_section;
                            alg_root(&v_section, 1);
                            alg_hold_top = rh_473;
                            {
                                int32_t rt_474 = alg_root_top;
                                Value loop_98 = alg_iterable(v_section);
                                (void)loop_98;
                                alg_root(&loop_98, 1);
                                for (int32_t at_98 = 0; alg_iterable_more(loop_98, at_98); at_98++) {
                                    alg_safe_point();
                                    int32_t rt_475 = alg_root_top;
                                    Value v_declaration = alg_iterable_at(loop_98, at_98);
                                    (void)v_declaration;
                                    alg_root(&v_declaration, 1);
                                    (void)(alg_hold(alg_invoke(v_body, "Add", (Value[]){v_declaration}, 1)));
                                    alg_root_top = rt_475;
                                }
                                alg_root_top = rt_474;
                            }
                            alg_hold_top = rh_473;
                            alg_root_top = rt_472;
                        }
                    } else {
                        {
                            int32_t rh_476 = alg_hold_top;
                            (void)(alg_hold(alg_invoke(v_this, "Advance", NULL, 0)));
                            alg_hold_top = rh_476;
                            {
                                int32_t rh_477 = alg_hold_top;
                                while ((alg_hold_top = rh_477, alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsNextSection", NULL, 0))))))) {
                                    alg_safe_point();
                                    (void)(alg_hold((q_0 = alg_hold(v_body), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_invoke(v_this, "EnumDeclaration", NULL, 0))}, 1))));
                                }
                            }
                            alg_hold_top = rh_476;
                        }
                    }
                }
                alg_hold_top = rh_465;
            }
        }
    }
    alg_hold_top = rh_463;
    Value ret_99 = alg_nil();
    alg_root_top = rt_base;
    return ret_99;
}

static Value m_parser_forinstatement_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_478 = alg_hold_top;
    Value v_iterable = alg_nil();
    (void)v_iterable;
    alg_root(&v_iterable, 1);
    alg_hold_top = rh_478;
    Value v_body = alg_nil();
    (void)v_body;
    alg_root(&v_body, 1);
    alg_hold_top = rh_478;
    (void)((v_iterable = alg_hold(alg_invoke(v_this, "Expression", NULL, 0))));
    alg_hold_top = rh_478;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVdo, alg_literal("Expect 'do' after 'for ... in' clause.")}, 2)));
    alg_hold_top = rh_478;
    Value v_named = alg_hold(alg_invoke(v_this, "TakeLabel", NULL, 0));
    (void)v_named;
    alg_root(&v_named, 1);
    alg_hold_top = rh_478;
    (void)(alg_set_property(v_this, "LoopDepth", alg_hold(alg_add(alg_property(v_this, "LoopDepth"), alg_int(1)))));
    alg_hold_top = rh_478;
    (void)((v_body = alg_hold(alg_invoke(v_this, "BodyStatement", NULL, 0))));
    alg_hold_top = rh_478;
    (void)(alg_set_property(v_this, "LoopDepth", alg_hold(alg_subtract(alg_property(v_this, "LoopDepth"), alg_int(1)))));
    alg_hold_top = rh_478;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "LoopLabels")), alg_invoke(q_0, "RemoveAt", (Value[]){alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "LoopLabels"), "Length")), alg_int(1)))}, 1))));
    alg_hold_top = rh_478;
    Value v_loop = alg_hold(alg_new(k_forinstmt, (Value[]){v_name, v_iterable, v_body}, 3));
    (void)v_loop;
    alg_root(&v_loop, 1);
    alg_hold_top = rh_478;
    (void)(alg_hold(alg_set_property(v_loop, "Label", v_named)));
    alg_hold_top = rh_478;
    Value ret_100 = v_loop;
    alg_root_top = rt_base;
    return ret_100;
    alg_hold_top = rh_478;
    Value ret_101 = alg_nil();
    alg_root_top = rt_base;
    return ret_101;
}

static Value m_parser_breakstatement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_479 = alg_hold_top;
    Value v_keyword = alg_nil();
    (void)v_keyword;
    alg_root(&v_keyword, 1);
    alg_hold_top = rh_479;
    (void)((v_keyword = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
    alg_hold_top = rh_479;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "LoopDepth"), alg_int(0))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){v_keyword, alg_literal("Must be inside a loop to use 'break'.")}, 2)));
    }
    alg_hold_top = rh_479;
    Value v_named = alg_hold(alg_invoke(v_this, "JumpLabel", (Value[]){v_keyword, alg_literal("break")}, 2));
    (void)v_named;
    alg_root(&v_named, 1);
    alg_hold_top = rh_479;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after 'break'.")}, 2)));
    alg_hold_top = rh_479;
    Value v_leaving = alg_hold(alg_new(k_breakstmt, (Value[]){v_keyword}, 1));
    (void)v_leaving;
    alg_root(&v_leaving, 1);
    alg_hold_top = rh_479;
    (void)(alg_hold(alg_set_property(v_leaving, "Label", v_named)));
    alg_hold_top = rh_479;
    Value ret_102 = v_leaving;
    alg_root_top = rt_base;
    return ret_102;
    alg_hold_top = rh_479;
    Value ret_103 = alg_nil();
    alg_root_top = rt_base;
    return ret_103;
}

static Value m_parser_labelstatement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_480 = alg_hold_top;
    Value v_name = alg_nil();
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_480;
    (void)((v_name = alg_hold(alg_invoke(v_this, "Advance", NULL, 0))));
    alg_hold_top = rh_480;
    (void)(alg_hold(alg_invoke(v_this, "Advance", NULL, 0)));
    alg_hold_top = rh_480;
    (void)(alg_set_property(v_this, "PendingLabel", alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme"))))));
    alg_hold_top = rh_480;
    Value v_inner = alg_hold(alg_invoke(v_this, "Statement", NULL, 0));
    (void)v_inner;
    alg_root(&v_inner, 1);
    alg_hold_top = rh_480;
    (void)(alg_set_property(v_this, "PendingLabel", alg_literal("")));
    alg_hold_top = rh_480;
    Value ret_104 = alg_hold(alg_new(k_labelstmt, (Value[]){v_name, v_inner}, 2));
    alg_root_top = rt_base;
    return ret_104;
    alg_hold_top = rh_480;
    Value ret_105 = alg_nil();
    alg_root_top = rt_base;
    return ret_105;
}

static Value m_parser_takelabel_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_481 = alg_hold_top;
    Value v_taken = alg_nil();
    (void)v_taken;
    alg_root(&v_taken, 1);
    alg_hold_top = rh_481;
    (void)((v_taken = alg_property(v_this, "PendingLabel")));
    alg_hold_top = rh_481;
    (void)(alg_set_property(v_this, "PendingLabel", alg_literal("")));
    alg_hold_top = rh_481;
    (void)(alg_hold(alg_invoke(alg_property(v_this, "LoopLabels"), "Add", (Value[]){v_taken}, 1)));
    alg_hold_top = rh_481;
    Value ret_106 = v_taken;
    alg_root_top = rt_base;
    return ret_106;
    alg_hold_top = rh_481;
    Value ret_107 = alg_nil();
    alg_root_top = rt_base;
    return ret_107;
}

static Value m_parser_enclosingloop_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thelabel = alg_widen(args[0], "String");
    (void)v_thelabel;
    alg_root(&v_thelabel, 1);
    int32_t rh_482 = alg_hold_top;
    {
        int32_t rt_483 = alg_root_top;
        Value loop_108 = alg_iterable(alg_property(v_this, "LoopLabels"));
        (void)loop_108;
        alg_root(&loop_108, 1);
        for (int32_t at_108 = 0; alg_iterable_more(loop_108, at_108); at_108++) {
            alg_safe_point();
            int32_t rt_484 = alg_root_top;
            Value v_looplabel = alg_iterable_at(loop_108, at_108);
            (void)v_looplabel;
            alg_root(&v_looplabel, 1);
            if (alg_truthy(alg_hold((q_0 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_str(v_looplabel))}, 1)), alg_equal(q_0, alg_hold(f_foldcase(NULL, (Value[]){v_thelabel}, 1))))))) {
                Value ret_109 = alg_bool(true);
                alg_root_top = rt_base;
                return ret_109;
            }
            alg_root_top = rt_484;
        }
        alg_root_top = rt_483;
    }
    alg_hold_top = rh_482;
    Value ret_110 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_110;
    alg_hold_top = rh_482;
    Value ret_111 = alg_nil();
    alg_root_top = rt_base;
    return ret_111;
}

static Value m_parser_jumplabel_2_token_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_keyword = alg_widen(args[0], "Token");
    (void)v_keyword;
    alg_root(&v_keyword, 1);
    Value v_verb = alg_widen(args[1], "String");
    (void)v_verb;
    alg_root(&v_verb, 1);
    int32_t rh_485 = alg_hold_top;
    Value v_named = alg_nil();
    (void)v_named;
    alg_root(&v_named, 1);
    alg_hold_top = rh_485;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVidentifier}, 1)))))) {
        Value ret_112 = alg_literal("");
        alg_root_top = rt_base;
        return ret_112;
    }
    alg_hold_top = rh_485;
    (void)((v_named = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Advance", NULL, 0)), "Lexeme"))))));
    alg_hold_top = rh_485;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "EnclosingLoop", (Value[]){v_named}, 1)))))) {
        alg_raise(alg_hold((q_0 = alg_hold(v_keyword), alg_invoke(v_this, "Error", (Value[]){q_0, alg_hold(alg_add(alg_hold(alg_add(alg_literal("No enclosing loop is labelled '"), v_named)), alg_literal("'.")))}, 2))));
    }
    alg_hold_top = rh_485;
    Value ret_113 = v_named;
    alg_root_top = rt_base;
    return ret_113;
    alg_hold_top = rh_485;
    Value ret_114 = alg_nil();
    alg_root_top = rt_base;
    return ret_114;
}

static Value m_parser_continuestatement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_486 = alg_hold_top;
    Value v_keyword = alg_nil();
    (void)v_keyword;
    alg_root(&v_keyword, 1);
    alg_hold_top = rh_486;
    (void)((v_keyword = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
    alg_hold_top = rh_486;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "LoopDepth"), alg_int(0))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){v_keyword, alg_literal("Must be inside a loop to use 'continue'.")}, 2)));
    }
    alg_hold_top = rh_486;
    Value v_named = alg_hold(alg_invoke(v_this, "JumpLabel", (Value[]){v_keyword, alg_literal("continue")}, 2));
    (void)v_named;
    alg_root(&v_named, 1);
    alg_hold_top = rh_486;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after 'continue'.")}, 2)));
    alg_hold_top = rh_486;
    Value v_beginning = alg_hold(alg_new(k_continuestmt, (Value[]){v_keyword}, 1));
    (void)v_beginning;
    alg_root(&v_beginning, 1);
    alg_hold_top = rh_486;
    (void)(alg_hold(alg_set_property(v_beginning, "Label", v_named)));
    alg_hold_top = rh_486;
    Value ret_115 = v_beginning;
    alg_root_top = rt_base;
    return ret_115;
    alg_hold_top = rh_486;
    Value ret_116 = alg_nil();
    alg_root_top = rt_base;
    return ret_116;
}

static Value m_parser_operatortoken_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_487 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[36] = alg_hold((or_slots[35] = alg_hold((or_slots[34] = alg_hold((or_slots[33] = alg_hold((or_slots[32] = alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVplus}, 1)), alg_truthy(or_slots[32]) ? or_slots[32] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVminus}, 1)))), alg_truthy(or_slots[33]) ? or_slots[33] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVstar}, 1)))), alg_truthy(or_slots[34]) ? or_slots[34] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVslash}, 1)))), alg_truthy(or_slots[35]) ? or_slots[35] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVdiv}, 1)))), alg_truthy(or_slots[36]) ? or_slots[36] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVmod}, 1)))))) {
        Value ret_117 = alg_hold(alg_invoke(v_this, "Advance", NULL, 0));
        alg_root_top = rt_base;
        return ret_117;
    }
    alg_hold_top = rh_487;
    if (alg_truthy(alg_hold((or_slots[41] = alg_hold((or_slots[40] = alg_hold((or_slots[39] = alg_hold((or_slots[38] = alg_hold((or_slots[37] = alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVampersand}, 1)), alg_truthy(or_slots[37]) ? or_slots[37] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVpipe}, 1)))), alg_truthy(or_slots[38]) ? or_slots[38] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVcaret}, 1)))), alg_truthy(or_slots[39]) ? or_slots[39] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVtilde}, 1)))), alg_truthy(or_slots[40]) ? or_slots[40] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVshiftVleft}, 1)))), alg_truthy(or_slots[41]) ? or_slots[41] : alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVshiftVright}, 1)))))) {
        Value ret_118 = alg_hold(alg_invoke(v_this, "Advance", NULL, 0));
        alg_root_top = rt_base;
        return ret_118;
    }
    alg_hold_top = rh_487;
    alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){alg_hold(alg_invoke(v_this, "Peek", NULL, 0)), alg_literal("An operator must be one of + - * / div mod & | ^ ~ << >>.")}, 2)));
    alg_hold_top = rh_487;
    Value ret_119 = alg_nil();
    alg_root_top = rt_base;
    return ret_119;
}

static Value m_parser_parseoperator_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_488 = alg_hold_top;
    Value v_name = alg_nil();
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_488;
    Value v_params = alg_nil();
    (void)v_params;
    alg_root(&v_params, 1);
    alg_hold_top = rh_488;
    Value v_body = alg_nil();
    (void)v_body;
    alg_root(&v_body, 1);
    alg_hold_top = rh_488;
    (void)((v_name = alg_hold(alg_invoke(v_this, "OperatorToken", NULL, 0))));
    alg_hold_top = rh_488;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVleftVparen, alg_literal("Expect '(' after operator.")}, 2)));
    alg_hold_top = rh_488;
    (void)((v_params = alg_hold(alg_list())));
    alg_hold_top = rh_488;
    Value v_paramtypes = alg_hold(alg_list());
    (void)v_paramtypes;
    alg_root(&v_paramtypes, 1);
    alg_hold_top = rh_488;
    Value v_paramgenerics = alg_hold(alg_list());
    (void)v_paramgenerics;
    alg_root(&v_paramgenerics, 1);
    alg_hold_top = rh_488;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVrightVparen}, 1)))))) {
        {
            int32_t rh_489 = alg_hold_top;
            (void)(alg_hold((q_0 = alg_hold(v_params), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect parameter name.")}, 2))}, 1))));
            alg_hold_top = rh_489;
            (void)(alg_hold((q_1 = alg_hold(v_paramtypes), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_invoke(v_this, "ParameterType", NULL, 0))}, 1))));
            alg_hold_top = rh_489;
            (void)(alg_hold(alg_invoke(v_paramgenerics, "Add", (Value[]){alg_property(v_this, "LastGeneric")}, 1)));
            alg_hold_top = rh_489;
        }
    }
    alg_hold_top = rh_488;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVrightVparen, alg_literal("Expect ')' after operator parameters.")}, 2)));
    alg_hold_top = rh_488;
    if (alg_truthy(alg_hold(alg_greater(alg_hold(alg_property(v_params, "Length")), alg_int(1))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){v_name, alg_literal("An operator takes one argument, or none for a unary one.")}, 2)));
    }
    alg_hold_top = rh_488;
    Value v_returntype = alg_literal("");
    (void)v_returntype;
    alg_root(&v_returntype, 1);
    alg_hold_top = rh_488;
    Value v_returngeneric = alg_literal("");
    (void)v_returngeneric;
    alg_root(&v_returngeneric, 1);
    alg_hold_top = rh_488;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcolon}, 1)))) {
        {
            int32_t rh_490 = alg_hold_top;
            (void)((v_returntype = alg_hold(alg_invoke(v_this, "WrittenType", (Value[]){alg_literal("Expect type name.")}, 1))));
            alg_hold_top = rh_490;
            if (alg_truthy(alg_hold((or_slots[42] = alg_hold(alg_invoke(v_this, "IsCollectionType", (Value[]){v_returntype}, 1)), !alg_truthy(or_slots[42]) ? or_slots[42] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVof}, 1)))))) {
                (void)((v_returngeneric = alg_hold(alg_invoke(v_this, "GenericType", NULL, 0))));
            }
            alg_hold_top = rh_490;
        }
    }
    alg_hold_top = rh_488;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after operator signature.")}, 2)));
    alg_hold_top = rh_488;
    (void)(alg_hold(alg_invoke(v_this, "RefuseSingles", (Value[]){v_name, v_paramtypes, v_returntype}, 3)));
    alg_hold_top = rh_488;
    (void)((v_body = alg_hold(alg_list())));
    alg_hold_top = rh_488;
    (void)(alg_hold(alg_invoke(v_this, "ReadDeclarationSections", (Value[]){v_body}, 1)));
    alg_hold_top = rh_488;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVbegin, alg_literal("Expect 'begin' before operator body.")}, 2)));
    alg_hold_top = rh_488;
    Value v_wasinprocedure = alg_property(v_this, "InProcedure");
    (void)v_wasinprocedure;
    alg_root(&v_wasinprocedure, 1);
    alg_hold_top = rh_488;
    (void)(alg_set_property(v_this, "InProcedure", alg_bool(false)));
    alg_hold_top = rh_488;
    (void)(alg_hold(alg_invoke(v_this, "EnterBody", NULL, 0)));
    alg_hold_top = rh_488;
    Value v_rest = alg_hold(alg_invoke(v_this, "Block", NULL, 0));
    (void)v_rest;
    alg_root(&v_rest, 1);
    alg_hold_top = rh_488;
    (void)(alg_hold(alg_invoke(v_this, "LeaveBody", NULL, 0)));
    alg_hold_top = rh_488;
    (void)(alg_set_property(v_this, "InProcedure", v_wasinprocedure));
    alg_hold_top = rh_488;
    {
        int32_t rt_491 = alg_root_top;
        Value loop_120 = alg_iterable(v_rest);
        (void)loop_120;
        alg_root(&loop_120, 1);
        for (int32_t at_120 = 0; alg_iterable_more(loop_120, at_120); at_120++) {
            alg_safe_point();
            int32_t rt_492 = alg_root_top;
            Value v_each = alg_iterable_at(loop_120, at_120);
            (void)v_each;
            alg_root(&v_each, 1);
            (void)(alg_hold(alg_invoke(v_body, "Add", (Value[]){v_each}, 1)));
            alg_root_top = rt_492;
        }
        alg_root_top = rt_491;
    }
    alg_hold_top = rh_488;
    Value v_theoperator = alg_hold(alg_new(k_functionstmt, (Value[]){v_name, v_params, v_body}, 3));
    (void)v_theoperator;
    alg_root(&v_theoperator, 1);
    alg_hold_top = rh_488;
    (void)(alg_hold(alg_set_property(v_theoperator, "ReturnType", v_returntype)));
    alg_hold_top = rh_488;
    (void)(alg_hold(alg_set_property(v_theoperator, "ReturnGeneric", v_returngeneric)));
    alg_hold_top = rh_488;
    (void)(alg_hold(alg_set_property(v_theoperator, "ParamTypes", v_paramtypes)));
    alg_hold_top = rh_488;
    (void)(alg_hold(alg_set_property(v_theoperator, "ParamGenerics", v_paramgenerics)));
    alg_hold_top = rh_488;
    Value ret_121 = v_theoperator;
    alg_root_top = rt_base;
    return ret_121;
    alg_hold_top = rh_488;
    Value ret_122 = alg_nil();
    alg_root_top = rt_base;
    return ret_122;
}

static Value m_parser_parseproperty_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_493 = alg_hold_top;
    Value v_name = alg_nil();
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_493;
    Value v_body = alg_nil();
    (void)v_body;
    alg_root(&v_body, 1);
    alg_hold_top = rh_493;
    (void)((v_name = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect property name.")}, 2))));
    alg_hold_top = rh_493;
    Value v_returntype = alg_literal("");
    (void)v_returntype;
    alg_root(&v_returntype, 1);
    alg_hold_top = rh_493;
    Value v_returngeneric = alg_literal("");
    (void)v_returngeneric;
    alg_root(&v_returngeneric, 1);
    alg_hold_top = rh_493;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcolon}, 1)))) {
        {
            int32_t rh_494 = alg_hold_top;
            (void)((v_returntype = alg_hold(alg_invoke(v_this, "WrittenType", (Value[]){alg_literal("Expect type name.")}, 1))));
            alg_hold_top = rh_494;
            if (alg_truthy(alg_hold((or_slots[43] = alg_hold(alg_invoke(v_this, "IsCollectionType", (Value[]){v_returntype}, 1)), !alg_truthy(or_slots[43]) ? or_slots[43] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVof}, 1)))))) {
                (void)((v_returngeneric = alg_hold(alg_invoke(v_this, "GenericType", NULL, 0))));
            }
            alg_hold_top = rh_494;
        }
    }
    alg_hold_top = rh_493;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after property signature.")}, 2)));
    alg_hold_top = rh_493;
    (void)((v_body = alg_hold(alg_list())));
    alg_hold_top = rh_493;
    (void)(alg_hold(alg_invoke(v_this, "ReadDeclarationSections", (Value[]){v_body}, 1)));
    alg_hold_top = rh_493;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVbegin, alg_literal("Expect 'begin' before property body.")}, 2)));
    alg_hold_top = rh_493;
    Value v_wasinprocedure = alg_property(v_this, "InProcedure");
    (void)v_wasinprocedure;
    alg_root(&v_wasinprocedure, 1);
    alg_hold_top = rh_493;
    (void)(alg_set_property(v_this, "InProcedure", alg_bool(false)));
    alg_hold_top = rh_493;
    (void)(alg_hold(alg_invoke(v_this, "EnterBody", NULL, 0)));
    alg_hold_top = rh_493;
    Value v_rest = alg_hold(alg_invoke(v_this, "Block", NULL, 0));
    (void)v_rest;
    alg_root(&v_rest, 1);
    alg_hold_top = rh_493;
    (void)(alg_hold(alg_invoke(v_this, "LeaveBody", NULL, 0)));
    alg_hold_top = rh_493;
    (void)(alg_set_property(v_this, "InProcedure", v_wasinprocedure));
    alg_hold_top = rh_493;
    {
        int32_t rt_495 = alg_root_top;
        Value loop_123 = alg_iterable(v_rest);
        (void)loop_123;
        alg_root(&loop_123, 1);
        for (int32_t at_123 = 0; alg_iterable_more(loop_123, at_123); at_123++) {
            alg_safe_point();
            int32_t rt_496 = alg_root_top;
            Value v_each = alg_iterable_at(loop_123, at_123);
            (void)v_each;
            alg_root(&v_each, 1);
            (void)(alg_hold(alg_invoke(v_body, "Add", (Value[]){v_each}, 1)));
            alg_root_top = rt_496;
        }
        alg_root_top = rt_495;
    }
    alg_hold_top = rh_493;
    Value v_theproperty = alg_hold((q_0 = alg_hold(v_name), q_1 = alg_hold(alg_list()), alg_new(k_functionstmt, (Value[]){q_0, q_1, v_body}, 3)));
    (void)v_theproperty;
    alg_root(&v_theproperty, 1);
    alg_hold_top = rh_493;
    (void)(alg_hold(alg_set_property(v_theproperty, "ReturnType", v_returntype)));
    alg_hold_top = rh_493;
    (void)(alg_hold(alg_set_property(v_theproperty, "ReturnGeneric", v_returngeneric)));
    alg_hold_top = rh_493;
    (void)(alg_hold(alg_set_property(v_theproperty, "IsProperty", alg_bool(true))));
    alg_hold_top = rh_493;
    Value ret_124 = v_theproperty;
    alg_root_top = rt_base;
    return ret_124;
    alg_hold_top = rh_493;
    Value ret_125 = alg_nil();
    alg_root_top = rt_base;
    return ret_125;
}

static Value m_parser_gotostatement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_497 = alg_hold_top;
    Value v_keyword = alg_nil();
    (void)v_keyword;
    alg_root(&v_keyword, 1);
    alg_hold_top = rh_497;
    (void)((v_keyword = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
    alg_hold_top = rh_497;
    Value v_named = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect a label after 'goto'.")}, 2)), "Lexeme"))));
    (void)v_named;
    alg_root(&v_named, 1);
    alg_hold_top = rh_497;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after 'goto'.")}, 2)));
    alg_hold_top = rh_497;
    Value ret_126 = alg_hold(alg_new(k_gotostmt, (Value[]){v_keyword, v_named}, 2));
    alg_root_top = rt_base;
    return ret_126;
    alg_hold_top = rh_497;
    Value ret_127 = alg_nil();
    alg_root_top = rt_base;
    return ret_127;
}

static Value m_parser_raisestatement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_498 = alg_hold_top;
    Value v_keyword = alg_nil();
    (void)v_keyword;
    alg_root(&v_keyword, 1);
    alg_hold_top = rh_498;
    Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_498;
    (void)((v_keyword = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
    alg_hold_top = rh_498;
    (void)((v_value = alg_hold(alg_invoke(v_this, "Expression", NULL, 0))));
    alg_hold_top = rh_498;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after raised value.")}, 2)));
    alg_hold_top = rh_498;
    Value ret_128 = alg_hold(alg_new(k_raisestmt, (Value[]){v_keyword, v_value}, 2));
    alg_root_top = rt_base;
    return ret_128;
    alg_hold_top = rh_498;
    Value ret_129 = alg_nil();
    alg_root_top = rt_base;
    return ret_129;
}

static Value m_parser_trystatement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10, q_11, q_12, q_13, q_14;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_499 = alg_hold_top;
    Value v_statements = alg_nil();
    (void)v_statements;
    alg_root(&v_statements, 1);
    alg_hold_top = rh_499;
    Value v_handlers = alg_nil();
    (void)v_handlers;
    alg_root(&v_handlers, 1);
    alg_hold_top = rh_499;
    Value v_hashandlers = alg_nil();
    (void)v_hashandlers;
    alg_root(&v_hashandlers, 1);
    alg_hold_top = rh_499;
    Value v_variable = alg_nil();
    (void)v_variable;
    alg_root(&v_variable, 1);
    alg_hold_top = rh_499;
    Value v_thetype = alg_nil();
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    alg_hold_top = rh_499;
    Value v_key = alg_nil();
    (void)v_key;
    alg_root(&v_key, 1);
    alg_hold_top = rh_499;
    Value v_trailing = alg_nil();
    (void)v_trailing;
    alg_root(&v_trailing, 1);
    alg_hold_top = rh_499;
    Value v_exceptstmts = alg_nil();
    (void)v_exceptstmts;
    alg_root(&v_exceptstmts, 1);
    alg_hold_top = rh_499;
    Value v_ending = alg_nil();
    (void)v_ending;
    alg_root(&v_ending, 1);
    alg_hold_top = rh_499;
    (void)((v_statements = alg_hold(alg_list())));
    alg_hold_top = rh_499;
    {
        int32_t rh_500 = alg_hold_top;
        while ((alg_hold_top = rh_500, alg_truthy(alg_hold((or_slots[45] = alg_hold((or_slots[44] = alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVexcept}, 1)))), !alg_truthy(or_slots[44]) ? or_slots[44] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVfinally}, 1)))))), !alg_truthy(or_slots[45]) ? or_slots[45] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsAtEnd", NULL, 0))))))))) {
            alg_safe_point();
            (void)(alg_hold((q_0 = alg_hold(v_statements), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Statement", NULL, 0))}, 1))));
        }
    }
    alg_hold_top = rh_499;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVexcept}, 1)))))) {
        {
            int32_t rh_501 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVfinally, alg_literal("Expect 'except' or 'finally' after try block.")}, 2)));
            alg_hold_top = rh_501;
            (void)((v_ending = alg_hold(alg_list())));
            alg_hold_top = rh_501;
            {
                int32_t rh_502 = alg_hold_top;
                while ((alg_hold_top = rh_502, alg_truthy(alg_hold((or_slots[46] = alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVend}, 1)))), !alg_truthy(or_slots[46]) ? or_slots[46] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsAtEnd", NULL, 0))))))))) {
                    alg_safe_point();
                    (void)(alg_hold((q_1 = alg_hold(v_ending), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Statement", NULL, 0))}, 1))));
                }
            }
            alg_hold_top = rh_501;
            (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVend, alg_literal("Expect 'end' after finally block.")}, 2)));
            alg_hold_top = rh_501;
            Value ret_130 = alg_hold((q_2 = alg_hold(alg_new(k_blockstmt, (Value[]){v_statements}, 1)), q_3 = alg_hold(alg_map()), alg_new(k_trystmt, (Value[]){q_2, q_3, alg_hold(alg_new(k_blockstmt, (Value[]){v_ending}, 1))}, 3)));
            alg_root_top = rt_base;
            return ret_130;
            alg_hold_top = rh_501;
        }
    }
    alg_hold_top = rh_499;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVexcept, alg_literal("Expect 'except' after try block.")}, 2)));
    alg_hold_top = rh_499;
    (void)((v_handlers = alg_hold(alg_map())));
    alg_hold_top = rh_499;
    (void)((v_hashandlers = alg_bool(false)));
    alg_hold_top = rh_499;
    {
        int32_t rh_503 = alg_hold_top;
        while ((alg_hold_top = rh_503, alg_truthy(alg_hold(alg_invoke(v_this, "CheckWord", (Value[]){alg_literal("on")}, 1))))) {
            alg_safe_point();
            {
                int32_t rh_504 = alg_hold_top;
                (void)((v_hashandlers = alg_bool(true)));
                alg_hold_top = rh_504;
                (void)(alg_hold(alg_invoke(v_this, "Advance", NULL, 0)));
                alg_hold_top = rh_504;
                (void)((v_variable = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expected variable name.")}, 2))));
                alg_hold_top = rh_504;
                (void)((v_thetype = alg_widen(alg_nil(), "Token")));
                alg_hold_top = rh_504;
                if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcolon}, 1)))) {
                    (void)((v_thetype = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expected type.")}, 2))));
                }
                alg_hold_top = rh_504;
                (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVdo, alg_literal("Expected 'do'.")}, 2)));
                alg_hold_top = rh_504;
                (void)((v_key = alg_literal("default")));
                alg_hold_top = rh_504;
                if (alg_truthy(alg_hold(alg_not_equal(v_thetype, alg_nil())))) {
                    (void)((v_key = alg_hold(alg_str(alg_hold(alg_property(v_thetype, "Lexeme"))))));
                }
                alg_hold_top = rh_504;
                if (alg_truthy(alg_hold(alg_invoke(v_handlers, "Contains", (Value[]){v_key}, 1)))) {
                    {
                        int32_t rh_505 = alg_hold_top;
                        if (alg_truthy(alg_hold(alg_equal(v_thetype, alg_nil())))) {
                            alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){v_variable, alg_literal("A handler for any exception is already given.")}, 2)));
                        }
                        alg_hold_top = rh_505;
                        alg_raise(alg_hold((q_4 = alg_hold(v_thetype), alg_invoke(v_this, "Error", (Value[]){q_4, alg_hold(alg_add(alg_hold(alg_add(alg_literal("Duplicate handler for '"), v_key)), alg_literal("'.")))}, 2))));
                        alg_hold_top = rh_505;
                    }
                }
                alg_hold_top = rh_504;
                (void)(alg_hold((q_7 = alg_hold(v_handlers), q_8 = alg_hold(v_key), alg_invoke(q_7, "Put", (Value[]){q_8, alg_hold((q_5 = alg_hold(alg_str(alg_hold(alg_property(v_variable, "Lexeme")))), q_6 = alg_hold(v_variable), alg_new(k_excepthandler, (Value[]){q_5, q_6, alg_hold(alg_invoke(v_this, "Statement", NULL, 0))}, 3)))}, 2))));
                alg_hold_top = rh_504;
            }
        }
    }
    alg_hold_top = rh_499;
    (void)((v_trailing = alg_hold(alg_invoke(v_this, "Peek", NULL, 0))));
    alg_hold_top = rh_499;
    (void)((v_exceptstmts = alg_hold(alg_list())));
    alg_hold_top = rh_499;
    {
        int32_t rh_506 = alg_hold_top;
        while ((alg_hold_top = rh_506, alg_truthy(alg_hold((or_slots[48] = alg_hold((or_slots[47] = alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVend}, 1)))), !alg_truthy(or_slots[47]) ? or_slots[47] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVfinally}, 1)))))), !alg_truthy(or_slots[48]) ? or_slots[48] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsAtEnd", NULL, 0))))))))) {
            alg_safe_point();
            (void)(alg_hold((q_9 = alg_hold(v_exceptstmts), alg_invoke(q_9, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Statement", NULL, 0))}, 1))));
        }
    }
    alg_hold_top = rh_499;
    if (alg_truthy(alg_hold((or_slots[49] = alg_hold(alg_not(v_hashandlers)), alg_truthy(or_slots[49]) ? or_slots[49] : alg_hold(alg_not(alg_hold(alg_property(v_exceptstmts, "IsEmpty")))))))) {
        {
            int32_t rh_507 = alg_hold_top;
            if (alg_truthy(alg_hold((or_slots[50] = alg_hold(alg_not(alg_hold(alg_property(v_exceptstmts, "IsEmpty")))), !alg_truthy(or_slots[50]) ? or_slots[50] : alg_hold(alg_invoke(v_handlers, "Contains", (Value[]){alg_literal("default")}, 1)))))) {
                alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){v_trailing, alg_literal("A handler for any exception is already given by an untyped 'on'.")}, 2)));
            }
            alg_hold_top = rh_507;
            (void)(alg_hold((q_10 = alg_hold(v_handlers), alg_invoke(q_10, "Put", (Value[]){alg_literal("default"), alg_hold(alg_new(k_excepthandler, (Value[]){alg_literal("Any"), alg_nil(), alg_hold(alg_new(k_blockstmt, (Value[]){v_exceptstmts}, 1))}, 3))}, 2))));
            alg_hold_top = rh_507;
        }
    }
    alg_hold_top = rh_499;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVfinally}, 1)))) {
        {
            int32_t rh_508 = alg_hold_top;
            (void)((v_ending = alg_hold(alg_list())));
            alg_hold_top = rh_508;
            {
                int32_t rh_509 = alg_hold_top;
                while ((alg_hold_top = rh_509, alg_truthy(alg_hold((or_slots[51] = alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVend}, 1)))), !alg_truthy(or_slots[51]) ? or_slots[51] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsAtEnd", NULL, 0))))))))) {
                    alg_safe_point();
                    (void)(alg_hold((q_11 = alg_hold(v_ending), alg_invoke(q_11, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Statement", NULL, 0))}, 1))));
                }
            }
            alg_hold_top = rh_508;
            (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVend, alg_literal("Expect 'end' after finally block.")}, 2)));
            alg_hold_top = rh_508;
            Value ret_131 = alg_hold((q_12 = alg_hold(alg_new(k_blockstmt, (Value[]){v_statements}, 1)), q_13 = alg_hold(v_handlers), alg_new(k_trystmt, (Value[]){q_12, q_13, alg_hold(alg_new(k_blockstmt, (Value[]){v_ending}, 1))}, 3)));
            alg_root_top = rt_base;
            return ret_131;
            alg_hold_top = rh_508;
        }
    }
    alg_hold_top = rh_499;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVend, alg_literal("Expect 'end' after except block.")}, 2)));
    alg_hold_top = rh_499;
    Value ret_132 = alg_hold((q_14 = alg_hold(alg_new(k_blockstmt, (Value[]){v_statements}, 1)), alg_new(k_trystmt, (Value[]){q_14, v_handlers}, 2)));
    alg_root_top = rt_base;
    return ret_132;
    alg_hold_top = rh_499;
    Value ret_133 = alg_nil();
    alg_root_top = rt_base;
    return ret_133;
}

static Value m_parser_vardeclaration_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_510 = alg_hold_top;
    Value ret_134 = alg_hold(alg_invoke(v_this, "VarDeclaration", (Value[]){alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect variable name.")}, 2))}, 1));
    alg_root_top = rt_base;
    return ret_134;
    alg_hold_top = rh_510;
    Value ret_135 = alg_nil();
    alg_root_top = rt_base;
    return ret_135;
}

static Value m_parser_vardeclaration_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_511 = alg_hold_top;
    Value v_initializer = alg_nil();
    (void)v_initializer;
    alg_root(&v_initializer, 1);
    alg_hold_top = rh_511;
    Value v_typename = alg_literal("");
    (void)v_typename;
    alg_root(&v_typename, 1);
    alg_hold_top = rh_511;
    Value v_generic = alg_literal("");
    (void)v_generic;
    alg_root(&v_generic, 1);
    alg_hold_top = rh_511;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcolon}, 1)))) {
        {
            int32_t rh_512 = alg_hold_top;
            (void)((v_typename = alg_hold(alg_invoke(v_this, "WrittenType", (Value[]){alg_literal("Expect type name.")}, 1))));
            alg_hold_top = rh_512;
            if (alg_truthy(alg_hold((or_slots[52] = alg_hold(alg_invoke(v_this, "IsCollectionType", (Value[]){v_typename}, 1)), !alg_truthy(or_slots[52]) ? or_slots[52] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVof}, 1)))))) {
                (void)((v_generic = alg_hold(alg_invoke(v_this, "GenericType", NULL, 0))));
            }
            alg_hold_top = rh_512;
        }
    }
    alg_hold_top = rh_511;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVassign}, 1)))) {
        {
            int32_t rh_513 = alg_hold_top;
            (void)((v_initializer = alg_hold(alg_invoke(v_this, "Expression", NULL, 0))));
            alg_hold_top = rh_513;
        }
    }
    alg_hold_top = rh_511;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after variable declaration.")}, 2)));
    alg_hold_top = rh_511;
    Value v_thevar = alg_hold(alg_new(k_varstmt, (Value[]){v_name, v_initializer}, 2));
    (void)v_thevar;
    alg_root(&v_thevar, 1);
    alg_hold_top = rh_511;
    (void)(alg_hold(alg_set_property(v_thevar, "TypeName", v_typename)));
    alg_hold_top = rh_511;
    (void)(alg_hold(alg_set_property(v_thevar, "Generic", v_generic)));
    alg_hold_top = rh_511;
    Value ret_136 = v_thevar;
    alg_root_top = rt_base;
    return ret_136;
    alg_hold_top = rh_511;
    Value ret_137 = alg_nil();
    alg_root_top = rt_base;
    return ret_137;
}

static Value m_parser_expressionstatement_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_514 = alg_hold_top;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_514;
    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "Expression", NULL, 0))));
    alg_hold_top = rh_514;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after expression.")}, 2)));
    alg_hold_top = rh_514;
    Value ret_138 = alg_hold(alg_new(k_expressionstmt, (Value[]){v_theexpr}, 1));
    alg_root_top = rt_base;
    return ret_138;
    alg_hold_top = rh_514;
    Value ret_139 = alg_nil();
    alg_root_top = rt_base;
    return ret_139;
}

static Value m_parser_iscarrierdeclaration_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_515 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "CheckWord", (Value[]){alg_literal("carrier")}, 1)))))) {
        Value ret_140 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_140;
    }
    alg_hold_top = rh_515;
    Value ret_141 = alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "PeekNext", NULL, 0)), "TypeOfToken")), alg_equal(q_0, e_tokentype_tokenVvar)));
    alg_root_top = rt_base;
    return ret_141;
    alg_hold_top = rh_515;
    Value ret_142 = alg_nil();
    alg_root_top = rt_base;
    return ret_142;
}

static Value m_parser_carrierdeclaration_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_516 = alg_hold_top;
    Value v_word = alg_nil();
    (void)v_word;
    alg_root(&v_word, 1);
    alg_hold_top = rh_516;
    Value v_declared = alg_nil();
    (void)v_declared;
    alg_root(&v_declared, 1);
    alg_hold_top = rh_516;
    (void)((v_word = alg_hold(alg_invoke(v_this, "Advance", NULL, 0))));
    alg_hold_top = rh_516;
    if (alg_truthy(alg_hold(alg_greater(alg_property(v_this, "SubprogramDepth"), alg_int(0))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){v_word, alg_literal("'carrier' applies only to a top-level variable.")}, 2)));
    }
    alg_hold_top = rh_516;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVvar, alg_literal("Expect 'var' after 'carrier'.")}, 2)));
    alg_hold_top = rh_516;
    (void)((v_declared = alg_hold(alg_invoke(v_this, "VarDeclaration", NULL, 0))));
    alg_hold_top = rh_516;
    if (alg_truthy(alg_is_class(v_declared, k_varstmt))) {
        (void)(alg_hold(alg_set_property((alg_cast_class(v_declared, k_varstmt, "VarStmt")), "PerCarrier", alg_bool(true))));
    }
    alg_hold_top = rh_516;
    if (alg_truthy(alg_is_class(v_declared, k_vargroupstmt))) {
        (void)(alg_hold(alg_set_property((alg_cast_class(v_declared, k_vargroupstmt, "VarGroupStmt")), "PerCarrier", alg_bool(true))));
    }
    alg_hold_top = rh_516;
    Value ret_143 = v_declared;
    alg_root_top = rt_base;
    return ret_143;
    alg_hold_top = rh_516;
    Value ret_144 = alg_nil();
    alg_root_top = rt_base;
    return ret_144;
}

static Value m_parser_isextensiondeclaration_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_517 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "CheckWord", (Value[]){alg_literal("extension")}, 1)))))) {
        Value ret_145 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_145;
    }
    alg_hold_top = rh_517;
    Value ret_146 = alg_hold((or_slots[53] = alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "PeekNext", NULL, 0)), "TypeOfToken")), alg_equal(q_0, e_tokentype_tokenVfunction))), alg_truthy(or_slots[53]) ? or_slots[53] : alg_hold((q_1 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "PeekNext", NULL, 0)), "TypeOfToken")), alg_equal(q_1, e_tokentype_tokenVprocedure)))));
    alg_root_top = rt_base;
    return ret_146;
    alg_hold_top = rh_517;
    Value ret_147 = alg_nil();
    alg_root_top = rt_base;
    return ret_147;
}

static Value m_parser_extensiondeclaration_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_518 = alg_hold_top;
    Value v_word = alg_nil();
    (void)v_word;
    alg_root(&v_word, 1);
    alg_hold_top = rh_518;
    (void)((v_word = alg_hold(alg_invoke(v_this, "Advance", NULL, 0))));
    alg_hold_top = rh_518;
    if (alg_truthy(alg_hold(alg_greater(alg_property(v_this, "SubprogramDepth"), alg_int(0))))) {
        alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){v_word, alg_literal("'extension' applies only to a top-level subprogram.")}, 2)));
    }
    alg_hold_top = rh_518;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVprocedure}, 1)))) {
        Value ret_148 = alg_hold(alg_invoke(v_this, "ParseFunction", (Value[]){alg_literal("procedure"), alg_bool(true)}, 2));
        alg_root_top = rt_base;
        return ret_148;
    }
    alg_hold_top = rh_518;
    (void)(alg_hold(alg_invoke(v_this, "Advance", NULL, 0)));
    alg_hold_top = rh_518;
    Value ret_149 = alg_hold(alg_invoke(v_this, "ParseFunction", (Value[]){alg_literal("function"), alg_bool(true)}, 2));
    alg_root_top = rt_base;
    return ret_149;
    alg_hold_top = rh_518;
    Value ret_150 = alg_nil();
    alg_root_top = rt_base;
    return ret_150;
}

static Value m_parser_parsefunction_2_string_boolean(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8, q_9, q_10;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_kind = alg_widen(args[0], "String");
    (void)v_kind;
    alg_root(&v_kind, 1);
    Value v_isextension = alg_widen(args[1], "Boolean");
    (void)v_isextension;
    alg_root(&v_isextension, 1);
    int32_t rh_519 = alg_hold_top;
    Value v_name = alg_nil();
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_519;
    Value v_params = alg_nil();
    (void)v_params;
    alg_root(&v_params, 1);
    alg_hold_top = rh_519;
    Value v_body = alg_nil();
    (void)v_body;
    alg_root(&v_body, 1);
    alg_hold_top = rh_519;
    (void)((v_name = alg_hold((q_0 = alg_hold(e_tokentype_tokenVidentifier), alg_invoke(v_this, "Consume", (Value[]){q_0, alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expect "), v_kind)), alg_literal(" name.")))}, 2)))));
    alg_hold_top = rh_519;
    (void)(alg_hold((q_1 = alg_hold(e_tokentype_tokenVleftVparen), alg_invoke(v_this, "Consume", (Value[]){q_1, alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expect '(' after "), v_kind)), alg_literal(" name.")))}, 2))));
    alg_hold_top = rh_519;
    (void)((v_params = alg_hold(alg_list())));
    alg_hold_top = rh_519;
    Value v_paramtypes = alg_hold(alg_list());
    (void)v_paramtypes;
    alg_root(&v_paramtypes, 1);
    alg_hold_top = rh_519;
    Value v_paramgenerics = alg_hold(alg_list());
    (void)v_paramgenerics;
    alg_root(&v_paramgenerics, 1);
    alg_hold_top = rh_519;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVrightVparen}, 1)))))) {
        {
            int32_t rh_520 = alg_hold_top;
            (void)(alg_hold((q_2 = alg_hold(v_params), alg_invoke(q_2, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect parameter name.")}, 2))}, 1))));
            alg_hold_top = rh_520;
            (void)(alg_hold((q_3 = alg_hold(v_paramtypes), alg_invoke(q_3, "Add", (Value[]){alg_hold(alg_invoke(v_this, "ParameterType", NULL, 0))}, 1))));
            alg_hold_top = rh_520;
            (void)(alg_hold(alg_invoke(v_paramgenerics, "Add", (Value[]){alg_property(v_this, "LastGeneric")}, 1)));
            alg_hold_top = rh_520;
            {
                int32_t rh_521 = alg_hold_top;
                while ((alg_hold_top = rh_521, alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcomma}, 1))))) {
                    alg_safe_point();
                    {
                        int32_t rh_522 = alg_hold_top;
                        if (alg_truthy(alg_hold(alg_greater_equal(alg_hold(alg_property(v_params, "Length")), alg_int(255))))) {
                            {
                                int32_t rh_523 = alg_hold_top;
                                alg_raise(alg_literal("Can't have more than 255 parameters."));
                                alg_hold_top = rh_523;
                            }
                        }
                        alg_hold_top = rh_522;
                        (void)(alg_hold((q_4 = alg_hold(v_params), alg_invoke(q_4, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect parameter name.")}, 2))}, 1))));
                        alg_hold_top = rh_522;
                        (void)(alg_hold((q_5 = alg_hold(v_paramtypes), alg_invoke(q_5, "Add", (Value[]){alg_hold(alg_invoke(v_this, "ParameterType", NULL, 0))}, 1))));
                        alg_hold_top = rh_522;
                        (void)(alg_hold(alg_invoke(v_paramgenerics, "Add", (Value[]){alg_property(v_this, "LastGeneric")}, 1)));
                        alg_hold_top = rh_522;
                    }
                }
            }
            alg_hold_top = rh_520;
        }
    }
    alg_hold_top = rh_519;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVrightVparen, alg_literal("Expect ')' after parameters.")}, 2)));
    alg_hold_top = rh_519;
    if (alg_truthy(v_isextension)) {
        {
            int32_t rh_524 = alg_hold_top;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_params, "Length")), alg_int(0))))) {
                alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){v_name, alg_literal("An extension must declare a receiver.")}, 2)));
            }
            alg_hold_top = rh_524;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_str(alg_hold(alg_subscript_get(v_paramtypes, alg_int(0))))), alg_literal(""))))) {
                alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){alg_hold(alg_subscript_get(v_params, alg_int(0))), alg_literal("An extension's receiver must have a written type.")}, 2)));
            }
            alg_hold_top = rh_524;
        }
    }
    alg_hold_top = rh_519;
    Value v_returntype = alg_literal("");
    (void)v_returntype;
    alg_root(&v_returntype, 1);
    alg_hold_top = rh_519;
    Value v_returngeneric = alg_literal("");
    (void)v_returngeneric;
    alg_root(&v_returngeneric, 1);
    alg_hold_top = rh_519;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcolon}, 1)))) {
        (void)((v_returntype = alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect return type.")}, 2)), "Lexeme"))}, 1))));
    }
    alg_hold_top = rh_519;
    if (alg_truthy(alg_hold((or_slots[54] = alg_hold(alg_invoke(v_this, "IsCollectionType", (Value[]){v_returntype}, 1)), !alg_truthy(or_slots[54]) ? or_slots[54] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVof}, 1)))))) {
        (void)((v_returngeneric = alg_hold(alg_invoke(v_this, "GenericType", NULL, 0))));
    }
    alg_hold_top = rh_519;
    (void)(alg_hold((q_6 = alg_hold(e_tokentype_tokenVsemicolon), alg_invoke(v_this, "Consume", (Value[]){q_6, alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expect ';' after "), v_kind)), alg_literal(" signature.")))}, 2))));
    alg_hold_top = rh_519;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVexternal}, 1)))) {
        {
            int32_t rt_525 = alg_root_top;
            int32_t rh_526 = alg_hold_top;
            Value v_symbol = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVstring, alg_literal("Expect a symbol name after 'external'.")}, 2));
            (void)v_symbol;
            alg_root(&v_symbol, 1);
            alg_hold_top = rh_526;
            Value v_inlibrary = alg_literal("");
            (void)v_inlibrary;
            alg_root(&v_inlibrary, 1);
            alg_hold_top = rh_526;
            if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVin}, 1)))) {
                (void)((v_inlibrary = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVstring, alg_literal("Expect a library name after 'in'.")}, 2)), "Literal"))))));
            }
            alg_hold_top = rh_526;
            (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after an external declaration.")}, 2)));
            alg_hold_top = rh_526;
            Value v_foreign = alg_hold((q_7 = alg_hold(v_name), q_8 = alg_hold(v_params), alg_new(k_functionstmt, (Value[]){q_7, q_8, alg_hold(alg_list())}, 3)));
            (void)v_foreign;
            alg_root(&v_foreign, 1);
            alg_hold_top = rh_526;
            (void)(alg_hold(alg_set_property(v_foreign, "ReturnType", v_returntype)));
            alg_hold_top = rh_526;
            (void)(alg_hold(alg_set_property(v_foreign, "ReturnGeneric", v_returngeneric)));
            alg_hold_top = rh_526;
            (void)(alg_hold(alg_set_property(v_foreign, "ParamTypes", v_paramtypes)));
            alg_hold_top = rh_526;
            (void)(alg_hold(alg_set_property(v_foreign, "ParamGenerics", v_paramgenerics)));
            alg_hold_top = rh_526;
            (void)(alg_hold((q_9 = alg_hold(v_foreign), alg_set_property(q_9, "Symbol", alg_hold(alg_str(alg_hold(alg_property(v_symbol, "Literal"))))))));
            alg_hold_top = rh_526;
            (void)(alg_hold(alg_set_property(v_foreign, "Library", v_inlibrary)));
            alg_hold_top = rh_526;
            (void)(alg_hold(alg_set_property(v_foreign, "IsExtension", v_isextension)));
            alg_hold_top = rh_526;
            Value ret_151 = v_foreign;
            alg_root_top = rt_base;
            return ret_151;
            alg_hold_top = rh_526;
            alg_root_top = rt_525;
        }
    }
    alg_hold_top = rh_519;
    (void)(alg_hold(alg_invoke(v_this, "RefuseSingles", (Value[]){v_name, v_paramtypes, v_returntype}, 3)));
    alg_hold_top = rh_519;
    (void)((v_body = alg_hold(alg_list())));
    alg_hold_top = rh_519;
    (void)(alg_hold(alg_invoke(v_this, "ReadDeclarationSections", (Value[]){v_body}, 1)));
    alg_hold_top = rh_519;
    (void)(alg_hold((q_10 = alg_hold(e_tokentype_tokenVbegin), alg_invoke(v_this, "Consume", (Value[]){q_10, alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expect 'begin' before "), v_kind)), alg_literal(" body.")))}, 2))));
    alg_hold_top = rh_519;
    Value v_wasinprocedure = alg_property(v_this, "InProcedure");
    (void)v_wasinprocedure;
    alg_root(&v_wasinprocedure, 1);
    alg_hold_top = rh_519;
    (void)(alg_set_property(v_this, "InProcedure", alg_hold(alg_equal(v_kind, alg_literal("procedure")))));
    alg_hold_top = rh_519;
    (void)(alg_hold(alg_invoke(v_this, "EnterBody", NULL, 0)));
    alg_hold_top = rh_519;
    Value v_rest = alg_hold(alg_invoke(v_this, "Block", NULL, 0));
    (void)v_rest;
    alg_root(&v_rest, 1);
    alg_hold_top = rh_519;
    (void)(alg_hold(alg_invoke(v_this, "LeaveBody", NULL, 0)));
    alg_hold_top = rh_519;
    (void)(alg_set_property(v_this, "InProcedure", v_wasinprocedure));
    alg_hold_top = rh_519;
    {
        int32_t rt_527 = alg_root_top;
        Value loop_152 = alg_iterable(v_rest);
        (void)loop_152;
        alg_root(&loop_152, 1);
        for (int32_t at_152 = 0; alg_iterable_more(loop_152, at_152); at_152++) {
            alg_safe_point();
            int32_t rt_528 = alg_root_top;
            Value v_each = alg_iterable_at(loop_152, at_152);
            (void)v_each;
            alg_root(&v_each, 1);
            (void)(alg_hold(alg_invoke(v_body, "Add", (Value[]){v_each}, 1)));
            alg_root_top = rt_528;
        }
        alg_root_top = rt_527;
    }
    alg_hold_top = rh_519;
    Value v_thefunction = alg_hold(alg_new(k_functionstmt, (Value[]){v_name, v_params, v_body}, 3));
    (void)v_thefunction;
    alg_root(&v_thefunction, 1);
    alg_hold_top = rh_519;
    (void)(alg_hold(alg_set_property(v_thefunction, "ReturnType", v_returntype)));
    alg_hold_top = rh_519;
    (void)(alg_hold(alg_set_property(v_thefunction, "ReturnGeneric", v_returngeneric)));
    alg_hold_top = rh_519;
    (void)(alg_hold(alg_set_property(v_thefunction, "ParamTypes", v_paramtypes)));
    alg_hold_top = rh_519;
    (void)(alg_hold(alg_set_property(v_thefunction, "ParamGenerics", v_paramgenerics)));
    alg_hold_top = rh_519;
    (void)(alg_hold(alg_set_property(v_thefunction, "IsExtension", v_isextension)));
    alg_hold_top = rh_519;
    Value ret_153 = v_thefunction;
    alg_root_top = rt_base;
    return ret_153;
    alg_hold_top = rh_519;
    Value ret_154 = alg_nil();
    alg_root_top = rt_base;
    return ret_154;
}

static Value m_parser_refusedsingle_2_token_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_where = alg_widen(args[0], "Token");
    (void)v_where;
    alg_root(&v_where, 1);
    Value v_named = alg_widen(args[1], "String");
    (void)v_named;
    alg_root(&v_named, 1);
    int32_t rh_529 = alg_hold_top;
    Value ret_155 = alg_hold((q_0 = alg_hold(v_where), alg_invoke(v_this, "Error", (Value[]){q_0, alg_hold(alg_add(alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(f_foreignonlyspelled(NULL, (Value[]){v_named}, 1)))), alg_literal("' may be "))), alg_literal("written only in an external declaration.")))}, 2)));
    alg_root_top = rt_base;
    return ret_155;
    alg_hold_top = rh_529;
    Value ret_156 = alg_nil();
    alg_root_top = rt_base;
    return ret_156;
}

static Value m_parser_generictype_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_530 = alg_hold_top;
    Value v_named = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect generic type.")}, 2));
    (void)v_named;
    alg_root(&v_named, 1);
    alg_hold_top = rh_530;
    if (alg_truthy(alg_hold(f_isforeignonlytype(NULL, (Value[]){alg_hold(alg_property(v_named, "Lexeme"))}, 1)))) {
        alg_raise(alg_hold((q_0 = alg_hold(v_named), alg_invoke(v_this, "RefusedSingle", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(v_named, "Lexeme"))))}, 2))));
    }
    alg_hold_top = rh_530;
    Value ret_157 = alg_hold(alg_str(alg_hold(alg_property(v_named, "Lexeme"))));
    alg_root_top = rt_base;
    return ret_157;
    alg_hold_top = rh_530;
    Value ret_158 = alg_nil();
    alg_root_top = rt_base;
    return ret_158;
}

static Value m_parser_writtentype_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_what = alg_widen(args[0], "String");
    (void)v_what;
    alg_root(&v_what, 1);
    int32_t rh_531 = alg_hold_top;
    Value v_named = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, v_what}, 2));
    (void)v_named;
    alg_root(&v_named, 1);
    alg_hold_top = rh_531;
    if (alg_truthy(alg_hold(f_isforeignonlytype(NULL, (Value[]){alg_hold(alg_property(v_named, "Lexeme"))}, 1)))) {
        alg_raise(alg_hold((q_0 = alg_hold(v_named), alg_invoke(v_this, "RefusedSingle", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(v_named, "Lexeme"))))}, 2))));
    }
    alg_hold_top = rh_531;
    Value ret_159 = alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold(alg_property(v_named, "Lexeme"))}, 1));
    alg_root_top = rt_base;
    return ret_159;
    alg_hold_top = rh_531;
    Value ret_160 = alg_nil();
    alg_root_top = rt_base;
    return ret_160;
}

static Value m_parser_refusesingles_3_token_list_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_where = alg_widen(args[0], "Token");
    (void)v_where;
    alg_root(&v_where, 1);
    Value v_written = alg_widen(args[1], "List");
    (void)v_written;
    alg_root(&v_written, 1);
    Value v_returns = alg_widen(args[2], "String");
    (void)v_returns;
    alg_root(&v_returns, 1);
    int32_t rh_532 = alg_hold_top;
    {
        int32_t rt_533 = alg_root_top;
        Value loop_161 = alg_iterable(v_written);
        (void)loop_161;
        alg_root(&loop_161, 1);
        for (int32_t at_161 = 0; alg_iterable_more(loop_161, at_161); at_161++) {
            alg_safe_point();
            int32_t rt_534 = alg_root_top;
            Value v_named = alg_iterable_at(loop_161, at_161);
            (void)v_named;
            alg_root(&v_named, 1);
            if (alg_truthy(alg_hold(f_isforeignonlytype(NULL, (Value[]){v_named}, 1)))) {
                alg_raise(alg_hold((q_0 = alg_hold(v_where), alg_invoke(v_this, "RefusedSingle", (Value[]){q_0, alg_hold(alg_str(v_named))}, 2))));
            }
            alg_root_top = rt_534;
        }
        alg_root_top = rt_533;
    }
    alg_hold_top = rh_532;
    if (alg_truthy(alg_hold(f_isforeignonlytype(NULL, (Value[]){v_returns}, 1)))) {
        alg_raise(alg_hold(alg_invoke(v_this, "RefusedSingle", (Value[]){v_where, v_returns}, 2)));
    }
    alg_hold_top = rh_532;
    Value ret_162 = alg_nil();
    alg_root_top = rt_base;
    return ret_162;
}

static Value m_parser_parametertype_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_535 = alg_hold_top;
    (void)(alg_set_property(v_this, "LastGeneric", alg_literal("")));
    alg_hold_top = rh_535;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcolon}, 1)))))) {
        Value ret_163 = alg_literal("");
        alg_root_top = rt_base;
        return ret_163;
    }
    alg_hold_top = rh_535;
    Value v_typename = alg_hold(f_canonicaltype(NULL, (Value[]){alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect type name.")}, 2)), "Lexeme"))}, 1));
    (void)v_typename;
    alg_root(&v_typename, 1);
    alg_hold_top = rh_535;
    if (alg_truthy(alg_hold((or_slots[55] = alg_hold(alg_invoke(v_this, "IsCollectionType", (Value[]){v_typename}, 1)), !alg_truthy(or_slots[55]) ? or_slots[55] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVof}, 1)))))) {
        (void)(alg_set_property(v_this, "LastGeneric", alg_hold(alg_invoke(v_this, "GenericType", NULL, 0))));
    }
    alg_hold_top = rh_535;
    Value ret_164 = v_typename;
    alg_root_top = rt_base;
    return ret_164;
    alg_hold_top = rh_535;
    Value ret_165 = alg_nil();
    alg_root_top = rt_base;
    return ret_165;
}

static Value m_parser_block_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_536 = alg_hold_top;
    Value v_statements = alg_nil();
    (void)v_statements;
    alg_root(&v_statements, 1);
    alg_hold_top = rh_536;
    (void)((v_statements = alg_hold(alg_list())));
    alg_hold_top = rh_536;
    {
        int32_t rh_537 = alg_hold_top;
        while ((alg_hold_top = rh_537, alg_truthy(alg_hold((or_slots[56] = alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVend}, 1)))), !alg_truthy(or_slots[56]) ? or_slots[56] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsAtEnd", NULL, 0))))))))) {
            alg_safe_point();
            {
                int32_t rh_538 = alg_hold_top;
                (void)(alg_hold((q_0 = alg_hold(v_statements), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Declaration", NULL, 0))}, 1))));
                alg_hold_top = rh_538;
            }
        }
    }
    alg_hold_top = rh_536;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVend, alg_literal("Expect 'end' after block.")}, 2)));
    alg_hold_top = rh_536;
    Value ret_166 = v_statements;
    alg_root_top = rt_base;
    return ret_166;
    alg_hold_top = rh_536;
    Value ret_167 = alg_nil();
    alg_root_top = rt_base;
    return ret_167;
}

static Value m_parser_assignment_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_539 = alg_hold_top;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_539;
    Value v_equals = alg_nil();
    (void)v_equals;
    alg_root(&v_equals, 1);
    alg_hold_top = rh_539;
    Value v_value = alg_nil();
    (void)v_value;
    alg_root(&v_value, 1);
    alg_hold_top = rh_539;
    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "ParseOr", NULL, 0))));
    alg_hold_top = rh_539;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVassign}, 1)))) {
        {
            int32_t rh_540 = alg_hold_top;
            (void)((v_equals = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
            alg_hold_top = rh_540;
            (void)((v_value = alg_hold(alg_invoke(v_this, "Assignment", NULL, 0))));
            alg_hold_top = rh_540;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_theexpr, "ClassName")), alg_literal("VariableExpr"))))) {
                Value ret_168 = alg_hold((q_0 = alg_hold(alg_property(v_theexpr, "Name")), alg_new(k_assignexpr, (Value[]){q_0, v_value}, 2)));
                alg_root_top = rt_base;
                return ret_168;
            } else {
                if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_theexpr, "ClassName")), alg_literal("GetExpr"))))) {
                    Value ret_169 = alg_hold((q_1 = alg_hold(alg_property(v_theexpr, "Obj")), q_2 = alg_hold(alg_property(v_theexpr, "Name")), alg_new(k_setexpr, (Value[]){q_1, q_2, v_value}, 3)));
                    alg_root_top = rt_base;
                    return ret_169;
                } else {
                    if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_theexpr, "ClassName")), alg_literal("SubscriptExpr"))))) {
                        Value ret_170 = alg_hold((q_3 = alg_hold(alg_property(v_theexpr, "Obj")), q_4 = alg_hold(alg_property(v_theexpr, "Index")), q_5 = alg_hold(v_value), alg_new(k_setsubscriptexpr, (Value[]){q_3, q_4, q_5, alg_hold(alg_property(v_theexpr, "Bracket"))}, 4)));
                        alg_root_top = rt_base;
                        return ret_170;
                    }
                }
            }
            alg_hold_top = rh_540;
            if (alg_truthy(alg_hold(alg_equal(alg_hold(alg_property(v_theexpr, "ClassName")), alg_literal("ChainExpr"))))) {
                alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){v_equals, alg_literal("A value cannot be assigned through '.?'.")}, 2)));
            }
            alg_hold_top = rh_540;
            alg_raise(alg_literal("Invalid assignment target."));
            alg_hold_top = rh_540;
        }
    }
    alg_hold_top = rh_539;
    Value ret_171 = v_theexpr;
    alg_root_top = rt_base;
    return ret_171;
    alg_hold_top = rh_539;
    Value ret_172 = alg_nil();
    alg_root_top = rt_base;
    return ret_172;
}

static Value m_parser_parseor_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_541 = alg_hold_top;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_541;
    Value v_op = alg_nil();
    (void)v_op;
    alg_root(&v_op, 1);
    alg_hold_top = rh_541;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_541;
    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "ParseAnd", NULL, 0))));
    alg_hold_top = rh_541;
    {
        int32_t rh_542 = alg_hold_top;
        while ((alg_hold_top = rh_542, alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVor}, 1))))) {
            alg_safe_point();
            {
                int32_t rh_543 = alg_hold_top;
                (void)((v_op = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
                alg_hold_top = rh_543;
                (void)((v_right = alg_hold(alg_invoke(v_this, "ParseAnd", NULL, 0))));
                alg_hold_top = rh_543;
                (void)((v_theexpr = alg_widen(alg_hold(alg_new(k_logicalexpr, (Value[]){v_theexpr, v_op, v_right}, 3)), "Expr")));
                alg_hold_top = rh_543;
            }
        }
    }
    alg_hold_top = rh_541;
    Value ret_173 = v_theexpr;
    alg_root_top = rt_base;
    return ret_173;
    alg_hold_top = rh_541;
    Value ret_174 = alg_nil();
    alg_root_top = rt_base;
    return ret_174;
}

static Value m_parser_parseand_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_544 = alg_hold_top;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_544;
    Value v_op = alg_nil();
    (void)v_op;
    alg_root(&v_op, 1);
    alg_hold_top = rh_544;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_544;
    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "Equality", NULL, 0))));
    alg_hold_top = rh_544;
    {
        int32_t rh_545 = alg_hold_top;
        while ((alg_hold_top = rh_545, alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVand}, 1))))) {
            alg_safe_point();
            {
                int32_t rh_546 = alg_hold_top;
                (void)((v_op = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
                alg_hold_top = rh_546;
                (void)((v_right = alg_hold(alg_invoke(v_this, "Equality", NULL, 0))));
                alg_hold_top = rh_546;
                (void)((v_theexpr = alg_widen(alg_hold(alg_new(k_logicalexpr, (Value[]){v_theexpr, v_op, v_right}, 3)), "Expr")));
                alg_hold_top = rh_546;
            }
        }
    }
    alg_hold_top = rh_544;
    Value ret_175 = v_theexpr;
    alg_root_top = rt_base;
    return ret_175;
    alg_hold_top = rh_544;
    Value ret_176 = alg_nil();
    alg_root_top = rt_base;
    return ret_176;
}

static Value m_parser_expression_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_547 = alg_hold_top;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_547;
    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "Assignment", NULL, 0))));
    alg_hold_top = rh_547;
    Value ret_177 = v_theexpr;
    alg_root_top = rt_base;
    return ret_177;
    alg_hold_top = rh_547;
    Value ret_178 = alg_nil();
    alg_root_top = rt_base;
    return ret_178;
}

static Value m_parser_declaration_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_548 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsTestBlock", NULL, 0)))) {
        Value ret_179 = alg_hold(alg_invoke(v_this, "TestDeclaration", NULL, 0));
        alg_root_top = rt_base;
        return ret_179;
    }
    alg_hold_top = rh_548;
    Value ret_180 = alg_hold(alg_invoke(v_this, "Statement", NULL, 0));
    alg_root_top = rt_base;
    return ret_180;
    alg_hold_top = rh_548;
    Value ret_181 = alg_nil();
    alg_root_top = rt_base;
    return ret_181;
}

static Value m_parser_istestblock_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_549 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVidentifier}, 1)))))) {
        Value ret_182 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_182;
    }
    alg_hold_top = rh_549;
    if (alg_truthy(alg_hold(alg_not_equal(alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Peek", NULL, 0)), "Lexeme")), alg_literal("test"))))) {
        Value ret_183 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_183;
    }
    alg_hold_top = rh_549;
    Value ret_184 = alg_hold((or_slots[57] = alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "PeekNext", NULL, 0)), "TypeOfToken")), alg_equal(q_0, e_tokentype_tokenVstring))), alg_truthy(or_slots[57]) ? or_slots[57] : alg_hold((q_1 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "PeekNext", NULL, 0)), "TypeOfToken")), alg_equal(q_1, e_tokentype_tokenVchar)))));
    alg_root_top = rt_base;
    return ret_184;
    alg_hold_top = rh_549;
    Value ret_185 = alg_nil();
    alg_root_top = rt_base;
    return ret_185;
}

static Value m_parser_testdeclaration_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_550 = alg_hold_top;
    Value v_name = alg_nil();
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_550;
    Value v_body = alg_nil();
    (void)v_body;
    alg_root(&v_body, 1);
    alg_hold_top = rh_550;
    (void)(alg_hold(alg_invoke(v_this, "Advance", NULL, 0)));
    alg_hold_top = rh_550;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVchar}, 1)))) {
        (void)((v_name = alg_hold(alg_invoke(v_this, "Advance", NULL, 0))));
    } else {
        (void)((v_name = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVstring, alg_literal("Expect a test name.")}, 2))));
    }
    alg_hold_top = rh_550;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after test name.")}, 2)));
    alg_hold_top = rh_550;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVbegin, alg_literal("Expect 'begin' before test body.")}, 2)));
    alg_hold_top = rh_550;
    (void)((v_body = alg_hold(alg_invoke(v_this, "Block", NULL, 0))));
    alg_hold_top = rh_550;
    Value ret_186 = alg_hold((q_0 = alg_hold(v_name), q_1 = alg_hold(alg_list()), alg_new(k_functionstmt, (Value[]){q_0, q_1, v_body}, 3)));
    alg_root_top = rt_base;
    return ret_186;
    alg_hold_top = rh_550;
    Value ret_187 = alg_nil();
    alg_root_top = rt_base;
    return ret_187;
}

static Value m_parser_enumdeclaration_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_551 = alg_hold_top;
    Value v_name = alg_nil();
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_551;
    Value v_members = alg_nil();
    (void)v_members;
    alg_root(&v_members, 1);
    alg_hold_top = rh_551;
    (void)((v_name = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect enum name.")}, 2))));
    alg_hold_top = rh_551;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVequal, alg_literal("Expect '=' after enum declaration.")}, 2)));
    alg_hold_top = rh_551;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVleftVparen}, 1)))))) {
        Value ret_188 = alg_hold(alg_invoke(v_this, "SubrangeDeclaration", (Value[]){v_name}, 1));
        alg_root_top = rt_base;
        return ret_188;
    }
    alg_hold_top = rh_551;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVleftVparen, alg_literal("Expect '(' before enum members.")}, 2)));
    alg_hold_top = rh_551;
    (void)((v_members = alg_hold(alg_list())));
    alg_hold_top = rh_551;
    (void)(alg_hold((q_0 = alg_hold(v_members), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect member name.")}, 2))}, 1))));
    alg_hold_top = rh_551;
    {
        int32_t rh_552 = alg_hold_top;
        while ((alg_hold_top = rh_552, alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcomma}, 1))))) {
            alg_safe_point();
            (void)(alg_hold((q_1 = alg_hold(v_members), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect member name.")}, 2))}, 1))));
        }
    }
    alg_hold_top = rh_551;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVrightVparen, alg_literal("Expect ')' after enum members.")}, 2)));
    alg_hold_top = rh_551;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after enum declaration.")}, 2)));
    alg_hold_top = rh_551;
    Value ret_189 = alg_hold(alg_new(k_enumstmt, (Value[]){v_name, v_members}, 2));
    alg_root_top = rt_base;
    return ret_189;
    alg_hold_top = rh_551;
    Value ret_190 = alg_nil();
    alg_root_top = rt_base;
    return ret_190;
}

static Value m_parser_subrangedeclaration_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_553 = alg_hold_top;
    Value v_low = alg_nil();
    (void)v_low;
    alg_root(&v_low, 1);
    alg_hold_top = rh_553;
    Value v_high = alg_nil();
    (void)v_high;
    alg_root(&v_high, 1);
    alg_hold_top = rh_553;
    (void)((v_low = alg_hold(alg_invoke(v_this, "SubrangeBound", NULL, 0))));
    alg_hold_top = rh_553;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVdotVdot, alg_literal("Expect '..' between subrange bounds.")}, 2)));
    alg_hold_top = rh_553;
    (void)((v_high = alg_hold(alg_invoke(v_this, "SubrangeBound", NULL, 0))));
    alg_hold_top = rh_553;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVsemicolon, alg_literal("Expect ';' after subrange declaration.")}, 2)));
    alg_hold_top = rh_553;
    if (alg_truthy(alg_hold(alg_greater(v_low, v_high)))) {
        (void)(alg_hold((q_1 = alg_hold(v_name), alg_invoke(v_this, "Error", (Value[]){q_1, alg_hold(alg_add(alg_hold((q_0 = alg_hold(alg_add(alg_hold(alg_add(alg_literal("A subrange must not be empty: "), alg_hold(alg_str(v_low)))), alg_literal(" is above "))), alg_add(q_0, alg_hold(alg_str(v_high))))), alg_char_value(46)))}, 2))));
    }
    alg_hold_top = rh_553;
    Value ret_191 = alg_hold(alg_new(k_subrangestmt, (Value[]){v_name, v_low, v_high}, 3));
    alg_root_top = rt_base;
    return ret_191;
    alg_hold_top = rh_553;
    Value ret_192 = alg_nil();
    alg_root_top = rt_base;
    return ret_192;
}

static Value m_parser_subrangebound_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_554 = alg_hold_top;
    Value v_negative = alg_nil();
    (void)v_negative;
    alg_root(&v_negative, 1);
    alg_hold_top = rh_554;
    (void)((v_negative = alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVminus}, 1))));
    alg_hold_top = rh_554;
    Value v_bound = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVinteger, alg_literal("Expect an integer bound.")}, 2));
    (void)v_bound;
    alg_root(&v_bound, 1);
    alg_hold_top = rh_554;
    if (alg_truthy(v_negative)) {
        Value ret_193 = alg_hold(alg_subtract(alg_int(0), (alg_hold(alg_cast_kind(alg_property(v_bound, "Literal"), ALG_KIND_INTEGER, "Integer")))));
        alg_root_top = rt_base;
        return ret_193;
    }
    alg_hold_top = rh_554;
    Value ret_194 = alg_hold(alg_cast_kind(alg_property(v_bound, "Literal"), ALG_KIND_INTEGER, "Integer"));
    alg_root_top = rt_base;
    return ret_194;
    alg_hold_top = rh_554;
    Value ret_195 = alg_nil();
    alg_root_top = rt_base;
    return ret_195;
}

static Value m_parser_classdeclaration_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_555 = alg_hold_top;
    Value ret_196 = alg_hold(alg_invoke(v_this, "ClassDeclaration", (Value[]){alg_literal("class")}, 1));
    alg_root_top = rt_base;
    return ret_196;
    alg_hold_top = rh_555;
    Value ret_197 = alg_nil();
    alg_root_top = rt_base;
    return ret_197;
}

static Value m_parser_classdeclaration_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_kind = alg_widen(args[0], "String");
    (void)v_kind;
    alg_root(&v_kind, 1);
    int32_t rh_556 = alg_hold_top;
    Value v_name = alg_nil();
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_556;
    Value v_methods = alg_nil();
    (void)v_methods;
    alg_root(&v_methods, 1);
    alg_hold_top = rh_556;
    Value v_fields = alg_nil();
    (void)v_fields;
    alg_root(&v_fields, 1);
    alg_hold_top = rh_556;
    Value v_superclass = alg_nil();
    (void)v_superclass;
    alg_root(&v_superclass, 1);
    alg_hold_top = rh_556;
    (void)((v_name = alg_hold((q_0 = alg_hold(e_tokentype_tokenVidentifier), alg_invoke(v_this, "Consume", (Value[]){q_0, alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expect "), v_kind)), alg_literal(" name.")))}, 2)))));
    alg_hold_top = rh_556;
    (void)((v_superclass = alg_cast_class(alg_nil(), k_variableexpr, "VariableExpr")));
    alg_hold_top = rh_556;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVleftVparen}, 1)))) {
        {
            int32_t rh_557 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect superclass name.")}, 2)));
            alg_hold_top = rh_557;
            (void)((v_superclass = alg_hold(alg_new(k_variableexpr, (Value[]){alg_hold(alg_invoke(v_this, "Previous", NULL, 0))}, 1))));
            alg_hold_top = rh_557;
            (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVrightVparen, alg_literal("Expect ')' after superclass name.")}, 2)));
            alg_hold_top = rh_557;
        }
    }
    alg_hold_top = rh_556;
    (void)(alg_hold((q_1 = alg_hold(e_tokentype_tokenVsemicolon), alg_invoke(v_this, "Consume", (Value[]){q_1, alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expect ';' after "), v_kind)), alg_literal(" declaration.")))}, 2))));
    alg_hold_top = rh_556;
    (void)(alg_set_property(v_this, "ClassPrivates", alg_hold(alg_list())));
    alg_hold_top = rh_556;
    (void)(alg_set_property(v_this, "InPrivateSection", alg_bool(false)));
    alg_hold_top = rh_556;
    (void)((v_fields = alg_hold(alg_list())));
    alg_hold_top = rh_556;
    Value v_section = alg_hold(alg_list());
    (void)v_section;
    alg_root(&v_section, 1);
    alg_hold_top = rh_556;
    (void)(alg_hold(alg_invoke(v_this, "ReadDeclarationSections", (Value[]){v_section, alg_bool(true)}, 2)));
    alg_hold_top = rh_556;
    {
        int32_t rt_558 = alg_root_top;
        Value loop_198 = alg_iterable(v_section);
        (void)loop_198;
        alg_root(&loop_198, 1);
        for (int32_t at_198 = 0; alg_iterable_more(loop_198, at_198); at_198++) {
            alg_safe_point();
            int32_t rt_559 = alg_root_top;
            Value v_each = alg_iterable_at(loop_198, at_198);
            (void)v_each;
            alg_root(&v_each, 1);
            {
                int32_t rh_560 = alg_hold_top;
                if (alg_truthy(alg_is_class(v_each, k_vargroupstmt))) {
                    {
                        int32_t rh_561 = alg_hold_top;
                        {
                            int32_t rt_562 = alg_root_top;
                            Value loop_199 = alg_iterable(alg_hold(alg_property(v_each, "Names")));
                            (void)loop_199;
                            alg_root(&loop_199, 1);
                            for (int32_t at_199 = 0; alg_iterable_more(loop_199, at_199); at_199++) {
                                alg_safe_point();
                                int32_t rt_563 = alg_root_top;
                                Value v_thename = alg_iterable_at(loop_199, at_199);
                                (void)v_thename;
                                alg_root(&v_thename, 1);
                                {
                                    int32_t rt_564 = alg_root_top;
                                    int32_t rh_565 = alg_hold_top;
                                    Value v_field = alg_hold((q_2 = alg_hold(v_thename), alg_new(k_varstmt, (Value[]){q_2, alg_hold(alg_property(v_each, "Initializer"))}, 2)));
                                    (void)v_field;
                                    alg_root(&v_field, 1);
                                    alg_hold_top = rh_565;
                                    (void)(alg_hold((q_3 = alg_hold(v_field), alg_set_property(q_3, "TypeName", alg_hold(alg_cast_kind(alg_property(v_each, "TypeName"), ALG_KIND_STRING, "String"))))));
                                    alg_hold_top = rh_565;
                                    (void)(alg_hold((q_4 = alg_hold(v_field), alg_set_property(q_4, "Generic", alg_hold(alg_cast_kind(alg_property(v_each, "Generic"), ALG_KIND_STRING, "String"))))));
                                    alg_hold_top = rh_565;
                                    (void)(alg_hold(alg_invoke(v_fields, "Add", (Value[]){v_field}, 1)));
                                    alg_hold_top = rh_565;
                                    alg_root_top = rt_564;
                                }
                                alg_root_top = rt_563;
                            }
                            alg_root_top = rt_562;
                        }
                        alg_hold_top = rh_561;
                    }
                } else {
                    (void)(alg_hold(alg_invoke(v_fields, "Add", (Value[]){v_each}, 1)));
                }
                alg_hold_top = rh_560;
            }
            alg_root_top = rt_559;
        }
        alg_root_top = rt_558;
    }
    alg_hold_top = rh_556;
    (void)(alg_hold((q_5 = alg_hold(e_tokentype_tokenVbegin), alg_invoke(v_this, "Consume", (Value[]){q_5, alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expect 'begin' before "), v_kind)), alg_literal(" body.")))}, 2))));
    alg_hold_top = rh_556;
    (void)(alg_set_property(v_this, "InPrivateSection", alg_bool(false)));
    alg_hold_top = rh_556;
    (void)((v_methods = alg_hold(alg_list())));
    alg_hold_top = rh_556;
    {
        int32_t rh_566 = alg_hold_top;
        while ((alg_hold_top = rh_566, alg_truthy(alg_hold((or_slots[58] = alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVend}, 1)))), !alg_truthy(or_slots[58]) ? or_slots[58] : alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsAtEnd", NULL, 0))))))))) {
            alg_safe_point();
            {
                int32_t rt_567 = alg_root_top;
                int32_t rh_568 = alg_hold_top;
                {
                    int32_t rh_569 = alg_hold_top;
                    while ((alg_hold_top = rh_569, alg_truthy(alg_hold(alg_invoke(v_this, "MatchVisibility", NULL, 0))))) {
                        alg_safe_point();
                        {
                            int32_t rh_570 = alg_hold_top;
                        }
                    }
                }
                alg_hold_top = rh_568;
                if (alg_truthy(alg_hold((or_slots[59] = alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVend}, 1)), alg_truthy(or_slots[59]) ? or_slots[59] : alg_hold(alg_invoke(v_this, "IsAtEnd", NULL, 0)))))) {
                    break;
                }
                alg_hold_top = rh_568;
                Value v_method = alg_nil();
                (void)v_method;
                alg_root(&v_method, 1);
                alg_hold_top = rh_568;
                if (alg_truthy(alg_hold(alg_invoke(v_this, "CheckWord", (Value[]){alg_literal("extension")}, 1)))) {
                    alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){alg_hold(alg_invoke(v_this, "Peek", NULL, 0)), alg_literal("'extension' applies only to a top-level subprogram.")}, 2)));
                }
                alg_hold_top = rh_568;
                if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVconstructor}, 1)))) {
                    (void)((v_method = alg_hold(alg_invoke(v_this, "ParseFunction", (Value[]){alg_literal("constructor"), alg_bool(false)}, 2))));
                } else {
                    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVprocedure}, 1)))) {
                        (void)((v_method = alg_hold(alg_invoke(v_this, "ParseFunction", (Value[]){alg_literal("procedure"), alg_bool(false)}, 2))));
                    } else {
                        if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVproperty}, 1)))) {
                            (void)((v_method = alg_hold(alg_invoke(v_this, "ParseProperty", NULL, 0))));
                        } else {
                            if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVoperator}, 1)))) {
                                (void)((v_method = alg_hold(alg_invoke(v_this, "ParseOperator", NULL, 0))));
                            } else {
                                {
                                    int32_t rh_571 = alg_hold_top;
                                    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVfunction, alg_literal("Expect 'function', 'procedure' or 'constructor' in class body.")}, 2)));
                                    alg_hold_top = rh_571;
                                    (void)((v_method = alg_hold(alg_invoke(v_this, "ParseFunction", (Value[]){alg_literal("method"), alg_bool(false)}, 2))));
                                    alg_hold_top = rh_571;
                                }
                            }
                        }
                    }
                }
                alg_hold_top = rh_568;
                if (alg_truthy(alg_property(v_this, "InPrivateSection"))) {
                    (void)(alg_hold((q_6 = alg_hold(alg_property(v_this, "ClassPrivates")), alg_invoke(q_6, "Add", (Value[]){alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_property(v_method, "Name")), "Lexeme"))))}, 1))));
                }
                alg_hold_top = rh_568;
                (void)(alg_hold(alg_invoke(v_methods, "Add", (Value[]){v_method}, 1)));
                alg_hold_top = rh_568;
                alg_root_top = rt_567;
            }
        }
    }
    alg_hold_top = rh_556;
    (void)(alg_hold((q_7 = alg_hold(e_tokentype_tokenVend), alg_invoke(v_this, "Consume", (Value[]){q_7, alg_hold(alg_add(alg_hold(alg_add(alg_literal("Expect 'end' after "), v_kind)), alg_literal(" body.")))}, 2))));
    alg_hold_top = rh_556;
    if (alg_truthy(alg_hold(alg_equal(v_kind, alg_literal("object"))))) {
        {
            int32_t rt_572 = alg_root_top;
            int32_t rh_573 = alg_hold_top;
            Value v_theobject = alg_hold(alg_new(k_objectstmt, (Value[]){v_name, v_superclass, v_methods, v_fields}, 4));
            (void)v_theobject;
            alg_root(&v_theobject, 1);
            alg_hold_top = rh_573;
            (void)(alg_hold(alg_set_property(v_theobject, "PrivateMembers", alg_property(v_this, "ClassPrivates"))));
            alg_hold_top = rh_573;
            Value ret_200 = v_theobject;
            alg_root_top = rt_base;
            return ret_200;
            alg_hold_top = rh_573;
            alg_root_top = rt_572;
        }
    }
    alg_hold_top = rh_556;
    Value v_theclass = alg_hold(alg_new(k_classstmt, (Value[]){v_name, v_superclass, v_methods, v_fields}, 4));
    (void)v_theclass;
    alg_root(&v_theclass, 1);
    alg_hold_top = rh_556;
    (void)(alg_hold(alg_set_property(v_theclass, "PrivateMembers", alg_property(v_this, "ClassPrivates"))));
    alg_hold_top = rh_556;
    Value ret_201 = v_theclass;
    alg_root_top = rt_base;
    return ret_201;
    alg_hold_top = rh_556;
    Value ret_202 = alg_nil();
    alg_root_top = rt_base;
    return ret_202;
}

static Value m_parser_equality_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_574 = alg_hold_top;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_574;
    Value v_theoperator = alg_nil();
    (void)v_theoperator;
    alg_root(&v_theoperator, 1);
    alg_hold_top = rh_574;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_574;
    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "Comparison", NULL, 0))));
    alg_hold_top = rh_574;
    {
        int32_t rh_575 = alg_hold_top;
        while ((alg_hold_top = rh_575, alg_truthy(alg_hold((or_slots[60] = alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVnotVequal}, 1)), alg_truthy(or_slots[60]) ? or_slots[60] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVequal}, 1))))))) {
            alg_safe_point();
            {
                int32_t rh_576 = alg_hold_top;
                (void)((v_theoperator = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
                alg_hold_top = rh_576;
                (void)((v_right = alg_hold(alg_invoke(v_this, "Comparison", NULL, 0))));
                alg_hold_top = rh_576;
                (void)((v_theexpr = alg_widen(alg_hold(alg_new(k_binaryexpr, (Value[]){v_theexpr, v_theoperator, v_right}, 3)), "Expr")));
                alg_hold_top = rh_576;
            }
        }
    }
    alg_hold_top = rh_574;
    Value ret_203 = v_theexpr;
    alg_root_top = rt_base;
    return ret_203;
    alg_hold_top = rh_574;
    Value ret_204 = alg_nil();
    alg_root_top = rt_base;
    return ret_204;
}

static Value m_parser_comparison_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_577 = alg_hold_top;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_577;
    Value v_theoperator = alg_nil();
    (void)v_theoperator;
    alg_root(&v_theoperator, 1);
    alg_hold_top = rh_577;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_577;
    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "BitOr", NULL, 0))));
    alg_hold_top = rh_577;
    {
        int32_t rh_578 = alg_hold_top;
        while ((alg_hold_top = rh_578, alg_truthy(alg_bool(true)))) {
            alg_safe_point();
            {
                int32_t rh_579 = alg_hold_top;
                if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVis}, 1)))) {
                    {
                        int32_t rt_580 = alg_root_top;
                        int32_t rh_581 = alg_hold_top;
                        Value v_tested = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect type name after 'is'.")}, 2));
                        (void)v_tested;
                        alg_root(&v_tested, 1);
                        alg_hold_top = rh_581;
                        if (alg_truthy(alg_hold(f_isforeignonlytype(NULL, (Value[]){alg_hold(alg_property(v_tested, "Lexeme"))}, 1)))) {
                            alg_raise(alg_hold((q_0 = alg_hold(v_tested), alg_invoke(v_this, "RefusedSingle", (Value[]){q_0, alg_hold(alg_str(alg_hold(alg_property(v_tested, "Lexeme"))))}, 2))));
                        }
                        alg_hold_top = rh_581;
                        (void)((v_theexpr = alg_widen(alg_hold(alg_new(k_isexpr, (Value[]){v_theexpr, v_tested}, 2)), "Expr")));
                        alg_hold_top = rh_581;
                        alg_root_top = rt_580;
                    }
                } else {
                    if (alg_truthy(alg_hold((or_slots[64] = alg_hold((or_slots[63] = alg_hold((or_slots[62] = alg_hold((or_slots[61] = alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVgreater}, 1)), alg_truthy(or_slots[61]) ? or_slots[61] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVgreaterVequal}, 1)))), alg_truthy(or_slots[62]) ? or_slots[62] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVless}, 1)))), alg_truthy(or_slots[63]) ? or_slots[63] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVlessVequal}, 1)))), alg_truthy(or_slots[64]) ? or_slots[64] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVin}, 1)))))) {
                        {
                            int32_t rh_582 = alg_hold_top;
                            (void)((v_theoperator = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
                            alg_hold_top = rh_582;
                            (void)((v_right = alg_hold(alg_invoke(v_this, "BitOr", NULL, 0))));
                            alg_hold_top = rh_582;
                            (void)((v_theexpr = alg_widen(alg_hold(alg_new(k_binaryexpr, (Value[]){v_theexpr, v_theoperator, v_right}, 3)), "Expr")));
                            alg_hold_top = rh_582;
                        }
                    } else {
                        Value ret_205 = v_theexpr;
                        alg_root_top = rt_base;
                        return ret_205;
                    }
                }
                alg_hold_top = rh_579;
            }
        }
    }
    alg_hold_top = rh_577;
    Value ret_206 = v_theexpr;
    alg_root_top = rt_base;
    return ret_206;
    alg_hold_top = rh_577;
    Value ret_207 = alg_nil();
    alg_root_top = rt_base;
    return ret_207;
}

static Value m_parser_bitor_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_583 = alg_hold_top;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_583;
    Value v_theoperator = alg_nil();
    (void)v_theoperator;
    alg_root(&v_theoperator, 1);
    alg_hold_top = rh_583;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_583;
    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "BitXor", NULL, 0))));
    alg_hold_top = rh_583;
    {
        int32_t rh_584 = alg_hold_top;
        while ((alg_hold_top = rh_584, alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVpipe}, 1))))) {
            alg_safe_point();
            {
                int32_t rh_585 = alg_hold_top;
                (void)((v_theoperator = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
                alg_hold_top = rh_585;
                (void)((v_right = alg_hold(alg_invoke(v_this, "BitXor", NULL, 0))));
                alg_hold_top = rh_585;
                (void)((v_theexpr = alg_widen(alg_hold(alg_new(k_binaryexpr, (Value[]){v_theexpr, v_theoperator, v_right}, 3)), "Expr")));
                alg_hold_top = rh_585;
            }
        }
    }
    alg_hold_top = rh_583;
    Value ret_208 = v_theexpr;
    alg_root_top = rt_base;
    return ret_208;
    alg_hold_top = rh_583;
    Value ret_209 = alg_nil();
    alg_root_top = rt_base;
    return ret_209;
}

static Value m_parser_bitxor_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_586 = alg_hold_top;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_586;
    Value v_theoperator = alg_nil();
    (void)v_theoperator;
    alg_root(&v_theoperator, 1);
    alg_hold_top = rh_586;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_586;
    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "BitAnd", NULL, 0))));
    alg_hold_top = rh_586;
    {
        int32_t rh_587 = alg_hold_top;
        while ((alg_hold_top = rh_587, alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcaret}, 1))))) {
            alg_safe_point();
            {
                int32_t rh_588 = alg_hold_top;
                (void)((v_theoperator = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
                alg_hold_top = rh_588;
                (void)((v_right = alg_hold(alg_invoke(v_this, "BitAnd", NULL, 0))));
                alg_hold_top = rh_588;
                (void)((v_theexpr = alg_widen(alg_hold(alg_new(k_binaryexpr, (Value[]){v_theexpr, v_theoperator, v_right}, 3)), "Expr")));
                alg_hold_top = rh_588;
            }
        }
    }
    alg_hold_top = rh_586;
    Value ret_210 = v_theexpr;
    alg_root_top = rt_base;
    return ret_210;
    alg_hold_top = rh_586;
    Value ret_211 = alg_nil();
    alg_root_top = rt_base;
    return ret_211;
}

static Value m_parser_bitand_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_589 = alg_hold_top;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_589;
    Value v_theoperator = alg_nil();
    (void)v_theoperator;
    alg_root(&v_theoperator, 1);
    alg_hold_top = rh_589;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_589;
    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "Term", NULL, 0))));
    alg_hold_top = rh_589;
    {
        int32_t rh_590 = alg_hold_top;
        while ((alg_hold_top = rh_590, alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVampersand}, 1))))) {
            alg_safe_point();
            {
                int32_t rh_591 = alg_hold_top;
                (void)((v_theoperator = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
                alg_hold_top = rh_591;
                (void)((v_right = alg_hold(alg_invoke(v_this, "Term", NULL, 0))));
                alg_hold_top = rh_591;
                (void)((v_theexpr = alg_widen(alg_hold(alg_new(k_binaryexpr, (Value[]){v_theexpr, v_theoperator, v_right}, 3)), "Expr")));
                alg_hold_top = rh_591;
            }
        }
    }
    alg_hold_top = rh_589;
    Value ret_212 = v_theexpr;
    alg_root_top = rt_base;
    return ret_212;
    alg_hold_top = rh_589;
    Value ret_213 = alg_nil();
    alg_root_top = rt_base;
    return ret_213;
}

static Value m_parser_term_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_592 = alg_hold_top;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_592;
    Value v_theoperator = alg_nil();
    (void)v_theoperator;
    alg_root(&v_theoperator, 1);
    alg_hold_top = rh_592;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_592;
    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "Factor", NULL, 0))));
    alg_hold_top = rh_592;
    {
        int32_t rh_593 = alg_hold_top;
        while ((alg_hold_top = rh_593, alg_truthy(alg_hold((or_slots[65] = alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVminus}, 1)), alg_truthy(or_slots[65]) ? or_slots[65] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVplus}, 1))))))) {
            alg_safe_point();
            {
                int32_t rh_594 = alg_hold_top;
                (void)((v_theoperator = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
                alg_hold_top = rh_594;
                (void)((v_right = alg_hold(alg_invoke(v_this, "Factor", NULL, 0))));
                alg_hold_top = rh_594;
                (void)((v_theexpr = alg_widen(alg_hold(alg_new(k_binaryexpr, (Value[]){v_theexpr, v_theoperator, v_right}, 3)), "Expr")));
                alg_hold_top = rh_594;
            }
        }
    }
    alg_hold_top = rh_592;
    Value ret_214 = v_theexpr;
    alg_root_top = rt_base;
    return ret_214;
    alg_hold_top = rh_592;
    Value ret_215 = alg_nil();
    alg_root_top = rt_base;
    return ret_215;
}

static Value m_parser_factor_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_595 = alg_hold_top;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_595;
    Value v_theoperator = alg_nil();
    (void)v_theoperator;
    alg_root(&v_theoperator, 1);
    alg_hold_top = rh_595;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_595;
    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "Unary", NULL, 0))));
    alg_hold_top = rh_595;
    {
        int32_t rh_596 = alg_hold_top;
        while ((alg_hold_top = rh_596, alg_truthy(alg_hold((or_slots[70] = alg_hold((or_slots[69] = alg_hold((or_slots[68] = alg_hold((or_slots[67] = alg_hold((or_slots[66] = alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVslash}, 1)), alg_truthy(or_slots[66]) ? or_slots[66] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVstar}, 1)))), alg_truthy(or_slots[67]) ? or_slots[67] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVdiv}, 1)))), alg_truthy(or_slots[68]) ? or_slots[68] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVmod}, 1)))), alg_truthy(or_slots[69]) ? or_slots[69] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVshiftVleft}, 1)))), alg_truthy(or_slots[70]) ? or_slots[70] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVshiftVright}, 1))))))) {
            alg_safe_point();
            {
                int32_t rh_597 = alg_hold_top;
                (void)((v_theoperator = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
                alg_hold_top = rh_597;
                (void)((v_right = alg_hold(alg_invoke(v_this, "Unary", NULL, 0))));
                alg_hold_top = rh_597;
                (void)((v_theexpr = alg_widen(alg_hold(alg_new(k_binaryexpr, (Value[]){v_theexpr, v_theoperator, v_right}, 3)), "Expr")));
                alg_hold_top = rh_597;
            }
        }
    }
    alg_hold_top = rh_595;
    Value ret_216 = v_theexpr;
    alg_root_top = rt_base;
    return ret_216;
    alg_hold_top = rh_595;
    Value ret_217 = alg_nil();
    alg_root_top = rt_base;
    return ret_217;
}

static Value m_parser_unary_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_598 = alg_hold_top;
    Value v_theoperator = alg_nil();
    (void)v_theoperator;
    alg_root(&v_theoperator, 1);
    alg_hold_top = rh_598;
    Value v_right = alg_nil();
    (void)v_right;
    alg_root(&v_right, 1);
    alg_hold_top = rh_598;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_598;
    if (alg_truthy(alg_hold((or_slots[72] = alg_hold((or_slots[71] = alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVnot}, 1)), alg_truthy(or_slots[71]) ? or_slots[71] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVminus}, 1)))), alg_truthy(or_slots[72]) ? or_slots[72] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVtilde}, 1)))))) {
        {
            int32_t rh_599 = alg_hold_top;
            (void)((v_theoperator = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
            alg_hold_top = rh_599;
            (void)((v_right = alg_hold(alg_invoke(v_this, "Unary", NULL, 0))));
            alg_hold_top = rh_599;
            Value ret_218 = alg_hold(alg_new(k_unaryexpr, (Value[]){v_theoperator, v_right}, 2));
            alg_root_top = rt_base;
            return ret_218;
            alg_hold_top = rh_599;
        }
    }
    alg_hold_top = rh_598;
    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "Call", NULL, 0))));
    alg_hold_top = rh_598;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVas}, 1)))) {
        (void)(alg_hold((q_0 = alg_hold(v_theexpr), alg_set_property(q_0, "Cast", alg_hold(alg_invoke(v_this, "WrittenType", (Value[]){alg_literal("Expect typecast identifier.")}, 1))))));
    }
    alg_hold_top = rh_598;
    Value ret_219 = v_theexpr;
    alg_root_top = rt_base;
    return ret_219;
    alg_hold_top = rh_598;
    Value ret_220 = alg_nil();
    alg_root_top = rt_base;
    return ret_220;
}

static Value m_parser_collectionliteral_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_600 = alg_hold_top;
    Value v_keys = alg_nil();
    (void)v_keys;
    alg_root(&v_keys, 1);
    alg_hold_top = rh_600;
    Value v_values = alg_nil();
    (void)v_values;
    alg_root(&v_values, 1);
    alg_hold_top = rh_600;
    Value v_ismap = alg_nil();
    (void)v_ismap;
    alg_root(&v_ismap, 1);
    alg_hold_top = rh_600;
    (void)((v_keys = alg_hold(alg_list())));
    alg_hold_top = rh_600;
    (void)((v_values = alg_hold(alg_list())));
    alg_hold_top = rh_600;
    (void)((v_ismap = alg_bool(false)));
    alg_hold_top = rh_600;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcolon}, 1)))) {
        {
            int32_t rh_601 = alg_hold_top;
            (void)((v_ismap = alg_bool(true)));
            alg_hold_top = rh_601;
            (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVrightVbracket, alg_literal("Expect ']' after map.")}, 2)));
            alg_hold_top = rh_601;
            Value ret_221 = alg_hold(alg_new(k_collectionexpr, (Value[]){alg_bool(true), v_keys, v_values}, 3));
            alg_root_top = rt_base;
            return ret_221;
            alg_hold_top = rh_601;
        }
    }
    alg_hold_top = rh_600;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVrightVbracket}, 1)))) {
        Value ret_222 = alg_hold(alg_new(k_collectionexpr, (Value[]){alg_bool(false), v_keys, v_values}, 3));
        alg_root_top = rt_base;
        return ret_222;
    }
    alg_hold_top = rh_600;
    Value v_first = alg_hold(alg_invoke(v_this, "Expression", NULL, 0));
    (void)v_first;
    alg_root(&v_first, 1);
    alg_hold_top = rh_600;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcolon}, 1)))) {
        {
            int32_t rh_602 = alg_hold_top;
            (void)((v_ismap = alg_bool(true)));
            alg_hold_top = rh_602;
            (void)(alg_hold(alg_invoke(v_keys, "Add", (Value[]){v_first}, 1)));
            alg_hold_top = rh_602;
            (void)(alg_hold((q_0 = alg_hold(v_values), alg_invoke(q_0, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Expression", NULL, 0))}, 1))));
            alg_hold_top = rh_602;
        }
    } else {
        (void)(alg_hold(alg_invoke(v_values, "Add", (Value[]){v_first}, 1)));
    }
    alg_hold_top = rh_600;
    {
        int32_t rh_603 = alg_hold_top;
        while ((alg_hold_top = rh_603, alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcomma}, 1))))) {
            alg_safe_point();
            {
                int32_t rh_604 = alg_hold_top;
                if (alg_truthy(v_ismap)) {
                    {
                        int32_t rh_605 = alg_hold_top;
                        (void)(alg_hold((q_1 = alg_hold(v_keys), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Expression", NULL, 0))}, 1))));
                        alg_hold_top = rh_605;
                        (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVcolon, alg_literal("Expect ':' after key.")}, 2)));
                        alg_hold_top = rh_605;
                        (void)(alg_hold((q_2 = alg_hold(v_values), alg_invoke(q_2, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Expression", NULL, 0))}, 1))));
                        alg_hold_top = rh_605;
                    }
                } else {
                    (void)(alg_hold((q_3 = alg_hold(v_values), alg_invoke(q_3, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Expression", NULL, 0))}, 1))));
                }
                alg_hold_top = rh_604;
            }
        }
    }
    alg_hold_top = rh_600;
    (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVrightVbracket, alg_literal("Expect ']' after list.")}, 2)));
    alg_hold_top = rh_600;
    Value ret_223 = alg_hold(alg_new(k_collectionexpr, (Value[]){v_ismap, v_keys, v_values}, 3));
    alg_root_top = rt_base;
    return ret_223;
    alg_hold_top = rh_600;
    Value ret_224 = alg_nil();
    alg_root_top = rt_base;
    return ret_224;
}

static Value m_parser_call_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_606 = alg_hold_top;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_606;
    Value v_name = alg_nil();
    (void)v_name;
    alg_root(&v_name, 1);
    alg_hold_top = rh_606;
    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "Primary", NULL, 0))));
    alg_hold_top = rh_606;
    Value v_stops = alg_bool(false);
    (void)v_stops;
    alg_root(&v_stops, 1);
    alg_hold_top = rh_606;
    {
        int32_t rh_607 = alg_hold_top;
        while ((alg_hold_top = rh_607, alg_truthy(alg_bool(true)))) {
            alg_safe_point();
            {
                int32_t rh_608 = alg_hold_top;
                if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVleftVparen}, 1)))) {
                    (void)((v_theexpr = alg_hold(alg_invoke(v_this, "FinishCall", (Value[]){v_theexpr}, 1))));
                } else {
                    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVleftVbracket}, 1)))) {
                        {
                            int32_t rt_609 = alg_root_top;
                            int32_t rh_610 = alg_hold_top;
                            Value v_bracket = alg_hold(alg_invoke(v_this, "Previous", NULL, 0));
                            (void)v_bracket;
                            alg_root(&v_bracket, 1);
                            alg_hold_top = rh_610;
                            Value v_index = alg_hold(alg_invoke(v_this, "Expression", NULL, 0));
                            (void)v_index;
                            alg_root(&v_index, 1);
                            alg_hold_top = rh_610;
                            (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVrightVbracket, alg_literal("Expect ']' after subscript.")}, 2)));
                            alg_hold_top = rh_610;
                            (void)((v_theexpr = alg_widen(alg_hold(alg_new(k_subscriptexpr, (Value[]){v_theexpr, v_index, v_bracket}, 3)), "Expr")));
                            alg_hold_top = rh_610;
                            alg_root_top = rt_609;
                        }
                    } else {
                        if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVdot}, 1)))) {
                            {
                                int32_t rh_611 = alg_hold_top;
                                (void)((v_name = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect property name after '.'.")}, 2))));
                                alg_hold_top = rh_611;
                                (void)((v_theexpr = alg_widen(alg_hold(alg_new(k_getexpr, (Value[]){v_theexpr, v_name}, 2)), "Expr")));
                                alg_hold_top = rh_611;
                            }
                        } else {
                            if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVdotVquery}, 1)))) {
                                {
                                    int32_t rt_612 = alg_root_top;
                                    int32_t rh_613 = alg_hold_top;
                                    Value v_mark = alg_hold(alg_invoke(v_this, "Previous", NULL, 0));
                                    (void)v_mark;
                                    alg_root(&v_mark, 1);
                                    alg_hold_top = rh_613;
                                    (void)((v_name = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect property name after '.?'.")}, 2))));
                                    alg_hold_top = rh_613;
                                    (void)((v_theexpr = alg_widen(alg_hold((q_0 = alg_hold(alg_new(k_guardexpr, (Value[]){v_theexpr, v_mark}, 2)), alg_new(k_getexpr, (Value[]){q_0, v_name}, 2))), "Expr")));
                                    alg_hold_top = rh_613;
                                    (void)((v_stops = alg_bool(true)));
                                    alg_hold_top = rh_613;
                                    alg_root_top = rt_612;
                                }
                            } else {
                                break;
                            }
                        }
                    }
                }
                alg_hold_top = rh_608;
            }
        }
    }
    alg_hold_top = rh_606;
    if (alg_truthy(v_stops)) {
        Value ret_225 = alg_hold(alg_new(k_chainexpr, (Value[]){v_theexpr}, 1));
        alg_root_top = rt_base;
        return ret_225;
    }
    alg_hold_top = rh_606;
    Value ret_226 = v_theexpr;
    alg_root_top = rt_base;
    return ret_226;
    alg_hold_top = rh_606;
    Value ret_227 = alg_nil();
    alg_root_top = rt_base;
    return ret_227;
}

static Value m_parser_finishcall_1_expr(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_callee = alg_widen(args[0], "Expr");
    (void)v_callee;
    alg_root(&v_callee, 1);
    int32_t rh_614 = alg_hold_top;
    Value v_arguments = alg_nil();
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    alg_hold_top = rh_614;
    Value v_names = alg_nil();
    (void)v_names;
    alg_root(&v_names, 1);
    alg_hold_top = rh_614;
    Value v_paren = alg_nil();
    (void)v_paren;
    alg_root(&v_paren, 1);
    alg_hold_top = rh_614;
    (void)((v_arguments = alg_hold(alg_list())));
    alg_hold_top = rh_614;
    (void)((v_names = alg_hold(alg_list())));
    alg_hold_top = rh_614;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVrightVparen}, 1)))))) {
        {
            int32_t rh_615 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Argument", (Value[]){v_arguments, v_names}, 2)));
            alg_hold_top = rh_615;
            {
                int32_t rh_616 = alg_hold_top;
                while ((alg_hold_top = rh_616, alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVcomma}, 1))))) {
                    alg_safe_point();
                    {
                        int32_t rh_617 = alg_hold_top;
                        if (alg_truthy(alg_hold(alg_greater_equal(alg_hold(alg_property(v_arguments, "Length")), alg_int(255))))) {
                            alg_raise(alg_literal("Can't have more than 255 arguments."));
                        }
                        alg_hold_top = rh_617;
                        (void)(alg_hold(alg_invoke(v_this, "Argument", (Value[]){v_arguments, v_names}, 2)));
                        alg_hold_top = rh_617;
                    }
                }
            }
            alg_hold_top = rh_615;
        }
    }
    alg_hold_top = rh_614;
    (void)((v_paren = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVrightVparen, alg_literal("Expect ')' after arguments.")}, 2))));
    alg_hold_top = rh_614;
    Value v_thecall = alg_hold(alg_new(k_callexpr, (Value[]){v_callee, v_paren, v_arguments}, 3));
    (void)v_thecall;
    alg_root(&v_thecall, 1);
    alg_hold_top = rh_614;
    (void)(alg_hold(alg_set_property(v_thecall, "ArgumentNames", v_names)));
    alg_hold_top = rh_614;
    Value ret_228 = v_thecall;
    alg_root_top = rt_base;
    return ret_228;
    alg_hold_top = rh_614;
    Value ret_229 = alg_nil();
    alg_root_top = rt_base;
    return ret_229;
}

static Value m_parser_argument_2_list_list(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_arguments = alg_widen(args[0], "List");
    (void)v_arguments;
    alg_root(&v_arguments, 1);
    Value v_names = alg_widen(args[1], "List");
    (void)v_names;
    alg_root(&v_names, 1);
    int32_t rh_618 = alg_hold_top;
    if (alg_truthy(alg_hold((or_slots[73] = alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVidentifier}, 1)), !alg_truthy(or_slots[73]) ? or_slots[73] : alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "PeekNext", NULL, 0)), "TypeOfToken")), alg_equal(q_0, e_tokentype_tokenVcolon))))))) {
        {
            int32_t rt_619 = alg_root_top;
            int32_t rh_620 = alg_hold_top;
            Value v_thename = alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Advance", NULL, 0)), "Lexeme"))));
            (void)v_thename;
            alg_root(&v_thename, 1);
            alg_hold_top = rh_620;
            (void)(alg_hold(alg_invoke(v_this, "Advance", NULL, 0)));
            alg_hold_top = rh_620;
            (void)(alg_hold(alg_invoke(v_names, "Add", (Value[]){v_thename}, 1)));
            alg_hold_top = rh_620;
            (void)(alg_hold((q_1 = alg_hold(v_arguments), alg_invoke(q_1, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Expression", NULL, 0))}, 1))));
            alg_hold_top = rh_620;
            Value ret_230 = alg_nil();
            alg_root_top = rt_base;
            return ret_230;
            alg_hold_top = rh_620;
            alg_root_top = rt_619;
        }
    }
    alg_hold_top = rh_618;
    if (alg_truthy(alg_hold((or_slots[74] = alg_hold(alg_greater(alg_hold(alg_property(v_names, "Length")), alg_int(0))), !alg_truthy(or_slots[74]) ? or_slots[74] : alg_hold(alg_not_equal(alg_hold(alg_str(alg_hold((q_2 = alg_hold(v_names), alg_subscript_get(q_2, alg_hold(alg_subtract(alg_hold(alg_property(v_names, "Length")), alg_int(1)))))))), alg_literal(""))))))) {
        alg_raise(alg_literal("A positional argument cannot follow a named one."));
    }
    alg_hold_top = rh_618;
    (void)(alg_hold(alg_invoke(v_names, "Add", (Value[]){alg_literal("")}, 1)));
    alg_hold_top = rh_618;
    (void)(alg_hold((q_3 = alg_hold(v_arguments), alg_invoke(q_3, "Add", (Value[]){alg_hold(alg_invoke(v_this, "Expression", NULL, 0))}, 1))));
    alg_hold_top = rh_618;
    Value ret_231 = alg_nil();
    alg_root_top = rt_base;
    return ret_231;
}

static Value m_parser_primary_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_621 = alg_hold_top;
    Value v_theexpr = alg_nil();
    (void)v_theexpr;
    alg_root(&v_theexpr, 1);
    alg_hold_top = rh_621;
    Value v_keyword = alg_nil();
    (void)v_keyword;
    alg_root(&v_keyword, 1);
    alg_hold_top = rh_621;
    Value v_method = alg_nil();
    (void)v_method;
    alg_root(&v_method, 1);
    alg_hold_top = rh_621;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVfalse}, 1)))) {
        Value ret_232 = alg_hold(alg_new(k_literalexpr, (Value[]){alg_bool(false)}, 1));
        alg_root_top = rt_base;
        return ret_232;
    }
    alg_hold_top = rh_621;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVtrue}, 1)))) {
        Value ret_233 = alg_hold(alg_new(k_literalexpr, (Value[]){alg_bool(true)}, 1));
        alg_root_top = rt_base;
        return ret_233;
    }
    alg_hold_top = rh_621;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVnil}, 1)))) {
        Value ret_234 = alg_hold(alg_new(k_literalexpr, (Value[]){alg_nil()}, 1));
        alg_root_top = rt_base;
        return ret_234;
    }
    alg_hold_top = rh_621;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVleftVbracket}, 1)))) {
        Value ret_235 = alg_hold(alg_invoke(v_this, "CollectionLiteral", NULL, 0));
        alg_root_top = rt_base;
        return ret_235;
    }
    alg_hold_top = rh_621;
    if (alg_truthy(alg_hold((or_slots[77] = alg_hold((or_slots[76] = alg_hold((or_slots[75] = alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVinteger}, 1)), alg_truthy(or_slots[75]) ? or_slots[75] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVnumber}, 1)))), alg_truthy(or_slots[76]) ? or_slots[76] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVstring}, 1)))), alg_truthy(or_slots[77]) ? or_slots[77] : alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVchar}, 1)))))) {
        {
            int32_t rh_622 = alg_hold_top;
            Value ret_236 = alg_hold(alg_new(k_literalexpr, (Value[]){alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Previous", NULL, 0)), "Literal"))}, 1));
            alg_root_top = rt_base;
            return ret_236;
            alg_hold_top = rh_622;
        }
    }
    alg_hold_top = rh_621;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVsuper}, 1)))) {
        {
            int32_t rh_623 = alg_hold_top;
            (void)((v_keyword = alg_hold(alg_invoke(v_this, "Previous", NULL, 0))));
            alg_hold_top = rh_623;
            if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVdotVquery}, 1)))) {
                alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){alg_hold(alg_invoke(v_this, "Previous", NULL, 0)), alg_literal("'super' is never nil, so '.?' cannot follow it.")}, 2)));
            }
            alg_hold_top = rh_623;
            (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVdot, alg_literal("Expect '.' after 'super'.")}, 2)));
            alg_hold_top = rh_623;
            (void)((v_method = alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVidentifier, alg_literal("Expect superclass method name.")}, 2))));
            alg_hold_top = rh_623;
            Value ret_237 = alg_hold(alg_new(k_superexpr, (Value[]){v_keyword, v_method}, 2));
            alg_root_top = rt_base;
            return ret_237;
            alg_hold_top = rh_623;
        }
    }
    alg_hold_top = rh_621;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVthis}, 1)))) {
        Value ret_238 = alg_hold(alg_new(k_thisexpr, (Value[]){alg_hold(alg_invoke(v_this, "Previous", NULL, 0))}, 1));
        alg_root_top = rt_base;
        return ret_238;
    }
    alg_hold_top = rh_621;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVidentifier}, 1)))) {
        {
            int32_t rh_624 = alg_hold_top;
            Value ret_239 = alg_hold(alg_new(k_variableexpr, (Value[]){alg_hold(alg_invoke(v_this, "Previous", NULL, 0))}, 1));
            alg_root_top = rt_base;
            return ret_239;
            alg_hold_top = rh_624;
        }
    }
    alg_hold_top = rh_621;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Match", (Value[]){e_tokentype_tokenVleftVparen}, 1)))) {
        {
            int32_t rh_625 = alg_hold_top;
            (void)((v_theexpr = alg_hold(alg_invoke(v_this, "Expression", NULL, 0))));
            alg_hold_top = rh_625;
            (void)(alg_hold(alg_invoke(v_this, "Consume", (Value[]){e_tokentype_tokenVrightVparen, alg_literal("Expect ')' after expression.")}, 2)));
            alg_hold_top = rh_625;
            Value ret_240 = alg_hold(alg_new(k_groupingexpr, (Value[]){v_theexpr}, 1));
            alg_root_top = rt_base;
            return ret_240;
            alg_hold_top = rh_625;
        }
    }
    alg_hold_top = rh_621;
    alg_raise(alg_hold(alg_invoke(v_this, "Error", (Value[]){alg_hold(alg_invoke(v_this, "Peek", NULL, 0)), alg_literal("Expect expression!")}, 2)));
    alg_hold_top = rh_621;
    Value ret_241 = alg_nil();
    alg_root_top = rt_base;
    return ret_241;
}

static Value m_parser_match_1_tokentype(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thetype = alg_widen(args[0], "TokenType");
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    int32_t rh_626 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_thetype}, 1)))) {
        {
            int32_t rh_627 = alg_hold_top;
            (void)(alg_hold(alg_invoke(v_this, "Advance", NULL, 0)));
            alg_hold_top = rh_627;
            Value ret_242 = alg_bool(true);
            alg_root_top = rt_base;
            return ret_242;
            alg_hold_top = rh_627;
        }
    }
    alg_hold_top = rh_626;
    Value ret_243 = alg_bool(false);
    alg_root_top = rt_base;
    return ret_243;
    alg_hold_top = rh_626;
    Value ret_244 = alg_nil();
    alg_root_top = rt_base;
    return ret_244;
}

static Value m_parser_error_2_token_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thetoken = alg_widen(args[0], "Token");
    (void)v_thetoken;
    alg_root(&v_thetoken, 1);
    Value v_message = alg_widen(args[1], "String");
    (void)v_message;
    alg_root(&v_message, 1);
    int32_t rh_628 = alg_hold_top;
    (void)(alg_hold(alg_invoke(alg_singleton(k_console), "Error", (Value[]){v_thetoken, v_message}, 2)));
    alg_hold_top = rh_628;
    Value ret_245 = v_message;
    alg_root_top = rt_base;
    return ret_245;
    alg_hold_top = rh_628;
    Value ret_246 = alg_nil();
    alg_root_top = rt_base;
    return ret_246;
}

static Value m_parser_consume_2_tokentype_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_typeoftoken = alg_widen(args[0], "TokenType");
    (void)v_typeoftoken;
    alg_root(&v_typeoftoken, 1);
    Value v_message = alg_widen(args[1], "String");
    (void)v_message;
    alg_root(&v_message, 1);
    int32_t rh_629 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "Check", (Value[]){v_typeoftoken}, 1)))) {
        Value ret_247 = alg_hold(alg_invoke(v_this, "Advance", NULL, 0));
        alg_root_top = rt_base;
        return ret_247;
    }
    alg_hold_top = rh_629;
    alg_raise(alg_hold((q_0 = alg_hold(alg_invoke(v_this, "Previous", NULL, 0)), alg_invoke(v_this, "Error", (Value[]){q_0, v_message}, 2))));
    alg_hold_top = rh_629;
    Value ret_248 = alg_nil();
    alg_root_top = rt_base;
    return ret_248;
}

static Value m_parser_check_1_tokentype(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_thetype = alg_widen(args[0], "TokenType");
    (void)v_thetype;
    alg_root(&v_thetype, 1);
    int32_t rh_630 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_invoke(v_this, "IsAtEnd", NULL, 0)))) {
        Value ret_249 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_249;
    }
    alg_hold_top = rh_630;
    Value ret_250 = alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Peek", NULL, 0)), "TypeOfToken")), alg_equal(q_0, v_thetype)));
    alg_root_top = rt_base;
    return ret_250;
    alg_hold_top = rh_630;
    Value ret_251 = alg_nil();
    alg_root_top = rt_base;
    return ret_251;
}

static Value m_parser_checkword_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_word = alg_widen(args[0], "String");
    (void)v_word;
    alg_root(&v_word, 1);
    int32_t rh_631 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "Check", (Value[]){e_tokentype_tokenVidentifier}, 1)))))) {
        Value ret_252 = alg_bool(false);
        alg_root_top = rt_base;
        return ret_252;
    }
    alg_hold_top = rh_631;
    Value ret_253 = alg_hold((q_0 = alg_hold(alg_to_lower(alg_hold(alg_str(alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Peek", NULL, 0)), "Lexeme")))))), alg_equal(q_0, v_word)));
    alg_root_top = rt_base;
    return ret_253;
    alg_hold_top = rh_631;
    Value ret_254 = alg_nil();
    alg_root_top = rt_base;
    return ret_254;
}

static Value m_parser_advance_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_632 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_not(alg_hold(alg_invoke(v_this, "IsAtEnd", NULL, 0)))))) {
        (void)(alg_set_property(v_this, "Current", alg_hold(alg_add(alg_property(v_this, "Current"), alg_int(1)))));
    }
    alg_hold_top = rh_632;
    Value ret_255 = alg_hold(alg_invoke(v_this, "Previous", NULL, 0));
    alg_root_top = rt_base;
    return ret_255;
    alg_hold_top = rh_632;
    Value ret_256 = alg_nil();
    alg_root_top = rt_base;
    return ret_256;
}

static Value m_parser_isatend_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_633 = alg_hold_top;
    Value ret_257 = alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Peek", NULL, 0)), "TypeOfToken")), alg_equal(q_0, e_tokentype_eof)));
    alg_root_top = rt_base;
    return ret_257;
    alg_hold_top = rh_633;
    Value ret_258 = alg_nil();
    alg_root_top = rt_base;
    return ret_258;
}

static Value m_parser_peek_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_634 = alg_hold_top;
    Value ret_259 = alg_hold(alg_subscript_get(alg_property(v_this, "Tokens"), alg_property(v_this, "Current")));
    alg_root_top = rt_base;
    return ret_259;
    alg_hold_top = rh_634;
    Value ret_260 = alg_nil();
    alg_root_top = rt_base;
    return ret_260;
}

static Value m_parser_peeknext_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_635 = alg_hold_top;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_add(alg_property(v_this, "Current"), alg_int(1))), alg_greater_equal(q_0, alg_hold(alg_property(alg_property(v_this, "Tokens"), "Length"))))))) {
        Value ret_261 = alg_hold((q_1 = alg_hold(alg_property(v_this, "Tokens")), alg_subscript_get(q_1, alg_hold(alg_subtract(alg_hold(alg_property(alg_property(v_this, "Tokens"), "Length")), alg_int(1))))));
        alg_root_top = rt_base;
        return ret_261;
    }
    alg_hold_top = rh_635;
    Value ret_262 = alg_hold((q_2 = alg_hold(alg_property(v_this, "Tokens")), alg_subscript_get(q_2, alg_hold(alg_add(alg_property(v_this, "Current"), alg_int(1))))));
    alg_root_top = rt_base;
    return ret_262;
    alg_hold_top = rh_635;
    Value ret_263 = alg_nil();
    alg_root_top = rt_base;
    return ret_263;
}

static Value m_parser_previous_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_636 = alg_hold_top;
    Value ret_264 = alg_hold((q_0 = alg_hold(alg_property(v_this, "Tokens")), alg_subscript_get(q_0, alg_hold(alg_subtract(alg_property(v_this, "Current"), alg_int(1))))));
    alg_root_top = rt_base;
    return ret_264;
    alg_hold_top = rh_636;
    Value ret_265 = alg_nil();
    alg_root_top = rt_base;
    return ret_265;
}

static Value *roots_Parser[] = {
    &fn_readwholefile,
    &v_moduleVfolders,
    &fn_setmodulefolders,
    &fn_folderof,
    &fn_libraryfolders,
    &k_parser,
};

void init_Parser(void) {
    alg_roots(roots_Parser, 6);
    k_parser = alg_class("Parser", alg_nil());
    fn_readwholefile = alg_closure("ReadWholeFile", f_readwholefile, NULL, 0, 1, t_f_readwholefile);
    fn_setmodulefolders = alg_closure("SetModuleFolders", f_setmodulefolders, NULL, 0, 1, t_f_setmodulefolders);
    fn_folderof = alg_closure("FolderOf", f_folderof, NULL, 0, 1, t_f_folderof);
    fn_libraryfolders = alg_closure("LibraryFolders", f_libraryfolders, NULL, 0, 0, NULL);
    alg_class_field(k_parser, "Tokens", "List");
    alg_class_field(k_parser, "Current", "Integer");
    alg_class_field(k_parser, "FileName", "String");
    alg_class_field(k_parser, "Loaded", "Map");
    alg_class_field(k_parser, "Claimed", "Map");
    alg_class_field(k_parser, "PrivateNames", "List");
    alg_class_field(k_parser, "InPrivateSection", "Boolean");
    alg_class_field(k_parser, "ClassPrivates", "List");
    alg_class_field(k_parser, "LoopDepth", "Integer");
    alg_class_field(k_parser, "InProcedure", "Boolean");
    alg_class_field(k_parser, "SubprogramDepth", "Integer");
    alg_class_field(k_parser, "LastGeneric", "String");
    alg_class_field(k_parser, "PendingLabel", "String");
    alg_class_field(k_parser, "LoopLabels", "List");
    alg_class_field(k_parser, "OuterLoops", "List");
    alg_class_initializer(k_parser, i_parser);
    alg_class_method(k_parser, "EnterBody", m_parser_enterbody_0, 0, NULL);
    alg_class_method(k_parser, "LeaveBody", m_parser_leavebody_0, 0, NULL);
    alg_class_method(k_parser, "Init", m_parser_init_1_list, 1, t_parser_init_1_list);
    alg_class_method(k_parser, "UnitHeader", m_parser_unitheader_0, 0, NULL);
    alg_class_method(k_parser, "ClaimUnit", m_parser_claimunit_2_token_string, 2, t_parser_claimunit_2_token_string);
    alg_class_method(k_parser, "UnitStem", m_parser_unitstem_1_string, 1, t_parser_unitstem_1_string);
    alg_class_method(k_parser, "Parse", m_parser_parse_0, 0, NULL);
    alg_class_method(k_parser, "Statement", m_parser_statement_0, 0, NULL);
    alg_class_method(k_parser, "StatementBody", m_parser_statementbody_0, 0, NULL);
    alg_class_method(k_parser, "CaseStatement", m_parser_casestatement_0, 0, NULL);
    alg_class_method(k_parser, "Equals", m_parser_equals_0, 0, NULL);
    alg_class_method(k_parser, "Either", m_parser_either_0, 0, NULL);
    alg_class_method(k_parser, "BodyStatement", m_parser_bodystatement_0, 0, NULL);
    alg_class_method(k_parser, "IsCollectionType", m_parser_iscollectiontype_1_string, 1, t_parser_iscollectiontype_1_string);
    alg_class_method(k_parser, "IfStatement", m_parser_ifstatement_0, 0, NULL);
    alg_class_method(k_parser, "ForStatement", m_parser_forstatement_0, 0, NULL);
    alg_class_method(k_parser, "WhileStatement", m_parser_whilestatement_0, 0, NULL);
    alg_class_method(k_parser, "ReturnStatement", m_parser_returnstatement_0, 0, NULL);
    alg_class_method(k_parser, "RecordPrivate", m_parser_recordprivate_1, 1, t_parser_recordprivate_1);
    alg_class_method(k_parser, "ResolveModule", m_parser_resolvemodule_2_token_string, 2, t_parser_resolvemodule_2_token_string);
    alg_class_method(k_parser, "UsesStatement", m_parser_usesstatement_0, 0, NULL);
    alg_class_method(k_parser, "ConstDeclaration", m_parser_constdeclaration_0, 0, NULL);
    alg_class_method(k_parser, "MatchVisibility", m_parser_matchvisibility_0, 0, NULL);
    alg_class_method(k_parser, "IsDeclarationSection", m_parser_isdeclarationsection_0, 0, NULL);
    alg_class_method(k_parser, "IsNextSection", m_parser_isnextsection_0, 0, NULL);
    alg_class_method(k_parser, "DeclarationSection", m_parser_declarationsection_1_boolean, 1, t_parser_declarationsection_1_boolean);
    alg_class_method(k_parser, "ReadDeclarationSections", m_parser_readdeclarationsections_1_list, 1, t_parser_readdeclarationsections_1_list);
    alg_class_method(k_parser, "ReadDeclarationSections", m_parser_readdeclarationsections_2_list_boolean, 2, t_parser_readdeclarationsections_2_list_boolean);
    alg_class_method(k_parser, "ForInStatement", m_parser_forinstatement_1_token, 1, t_parser_forinstatement_1_token);
    alg_class_method(k_parser, "BreakStatement", m_parser_breakstatement_0, 0, NULL);
    alg_class_method(k_parser, "LabelStatement", m_parser_labelstatement_0, 0, NULL);
    alg_class_method(k_parser, "TakeLabel", m_parser_takelabel_0, 0, NULL);
    alg_class_method(k_parser, "EnclosingLoop", m_parser_enclosingloop_1_string, 1, t_parser_enclosingloop_1_string);
    alg_class_method(k_parser, "JumpLabel", m_parser_jumplabel_2_token_string, 2, t_parser_jumplabel_2_token_string);
    alg_class_method(k_parser, "ContinueStatement", m_parser_continuestatement_0, 0, NULL);
    alg_class_method(k_parser, "OperatorToken", m_parser_operatortoken_0, 0, NULL);
    alg_class_method(k_parser, "ParseOperator", m_parser_parseoperator_0, 0, NULL);
    alg_class_method(k_parser, "ParseProperty", m_parser_parseproperty_0, 0, NULL);
    alg_class_method(k_parser, "GotoStatement", m_parser_gotostatement_0, 0, NULL);
    alg_class_method(k_parser, "RaiseStatement", m_parser_raisestatement_0, 0, NULL);
    alg_class_method(k_parser, "TryStatement", m_parser_trystatement_0, 0, NULL);
    alg_class_method(k_parser, "VarDeclaration", m_parser_vardeclaration_0, 0, NULL);
    alg_class_method(k_parser, "VarDeclaration", m_parser_vardeclaration_1_token, 1, t_parser_vardeclaration_1_token);
    alg_class_method(k_parser, "ExpressionStatement", m_parser_expressionstatement_0, 0, NULL);
    alg_class_method(k_parser, "IsCarrierDeclaration", m_parser_iscarrierdeclaration_0, 0, NULL);
    alg_class_method(k_parser, "CarrierDeclaration", m_parser_carrierdeclaration_0, 0, NULL);
    alg_class_method(k_parser, "IsExtensionDeclaration", m_parser_isextensiondeclaration_0, 0, NULL);
    alg_class_method(k_parser, "ExtensionDeclaration", m_parser_extensiondeclaration_0, 0, NULL);
    alg_class_method(k_parser, "ParseFunction", m_parser_parsefunction_2_string_boolean, 2, t_parser_parsefunction_2_string_boolean);
    alg_class_method(k_parser, "RefusedSingle", m_parser_refusedsingle_2_token_string, 2, t_parser_refusedsingle_2_token_string);
    alg_class_method(k_parser, "GenericType", m_parser_generictype_0, 0, NULL);
    alg_class_method(k_parser, "WrittenType", m_parser_writtentype_1_string, 1, t_parser_writtentype_1_string);
    alg_class_method(k_parser, "RefuseSingles", m_parser_refusesingles_3_token_list_string, 3, t_parser_refusesingles_3_token_list_string);
    alg_class_method(k_parser, "ParameterType", m_parser_parametertype_0, 0, NULL);
    alg_class_method(k_parser, "Block", m_parser_block_0, 0, NULL);
    alg_class_method(k_parser, "Assignment", m_parser_assignment_0, 0, NULL);
    alg_class_method(k_parser, "ParseOr", m_parser_parseor_0, 0, NULL);
    alg_class_method(k_parser, "ParseAnd", m_parser_parseand_0, 0, NULL);
    alg_class_method(k_parser, "Expression", m_parser_expression_0, 0, NULL);
    alg_class_method(k_parser, "Declaration", m_parser_declaration_0, 0, NULL);
    alg_class_method(k_parser, "IsTestBlock", m_parser_istestblock_0, 0, NULL);
    alg_class_method(k_parser, "TestDeclaration", m_parser_testdeclaration_0, 0, NULL);
    alg_class_method(k_parser, "EnumDeclaration", m_parser_enumdeclaration_0, 0, NULL);
    alg_class_method(k_parser, "SubrangeDeclaration", m_parser_subrangedeclaration_1_token, 1, t_parser_subrangedeclaration_1_token);
    alg_class_method(k_parser, "SubrangeBound", m_parser_subrangebound_0, 0, NULL);
    alg_class_method(k_parser, "ClassDeclaration", m_parser_classdeclaration_0, 0, NULL);
    alg_class_method(k_parser, "ClassDeclaration", m_parser_classdeclaration_1_string, 1, t_parser_classdeclaration_1_string);
    alg_class_method(k_parser, "Equality", m_parser_equality_0, 0, NULL);
    alg_class_method(k_parser, "Comparison", m_parser_comparison_0, 0, NULL);
    alg_class_method(k_parser, "BitOr", m_parser_bitor_0, 0, NULL);
    alg_class_method(k_parser, "BitXor", m_parser_bitxor_0, 0, NULL);
    alg_class_method(k_parser, "BitAnd", m_parser_bitand_0, 0, NULL);
    alg_class_method(k_parser, "Term", m_parser_term_0, 0, NULL);
    alg_class_method(k_parser, "Factor", m_parser_factor_0, 0, NULL);
    alg_class_method(k_parser, "Unary", m_parser_unary_0, 0, NULL);
    alg_class_method(k_parser, "CollectionLiteral", m_parser_collectionliteral_0, 0, NULL);
    alg_class_method(k_parser, "Call", m_parser_call_0, 0, NULL);
    alg_class_method(k_parser, "FinishCall", m_parser_finishcall_1_expr, 1, t_parser_finishcall_1_expr);
    alg_class_method(k_parser, "Argument", m_parser_argument_2_list_list, 2, t_parser_argument_2_list_list);
    alg_class_method(k_parser, "Primary", m_parser_primary_0, 0, NULL);
    alg_class_method(k_parser, "Match", m_parser_match_1_tokentype, 1, t_parser_match_1_tokentype);
    alg_class_method(k_parser, "Error", m_parser_error_2_token_string, 2, t_parser_error_2_token_string);
    alg_class_method(k_parser, "Consume", m_parser_consume_2_tokentype_string, 2, t_parser_consume_2_tokentype_string);
    alg_class_method(k_parser, "Check", m_parser_check_1_tokentype, 1, t_parser_check_1_tokentype);
    alg_class_method(k_parser, "CheckWord", m_parser_checkword_1_string, 1, t_parser_checkword_1_string);
    alg_class_method(k_parser, "Advance", m_parser_advance_0, 0, NULL);
    alg_class_method(k_parser, "IsAtEnd", m_parser_isatend_0, 0, NULL);
    alg_class_method(k_parser, "Peek", m_parser_peek_0, 0, NULL);
    alg_class_method(k_parser, "PeekNext", m_parser_peeknext_0, 0, NULL);
    alg_class_method(k_parser, "Previous", m_parser_previous_0, 0, NULL);
    int32_t rh_369 = alg_hold_top;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    v_moduleVfolders = alg_hold(alg_hold(alg_list()));
    d_moduleVfolders = true;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
    alg_hold_top = rh_369;
}
