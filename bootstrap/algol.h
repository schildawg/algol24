#ifndef ALGOL_H
#define ALGOL_H

/* WHICH RELEASE THIS HEADER IS, so the body cannot be a different one.
   Encoded major * 10000 + minor * 100 + patch, so 0.2.4 is 204 and it only
   ever increases.

   algol.c and algol.h are a PAIR -- the body uses what the header declares --
   and --compile emits them together.  Nothing stopped a build taking one of
   each: anything that assembles a program out of both the compiler's output
   and a checkout of the compiler itself can, and a project packaging for
   Android did exactly that.  A v0.2.3 body against a 0.1.6 header gave twenty
   cc errors, the first two being 'call to undeclared function alg_collect' and
   'no member named marked in Obj'.  Not one of the twenty said "two
   versions"; they read as a corrupt runtime, and the first guess was a bad
   checkout.

   The _Static_assert in algol.c turns all twenty into one line naming the real
   fault.  It also catches a stale generated directory left by an earlier
   compiler, which is the other way to arrive here.

   ⚠️ NOTHING DERIVES THIS FROM compiler/Release.a24, because both halves of
   the runtime are hand-written and copied verbatim.  spec/spec.sh holds the
   three to each other instead, so bumping the release bumps this too or the
   gate goes red -- which is the whole point, since a version in two places
   with nothing comparing them is what Release.a24 was created to end. */
#define ALG_RUNTIME_VERSION 900001

/* glibc hides POSIX behind a feature test, and -std=c11 asks for it to: the
   flag defines __STRICT_ANSI__, which suppresses the _DEFAULT_SOURCE glibc
   would otherwise assume.  Every build line this project documents says
   -std=c11 -- build.sh's default, the README's line for emitted programs, and
   the Homebrew formula's own test -- so without this, 'realpath' and
   'readlink' are implicitly declared and a fresh clone does not build on a
   current Linux at all.  Measured on gcc 14.4 / glibc 2.41: four errors, two
   of them a char* initialised from an int.

   ⚠️ IT GOES HERE RATHER THAN IN algol.c, and the setjmp guard below is why.
   That guard asks whether POSIX is exposed, so the macro decides which of two
   setjmp variants the program uses -- and generated units call ALG_SETJMP on
   the same jmp_buf the runtime unwinds.  Defining it in algol.c alone would
   give the runtime '_setjmp' while every generated unit kept 'setjmp', which
   is one buffer written and read two ways.  Here, every translation unit
   agrees.

   Harmless where it means nothing: Darwin and the BSDs key on their own
   macros, and the branch below already picks the same variant for them. */
#define _DEFAULT_SOURCE 1

#include <setjmp.h>

#if defined(__APPLE__)  || defined(__FreeBSD__) || defined(__NetBSD__)   \
 || defined(__OpenBSD__) || defined(__DragonFly__)                       \
 || (defined(__GLIBC__) && (defined(__USE_MISC) || defined(__USE_XOPEN)))
#define ALG_SETJMP(buf)       _setjmp(buf)
#define ALG_LONGJMP(buf, val) _longjmp(buf, val)
#elif defined(__MINGW32__) && defined(__x86_64__)
/* ⚠️ mingw-w64's PLAIN setjmp UNWINDS, and that crashed one raise in five.
   <setjmp.h> spells setjmp(b) as _setjmp(b, __builtin_frame_address(0)), and
   a non-null frame makes msvcrt's longjmp walk the stack through RtlUnwind
   rather than restore registers.  At -O2 that walk faulted inside
   RtlVirtualUnwind2 on 10 of 50 runs of conformance/0155 -- intermittent
   because ASLR moves what it trips over, absent at -O0, and absent under gdb,
   which turns ASLR off.  A NULL frame is the non-unwinding form, the one the
   header itself picks under __USE_MINGW_SETJMP_NON_SEH: exactly what
   _setjmp/_longjmp mean on the branch above.  Nothing here relies on the
   unwind -- no C++ frames, no __try -- so there is nothing it was buying. */
#define ALG_SETJMP(buf)       _setjmp(buf, NULL)
#define ALG_LONGJMP(buf, val) longjmp(buf, val)
#else
#define ALG_SETJMP(buf)       setjmp(buf)
#define ALG_LONGJMP(buf, val) longjmp(buf, val)
#endif
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum {
    VAL_NIL,
    VAL_BOOL,
    VAL_INT,
    VAL_DOUBLE,
    VAL_STRING,

    VAL_CHAR,

    VAL_POINTER,

    VAL_OBJ
} ValueType;

typedef enum {
    OBJ_CLASS,
    OBJ_INSTANCE,
    OBJ_ENUM_TYPE,
    OBJ_ENUM,
    OBJ_CLOSURE,

    /* A boxed local: one Value, shared by the frame that declared it and by
       every closure made in that frame [FUN-009, FUN-010].

       ⚠️ IT IS AN OBJECT SO THAT THE COLLECTOR CAN SEE IT.  A cell used to be
       a bare `arena_alloc(sizeof(Value))` with no owning object, so a frame
       that declares a nested subprogram -- which boxes EVERY local,
       conservatively -- leaked one block per local per CALL for the life of
       the process. DEF-40. As an ordinary object it needs no machinery of its
       own: the shadow stack already roots the frame's locals, so `mark_value`
       reaches a cell the way it reaches any other value, and `obj_release`
       hands its body back by size class. That is the bytecode machine's own
       answer, where a cell is a `VmCell` in its heap. */
    OBJ_CELL,

    OBJ_BOUND,

    OBJ_BUILTIN_BOUND,

    OBJ_EXTENSION,

    OBJ_OVERLOADS,

    OBJ_BIGINT,
    OBJ_LIST,
    OBJ_SET,
    OBJ_STACK,
    OBJ_ARRAY,
    OBJ_MAP,
    OBJ_FILE,

    OBJ_BUFFER,

    /* An execution suspended mid-call: its own stack, its own shadow stack of
       roots and its own held temporaries, which is what lets a `Yield` several
       frames below the `Resume` come back to where it stopped. */
    OBJ_COROUTINE,

    /* Not a kind of object: what a RELEASED one is retagged as when poisoning
       is on, so the first use of it faults where the misuse is rather than
       wedging the program three operations later.  See obj_release. */
    OBJ_RELEASED
} ObjType;

/* Every heap object begins with one of these.

   Both bytes cost nothing: ObjType is an enum and every object that follows it
   holds a pointer, so there were already four bytes of padding here for them
   to sit in.  `marked` is the number of the collection that last reached it --
   see `mark_now` in algol.c.

   `dead` says the object is on a free list.  A released object KEEPS its place
   in the registry, because it keeps its place in the arena and may be handed
   out again; without this bit the next collection would find it unmarked and
   release it a second time, putting one block on the free list twice and
   handing it to two owners. */
typedef struct {
    ObjType type;
    uint8_t marked;
    bool    dead;

    /* How many fields an instance has, in the last two bytes of the padding:
       a sweep needs it and may have taken the class first.  Nothing else sets
       it. */
    uint16_t fields;
} Obj;

