/* Generated from Algol-24.  Do not edit. */
#include "Environment.h"
#include "Token.h"
#include "TokenType.h"

static ALG_PER_CARRIER Value or_slots[1];

Value k_environment;
static const char *t_environment_markambiguous_2_string_string[] = { "Name : String", "Owners : String" };
static const char *t_environment_raiseambiguousimport_2_string_string[] = { "Name : String", "Display : String" };
static const char *t_environment_isexported_1_string[] = { "Name : String" };
static const char *t_environment_ownerof_2_string_string[] = { "Name : String", "Display : String" };
static const char *t_environment_define_2_string[] = { "Name : String", "Value : Any" };
static const char *t_environment_assign_2_token[] = { "Name : Token", "Value : Any" };
static const char *t_environment_get_1_token[] = { "Name : Token" };
static const char *t_environment_getat_2_integer_string[] = { "Distance : Integer", "Name : String" };
static const char *t_environment_assignat_3_integer_token[] = { "Distance : Integer", "Name : Token", "Value : Any" };
static const char *t_environment_ancestor_1_integer[] = { "Distance : Integer" };

static Value i_environment(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_set_property(v_this, "Values", alg_nil());
    alg_set_property(v_this, "Enclosing", alg_nil());
    alg_set_property(v_this, "Imports", alg_nil());
    alg_set_property(v_this, "Exports", alg_nil());
    alg_set_property(v_this, "UnitName", alg_nil());
    alg_set_property(v_this, "Ambiguous", alg_nil());
    alg_root_top = rt_base;
    return alg_nil();
}

static Value m_environment_init_0(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    int32_t rh_94 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(v_this), alg_set_property(q_0, "Values", alg_hold(alg_map())))));
    alg_hold_top = rh_94;
    (void)(alg_hold(alg_set_property(v_this, "Enclosing", alg_widen(alg_nil(), "Environment"))));
    alg_hold_top = rh_94;
    (void)(alg_hold((q_1 = alg_hold(v_this), alg_set_property(q_1, "Imports", alg_hold(alg_list())))));
    alg_hold_top = rh_94;
    (void)(alg_hold(alg_set_property(v_this, "Exports", alg_widen(alg_nil(), "Set"))));
    alg_hold_top = rh_94;
    (void)(alg_hold(alg_set_property(v_this, "UnitName", alg_literal(""))));
    alg_hold_top = rh_94;
    (void)(alg_hold(alg_set_property(v_this, "Ambiguous", alg_widen(alg_nil(), "Map"))));
    alg_hold_top = rh_94;
    Value ret_0 = alg_nil();
    alg_root_top = rt_base;
    return ret_0;
}

static Value m_environment_markambiguous_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_owners = alg_widen(args[1], "String");
    (void)v_owners;
    alg_root(&v_owners, 1);
    int32_t rh_95 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Ambiguous"), alg_nil())))) {
        (void)(alg_set_property(v_this, "Ambiguous", alg_hold(alg_map())));
    }
    alg_hold_top = rh_95;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Ambiguous")), q_1 = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1)), alg_invoke(q_0, "Put", (Value[]){q_1, v_owners}, 2))));
    alg_hold_top = rh_95;
    (void)(alg_hold((q_2 = alg_hold(alg_property(v_this, "Values")), alg_invoke(q_2, "Remove", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))));
    alg_hold_top = rh_95;
    Value ret_1 = alg_nil();
    alg_root_top = rt_base;
    return ret_1;
}

