/* Generated from Algol-24.  Do not edit. */
#ifndef ALG_TYPECHECKER_H
#define ALG_TYPECHECKER_H

#include "algol.h"

Value f_foldedbuiltins(Value **cells, Value *args, int32_t count);
Value f_rejects(Value **cells, Value *args, int32_t count);
Value f_candidates(Value **cells, Value *args, int32_t count);
Value f_memberwarnings(Value **cells, Value *args, int32_t count);
extern Value k_typelookup;
extern Value fn_foldedbuiltins;
extern Value v_builtinVnames;
extern bool d_builtinVnames;
extern Value k_typechecker;
extern Value fn_rejects;
extern Value fn_candidates;
extern Value fn_memberwarnings;
extern Value v_hider;
extern bool d_hider;
void init_TypeChecker(void);

#endif