typedef struct {
    ValueType type;

    int32_t length;

    union {
        bool        boolean;
        int64_t     integer;
        double      number;
        const char *string;
        void       *pointer;
        Obj        *obj;
    };
} Value;

Value alg_nil(void);
Value alg_bool(bool b);
Value alg_int(int64_t i);

Value alg_integer(const char *digits);
Value alg_double(double d);
Value alg_string(const char *s);

/* A STRING LITERAL from generated code, interned by its address so one copy in
   the text heap serves every call.  Only ever called with a C static. */
Value alg_literal(const char *s);

Value alg_string_n(const char *s, int32_t n);
Value alg_char_value(int32_t code);

Value alg_add(Value a, Value b);
Value alg_subtract(Value a, Value b);
Value alg_multiply(Value a, Value b);
Value alg_divide(Value a, Value b);

Value alg_div_int(Value a, Value b);
Value alg_negate(Value a);

Value alg_greater(Value a, Value b);
Value alg_greater_equal(Value a, Value b);
Value alg_less(Value a, Value b);
Value alg_less_equal(Value a, Value b);
Value alg_equal(Value a, Value b);
Value alg_not_equal(Value a, Value b);
Value alg_not(Value a);

bool alg_truthy(Value v);

Value alg_list(void);
Value alg_set(void);
Value alg_set_of(Value items);
Value alg_stack(void);
Value alg_array(Value size);
Value alg_map(void);

Value alg_buffer(Value size);

/* A Buffer's bytes, for C that wants to read them without a call per byte.
 *
 * The same pointer `Buffer.Address` answers, which the language has always
 * given C [RT-022] -- this is the in-process form, so a caller already holding
 * the Value need not go through a Pointer to get at it.
 *
 * ⚠️ BORROWED, not owned, and only as valid as the Buffer.  A Buffer that
 * grows may move its bytes, and `Free` releases them, so a caller re-reads
 * this rather than keeping it: the machine's dispatch loop re-reads it every
 * instruction precisely because entering a frame swaps the chunk.
 *
 * Answers NULL for anything that is not a Buffer, rather than raising, because
 * the one caller is a loop that would rather check than carry a handler. */
const unsigned char *alg_buffer_bytes(Value v);

/* An Array's backing store, for C that wants to index it without a call per
 * element.
 *
 * The companion to alg_buffer_bytes, and there for the same reason: a
 * subscript goes through alg_subscript_get, which tries Map, Buffer, Set,
 * sequence and text in turn before it can index, and the machine's value stack
 * is an Array touched several times per instruction.
 *
 * BORROWED, and only as valid as the Array's capacity.  A List that grows
 * moves its items, so a caller re-reads this rather than keeping it; the
 * machine's stack is allocated once at a fixed size and never grows, which is
 * what makes it safe to touch this way at all.
 *
 * Answers NULL for anything that is not a sequence, so a caller checks rather
 * than carrying a handler. */
Value *alg_array_slots(Value v);

/* Whether a value is a number held INLINE -- an Integer inside a machine word
   or a Double.  Deliberately not true of a bignum, which is an object: this
   exists for fast paths that want the common case and are content to hand
   everything else to the general one. */
static inline bool alg_plain_number(Value v) {
    return v.type == VAL_INT || v.type == VAL_DOUBLE;
}

Value alg_list_keep(Value list, Value item);
Value alg_map_keep(Value map, Value key, Value value);

Value alg_add_item(Value receiver, Value item);
Value alg_put(Value receiver, Value key, Value value);
Value alg_get(Value receiver, Value key);
Value alg_set_at(Value receiver, Value index, Value item);
Value alg_remove(Value receiver, Value key);
Value alg_remove_at(Value receiver, Value index);
Value alg_insert(Value receiver, Value index, Value item);
Value alg_contains(Value receiver, Value item);
Value alg_index_of(Value receiver, Value item);
Value alg_clear(Value receiver);
Value alg_fill(Value receiver, Value item);
Value alg_push(Value receiver, Value item);
Value alg_pop(Value receiver);
Value alg_peek(Value receiver);
Value alg_sort(Value receiver);
Value alg_keys(Value receiver);
Value alg_values(Value receiver);
Value alg_to_list(Value receiver);

Value alg_length(Value v);
Value alg_is_empty(Value v);

Value alg_text_length(Value v);

Value alg_subscript_get(Value target, Value index);
Value alg_subscript_set(Value target, Value index, Value value);
Value alg_in(Value needle, Value haystack);

/* A `for ... in` walks a CURSOR, which is a snapshot for a collection
   [STM-009] and the value itself where it walks lazily [TYP-018] -- a
   coroutine, or an instance whose class declares `Next` and `Current`.  One
   loop shape serves both: `for (at = 0; alg_iterable_more (w, at); at++)`,
   with `at` ignored by a lazy walk and `alg_iterable_more` advancing it.

   It REPLACED a count, which a lazy source cannot answer. */
Value   alg_iterable(Value v);
bool    alg_iterable_more(Value walk, int32_t at);
Value   alg_iterable_at(Value walk, int32_t at);

typedef Value (*AlgMethod)(Value self, Value *args, int32_t count);

Value alg_class(const char *name, Value super);

void  alg_class_super(Value klass, Value super);

void  alg_class_declared(Value klass, const char *name);

/* A declared field and the type written on it, or "" where none was. */
void  alg_class_field(Value klass, const char *name, const char *type);

/* The fields a value's class declares, name -> declared type, parent-first.
   An empty Map for anything that is neither an instance nor a class. */
Value alg_fields(Value v);

/* The methods, or the properties, a class declares ITSELF -- name to a List
   of signatures, each a List of parameter type names.  Its own rather than
   the chain's, because an override replaces where an inherited field does
   not; Parent walks. */
Value alg_methods(Value v);
Value alg_properties(Value v);

/* A member read by a computed name, and a method called by one.  Invoke does
   not reach a property: a property's read IS its call [CLS-017]. */
Value alg_member(Value receiver, Value name);
Value alg_invoke_by_name(Value receiver, Value name, Value args);

/* An instance of a computed type, and a field written by a computed name.  The
   write widens against the type the field's declaration wrote, which is what a
   written assignment does; a property is refused, as the TypeChecker refuses
   the written form. */
Value alg_construct(Value type, Value args);
Value alg_set_member(Value receiver, Value name, Value value);

/* A value's type, as a value: a class answers itself, an instance answers its
   class, nil answers nil, and everything else answers an interned synthetic
   class carrying the type's name. */
Value alg_type_of(Value v);

void  alg_class_method(Value klass, const char *name, AlgMethod fn, int32_t arity,
                       const char **types);
void  alg_class_initializer(Value klass, AlgMethod fn);

void  alg_class_property(Value klass, const char *name, AlgMethod fn);

Value alg_new(Value klass, Value *args, int32_t count);

void  alg_class_is_object(Value klass);
Value alg_singleton(Value klass);

Value alg_enum_type(const char *name);
Value alg_enum_member(Value type, const char *name);