static Value m_environment_raiseambiguousimport_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_display = alg_widen(args[1], "String");
    (void)v_display;
    alg_root(&v_display, 1);
    int32_t rh_96 = alg_hold_top;
    Value v_owners = alg_nil();
    (void)v_owners;
    alg_root(&v_owners, 1);
    alg_hold_top = rh_96;
    Value v_seen = alg_nil();
    (void)v_seen;
    alg_root(&v_seen, 1);
    alg_hold_top = rh_96;
    (void)((v_owners = alg_literal("")));
    alg_hold_top = rh_96;
    (void)((v_seen = alg_hold(alg_set())));
    alg_hold_top = rh_96;
    {
        int32_t rt_97 = alg_root_top;
        Value loop_2 = alg_iterable(alg_property(v_this, "Imports"));
        (void)loop_2;
        alg_root(&loop_2, 1);
        for (int32_t at_2 = 0; alg_iterable_more(loop_2, at_2); at_2++) {
            alg_safe_point();
            int32_t rt_98 = alg_root_top;
            Value v_import = alg_iterable_at(loop_2, at_2);
            (void)v_import;
            alg_root(&v_import, 1);
            {
                int32_t rt_99 = alg_root_top;
                int32_t rh_100 = alg_hold_top;
                Value v_themodule = alg_cast_class(v_import, k_environment, "Environment");
                (void)v_themodule;
                alg_root(&v_themodule, 1);
                alg_hold_top = rh_100;
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(v_themodule, "Values")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))) {
                    if (alg_truthy(alg_hold(alg_invoke(v_themodule, "IsExported", (Value[]){v_name}, 1)))) {
                        if (alg_truthy(alg_hold(alg_not(alg_hold((q_1 = alg_hold(v_seen), alg_invoke(q_1, "Contains", (Value[]){alg_hold(alg_property(v_themodule, "UnitName"))}, 1))))))) {
                            {
                                int32_t rh_101 = alg_hold_top;
                                (void)(alg_hold((q_2 = alg_hold(v_seen), alg_invoke(q_2, "Add", (Value[]){alg_hold(alg_property(v_themodule, "UnitName"))}, 1))));
                                alg_hold_top = rh_101;
                                if (alg_truthy(alg_hold(alg_equal(v_owners, alg_literal(""))))) {
                                    (void)((v_owners = alg_hold(alg_property(v_themodule, "UnitName"))));
                                } else {
                                    (void)((v_owners = alg_hold((q_3 = alg_hold(alg_add(v_owners, alg_literal(" or "))), alg_add(q_3, alg_hold(alg_property(v_themodule, "UnitName")))))));
                                }
                                alg_hold_top = rh_101;
                            }
                        }
                    }
                }
                alg_hold_top = rh_100;
                alg_root_top = rt_99;
            }
            alg_root_top = rt_98;
        }
        alg_root_top = rt_97;
    }
    alg_hold_top = rh_96;
    alg_raise(alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(v_display)))), alg_literal("' is ambiguous: "))), alg_add(q_4, v_owners))), alg_char_value(46))));
    alg_hold_top = rh_96;
    Value ret_3 = alg_nil();
    alg_root_top = rt_base;
    return ret_3;
}

static Value m_environment_isexported_1_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_102 = alg_hold_top;
    if (alg_truthy(alg_hold(alg_equal(alg_property(v_this, "Exports"), alg_nil())))) {
        Value ret_4 = alg_bool(true);
        alg_root_top = rt_base;
        return ret_4;
    }
    alg_hold_top = rh_102;
    Value ret_5 = alg_hold((q_0 = alg_hold(alg_property(v_this, "Exports")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1)));
    alg_root_top = rt_base;
    return ret_5;
    alg_hold_top = rh_102;
    Value ret_6 = alg_nil();
    alg_root_top = rt_base;
    return ret_6;
}

static Value m_environment_ownerof_2_string_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_display = alg_widen(args[1], "String");
    (void)v_display;
    alg_root(&v_display, 1);
    int32_t rh_103 = alg_hold_top;
    Value v_found = alg_nil();
    (void)v_found;
    alg_root(&v_found, 1);
    alg_hold_top = rh_103;
    (void)((v_found = alg_widen(alg_nil(), "Environment")));
    alg_hold_top = rh_103;
    {
        int32_t rt_104 = alg_root_top;
        Value loop_7 = alg_iterable(alg_property(v_this, "Imports"));
        (void)loop_7;
        alg_root(&loop_7, 1);
        for (int32_t at_7 = 0; alg_iterable_more(loop_7, at_7); at_7++) {
            alg_safe_point();
            int32_t rt_105 = alg_root_top;
            Value v_import = alg_iterable_at(loop_7, at_7);
            (void)v_import;
            alg_root(&v_import, 1);
            {
                int32_t rt_106 = alg_root_top;
                int32_t rh_107 = alg_hold_top;
                Value v_themodule = alg_cast_class(v_import, k_environment, "Environment");
                (void)v_themodule;
                alg_root(&v_themodule, 1);
                alg_hold_top = rh_107;
                if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(v_themodule, "Values")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1))))) {
                    if (alg_truthy(alg_hold(alg_invoke(v_themodule, "IsExported", (Value[]){v_name}, 1)))) {
                        {
                            int32_t rh_108 = alg_hold_top;
                            if (alg_truthy(alg_hold((or_slots[0] = alg_hold(alg_not_equal(v_found, alg_nil())), !alg_truthy(or_slots[0]) ? or_slots[0] : alg_hold(alg_not_equal(v_themodule, v_found)))))) {
                                (void)(alg_hold(alg_invoke(v_this, "RaiseAmbiguousImport", (Value[]){v_name, v_display}, 2)));
                            }
                            alg_hold_top = rh_108;
                            (void)((v_found = v_themodule));
                            alg_hold_top = rh_108;
                        }
                    }
                }
                alg_hold_top = rh_107;
                alg_root_top = rt_106;
            }
            alg_root_top = rt_105;
        }
        alg_root_top = rt_104;
    }
    alg_hold_top = rh_103;
    Value ret_8 = v_found;
    alg_root_top = rt_base;
    return ret_8;
    alg_hold_top = rh_103;
    Value ret_9 = alg_nil();
    alg_root_top = rt_base;
    return ret_9;
}