void  alg_subrange(const char *name, const char *low, const char *high);

Value alg_property(Value receiver, const char *name);
Value alg_set_property(Value receiver, const char *name, Value value);
Value alg_invoke(Value receiver, const char *name, Value *args, int32_t count);

Value alg_bound_from(Value klass, Value receiver, const char *name);

Value alg_invoke_from(Value klass, Value receiver, const char *name, Value *args, int32_t count);

/* Extension functions [FUN-015].  A call written 'x.f (...)' where 'f' is not a
   member of x may mean 'f (x, ...)', and which it means is decided HERE rather
   than at emit time, because the checker is gradual and a receiver's type is
   often unknown until it holds a value [EXP-022].

   The emitter passes the extension as the value its name evaluates to -- a
   closure, or the overload set where the name is overloaded -- so selection
   among several of one name is the selection alg_call already does, with the
   receiver as the first argument.

   alg_responds asks by NAME and not by signature, which is what the rule
   requires: a receiver carrying an 'f' of another arity still takes the member,
   and the call then fails on its arity rather than quietly reaching past it. */
bool  alg_responds(Value receiver, const char *name);
Value alg_extension(Value receiver, Value target);

Value alg_invoke_or(Value receiver, const char *name, Value *args, int32_t count,
                    Value extension);
Value alg_invoke_or_named(Value receiver, const char *name, Value *args, int32_t count,
                          const char **names, Value extension);

/* 'x.f' with no call after it, which answers the extension bound to x -- the
   same thing reading a method off an instance answers [FUN-011]. */
Value alg_property_or(Value receiver, const char *name, Value extension);

/* ⚠️ `cells` IS AN ARRAY OF CELLS AND WAS AN ARRAY OF POINTERS TO VALUES.  A
   cell is an object now, so a captured one travels as an ordinary Value and
   `alg_cell_get` reads it -- which is what made a boxed local collectable
   (DEF-40).  This signature is the contract `vm/dispatch.c` calls Algol-24
   handlers through, so `vm/dispatch.sh` regenerates against it; anything else
   holding a copy of this convention has to move with it. */
typedef Value (*AlgFunction)(Value *cells, Value *args, int32_t count);

/* A BUILT-IN HELD AS A VALUE [FUN-011].  A built-in's name without parentheses
   is a value like any subprogram's, and reading one answers a callable that
   reaches the very same alg_* function a direct call reaches -- not a second
   implementation that would have to agree with the first forever.

   INTERNED BY NAME, and that is not an optimisation: these compare by identity
   [VAL-011], so 'Length = Length' is true only if both reads answer one object.
   The emitter calls this at every read and the first call for a name wins; the
   fn, arity and types are the emitter's own table either way, so a later caller
   passing the same name necessarily passes the same rest.

   Interning in the RUNTIME rather than in a generated unit is what makes the
   identity hold across units: a static per unit would make a Length read in one
   unit a different object from one read in another, where the interpreter keeps
   a single native per name in the environment every file encloses. */
Value alg_builtin(const char *name, AlgFunction fn, int32_t arity, const char **types);

/* A boxed local, whose layout is public here for the reason `Obj`'s is: the
   two accessors below are on the hot path of every boxing frame, and a call
   per cell read would be paid by code that only wanted an indirection.

   ⚠️ THE FRAME AND ITS CLOSURES SHARE THE OBJECT, which is the whole of what
   boxing is for [FUN-009, FUN-010]: capture is by reference, a captured
   variable outlives the call, and each call gets a fresh set.  All three fall
   out of the cell being a heap object that both the declaring frame's local
   and the closure's `cells` array name.

   ⚠️ AND A CELL IS NEVER NIL-CHECKED HERE.  A cell is made by the declaration
   that boxes it, before anything can read it, so a `Value` holding one always
   holds an OBJ_CELL -- which is why these do not test the tag.  A cell read
   through the WRONG slot is an emitter bug and shows up as a wrong answer
   rather than a crash, exactly as reading the wrong local would. */
typedef struct {
    Obj   obj;
    Value held;
} ObjCell;

static inline Value alg_cell_get(Value cell) {
    return ((ObjCell *)cell.obj)->held;
}

/* Whether a collection is marking, between the stops it marks in.  Read
   relaxed: it is a hint, settled for every carrier by the stop that sets it. */
extern int32_t alg_marking;

/* What a store is about to lose, told to a collection that is marking.
 *
 * ⚠️ EVERY STORE THAT OVERWRITES OR REMOVES A VALUE IN AN OBJECT MUST SAY SO
 * WHILE ONE IS MARKING.  A collection marks in slices with the carriers running
 * between them, from what was reachable when it began; a value that was only
 * in the slot being overwritten, and that a carrier has meanwhile put into an
 * object already marked, would be found by nothing and swept while held.  So
 * the value lost is marked instead.  A root needs none of this, its contents
 * having been taken when the collection began, and a store into an object just
 * made needs none either, there being nothing in it to lose.
 * `ALG_INCREMENTAL_CHECK=1` faults where one has been missed. */
void alg_remember(Value lost);

static inline void alg_losing(Value lost) {
    if (__atomic_load_n(&alg_marking, __ATOMIC_RELAXED)) alg_remember(lost);
}

static inline void alg_cell_set(Value cell, Value held) {
    alg_losing(((ObjCell *)cell.obj)->held);
    ((ObjCell *)cell.obj)->held = held;
}

/* The same write as an EXPRESSION, because assignment is one [EXP-017].
   `(*cell) = v` was both a store and a value; a setter that answers void is
   only the store, and `X := Y := 1` would stop compiling. */
static inline Value alg_cell_put(Value cell, Value held) {
    alg_losing(((ObjCell *)cell.obj)->held);
    ((ObjCell *)cell.obj)->held = held;

    return held;
}

/* An arity of -1 in alg_closure means ANY count, the callee checking for
   itself -- the interpreter's own convention for a variadic built-in.  Only a
   held built-in uses it. */
#define ALG_ANY_ARITY (-1)

/* The arity complaint for a built-in that takes SEVERAL counts, where 'expected'
   is the counts written out -- 'Expected 1, 2 or 3 arguments but got 4.'

   alg_arity cannot word it: it knows one expected count and these have a set of
   them, and an overload set cannot either -- call_overload answers 'No matching
   signature for function.', which is right for a subprogram and wrong here,
   since what is wrong is the COUNT and nothing about the types. */
void  alg_arity_counts(int32_t got, const char *expected);

Value   alg_cell(Value initial);
Value   alg_closure(const char *name, AlgFunction fn, Value *cells, int32_t cell_count, int32_t arity,
                    const char **types);
Value   alg_call(Value callee, Value *args, int32_t count);

Value   alg_call_named(Value callee, Value *args, int32_t count, const char **names);
Value   alg_invoke_named(Value receiver, const char *name, Value *args, int32_t count,
                         const char **names);
Value   alg_new_named(Value klass, Value *args, int32_t count, const char **names);

Value alg_pointer(void *address);

Value alg_foreign(const char *symbol, const char *library, const char **types,
                  int32_t count, const char *returns, Value *args);

Value alg_foreign_call(Value symbol, Value library, Value types, Value returns, Value args);

/* The collector.  `alg_roots` registers one unit's module-level variables by
   address, which the emitter calls from `init_<Unit>()`; `alg_collect` marks
   from every registered root and releases what nothing points at, answering
   how many objects it released.

   A caller chooses WHEN, because a value living only in a C local is invisible
   here: the VM collects at the top of its dispatch loop, where every live
   guest value is on its stack or in a global. */
void    alg_roots(Value **slots, int32_t count);
int32_t alg_collect(void);
Value   alg_collected(void);

/* Coroutines: an execution of its own, with its own stack, its own shadow
   stack of roots and its own held temporaries -- which is what lets a `Yield`
   several frames BELOW the `Resume` come back to where it stopped.

   `Resume`, `Current`, `Done` and `Close` are members rather than functions
   and are reached through `alg_invoke` and `alg_property` like a Buffer's, so
   one dispatch serves the tree walker and compiled code both.

   ⚠️ `alg_closing` IS HOW A BACK END ASKS WHETHER A RAISE IS A CLOSE'S
   UNWIND, and it must: every handler declines one and every `finally` runs.
   The runtime cannot enforce that alone, because a CATCH-ALL [STM-019] is the
   `else` an emitter writes rather than a name `alg_handler` is given -- so
   each back end asks this at the head of its handler chain and re-raises. */
Value   alg_coroutine(Value body);
Value   alg_yield(Value value);
Value   alg_yielded(void);
bool    alg_closing(Value raised);

/* ⚠️ A SYMBOL A NO-LIBRARY `external` LOOKS UP MUST SAY SO, and a link flag
   is not enough.  `-flto` sees the whole program, finds nothing that
   references the function and internalizes it -- or, on MinGW, keeps the
   symbol and answers an address that is not the function, so the call lands
   in the middle of nowhere.  `used` stops the discarding and
   `visibility("default")` keeps it in the table a by-name lookup searches;
   `dllexport` is both at once on Windows.  vm/dispatch.c carries the same
   three lines for its own two names, being generated and standing alone. */
#if defined(_WIN32)
#define ALG_EXPORTED __declspec(dllexport)
#else
#define ALG_EXPORTED __attribute__((used, visibility("default")))
#endif

/* Says that this processor's guest frames are not C frames, so a close is
   ANSWERED by the yield it interrupts rather than raised at it [RT-039].
   Only the bytecode machine calls it, through a no-library `external`, and it
   is never unsaid: a process either runs guest bytecode or it does not. */
ALG_EXPORTED void alg_answer_close(void);

/* The members, declared here because the two dispatches that reach them --
   `alg_property` for a read and `alg_invoke` for a call -- sit above the
   coroutine machinery in algol.c. A kind added to one is NOT added to the
   other: putting these in `alg_invoke` alone made `Resume` and `Close` work
   while reading `C.Done` answered `Only instances have properties.` */
bool    alg_coroutine_resume(Value co);
bool    alg_coroutine_close(Value co);
Value   alg_coroutine_current(Value co);
bool    alg_coroutine_done(Value co);

Value   alg_overloads(const char *name);
void    alg_overload(Value set, AlgFunction fn, int32_t arity, const char **types);

/* Str with a precision [RT-028]: exactly that many decimal places, never
   exponent form, correctly rounded from the binary value.  alg_str_padded
   right-aligns the result in a field it never truncates. */
Value alg_str_fixed(Value v, Value decimals);
Value alg_str_padded(Value v, Value width, Value decimals);

/* The bitwise operators [EXP-023], [EXP-024], over Integers of any size: two's
   complement extended infinitely to the left, so every operation is total and
   no width is named anywhere.  Each checks for a class's own operator first,
   as alg_div_int does. */
Value alg_bit_and(Value a, Value b);
Value alg_bit_or(Value a, Value b);
Value alg_bit_xor(Value a, Value b);
Value alg_bit_not(Value a);
Value alg_shift_left(Value a, Value b);
Value alg_shift_right(Value a, Value b);

Value alg_copy(Value text, Value begin, Value length);
Value alg_pos(Value text, Value part);

/* Pos from a starting index. The answer is still an index into the whole
   text, so it can be fed back in as the next search's start. */
Value alg_pos_from(Value text, Value part, Value start);

/* ASCII-only, and type-preserving: a Char folds to a Char, a String to a
   String.  Both refuse anything that is not text. */
Value alg_to_upper(Value text);
Value alg_to_lower(Value text);
Value alg_char(Value code);
Value alg_ord(Value v);
Value alg_val(Value v);

Value alg_succ(Value v);
Value alg_pred(Value v);
Value alg_max(Value a, Value b);

Value alg_clock(void);
Value alg_mod(Value a, Value b);

Value alg_text_file(void);
Value alg_file_exists(Value name);

/* Directories.  MkDir makes one, RmDir removes an empty one, ChDir moves the
   process, and GetDir answers where it is -- taking nothing, because the drive
   Turbo Pascal selects does not exist here.  Entries reads one, answering the
   names in it as a List, with '.' and '..' left out. */
Value alg_mkdir(Value name);
Value alg_rmdir(Value name);
Value alg_chdir(Value name);
Value alg_getdir(void);
Value alg_entries(Value name);

void alg_arity(int32_t got, int32_t expected);

void alg_declared(bool defined, const char *name);



/* Hands collection to a caller that has a safe point and an interval of its
 * own, turning the loop tick off.
 *
 * A processor that interprets -- the machine, over its instruction boundary --
 * states its own interval, and the loop tick is then a second driver on a
 * schedule nobody chose.  The two cover different work, so this is called
 * once the caller's own policy is in force and not before: the loop tick is
 * what collects while a program is being COMPILED, where the machine's
 * interval does not apply at all.
 *
 * Answers 0 and changes nothing where ALG_COLLECT_EVERY was set, so a swept
 * interval still reaches a processor that would otherwise own it. */
ALG_EXPORTED int32_t alg_own_collection(void);

/* The profile, for a window of a run; `ALG_PROFILE=path` profiles all of one
 * and needs none of these.  See "The profile" in algol.c.
 *
 * Each answers 1 where it did something, 0 where the build has no profiler
 * and 2 where it failed -- `alg_profile_write` given a path it cannot write.
 * Positive and not negative, so that a caller testing the answer for truth
 * never reads a failure as success.
 *
 * ⚠️ `int32_t`, AND A DECLARATION THAT SAYS OTHERWISE IS READ WRONG, as the
 * carrier primitives' is.  A foreign declaration wants `Int32` for each.
 *
 * ⚠️ THE NAMES ARE FIXED.  A unit finds them at run time, so that a program
 * using it still loads on a release without them, and a lookup by name
 * cannot notice a symbol that was renamed.
 *
 * `alg_profile_mark` copies its label and `alg_profile_write` reads its path
 * during the call alone, so text handed across the boundary is enough. */