static Value m_environment_define_2_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_value = args[1];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_109 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(v_this, "Values")), q_1 = alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1)), alg_invoke(q_0, "Put", (Value[]){q_1, v_value}, 2))));
    alg_hold_top = rh_109;
    Value ret_10 = alg_nil();
    alg_root_top = rt_base;
    return ret_10;
}

static Value m_environment_assign_2_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6, q_7, q_8;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_value = args[1];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_110 = alg_hold_top;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(v_this, "Values")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))) {
        {
            int32_t rh_111 = alg_hold_top;
            (void)(alg_hold((q_1 = alg_hold(alg_property(v_this, "Values")), q_2 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1)), alg_invoke(q_1, "Put", (Value[]){q_2, v_value}, 2))));
            alg_hold_top = rh_111;
            Value ret_11 = alg_nil();
            alg_root_top = rt_base;
            return ret_11;
            alg_hold_top = rh_111;
        }
    }
    alg_hold_top = rh_110;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Ambiguous"), alg_nil())))) {
        if (alg_truthy(alg_hold((q_3 = alg_hold(alg_property(v_this, "Ambiguous")), alg_invoke(q_3, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))) {
            alg_raise(alg_hold(alg_add(alg_hold((q_5 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme")))))), alg_literal("' is ambiguous: "))), alg_add(q_5, alg_hold(alg_str(alg_hold((q_4 = alg_hold(alg_property(v_this, "Ambiguous")), alg_invoke(q_4, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1)))))))), alg_char_value(46))));
        }
    }
    alg_hold_top = rh_110;
    Value v_owner = alg_hold((q_6 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1)), alg_invoke(v_this, "OwnerOf", (Value[]){q_6, alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme"))))}, 2)));
    (void)v_owner;
    alg_root(&v_owner, 1);
    alg_hold_top = rh_110;
    if (alg_truthy(alg_hold(alg_not_equal(v_owner, alg_nil())))) {
        {
            int32_t rh_112 = alg_hold_top;
            (void)(alg_hold((q_7 = alg_hold(alg_property((alg_cast_class(v_owner, k_environment, "Environment")), "Values")), q_8 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1)), alg_invoke(q_7, "Put", (Value[]){q_8, v_value}, 2))));
            alg_hold_top = rh_112;
            Value ret_12 = alg_nil();
            alg_root_top = rt_base;
            return ret_12;
            alg_hold_top = rh_112;
        }
    }
    alg_hold_top = rh_110;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Enclosing"), alg_nil())))) {
        {
            int32_t rh_113 = alg_hold_top;
            (void)(alg_hold(alg_invoke(alg_property(v_this, "Enclosing"), "Assign", (Value[]){v_name, v_value}, 2)));
            alg_hold_top = rh_113;
            Value ret_13 = alg_nil();
            alg_root_top = rt_base;
            return ret_13;
            alg_hold_top = rh_113;
        }
    }
    alg_hold_top = rh_110;
    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined variable '"), alg_hold(alg_property(v_name, "Lexeme")))), alg_literal("'."))));
    alg_hold_top = rh_110;
    Value ret_14 = alg_nil();
    alg_root_top = rt_base;
    return ret_14;
}

static Value m_environment_get_1_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1, q_2, q_3, q_4, q_5, q_6;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_name = alg_widen(args[0], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_114 = alg_hold_top;
    if (alg_truthy(alg_hold((q_0 = alg_hold(alg_property(v_this, "Values")), alg_invoke(q_0, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))) {
        {
            int32_t rh_115 = alg_hold_top;
            Value ret_15 = alg_hold((q_1 = alg_hold(alg_property(v_this, "Values")), alg_invoke(q_1, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1)));
            alg_root_top = rt_base;
            return ret_15;
            alg_hold_top = rh_115;
        }
    }
    alg_hold_top = rh_114;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Ambiguous"), alg_nil())))) {
        if (alg_truthy(alg_hold((q_2 = alg_hold(alg_property(v_this, "Ambiguous")), alg_invoke(q_2, "Contains", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1))))) {
            alg_raise(alg_hold(alg_add(alg_hold((q_4 = alg_hold(alg_add(alg_hold(alg_add(alg_char_value(39), alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme")))))), alg_literal("' is ambiguous: "))), alg_add(q_4, alg_hold(alg_str(alg_hold((q_3 = alg_hold(alg_property(v_this, "Ambiguous")), alg_invoke(q_3, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1)))))))), alg_char_value(46))));
        }
    }
    alg_hold_top = rh_114;
    Value v_owner = alg_hold((q_5 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1)), alg_invoke(v_this, "OwnerOf", (Value[]){q_5, alg_hold(alg_str(alg_hold(alg_property(v_name, "Lexeme"))))}, 2)));
    (void)v_owner;
    alg_root(&v_owner, 1);
    alg_hold_top = rh_114;
    if (alg_truthy(alg_hold(alg_not_equal(v_owner, alg_nil())))) {
        Value ret_16 = alg_hold((q_6 = alg_hold(alg_property((alg_cast_class(v_owner, k_environment, "Environment")), "Values")), alg_invoke(q_6, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1))}, 1)));
        alg_root_top = rt_base;
        return ret_16;
    }
    alg_hold_top = rh_114;
    if (alg_truthy(alg_hold(alg_not_equal(alg_property(v_this, "Enclosing"), alg_nil())))) {
        Value ret_17 = alg_hold(alg_invoke(alg_property(v_this, "Enclosing"), "Get", (Value[]){v_name}, 1));
        alg_root_top = rt_base;
        return ret_17;
    }
    alg_hold_top = rh_114;
    alg_raise(alg_hold(alg_add(alg_hold(alg_add(alg_literal("Undefined variable '"), alg_hold(alg_property(v_name, "Lexeme")))), alg_literal("'."))));
    alg_hold_top = rh_114;
    Value ret_18 = alg_nil();
    alg_root_top = rt_base;
    return ret_18;
}

static Value m_environment_getat_2_integer_string(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_distance = alg_widen(args[0], "Integer");
    (void)v_distance;
    alg_root(&v_distance, 1);
    Value v_name = alg_widen(args[1], "String");
    (void)v_name;
    alg_root(&v_name, 1);
    int32_t rh_116 = alg_hold_top;
    Value ret_19 = alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Ancestor", (Value[]){v_distance}, 1)), "Values")), alg_invoke(q_0, "Get", (Value[]){alg_hold(f_foldcase(NULL, (Value[]){v_name}, 1))}, 1)));
    alg_root_top = rt_base;
    return ret_19;
    alg_hold_top = rh_116;
    Value ret_20 = alg_nil();
    alg_root_top = rt_base;
    return ret_20;
}

static Value m_environment_assignat_3_integer_token(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    Value q_0, q_1;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_distance = alg_widen(args[0], "Integer");
    (void)v_distance;
    alg_root(&v_distance, 1);
    Value v_name = alg_widen(args[1], "Token");
    (void)v_name;
    alg_root(&v_name, 1);
    Value v_value = args[2];
    (void)v_value;
    alg_root(&v_value, 1);
    int32_t rh_117 = alg_hold_top;
    (void)(alg_hold((q_0 = alg_hold(alg_property(alg_hold(alg_invoke(v_this, "Ancestor", (Value[]){v_distance}, 1)), "Values")), q_1 = alg_hold(f_foldcase(NULL, (Value[]){alg_hold(alg_property(v_name, "Lexeme"))}, 1)), alg_invoke(q_0, "Put", (Value[]){q_1, v_value}, 2))));
    alg_hold_top = rh_117;
    Value ret_21 = alg_nil();
    alg_root_top = rt_base;
    return ret_21;
}

static Value m_environment_ancestor_1_integer(Value v_this, Value *args, int32_t count) {
    (void)v_this; (void)args; (void)count;
    int32_t rt_base = alg_root_top;
    alg_root(&v_this, 1);
    alg_root(args, count);
    Value v_distance = alg_widen(args[0], "Integer");
    (void)v_distance;
    alg_root(&v_distance, 1);
    int32_t rh_118 = alg_hold_top;
    Value v_env = alg_nil();
    (void)v_env;
    alg_root(&v_env, 1);
    alg_hold_top = rh_118;
    (void)((v_env = alg_cast_class(v_this, k_environment, "Environment")));
    alg_hold_top = rh_118;
    {
        int32_t rt_119 = alg_root_top;
        int32_t rh_120 = alg_hold_top;
        Value v_i = alg_int(0);
        (void)v_i;
        alg_root(&v_i, 1);
        alg_hold_top = rh_120;
        {
            int32_t rh_121 = alg_hold_top;
            for (; (alg_hold_top = rh_121, alg_truthy(alg_hold(alg_less(v_i, v_distance)))); (alg_hold_top = rh_121, (v_i = alg_hold(alg_add(v_i, alg_int(1)))))) {
                alg_safe_point();
                {
                    int32_t rh_122 = alg_hold_top;
                    (void)((v_env = alg_hold(alg_property(v_env, "Enclosing"))));
                    alg_hold_top = rh_122;
                }
            }
        }
        alg_hold_top = rh_120;
        alg_root_top = rt_119;
    }
    alg_hold_top = rh_118;
    Value ret_22 = v_env;
    alg_root_top = rt_base;
    return ret_22;
    alg_hold_top = rh_118;
    Value ret_23 = alg_nil();
    alg_root_top = rt_base;
    return ret_23;
}

static Value *roots_Environment[] = {
    &k_environment,
};

void init_Environment(void) {
    alg_roots(roots_Environment, 1);
    k_environment = alg_class("Environment", alg_nil());
    alg_class_field(k_environment, "Values", "Map");
    alg_class_field(k_environment, "Enclosing", "Environment");
    alg_class_field(k_environment, "Imports", "List");
    alg_class_field(k_environment, "Exports", "Set");
    alg_class_field(k_environment, "UnitName", "String");
    alg_class_field(k_environment, "Ambiguous", "Map");
    alg_class_initializer(k_environment, i_environment);
    alg_class_method(k_environment, "Init", m_environment_init_0, 0, NULL);
    alg_class_method(k_environment, "MarkAmbiguous", m_environment_markambiguous_2_string_string, 2, t_environment_markambiguous_2_string_string);
    alg_class_method(k_environment, "RaiseAmbiguousImport", m_environment_raiseambiguousimport_2_string_string, 2, t_environment_raiseambiguousimport_2_string_string);
    alg_class_method(k_environment, "IsExported", m_environment_isexported_1_string, 1, t_environment_isexported_1_string);
    alg_class_method(k_environment, "OwnerOf", m_environment_ownerof_2_string_string, 2, t_environment_ownerof_2_string_string);
    alg_class_method(k_environment, "Define", m_environment_define_2_string, 2, t_environment_define_2_string);
    alg_class_method(k_environment, "Assign", m_environment_assign_2_token, 2, t_environment_assign_2_token);
    alg_class_method(k_environment, "Get", m_environment_get_1_token, 1, t_environment_get_1_token);
    alg_class_method(k_environment, "GetAt", m_environment_getat_2_integer_string, 2, t_environment_getat_2_integer_string);
    alg_class_method(k_environment, "AssignAt", m_environment_assignat_3_integer_token, 3, t_environment_assignat_3_integer_token);
    alg_class_method(k_environment, "Ancestor", m_environment_ancestor_1_integer, 1, t_environment_ancestor_1_integer);
    int32_t rh_93 = alg_hold_top;
    alg_hold_top = rh_93;
    alg_hold_top = rh_93;
    alg_hold_top = rh_93;
    alg_hold_top = rh_93;
    alg_hold_top = rh_93;
    alg_hold_top = rh_93;
    alg_hold_top = rh_93;
    alg_hold_top = rh_93;
    alg_hold_top = rh_93;
    alg_hold_top = rh_93;
    alg_hold_top = rh_93;
    alg_hold_top = rh_93;
}