ALG_EXPORTED int32_t alg_profile_start(void);
ALG_EXPORTED int32_t alg_profile_stop(void);
ALG_EXPORTED int32_t alg_profile_mark(const char *label);
ALG_EXPORTED int32_t alg_profile_write(const char *path);
ALG_EXPORTED int32_t alg_profile_reset(void);

/* What a processor that interprets offers, so that a profile can count ITS
 * program's call stack and not the processor's own.
 *
 * `walk` fills `into` with the calling carrier's frames, outermost first, and
 * answers how many -- the innermost `room` of them where there are more.  It
 * runs on that carrier, at a safe point or on its way back from a call that
 * reached none, and it must not allocate.  `where` is whatever identifies a
 * function: an object, which the profile keeps alive.  `at` is a place in it.
 *
 * `name` is asked when a report is written, on whichever thread writes it:
 * the function's name into `name`, and for an `at` of 0 or more where that is
 * in the source into `place`, each within `room`. */
typedef struct { Value where; int64_t at; } AlgProfileFrame;

typedef int32_t (*AlgProfileWalk)(AlgProfileFrame *into, int32_t room);
typedef void    (*AlgProfileName)(Value where, int64_t at, char *name, char *place,
                                  int32_t room);

void alg_profile_offer(AlgProfileWalk walk, AlgProfileName name);

/* Registers the CALLING thread as a carrier: a slot, -1 where there is no room,
 * -2 in a build without carriers.
 *
 * ⚠️ IT ANSWERS AND MUST NOT RAISE, which is the one place in the carrier set
 * where that is about corruption rather than a lost `leave`.  Without the switch
 * the stacks record is ONE SHARED STRUCT for the process, so a raise from a
 * thread a shim created longjmps onto main's jmp_buf: the program CONTINUES ON
 * THAT THREAD, with an eighth of the stack (measured 524 KB against 8176) and
 * main abandoned in `pthread_join`, so it faults arbitrarily later wherever
 * something recurses.  Registering from a newly created thread is the NATURAL
 * shape -- the thread that wants a carrier is the thread that asks -- so the one
 * place this is called from is the one place a raise cannot be delivered.
 *
 * Both failures are negative, so a caller testing `>= 0` needs no change; and it
 * could never be tested for truth, main being slot 0.
 *
 * ⚠️ A SHIM MUST DECLARE THIS AT ITS OWN WIDTH, AND A NEGATIVE IS WHAT MAKES THAT
 * MATTER.  It answers `int32_t`.  Declared `int64_t` by a hand-written `extern`,
 * -2 arrives zero-extended as 4294967294 -- which is `>= 0`, so the very test a
 * shim writes to refuse starting a carrier in a build that has none PASSES, and
 * threads are created anyway.  While this raised instead, the upper half was
 * zero either way and a wrong width was harmless; the negative is what made the
 * mismatch observable, and it will present as a fault arbitrarily later.
 * `algol24-library` met exactly that within an hour of v0.8.3 and found it only
 * because it was deterministic.  The signatures here are the authority -- this
 * header is copied beside every emitted program for that reason. */
ALG_EXPORTED int32_t alg_carrier_enter(void);
ALG_EXPORTED void    alg_carrier_leave(int32_t which);

Value alg_is(Value v, const char *name);

Value alg_cast(Value v, const char *name);

/* `is` and `as` against a type the EMITTER resolved, which is every built-in
   type name [TYP-002].
 *
 * The pair above take the type as a string the emitter wrote, so each test
 * pays a linear scan of the subrange table and a case-insensitive comparison
 * for something fixed when the C was written -- and they were the two heaviest
 * functions in a profile of a real program.  A written type name folds and
 * cannot change at run time, so the emitter resolves it to one of these codes
 * and the test becomes an integer compare.
 *
 * Only the BUILT-IN names resolve.  A class, a singleton, an enumeration and a
 * subrange all keep the string form, because a program may declare one whose
 * name is a built-in's -- `class List` is legal, and `X is List` must then
 * answer for the instance as well as for a List.  CEmitter.ResolvedKind is
 * where that decision lives, and it refuses any name the program declares.
 *
 * Inline rather than called, because an out-of-line call was most of what the
 * string version cost: interning the names behind alg_is measured 1.05x on the
 * Inn where resolving them here measures more.  That is why Obj's layout is
 * public -- the same reason alg_root_top is. */
typedef enum {
    ALG_KIND_NONE = 0,

    ALG_KIND_BOOLEAN,
    ALG_KIND_INTEGER,
    ALG_KIND_DOUBLE,
    ALG_KIND_STRING,
    ALG_KIND_CHAR,
    ALG_KIND_POINTER,

    ALG_KIND_LIST,
    ALG_KIND_SET,
    ALG_KIND_STACK,
    ALG_KIND_ARRAY,
    ALG_KIND_MAP,
    ALG_KIND_TEXTFILE,
    ALG_KIND_BUFFER,
    ALG_KIND_COROUTINE
} AlgKind;

/* The code a value answers to, or ALG_KIND_NONE for nil and for every object
   no built-in type name describes -- an instance, a class, an enumeration
   member, a closure.  An Integer is two representations [LEX-018], so a
   bignum answers ALG_KIND_INTEGER as a machine word does. */
static inline int alg_kind_of(Value v) {
    switch (v.type) {
        case VAL_NIL:     return ALG_KIND_NONE;
        case VAL_BOOL:    return ALG_KIND_BOOLEAN;
        case VAL_INT:     return ALG_KIND_INTEGER;
        case VAL_DOUBLE:  return ALG_KIND_DOUBLE;
        case VAL_STRING:  return ALG_KIND_STRING;
        case VAL_CHAR:    return ALG_KIND_CHAR;
        case VAL_POINTER: return ALG_KIND_POINTER;
        case VAL_OBJ:     break;
    }

    switch (v.obj->type) {
        case OBJ_BIGINT: return ALG_KIND_INTEGER;
        case OBJ_LIST:   return ALG_KIND_LIST;
        case OBJ_SET:    return ALG_KIND_SET;
        case OBJ_STACK:  return ALG_KIND_STACK;
        case OBJ_ARRAY:  return ALG_KIND_ARRAY;
        case OBJ_MAP:    return ALG_KIND_MAP;
        case OBJ_FILE:   return ALG_KIND_TEXTFILE;
        case OBJ_BUFFER: return ALG_KIND_BUFFER;
        case OBJ_COROUTINE: return ALG_KIND_COROUTINE;

        default:         return ALG_KIND_NONE;
    }
}

/* Reports a cast that did not hold, which is the only part of `as` that is not
   a comparison.  Out of line so the path that succeeds carries none of it. */
Value alg_cast_failed(Value v, const char *name);

/* nil has no type, so it IS no kind and every test of it is false [VAL-010] --
   which falls out of nil answering ALG_KIND_NONE and no resolved code being
   ALG_KIND_NONE. */
static inline Value alg_is_kind(Value v, int kind) {
    return alg_bool(alg_kind_of(v) == kind);
}

/* A cast passes nil, where a test of it is false [VAR-005], and checks rather
   than converts: `7 as Double` raises as it always has. */
static inline Value alg_cast_kind(Value v, int kind, const char *name) {
    if (v.type == VAL_NIL) return v;

    if (alg_kind_of(v) == kind) return v;

    return alg_cast_failed(v, name);
}

/* `is` and `as` against a CLASS the emitter resolved to its handle, which walks
 * the instance's chain comparing ObjClass pointers instead of names.
 *
 * Out of line where the built-in pair above are inline, because ObjClass is
 * private to algol.c and exposing it would be a far wider contract than Obj's
 * three fields.  The win here is the strings rather than the call: the name
 * version compares one per class per level, and a member read walks that chain
 * several times.
 *
 * Sound only because alg_class allocates ONE ObjClass per class and the
 * handles are roots, so a class's identity is stable for the run.  The emitter
 * resolves a name only where the program declares exactly one class of it --
 * two classes of one name are two objects, where the other two processors
 * match a class by name and answer true for either, so comparing handles there
 * would diverge.  CEmitter.ResolvedClass is where that is decided. */
Value alg_is_class(Value v, Value klass);
Value alg_cast_class(Value v, Value klass, const char *name);

void  alg_set_arguments(int argc, char **argv);
Value alg_param_count(void);
Value alg_param_str(Value index);

void alg_test_begin(int32_t count, const char *file);
void alg_test_file(const char *file);
void alg_test_end_file(void);
void alg_test_run(const char *name, AlgFunction body);
int  alg_test_summary(void);

void alg_assert_true(Value value);
void alg_assert_equal(Value expected, Value actual);

void alg_assert_fail(Value message);

void  alg_write(Value v);

void  alg_halt(Value status);

/* Binds one argument to a parameter's declared type at the top of a
   subprogram body.  `called` is the subprogram's name, for the diagnostic: a
   lone subprogram has no candidate list to report, so the name is all there
   is to say which call failed. */
Value alg_param_of(Value argument, const char *declared, const char *called);

Value alg_widen(Value argument, const char *declared);
void  alg_writeln(Value v);

void  alg_writeln_blank(void);
Value alg_str(Value v);

/* Writes a line to the ERROR stream [RT-030].
 *
 * Named for the stream and not for the word 'error', deliberately: alg_error
 * RAISES and never returns, and two functions a few letters apart meaning
 * opposite things is a misreading waiting to happen.  This one prints and
 * returns.
 *
 * Flushes STDOUT first, so a program's own output cannot appear after a
 * diagnostic that followed it: stderr is unbuffered and stdout is
 * block-buffered the moment it is redirected, which is exactly the ordering
 * this built-in exists to let a program get right. */
void alg_stderr_line(Value v);

/* ── The shadow stack ─────────────────────────────────────────────────────
   Where a subprogram's locals are registered, so that a collection can see
   them.

   `alg_roots` covers every module-level variable, because the emitter can take
   a static's address once and be done.  A LOCAL has no such address: it is an
   ordinary C local, live only while its frame is, so the emitter registers a
   range on the way in and truncates the stack on the way out.  One entry
   serves a single local (`count` of 1), a subprogram's whole argument array,
   and a captured cell alike.

   The depth is read and written DIRECTLY by generated code -- `int32_t r =
   alg_root_top;` to save, `alg_root_top = r;` to restore -- because a block
   boundary is far more common than a declaration and a call per brace is a
   cost the generated code should not carry.  The push is inline for the same
   reason: a local declared inside a loop is registered once an iteration. */
/* The slots are VOLATILE because a local inside a `try` is: the emitter marks
   one so that a value written before the `setjmp` survives the `longjmp`, and
   registering it through a plain `Value *` would quietly cast that away.  The
   qualifier costs the collector nothing it can measure -- it reads each slot
   once per collection -- and a plain local converts to it without a cast. */
typedef struct {
    volatile Value *slots;
    int32_t         count;
} AlgRoots;

/* The stacks an execution owns, reached through one pointer.
 *
 * ⚠️ ONE POINTER RATHER THAN SIX THREAD-LOCAL VARIABLES, which is the whole
 * difference between carriers costing nothing and costing 16%.  A variable
 * qualified `_Thread_local` costs a descriptor access per variable per use,
 * and generated code touches `alg_root_top` at every block boundary -- about
 * four and a half thousand sites in this compiler alone.  One pointer costs a
 * descriptor lookup per FUNCTION, which the compiler hoists unasked, and a
 * load from a slot in L1 after it.  Measured in `spike/carriers/`: the first
 * is +16%, the second is nothing.
 *
 * ⚠️ AND WITH `ALG_CARRIERS` OFF IT IS THE SAME CODE AS A PLAIN GLOBAL.
 * `alg_stacks` answers the address of the one execution, the struct offset
 * folds into the addressing mode, and the instruction sequence is identical --
 * same opcodes, same registers, same count, only the symbol differs.  So the
 * emitted C never changes: one program, both configurations.
 *
 * The other eight members of `AlgExecution` belong here too and have not moved
 * yet, because the scratch buffers want two text-heap constants in this
 * header with them. */
/* The scratch buffers a number renders into.  In the contract because the
   per-execution record is, and the record holds a pointer to a row of
   them -- the emitted C never names either constant. */
#define TEXT_SCRATCH      4
#define TEXT_SCRATCH_ROOM 64

struct AlgFrame;

typedef struct {
    AlgRoots *root_stack;
    int32_t   root_top;
    int32_t   root_room;

    Value    *holds;
    int32_t   hold_top;
    int32_t   hold_room;

    /* The frame stack, for `try`.  A pointer, so an incomplete type is all the
       record needs and `AlgFrame` can stay where it reads best. */
    struct AlgFrame *frames;

    /* Renders: text no Value owns, released at the next safe point. */
    char           **renders;
    size_t           render_count;
    size_t           render_room;

    /* The tail of the last concatenation, so repeated `+` extends in place
       rather than copying.  Per execution because two of them each building a
       string would ping-pong the slot and every `+` would allocate afresh --
       the quadratic cliff the doubling exists to prevent. */
    const char      *text_tail_text;
    int32_t          text_tail_len;

    /* The four buffers a number renders into; see `next_scratch`.  Held by
       pointer so that exchanging an execution moves one word rather than
       copying 256 bytes. */
    char           (*text_scratch)[TEXT_SCRATCH_ROOM];
    int              text_scratch_at;

    /* How many loop tops since this execution last collected.  Per carrier
       because the counter is a COUNT where `alg_tick_every` is a POLICY:
       with one shared, N carriers would reach the interval N times sooner
       and collect N times as often.  Here rather than beside the policy
       because `alg_safe_point` reads it at every loop top, where this
       record is already being reached. */
    int32_t          tick;

    /* The coroutine this record belongs to, or NULL for a carrier's main
       execution.  Exchanged with the rest at a switch, so whichever record is
       marked marks its coroutine.
       ⚠️ THAT IS WHAT KEEPS A RUNNING COROUTINE ALIVE.  While one runs, its
       object holds its RESUMER's record, so a coroutine referenced only from
       the resumer's locals was a cycle nothing rooted: a collection inside it
       released it and unmapped the stack it was running on.  algol24.com
       found it, at v0.8.12. */
    Obj             *coroutine;
} AlgStacks;

/* The name the coroutines already use for this record: one execution`s state,
   which is what a carrier owns too. */
typedef AlgStacks AlgExecution;

#ifdef ALG_CARRIERS
extern _Thread_local AlgStacks *alg_stacks_of_carrier;
extern _Thread_local AlgStacks  alg_stacks_of_its_own;

/* A carrier that has not been given a record uses its own, which is what
   makes a carrier build RUN rather than merely compile: every thread
   starts with a null pointer, and the main execution is a thread like
   any other.  The test costs a predictable branch on a hot path and
   goes away once carriers are created explicitly. */

static inline AlgStacks *alg_stacks(void) {
    if (alg_stacks_of_carrier == NULL) alg_stacks_of_carrier = &alg_stacks_of_its_own;

    return alg_stacks_of_carrier;
}
#else
extern AlgStacks alg_the_only_stacks;

static inline AlgStacks *alg_stacks(void) { return &alg_the_only_stacks; }
#endif

/* The names the runtime and the emitted C already use, so neither changes a
   character.  Defined AFTER the struct on purpose: a macro over a field name
   would otherwise expand inside the member declarations above. */
#define alg_root_stack (alg_stacks()->root_stack)
#define alg_root_top   (alg_stacks()->root_top)
#define alg_root_room  (alg_stacks()->root_room)
#define alg_holds      (alg_stacks()->holds)
#define alg_hold_top   (alg_stacks()->hold_top)
#define alg_hold_room  (alg_stacks()->hold_room)
#define alg_tick       (alg_stacks()->tick)

/* ── The compiled safe point ──────────────────────────────────────────────
 * A compiled program used to collect only where it called `Collect` itself,
 * so a loop that allocated grew without bound -- while still paying for the
 * shadow stack that exists to make collection precise.  The runtime holds the
 * collector; the EMITTER holds the only knowledge of where collecting is
 * safe.  So the trigger is emitted: CEmitter puts one of these at the top of
 * every loop body, which is the compiled equivalent of the machine's
 * top-of-dispatch-loop and the tree walker's statement boundary.
 *
 * ⚠️ A LOOP BODY'S TOP IS SAFE WHERE AN ARBITRARY ALLOCATION IS NOT.  An
 * intermediate inside one expression is in no local and registered nowhere --
 * `alg_add(v_t, alg_text_length(alg_str(v_i)))` holds a string the shadow
 * stack cannot see -- which is why the runtime must not collect from
 * `obj_alloc`.  At the top of a body every live value is a registered local
 * or a module-level root.
 *
 * Inline, and a counter rather than a call, for the reason `alg_root_top` is
 * touched directly: this runs once per iteration of every loop a program has.
 *
 * `alg_tick_every` is how many of these pass before the runtime is asked
 * whether the heap has grown enough to collect, and 0 turns it off.
 * ALG_COLLECT_EVERY makes it a fixed interval between collections instead. */
extern int32_t alg_tick_every;

void alg_tick_over(void);

/* Parks a coroutine for a carrier to run and answers its handle.  The
 * table it goes in is a collector root, which is why this cannot live in a
 * shim: a parked body is reachable from no guest variable. */
/* ⚠️ A MODULE-LEVEL VARIABLE EACH CARRIER HOLDS ITS OWN COPY OF, written
 * `carrier var X` [VAR-019].  It is HERE rather than in algol.c because
 * generated code declares such variables, which is the whole point of the
 * marking: the machine keeps eighteen of them per execution, and one set for
 * the process is right for a coroutine and wrong for a carrier.  Measured at
 * +4.4% on the machine's own Fib (27) -- the cost is the number of lookups a
 * function needs rather than the qualifier, so eighteen cost a quarter of what
 * six separate thread-locals cost elsewhere in this runtime. */
#ifdef ALG_CARRIERS
#  define ALG_PER_CARRIER _Thread_local
#else
#  define ALG_PER_CARRIER
#endif

/* Registers the calling carrier's own copies of a unit's per-carrier globals.
 *
 * ⚠️ THEY CANNOT GO IN THE STATIC TABLE `alg_roots` TAKES, and the compiler says
 * so outright: `&v_slots` is not a compile-time constant once the variable is
 * per-thread.  So each carrier registers its own addresses as it enters, and the
 * collector walks every carrier's table rather than one table for the process. */
void alg_carrier_roots(Value **table, int32_t count);

/* Registers a function that fills one unit's per-carrier root table.
 *
 * Called once per unit at start-up; the runtime then calls every filler on each
 * carrier as it enters, which is what makes a carrier created later get the same
 * roots as the first. */
void alg_carrier_roots_filler(void (*fill)(void));

Value alg_handoff(Value work);

/* Runs parked work on the CALLING carrier: 0 returned, 2 raised, 3 this
 * processor does not run handed work.
 *
 * ⚠️ 3 IS ANSWERED RATHER THAN RAISED, because a raise here unwinds through the
 * foreign frame and the natural carrier loop loses its `leave`.
 *
 * ⚠️ IT CALLS RATHER THAN RESUMING.  A C-side resume of a coroutine exchanges
 * this runtime's execution record and NOT the machine's ten arrays or the tree
 * walker's environment, so the work ran on the resumer's slots and overwrote
 * them.  A carrier starts guest code; the resuming is the guest's own. */
ALG_EXPORTED int32_t alg_carrier_call(int64_t handle);

/* The work a handle names, for a processor that must run it itself.  The
 * machine's callable is a guest instance of one of its own classes, so only the
 * machine can enter it; this is how it gets the value. */
Value alg_handed(int64_t handle);

/* A processor offers its own way into parked work.  The machine calls this at
 * start-up, as it calls `UseCDispatch ()`; a compiled program offers nothing
 * and `alg_carrier_call` runs the work itself. */
void alg_vm_handoff_entry(int32_t (*enters)(int64_t));

/* Whether parked work can be RUN on this processor, asked BEFORE running it so
 * that a test can branch and say it skipped.  A status code answered after the
 * call cannot separate a processor declining from the work not running. */
ALG_EXPORTED int32_t alg_carrier_runnable(int64_t handle);

/* Forgets parked work that will never be run.  Parking is a collector root, so a
 * handle parked and never called is a permanent entry -- which is every handle
 * on a processor that cannot run work. */
ALG_EXPORTED void alg_handoff_discard(int64_t handle);

/* Which carrier the caller is, or -1 where it is not one.  A processor keeping
 * state of its own compares this so it can refuse rather than corrupt. */
ALG_EXPORTED int32_t alg_carrier_slot(void);

/* What collections have cost this program, for a program to ask.  Each is reached
 * by name, as the carrier functions are:
 *
 *     function Collections () : Integer; external 'alg_collections';
 *
 *   alg_collections         how many there have been
 *   alg_collection_stops    how many times the program was stopped for them,
 *                           which is more where one was marked in slices
 *   alg_collection_micros   how long the program was stopped for all of them
 *                           together, in microseconds
 *   alg_live_objects        how many objects the last one kept
 *   alg_memory_bytes        what the heap holds from the system: objects, text
 *                           and the bytes of every Buffer
 *
 * The first two only go up, so what one frame paid is the difference between two
 * readings, however many collections fell in it.  `alg_memory_bytes` counts
 * neither coroutines' stacks nor what a foreign library took for itself.
 *
 * A runtime without them raises at the call, as for any name it has not got, and
 * a `try` around the first one is how a program finds out. */
ALG_EXPORTED int64_t alg_collections(void);
ALG_EXPORTED int64_t alg_collection_stops(void);
ALG_EXPORTED int64_t alg_collection_micros(void);
ALG_EXPORTED int64_t alg_live_objects(void);
ALG_EXPORTED int64_t alg_memory_bytes(void);

/* ⚠️ DECLARED IN EVERY BUILD, BECAUSE THEY ARE DEFINED IN EVERY BUILD.  These
 * sat inside the carrier guard while `algol.c` defined them unconditionally, so
 * a build without carriers had `alg_carrier_blocking` present and undeclared --
 * which the runtime's own I/O then could not call, and which `algol24-library`
 * depends on being callable from a shim built once with no knowledge of the
 * consuming program.  A header that hides what the runtime defines is a header
 * that makes its own callers guess. */
ALG_EXPORTED void alg_carrier_park(void);

/* Declares a wait: 1 before it, 0 after.
 *
 * ⚠️ NEVER ANSWER 0 WHILE HOLDING A LOCK ANOTHER CARRIER MAY WANT.  Coming out
 * waits for a collection in progress to end, and the collection waits for every
 * carrier that is running -- so one queued for that lock, which is neither
 * parked nor declared, stops all three for good.  After `pthread_cond_wait`
 * give the mutex up, come out, and take it again. */
ALG_EXPORTED void alg_carrier_blocking(int32_t entering);

/* How many declared blocking spans the calling carrier is inside, and the
 * unwind a raise performs to put that back.  A span must be left on every way
 * out, and a raise is one of them. */
int32_t alg_blocking_depth(void);
void    alg_blocking_unwind(int32_t to);

ALG_EXPORTED int64_t alg_interlocked_add(void *cell, int64_t delta);
ALG_EXPORTED int64_t alg_interlocked_read(void *cell);
ALG_EXPORTED int32_t alg_interlocked_swap(void *cell, int64_t expect, int64_t want);

#ifdef ALG_CARRIERS
extern volatile int32_t alg_carrier_stop;
#endif

static inline void alg_safe_point(void) {
#ifdef ALG_CARRIERS
    /* Park, and RETURN -- the collection is the requester's, not this
       carrier's.  One predictable load on a path that already tests a
       counter; nothing at all without carriers.
     *
     * ⚠️ READ RELAXED RATHER THAN BARE, which costs nothing and is not about
     * ordering.  `volatile` says "re-read it" and says nothing to a race
     * detector, so a bare read here is the one data race ThreadSanitizer had
     * left to report in the whole carrier subsystem -- and a known race
     * nobody can distinguish from a consumer's own is worse than its cost.
     * RELAXED is the right strength because this load orders nothing: what a
     * carrier reads here is a HINT, and `alg_carrier_park` re-reads
     * `world_stopping` under `world_lock`, which is where the decision is
     * actually made.  Same instruction on every target, and the TYPE is
     * unchanged, so a shim that declares this itself still matches. */
    if (__atomic_load_n(&alg_carrier_stop, __ATOMIC_RELAXED)) alg_carrier_park();
#endif

    if (alg_tick_every > 0 && ++alg_tick >= alg_tick_every) alg_tick_over();
}

void alg_root_grow(void);

static inline void alg_root(volatile Value *slots, int32_t count) {
    if (alg_root_top == alg_root_room) {
        alg_root_grow();

        /* Out of memory here is not fatal to the program, only to collection,
           and `alg_root_grow` has already declined on its way out. */
        if (alg_root_top == alg_root_room) return;
    }

    alg_root_stack[alg_root_top].slots = slots;
    alg_root_stack[alg_root_top].count = count;

    alg_root_top++;
}

/* ── A TEMPORARY is a root too ────────────────────────────────────────────
   An intermediate inside one expression -- the left operand of a `+` whose
   right operand is a call -- is in no local and no argument array, so the
   shadow stack could not see it.  That was survivable while a collection
   happened only where a program asked for one: an expression is never
   interrupted by its own statement boundary.  It stopped being survivable
   the moment collection became automatic, because a safe point inside a
   CALLEE fires while the caller is still part way through an expression.

   So the emitter wraps each intermediate in `alg_hold`, which pushes the
   VALUE rather than a pointer to it: there is no C local whose address could
   be taken.

   ⚠️ A STACK OF ITS OWN, and sharing the shadow stack was both slower and
   harder to emit.  An entry there is a pointer and a count, so a held value
   needed a third field and three stores where this needs one -- and the two
   have different LIFETIMES: a declaration's root lives to the end of its
   block, a temporary to the end of its statement.  Separate tops mean a
   statement boundary restores one without the other, so a declaration in the
   middle of a block needs no special case at all.

   A Value that cannot reference the heap is not pushed, which is what keeps
   arithmetic free. */

void alg_hold_grow(void);

static inline Value alg_hold(Value v) {
    if (v.type != VAL_OBJ && v.type != VAL_STRING && v.type != VAL_CHAR) return v;

    if (alg_hold_top == alg_hold_room) {
        alg_hold_grow();

        /* Out of memory here is not fatal to the program, only to collection,
           and `alg_hold_grow` has already declined on its way out. */
        if (alg_hold_top == alg_hold_room) return v;
    }

    alg_holds[alg_hold_top++] = v;
    return v;
}

typedef struct AlgFrame {
    jmp_buf          jump;
    struct AlgFrame *previous;
    Value            raised;

    /* The shadow stack's depth when the `try` was entered, so that a raise
       several calls down truncates every frame it unwound past.  The normal
       path needs nothing: each block restores its own depth as it closes.
       `holds` is the same question for held temporaries, which a raise
       skips past in exactly the same way. */
    int32_t          roots;
    int32_t          holds;

    /* ⚠️ AND `blocking` IS THE SAME QUESTION FOR A DECLARED BLOCKING SPAN,
       which a raise skips past exactly as it skips a block.  The runtime
       declares itself blocking around its own I/O so that a carrier waiting to
       collect does not wait for a thread sitting in `fread` -- and a `file_
       error` or an out-of-memory raise from INSIDE that span would otherwise
       jump past the leave, leaving the world stopped for ever.  A declaration
       that is only undone on the happy path is not a declaration. */
    int32_t          blocking;
} AlgFrame;

void alg_push_frame(AlgFrame *frame);
void alg_pop_frame(void);
_Noreturn void alg_raise(Value value);

int32_t alg_handler(Value raised, const char **names, int32_t count);

_Noreturn void alg_error(const char *message);

#endif
