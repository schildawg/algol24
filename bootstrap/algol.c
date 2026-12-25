/* Before any header, and for TWO reasons on glibc.  `-std=c11`, which both
   build scripts pass, hides everything beyond ISO C -- `readlink` and
   `realpath` among it, which find the running binary through /proc/self/exe
   -- and this puts POSIX back.  And `pthread_getattr_np`, how a carrier's own
   stack bounds are found, is declared for it alone.

   ⚠️ THE FIRST REASON IS THE ONE TO REMEMBER BEFORE REMOVING IT.  This said
   only the second, so a change that stopped needing `pthread_getattr_np` would
   have dropped the define and broken the Linux build as v0.1.6 broke it: gcc
   14 refuses an implicit declaration, and `algol24.com`'s CI failed on
   `readlink`. */
#if defined(__linux__) && !defined(_GNU_SOURCE)
#  define _GNU_SOURCE 1
#endif

#include "algol.h"

/* The header this body was written against.  See ALG_RUNTIME_VERSION there for
   why a mismatched pair is worth one line of diagnostic rather than twenty of
   symptom. */
_Static_assert (ALG_RUNTIME_VERSION == 900,
                "algol.c and algol.h are from different releases");

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef ALG_CARRIERS
#  include <pthread.h>
#endif
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>

/* Reading a directory [RT-026].  POSIX spells it opendir/readdir; Windows has
   FindFirstFile under windows.h, so this header is asked for only where it
   exists -- MinGW ships a compatibility copy, and depending on it would make
   the build need one. */
#if !defined(_WIN32)
#include <dirent.h>
#endif

/* Reserving a stack for a coroutine, which wants a mapping it can put a guard
   page under rather than a malloc'd block.  POSIX only: Windows reserves one
   with VirtualAlloc out of windows.h, which is already included below. */
#if !defined(_WIN32)
#include <sys/mman.h>
#endif

/* Reporting a stack overflow instead of dying on the guard page without a
   word.  `signal.h` is ISO C and comes in everywhere, for `sig_atomic_t`;
   `sigaction`, `sigaltstack` and the resource limit are POSIX, and so is the
   whole handler -- Windows delivers a stack overflow as a structured exception
   rather than as a signal, so one installed here would never run there. */
#include <signal.h>

#ifdef ALG_CARRIERS
#include <sched.h>
#ifdef __APPLE__
#include <pthread/qos.h>
#endif
#endif

#if !defined(_WIN32)
#include <sys/resource.h>
#endif

#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

#if defined(_WIN32)
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#include <direct.h>
#include <wchar.h>
#endif

/* ------------------------------------------------------------ host paths -- */
/*
 * ⚠️ ON WINDOWS EVERY PATH GOES WIDE, because the language's text is UTF-8
 * and the C library's narrow calls are not: fopen, mkdir, chdir, getcwd,
 * remove, rename and the A entry points decode by the ANSI code page. So
 * `TextFile ('café.txt')` opened a file nobody had named, GetDir answered a
 * non-ASCII directory mangled, and Entries listed names in a code page the
 * program could not read. The library's `file` unit was measured doing the
 * same -- it found and listed its own mangled files perfectly, and missed a
 * name git had written. Each wrapper below widens once with
 * MultiByteToWideChar and calls the W form; elsewhere it is the plain call.
 * Text that is not valid UTF-8 fails as an unopenable path would.
 */

/* ⚠️ ABOVE THE PLATFORM SPLIT, because these are platform-INDEPENDENT and sat
 * in the `#else` arm -- so MinGW had neither and every use was an implicit
 * declaration.  The six configurations this repository compiles are all macOS,
 * which always takes that arm, so nothing here could have said so: the Windows
 * job did, which is the same lesson `as_coroutine` taught one gate along.
 */
/* ⚠️ A SPAN OF C THAT MAY BLOCK WITHOUT REACHING A SAFE POINT, declared so a
 * carrier waiting to collect does not wait for a thread sitting in `fread`.
 * Skipping one is a HANG rather than an error -- no diagnostic, no exit code,
 * and no partial output either, since what the program printed dies buffered
 * when the process is killed.
 *
 * A span is left on every way out, a raise included: `AlgFrame` records the
 * depth and `alg_raise` unwinds to it, because `file_error` out of a wrapped
 * read is the ordinary case rather than the exotic one. */
static void blocking_enter(void) { alg_carrier_blocking(1); }
static void blocking_leave(void) { alg_carrier_blocking(0); }

#if defined(_WIN32)

/* UTF-8 as UTF-16, malloc'd, or NULL if it is not valid UTF-8. */
static wchar_t *host_wide(const char *utf8) {
    int need = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, utf8, -1, NULL, 0);
    if (need <= 0) return NULL;

    wchar_t *wide = malloc((size_t)need * sizeof *wide);
    if (wide == NULL) return NULL;

    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, utf8, -1, wide, need)) {
        free(wide);
        return NULL;
    }
    return wide;
}

/* UTF-16 as UTF-8, malloc'd, or NULL. */
static char *host_utf8(const wchar_t *wide) {
    int need = WideCharToMultiByte(CP_UTF8, 0, wide, -1, NULL, 0, NULL, NULL);
    if (need <= 0) return NULL;

    char *utf8 = malloc((size_t)need);
    if (utf8 == NULL) return NULL;

    if (!WideCharToMultiByte(CP_UTF8, 0, wide, -1, utf8, need, NULL, NULL)) {
        free(utf8);
        return NULL;
    }
    return utf8;
}

static FILE *host_fopen(const char *path, const char *mode) {
    wchar_t *wide = host_wide(path);
    wchar_t *how  = host_wide(mode);
    FILE    *f    = (wide != NULL && how != NULL) ? _wfopen(wide, how) : NULL;

    free(wide);
    free(how);
    return f;
}

/* One path in, an int out: remove, mkdir, rmdir and chdir share the shape. */
static int host_path_call(int (*call)(const wchar_t *), const char *path) {
    wchar_t *wide = host_wide(path);
    if (wide == NULL) return -1;

    int answer = call(wide);

    free(wide);
    return answer;
}

static int host_remove(const char *path) { return host_path_call(_wremove, path); }
static int host_mkdir(const char *path)  { return host_path_call(_wmkdir,  path); }
static int host_rmdir(const char *path)  { return host_path_call(_wrmdir,  path); }
static int host_chdir(const char *path)  { return host_path_call(_wchdir,  path); }

static int host_rename(const char *from, const char *to) {
    wchar_t *a = host_wide(from);
    wchar_t *b = host_wide(to);
    int      answer = (a != NULL && b != NULL) ? _wrename(a, b) : -1;

    free(a);
    free(b);
    return answer;
}

/* The working directory as UTF-8 into `into`, or NULL. */
static char *host_getcwd(char *into, size_t size) {
    wchar_t here[4096];

    if (_wgetcwd(here, 4096) == NULL) return NULL;
    if (!WideCharToMultiByte(CP_UTF8, 0, here, -1, into, (int)size, NULL, NULL))
        return NULL;

    return into;
}

#else

/* Opens a file, which can block on a slow or remote filesystem. */
static FILE *host_fopen(const char *path, const char *mode) {
    blocking_enter();

    FILE *answer = fopen(path, mode);

    blocking_leave();

    return answer;
}
static int host_remove(const char *path) { return remove(path); }
static int host_rename(const char *from, const char *to) { return rename(from, to); }
static int host_mkdir(const char *path)  { return mkdir(path, 0777); }
static int host_rmdir(const char *path)  { return rmdir(path); }
static int host_chdir(const char *path)  { return chdir(path); }
static char *host_getcwd(char *into, size_t size) { return getcwd(into, size); }

#endif

#define ARENA_CHUNK (1024 * 1024)

typedef struct ArenaChunk {
    struct ArenaChunk *previous;
} ArenaChunk;

#define ARENA_HEADER ((sizeof(ArenaChunk) + 7u) & ~(size_t)7u)

static ArenaChunk *arena_chunks = NULL;
static size_t      arena_total  = 0;

/* What the heap holds from the system: the arena, the chunks of text, and the
   bytes of every Buffer.  Every carrier adds to it, so it is atomic, which is
   paid once for a chunk and once for each time a Buffer grows. */
static int64_t memory_held = 0;

static void memory_took(int64_t bytes) {
    __atomic_fetch_add(&memory_held, bytes, __ATOMIC_RELAXED);
}

/* ── When to collect ───────────────────────────────────────────────────────
   Once the heap has grown by as much as was alive after the last collection,
   and by at least a floor.  A collection costs what is ALIVE, so this makes a
   program pay in proportion to what it allocates, and bounds what it holds at
   about twice what it needs.  Counting iterations or instructions, which is
   what all three processors did, makes a large heap pay over and over for
   little garbage, and lets a small one run far ahead of itself.

   `heap_bytes` is what objects and all they own come to, for every carrier
   together, because a collection sweeps them all.  Text is each carrier's own,
   because a collection sweeps the text of the carrier that makes it and no
   other's, so each has to come to its own.

   Nothing collects HERE: a value part way through an expression is registered
   nowhere.  What is due is done at the next safe point, which is told by
   putting the carrier's tick at its end. */
/* The floor decides only for a small heap, and is a measurement.  On `prism`'s
   benchmark, six jobs at once: 4 MB stopped 655 times, 3.2 ms each, and main was
   held past 8 ms once; 16 MB stopped 238 times, 6.5 ms each, and held it 125
   times.  A compile and an interpreted run took the same time with either. */
#ifndef COLLECT_FLOOR
#define COLLECT_FLOOR ((int64_t)4 * 1024 * 1024)
#endif

#define HEAP_BATCH ((int64_t)64 * 1024)     /* what a carrier counts alone */

static bool    collect_by_growth = true;    /* unless an interval was asked for */
static int64_t heap_bytes        = 0;
static int64_t heap_due          = COLLECT_FLOOR;

static ALG_PER_CARRIER int64_t text_due       = COLLECT_FLOOR;

/* ALG_COLLECT_FLOOR replaces it, in bytes: for making a small program collect
   as often as a large one does, which is how a corpus is run against the
   collector. */
static int64_t collect_floor = COLLECT_FLOOR;

static int64_t due_after(int64_t alive) {
    return alive + (alive > collect_floor ? alive : collect_floor);
}

static void collect_soon(void) {
    if (collect_by_growth && alg_tick_every > 0) alg_tick = alg_tick_every;
}

/* ── Marking in slices ────────────────────────────────────────────────────
 *
 * A collection that came due as the heap grew marks in SLICES: it stops the
 * world, marks for at most `slice_budget`, and lets every carrier go on, until
 * a slice finds nothing left to mark -- which then finishes it.  A stop is a
 * slice, so it is as long as the budget whatever is alive.  `prism` asked for
 * it, marking 200,000 live objects in a stop of 10 to 20 ms every half minute
 * (P-127).
 *
 * ⚠️ IN SLICES WITH THE WORLD STOPPED, AND NOT BESIDE THE CARRIERS, because a
 * List or a Map is grown in place.  A marker reading one while its owner grows
 * it would read a block already handed back; in a slice nobody else runs.
 *
 * What it marks is what was reachable when it began (`mark_roots`), so the
 * carriers between slices say what a store is about to lose (`alg_losing`),
 * a switch to a coroutine says what its record holds, and what they make is
 * born marked.  `Collect` and an interval asked for (`ALG_COLLECT_EVERY`,
 * `--collect`) still collect in one stop, finishing one under way.
 *
 * ALG_SLICE_US is a slice's budget, ALG_SLICE_GAP_US the least time between
 * two, and ALG_INCREMENTAL=0 collects in one stop as before. */
static bool    slicing      = true;
static int64_t slice_budget = (int64_t)2 * 1000 * 1000;
static int64_t slice_gap    = (int64_t)8 * 1000 * 1000;
static int64_t slice_after  = 0;        /* no slice before this... */
static int64_t slice_grown  = 0;        /* ...unless the heap reaches this */
static bool    marking_open = false;    /* written in a stop */
static int64_t marking_from = 0;        /* the heap when it opened */

/* Whether the next slice is due: the gap has passed, or the program has made
   a quarter of what it may make before the collection was due.  A program that
   does nothing but allocate otherwise runs far ahead of the marking, and all
   it makes meanwhile is born marked: `growth` held 268 MB on a time gap alone,
   against 142 collected in one stop. */
static int64_t nanos_now(void);

static bool slice_due(void) {
    return nanos_now() >= __atomic_load_n(&slice_after, __ATOMIC_RELAXED)
        || __atomic_load_n(&heap_bytes, __ATOMIC_RELAXED)
               >= __atomic_load_n(&slice_grown, __ATOMIC_RELAXED);
}

/* Whether the heap has grown so far past what was due that the collection
   under way should finish in the next stop rather than another slice. */
static bool heap_far(void) {
    int64_t due = __atomic_load_n(&heap_due, __ATOMIC_RELAXED);

    return due != INT64_MAX && __atomic_load_n(&heap_bytes, __ATOMIC_RELAXED) >= 2 * due;
}

/* ── The text heap ────────────────────────────────────────────────────────
   Text used to live in the arena, which never frees, so every String a
   program made was held for the life of the process.  It now lives in a heap
   of its own that the collector sweeps.

   ⚠️ A VALUE STILL CARRIES `const char *string`, which is the whole reason
   this is small: every one of the thirty places that read a string's bytes is
   unchanged.  What moved is where the bytes come from, how they are marked,
   and that they are swept.

   Each block is a four-byte header followed by its payload:

       size   bytes of payload, a multiple of TEXT_STEP
       MARK   reached by this collection
       PERM   never swept -- an interned literal, or a fold cache entry
       FREE   on a size-class list, so the sweep leaves it alone

   The payload is what a Value points at, so the header sits immediately
   before it.  That is only ever true of heap text, which is why a literal is
   COPIED in
   and interned rather than pointed at where the compiler put it. */
#define TEXT_CHUNK   (512u * 1024u)
#define TEXT_STEP    8u
#define TEXT_CLASSES 64u
#define TEXT_DIRECT  (TEXT_STEP * TEXT_CLASSES)
#define TEXT_BANDS   40u

#define TEXT_FREE 1u
#define TEXT_PERM 2u
#define TEXT_MARK 4u

typedef struct {
    uint32_t size;
    uint32_t flags;
} TextHead;

typedef struct TextChunk {
    struct TextChunk *previous;
    size_t            used;
    size_t            room;
    char             *bytes;
} TextChunk;

/* Defined with the cache it clears, far below: the heap is declared early and
   the UTF-8 machinery is not. */

static bool text_poisoning = false;

/* What a carrier owns one of, where the record above is for what it touches
   TOGETHER.  A free list or a chunk list is read once in a function, so the
   compiler hoists its one descriptor lookup and the cost is a load; the bump
   pair is read several times per allocation, which is why that pair is a
   record and these are not.  `spike/carriers/` measured SIX separate
   thread-locals at +16% and one record at nothing -- the cost is the number
   of lookups a function needs, not the qualifier. */
/* ALG_PER_CARRIER is defined in algol.h, because generated code needs it. */

static ALG_PER_CARRIER TextChunk *text_chunks = NULL;

/* Two sets of free lists.  Small sizes band in steps of TEXT_STEP, which
   wastes at most seven bytes; above TEXT_DIRECT a size bands to the next
   power of two, which wastes up to half and is what makes a large block
   REUSABLE.  Exact sizing above the small bands would be tidier and would
   mean a long string released is never handed out again -- a leak for any
   program that reads a file line by line. */
typedef struct {
    char *small[TEXT_CLASSES + 1];
    char *big[TEXT_BANDS];
} TextLists;

static ALG_PER_CARRIER TextLists text_lists;

/* A statistic `ALG_MEM_REPORT` prints, about the same heap its chunk figures
   are about: the reporting carrier's own. */
static ALG_PER_CARRIER size_t text_live_bytes = 0;

/* How many sweeps of text there have been, by anybody.  Every carrier's cache
   of text lengths is dropped when this moves; see `text_info`. */
static size_t text_sweeps = 0;

/* Whether a collection is marking; see `alg_losing` in algol.h. */
int32_t alg_marking = 0;

/* What a live object is stamped with by the collection in hand: 1 and 2 by
 * turns, so the last one's stamp reads as unmarked and nobody has to walk the
 * heap wiping it off.  A new object carries 0, which neither ever is -- or,
 * made while a collection is marking, this one's.
 *
 * ⚠️ EVERYTHING REGISTERED MUST LEAVE A COLLECTION WITH THIS STAMP OR 0.  One
 * that kept an older stamp would read as marked two collections on, and be
 * passed over with nothing it holds followed. */
static uint8_t mark_now = 2;

/* How many collections have finished, and the last whose marks this carrier
 * has swept its own text by.
 *
 * ⚠️ A CARRIER SWEEPS ITS OWN TEXT, at its next safe point after a collection
 * finishes, and until it has, what it makes is born marked.  A collection
 * marks in slices and finishes in whichever carrier's stop finds nothing left
 * to mark, and text is a carrier's own -- its chunks and its lists are
 * thread-locals no other can reach.  So the sweep cannot be the finisher's,
 * and the marks it reads have to stay true until the owner gets to it: text
 * made after the collection began is marked, and so is text made after it
 * finished and before the owner swept.  A mark is only ever too many, which
 * keeps garbage one collection longer and frees nothing held. */
static size_t text_cycle = 0;
static ALG_PER_CARRIER size_t text_swept_at = 0;

/* Set while `incremental_check` walks: marking then reports rather than marks. */
static bool checking = false;
static void check_text(const char *payload);

/* Which root the checker is walking, so a fault names it. */
static char check_where[160] = "a root";
#define CHECK_AT(...) do { if (checking) snprintf(check_where, sizeof check_where, __VA_ARGS__); } while (0)

static inline uint32_t text_born(void) {
    return __atomic_load_n(&alg_marking, __ATOMIC_RELAXED)
        || text_swept_at != __atomic_load_n(&text_cycle, __ATOMIC_RELAXED) ? TEXT_MARK : 0u;
}

/* The last text `concat` wrote, so repeated `+` can extend it in place.  A
   collection must forget it: the block may be swept, and a fresh one could
   land at the same address with different contents. */

static TextHead *text_head(const char *payload) {
    return (TextHead *)(void *)((char *)payload - sizeof(TextHead));
}

static uint32_t text_size_of(const char *payload) {
    return text_head(payload)->size;
}

/* The free list a block of this size belongs to, or NULL if it banded to
   nothing -- which `text_take`'s rounding is what prevents. */
static char **text_list_for(TextLists *lists, uint32_t size) {
    if (size == 0) return NULL;

    if (size <= TEXT_DIRECT) {
        if (size % TEXT_STEP != 0) return NULL;

        return &lists->small[size / TEXT_STEP];
    }

    if ((size & (size - 1)) != 0) return NULL;

    uint32_t band = 0;
    while (band < TEXT_BANDS && ((uint64_t)1 << band) < (uint64_t)size) band++;

    return band < TEXT_BANDS ? &lists->big[band] : NULL;
}

/* Rounded up to a size that bands.  Doing this in one place is what keeps
   `text_release` able to recycle everything `text_take` hands out. */
static uint32_t text_banded_size(int32_t wants) {
    if (wants < 0) alg_error("Text is too long.");

    uint64_t size = (uint64_t)wants;

    if (size == 0) size = TEXT_STEP;

    if (size <= TEXT_DIRECT) return (uint32_t)((size + (TEXT_STEP - 1)) & ~(uint64_t)(TEXT_STEP - 1));

    uint64_t band = TEXT_DIRECT;
    while (band < size) band <<= 1;

    if (band > 0xFFFFFFFFu) alg_error("Text is too long.");

    return (uint32_t)band;
}

static TextChunk *text_chunk_for(size_t room) {
    TextChunk *chunk = malloc(sizeof(TextChunk));
    if (chunk == NULL) alg_error("Out of memory for text.");

    chunk->bytes = malloc(room);
    if (chunk->bytes == NULL) alg_error("Out of memory for text.");

    chunk->room = room;
    chunk->used = 0;

    memory_took((int64_t)(sizeof(TextChunk) + room));

    return chunk;
}

static char *text_block_in(TextChunk *chunk, uint32_t size) {
    char *block = chunk->bytes + chunk->used;

    chunk->used += (size_t)size + sizeof(TextHead);

    ((TextHead *)(void *)block)->size  = size;
    ((TextHead *)(void *)block)->flags = 0;

    return block + sizeof(TextHead);
}

static char *text_from_chunk(uint32_t size) {
    size_t wants = (size_t)size + sizeof(TextHead);

    /* ⚠️ A BIG BLOCK GOES BEHIND THE HEAD, NOT IN FRONT OF IT.  Pushing its
       own chunk as the head abandoned whatever room the head still had, and
       the compiler alternates a megabyte-sized concatenation with hundreds of
       short ones -- so it threw away most of a 512 KB chunk per big string
       and `algc --compile` of its own sources went from 53 MB to nearly
       seven GIGABYTES.  The head stays the head; the big chunk is spliced in
       behind it, where the sweep still walks it. */
    if (wants > TEXT_CHUNK / 2) {
        TextChunk *chunk = text_chunk_for(wants);
        char      *block = text_block_in(chunk, size);

        if (text_chunks == NULL) {
            chunk->previous = NULL;
            text_chunks     = chunk;
        }
        else {
            chunk->previous       = text_chunks->previous;
            text_chunks->previous = chunk;
        }

        return block;
    }

    if (text_chunks == NULL || text_chunks->room - text_chunks->used < wants) {
        TextChunk *chunk = text_chunk_for(TEXT_CHUNK);

        chunk->previous = text_chunks;
        text_chunks     = chunk;
    }

    return text_block_in(text_chunks, size);
}

/* A payload of at least `wants` bytes.  `flags` carries TEXT_PERM or nothing. */
/* Whether a profile is counting; see "The profile".  One relaxed load wherever
   something might be worth a line, and nothing else while it is off. */
static int32_t alg_profiling = 0;

static inline bool profiling(void) {
    return __atomic_load_n(&alg_profiling, __ATOMIC_RELAXED) != 0;
}

static void profile_made(const char *kind);

static char *text_take(int32_t wants, uint32_t flags) {
    if (profiling()) profile_made("text");

    uint32_t size  = text_banded_size(wants);
    char   **spare = text_list_for(&text_lists, size);

    if (spare != NULL && *spare != NULL) {
        char *payload = *spare;
        char *next;

        memcpy(&next, payload, sizeof(char *));
        *spare = next;

        text_head(payload)->flags = flags | text_born();
        text_live_bytes += size;
        if ((int64_t)text_live_bytes >= text_due) collect_soon();

        return payload;
    }

    char *payload = text_from_chunk(size);

    text_head(payload)->flags = flags | text_born();
    text_live_bytes += size;
    if ((int64_t)text_live_bytes >= text_due) collect_soon();

    return payload;
}

static void text_release(TextLists *lists, char *payload) {
    char **spare = text_list_for(lists, text_size_of(payload));

    text_head(payload)->flags = TEXT_FREE;

    /* ⚠️ POISONING SPLITS "MARKING IS WRONG" FROM "REUSE IS WRONG", which is
       the same split `ALG_POISON=1` already makes for objects and the only
       way this class of bug is diagnosable.  A released block is filled and
       withheld, so a Value still pointing at one reads 0xDD rather than the
       free-list pointer whose bytes include zeros -- and a wrong answer that
       needed the reuse disappears entirely. */
    if (text_poisoning) {
        memset(payload, 0xDD, text_size_of(payload));
        return;
    }

    if (spare == NULL) return;

    memcpy(payload, spare, sizeof(char *));
    *spare = payload;
}

/* ── A RENDER is text that no Value owns ──────────────────────────────────
   `as_text` answers a bare `const char *`, so a rendered Integer, a rendered
   collection and a `Buffer(12)` are bytes the collector cannot see and the
   language cannot name.  They used to come from the arena, which never
   frees, so every one of them was permanent.

   They are released at the next SAFE POINT instead.  That is sound for the
   same reason the temporaries gap is survivable: a collection happens only
   between statements, and a render is produced and consumed inside one
   expression -- so no render is live across the point that releases it.
   What it bounds is the cost: a program rendering in a loop holds at most
   one safe-point interval's worth rather than the whole run's. */

static char *render_alloc(size_t bytes) {
    if (alg_stacks()->render_count == alg_stacks()->render_room) {
        size_t room  = alg_stacks()->render_room < 32 ? 32 : alg_stacks()->render_room * 2;
        char **moved = realloc(alg_stacks()->renders, room * sizeof(char *));

        if (moved == NULL) alg_error("Out of memory for text.");

        alg_stacks()->renders     = moved;
        alg_stacks()->render_room = room;
    }

    char *payload = text_take((int32_t)bytes, 0);

    alg_stacks()->renders[alg_stacks()->render_count++] = payload;
    return payload;
}

static void renders_forget(void) {
    for (size_t at = 0; at < alg_stacks()->render_count; at++) text_release(&text_lists, alg_stacks()->renders[at]);

    alg_stacks()->render_count = 0;
}

/* The fold cache's table, up here rather than beside `folded` because the
   COLLECTOR reads it: a slot owns its key and its answer, so the occupied
   slots are roots.  See the comment on `folded` for what it is for. */
#define FOLD_CACHE 4096

typedef struct {
    const char *key;
    const char *answer;
    int32_t     length;
    bool        upper;
} FoldSlot;

static ALG_PER_CARRIER FoldSlot fold_cache[FOLD_CACHE];

static void text_mark(const char *payload);

/* Marks what a fold cache's occupied slots hold. */
static void fold_marked(FoldSlot *cache) {
    for (int32_t i = 0; i < FOLD_CACHE; i++) {
        if (cache[i].answer == NULL) continue;

        text_mark(cache[i].key);
        text_mark(cache[i].answer);
    }
}

/* ⚠️ MARKING NEEDS NO SEARCH, because a Value's bytes ARE a payload and the
   header sits immediately before them.  That holds for every String and Char
   in the language precisely because a literal is copied in. */
static void text_mark(const char *payload) {
    if (payload == NULL) return;

    if (checking) { check_text(payload); return; }

    TextHead *head = text_head(payload);

    /* Several markers may reach one text at once, and they write the same bit:
       read first, so a text many things hold is not fought over. */
    if ((__atomic_load_n(&head->flags, __ATOMIC_RELAXED) & TEXT_MARK) == 0)
        __atomic_fetch_or(&head->flags, TEXT_MARK, __ATOMIC_RELAXED);
}

/* Sweeps one owner's chunks, and answers how many bytes of them are live. */
static size_t text_sweep_chunks(TextChunk *chunks, TextLists *lists) {
    size_t live = 0;

    for (TextChunk *chunk = chunks; chunk != NULL; chunk = chunk->previous) {
        size_t at = 0;

        while (at + sizeof(TextHead) <= chunk->used) {
            TextHead *head = (TextHead *)(void *)(chunk->bytes + at);

            if (head->size == 0) break;        /* not a block: stop this chunk */

            if (head->flags & TEXT_PERM) {
                head->flags &= ~TEXT_MARK;
                live += head->size;
            }
            else if (head->flags & TEXT_FREE) {
                /* already on a list */
            }
            else if (head->flags & TEXT_MARK) {
                head->flags = 0;
                live += head->size;
            }
            else {
                text_release(lists, (char *)head + sizeof(TextHead));
            }

            at += (size_t)head->size + sizeof(TextHead);
        }
    }

    return live;
}

/* Sweeps this carrier's own text by the marks of the last collection to
   finish.  At a safe point, where no render is live, so its renders go first;
   and its fold cache's slots are its own, which no collection marks but the
   one it makes itself. */
static int64_t nanos_now(void);
static void    profile_text(int64_t since, size_t live);

static void text_sweep(void) {
    int64_t began = profiling() ? nanos_now() : 0;

    __atomic_fetch_add(&text_sweeps, 1, __ATOMIC_RELAXED);
    alg_stacks()->text_tail_text = NULL;

    renders_forget();

    fold_marked(fold_cache);

    text_live_bytes = text_sweep_chunks(text_chunks, &text_lists);
    text_due        = due_after((int64_t)text_live_bytes);
    text_swept_at   = __atomic_load_n(&text_cycle, __ATOMIC_RELAXED);

    if (began != 0) profile_text(began, text_live_bytes);
}

static void close_open_files(void);


/* ── The object registry ──────────────────────────────────────────────────
   Every heap object, in allocation order, so a sweep has something to walk.

   A side array rather than a link threaded through the objects themselves: it
   costs the same eight bytes an object, leaves every struct the size it was,
   and sweeps contiguously instead of chasing a pointer per object.  The arena
   has no object boundaries [constraint 4 of PROPOSAL-GC.md], so without this
   there is no way to enumerate what was allocated.

   It is deliberately NOT a free list.  Freeing is step 3; this is the step 2
   that makes step 3 possible, and on its own it costs memory rather than
   saving it -- which is recorded in the proposal rather than hidden here. */
static void *arena_alloc(size_t bytes);

/* Set when the collector cannot be trusted -- a root table that could not be
   recorded, say.  A collection that cannot see every root must not run. */
static bool collect_disabled = false;

/* The shadow stack, where generated code registers its locals.  Declared in
   algol.h because the push is inline there and the depth is read and written
   straight by the emitted C; see that comment for why. */
/* The one execution, where there are no carriers; see `alg_stacks` in
   algol.h for why this is a struct behind a pointer rather than six
   variables.  A carrier build points at one of these per carrier. */
#ifdef ALG_CARRIERS
_Thread_local AlgStacks *alg_stacks_of_carrier;
_Thread_local AlgStacks  alg_stacks_of_its_own;
#else
AlgStacks alg_the_only_stacks;
#endif

void alg_root_grow(void) {
    int32_t   room  = alg_root_room < 256 ? 256 : alg_root_room * 2;
    AlgRoots *grown = realloc(alg_root_stack, (size_t)room * sizeof(AlgRoots));

    /* A local that could not be registered is a local a collection cannot
       see, which [RT-029] answers for: an implementation that cannot see all
       of its roots must decline rather than release something still in use. */
    if (grown == NULL) { collect_disabled = true; return; }

    alg_root_stack = grown;
    alg_root_room  = room;
}

/* Held temporaries, where generated code parks each intermediate of an
   expression.  A stack of its own because its lifetime is the statement
   rather than the block; see `alg_hold` in algol.h. */

void alg_hold_grow(void) {
    int32_t room   = alg_hold_room < 256 ? 256 : alg_hold_room * 2;
    Value  *grown  = realloc(alg_holds, (size_t)room * sizeof(Value));

    if (grown == NULL) { collect_disabled = true; return; }

    alg_holds     = grown;
    alg_hold_room = room;
}
/* ---- The stack switch -------------------------------------------------- */

/* Saves the callee-saved registers and the stack pointer of the running stack
 * into *from, loads them from `to`, and returns into whatever that stack was
 * last doing.
 *
 * ONE function for both directions, as `alg_execution_swap` is: a switch away
 * and a switch back are the same operation from opposite sides.
 *
 * ⚠️ IT IS HAND-WRITTEN BECAUSE `swapcontext` IS NOT AVAILABLE TO US, which
 * was measured rather than assumed.  It works on this platform and macOS marks
 * it "No longer supported", emitting a deprecation warning per call -- and
 * `--compile` copies this file into every program's build, so that would be
 * four warnings in the output of everyone who builds an emitted program.  It
 * is also about fifty times slower than this.
 *
 * ⚠️ AND ONLY WHAT CAN BE TESTED IS WRITTEN.  AArch64, x86-64 SysV and
 * Microsoft x64 are here, and each has been RUN rather than merely compiled.
 * A platform without a switch gets ALG_COROUTINES undefined and refuses at RUN
 * time by name -- the shape [INI-008] already uses for a build without foreign
 * calls -- rather than failing to build or, far worse, running assembly nobody
 * has executed.
 *
 * ⚠️ NEITHER WRITING AN ARM NOR TESTING ONE WANTS THAT PLATFORM IN FRONT OF
 * YOU, which is how the Windows one came to exist.  The switch is a string in
 * this file, so writing wants the ABI and nothing else; the testing is
 * `.github/workflows/windows.yml`, which builds both binaries on a runner and
 * runs a coroutine on each.  Write the arm, push a branch, read the run.
 *
 * ⚠️ AND AN ARM THAT NOTHING RUNS PASSES CI, which is the trap that loop has
 * now sprung twice.  No test block on any platform makes a coroutine, so the
 * Windows arm went green on the run that first carried it -- green meaning
 * only that the assembly ASSEMBLED.  The step that resumes one, yields two
 * frames down, closes it and raises out of it segfaulted immediately
 * afterwards; see ALG_SWITCH_FRAME below for what it found.  The run before
 * that had caught `as_coroutine` sitting on the wrong side of this `#if`,
 * which every machine here compiles straight past.
 *
 * ⚠️ THE x86-64 ARM BELOW IS RUN HERE, not merely compiled, and the same trick
 * is why there is no excuse for an untested arm.  Apple Silicon builds it with
 * `cc -arch x86_64` and Rosetta runs it, so an aarch64 machine exercises the
 * SysV switch for real: 252 tests and every coroutine case, byte-identical to
 * native.  The only thing a platform gate can hide is an arm nobody thought
 * to run.
 *
 * ⚠️ `-DALG_NO_COROUTINES` FORCES THE NO-SWITCH PATH, and it exists because
 * that path shipped UNCOMPILED.  "Refuses at run time rather than failing to
 * build" is only true if somebody builds it, and every machine this repository
 * is developed on has a switch -- so `as_coroutine` sat inside this gate while
 * three members outside it called it, and the first compiler to say so was
 * MinGW in CI, after a green pull request. The flag makes the other half of
 * this `#if` buildable in one command on any machine, which is what
 * `./bootstrap/build.sh` and the compile checks in CLAUDE.md now use.
 */
#if (defined(__aarch64__) || defined(__arm64__)) && !defined(ALG_NO_COROUTINES)
#  define ALG_COROUTINES 1
#  if defined(__APPLE__)
#    define ALG_SYM(n) "_" #n
#  else
#    define ALG_SYM(n) #n
#  endif
/* x19-x28, x29 (fp), x30 (lr), d8-d15: twelve general and eight floating,
   160 bytes, which is already a multiple of sixteen as sp must be. */
#  define ALG_SWITCH_FRAME 160
#  define ALG_SWITCH_RETURN_SLOT 11          /* x30 sits at offset 88 */
void alg_stack_switch(void **from, void *to);
__asm__(
"   .text                            \n"
"   .align 4                         \n"
"   .globl " ALG_SYM(alg_stack_switch) "\n"
ALG_SYM(alg_stack_switch) ":         \n"
"   stp x19, x20, [sp, #-160]!       \n"
"   stp x21, x22, [sp, #16]          \n"
"   stp x23, x24, [sp, #32]          \n"
"   stp x25, x26, [sp, #48]          \n"
"   stp x27, x28, [sp, #64]          \n"
"   stp x29, x30, [sp, #80]          \n"
"   stp d8,  d9,  [sp, #96]          \n"
"   stp d10, d11, [sp, #112]         \n"
"   stp d12, d13, [sp, #128]         \n"
"   stp d14, d15, [sp, #144]         \n"
"   mov x2, sp                       \n"
"   str x2, [x0]                     \n"
"   mov sp, x1                       \n"
"   ldp d14, d15, [sp, #144]         \n"
"   ldp d12, d13, [sp, #128]         \n"
"   ldp d10, d11, [sp, #112]         \n"
"   ldp d8,  d9,  [sp, #96]          \n"
"   ldp x29, x30, [sp, #80]          \n"
"   ldp x27, x28, [sp, #64]          \n"
"   ldp x25, x26, [sp, #48]          \n"
"   ldp x23, x24, [sp, #32]          \n"
"   ldp x21, x22, [sp, #16]          \n"
"   ldp x19, x20, [sp], #160         \n"
"   ret                              \n");

#elif defined(__x86_64__) && !defined(_WIN32) && !defined(ALG_NO_COROUTINES)
#  define ALG_COROUTINES 1
#  if defined(__APPLE__)
#    define ALG_SYM(n) "_" #n
#  else
#    define ALG_SYM(n) #n
#  endif
/* rbp, rbx, r12-r15, then the address `ret` jumps to: seven slots.  A frame
   placed on a sixteen-byte boundary leaves the entry function's rsp congruent
   to 8 modulo 16, which is what a `call` would have left. */
#  define ALG_SWITCH_FRAME 56
#  define ALG_SWITCH_RETURN_SLOT 6
void alg_stack_switch(void **from, void *to);
__asm__(
"   .text                            \n"
"   .globl " ALG_SYM(alg_stack_switch) "\n"
ALG_SYM(alg_stack_switch) ":         \n"
"   pushq %rbp                       \n"
"   pushq %rbx                       \n"
"   pushq %r12                       \n"
"   pushq %r13                       \n"
"   pushq %r14                       \n"
"   pushq %r15                       \n"
"   movq %rsp, (%rdi)                \n"
"   movq %rsi, %rsp                  \n"
"   popq %r15                        \n"
"   popq %r14                        \n"
"   popq %r13                        \n"
"   popq %r12                        \n"
"   popq %rbx                        \n"
"   popq %rbp                        \n"
"   ret                              \n");

#elif defined(__x86_64__) && defined(_WIN32) && !defined(ALG_NO_COROUTINES)
#  define ALG_COROUTINES 1
#  define ALG_SYM(n) #n                  /* PE on x86-64 has no underscore */

/* Microsoft x64 keeps MORE than SysV and that is the whole difference: rbx,
   rbp, rdi, rsi and r12-r15 are callee-saved here, and so are xmm6-xmm15.
   SysV saves six registers and no vector state; this saves eight and ten.
   Sixty-four bytes of general registers, a hundred and sixty of vector, then
   the address `ret` jumps to.
 *
 * ⚠️ `movups` RATHER THAN `movaps`, deliberately.  The aligned form faults on
 * an address that is not a multiple of sixteen, and the alignment a switch
 * arrives at is exactly the thing this file cannot measure on a platform it
 * cannot run.  The unaligned form has been the same speed as the aligned one
 * on every x86-64 part since Nehalem when the address happens to be aligned,
 * which it will be -- so this trades nothing for removing a whole class of
 * crash from the one arm nobody here can execute.
 *
 * ⚠️ AND THE THREAD ENVIRONMENT BLOCK IS SWAPPED ALONGSIDE IT, which is the
 * part that makes this more than a register shuffle.  See
 * `coroutine_bounds_swap`. */
/* ⚠️ 240 RATHER THAN THE 232 THE SAVES OCCUPY, so that the trampoline is
 * entered with rsp congruent to 8 modulo 16 -- which is what a `call` leaves
 * and therefore what the compiler's prologue assumes.  The saves are 224 bytes
 * and the return address sits above them at offset 224; a frame of 232 would
 * put that slot at `top - 8` and hand the trampoline `top`, congruent to 0,
 * and Microsoft x64 spills vector registers with the ALIGNED form.  Eight
 * bytes of padding at the top of the frame buys the right parity.
 *
 * The POSIX arms above hand over 0 and work, measured: an over-aligned local
 * in the trampoline lands aligned on both.  This one is written to the rule
 * rather than to that observation, because it is the arm that cannot be run
 * here. */
#  define ALG_SWITCH_FRAME 240
#  define ALG_SWITCH_RETURN_SLOT 28
void alg_stack_switch(void **from, void *to);
__asm__(
"   .text                            \n"
"   .globl " ALG_SYM(alg_stack_switch) "\n"
ALG_SYM(alg_stack_switch) ":         \n"
"   subq $224, %rsp                  \n"
"   movups %xmm6,    0(%rsp)         \n"
"   movups %xmm7,   16(%rsp)         \n"
"   movups %xmm8,   32(%rsp)         \n"
"   movups %xmm9,   48(%rsp)         \n"
"   movups %xmm10,  64(%rsp)         \n"
"   movups %xmm11,  80(%rsp)         \n"
"   movups %xmm12,  96(%rsp)         \n"
"   movups %xmm13, 112(%rsp)         \n"
"   movups %xmm14, 128(%rsp)         \n"
"   movups %xmm15, 144(%rsp)         \n"
"   movq %rbx, 160(%rsp)             \n"
"   movq %rbp, 168(%rsp)             \n"
"   movq %rdi, 176(%rsp)             \n"
"   movq %rsi, 184(%rsp)             \n"
"   movq %r12, 192(%rsp)             \n"
"   movq %r13, 200(%rsp)             \n"
"   movq %r14, 208(%rsp)             \n"
"   movq %r15, 216(%rsp)             \n"
"   movq %rsp, (%rcx)                \n"
"   movq %rdx, %rsp                  \n"
"   movups   0(%rsp), %xmm6          \n"
"   movups  16(%rsp), %xmm7          \n"
"   movups  32(%rsp), %xmm8          \n"
"   movups  48(%rsp), %xmm9          \n"
"   movups  64(%rsp), %xmm10         \n"
"   movups  80(%rsp), %xmm11         \n"
"   movups  96(%rsp), %xmm12         \n"
"   movups 112(%rsp), %xmm13         \n"
"   movups 128(%rsp), %xmm14         \n"
"   movups 144(%rsp), %xmm15         \n"
"   movq 160(%rsp), %rbx             \n"
"   movq 168(%rsp), %rbp             \n"
"   movq 176(%rsp), %rdi             \n"
"   movq 184(%rsp), %rsi             \n"
"   movq 192(%rsp), %r12             \n"
"   movq 200(%rsp), %r13             \n"
"   movq 208(%rsp), %r14             \n"
"   movq 216(%rsp), %r15             \n"
"   addq $224, %rsp                  \n"
"   ret                              \n");
#endif

/* ---- What an execution owns ----------------------------------------- */


/* What an execution OWNS rather than shares, gathered so that a switch
   exchanges all of it with one call.

   Every member stays a PLAIN GLOBAL, read and written exactly as before; this
   holds a copy rather than becoming the storage.  That is forced rather than
   chosen: `algol.h` says the shadow stack's depth is "read and written DIRECTLY
   by generated code -- `int32_t r = alg_root_top;` to save, `alg_root_top = r;`
   to restore -- because a block boundary is far more common than a declaration
   and a call per brace is a cost the generated code should not carry", and
   `alg_root` and `alg_hold` are `static inline` beside it for the same reason.
   Turning these into `exec->root_top` would put an indirection on the hottest
   line the emitter writes.  `prism` asked for this shape to keep its own
   patched fast paths mergeable, and it is the only shape the contract allows.

   ⚠️ AND IT MEANS ONE EXECUTION AT A TIME PAYS NO THREAD-LOCAL COST AT ALL.
   The proposal's deciding figure -- +15% on a call-heavy compiled `Fib (27)`
   -- was measured with this record made thread-local.  A struct exchanged at
   the switch is not thread-local: the globals stay globals, and the cost is a
   dozen word stores against a switch already measured in tens of nanoseconds.
   The +15% belongs to CARRIERS, where executions run at the same time on
   different cores and a plain global stops being sound.

   The six groups are what the audit of every mutable module-level piece of
   this file found to be per-execution.  The arena, the object registry, the
   free lists, the four content-keyed caches and the intern tables are shared,
   and safely so while one execution runs at a time. */

/* How much stack an execution of its own gets, and what guards it.
 *
 * RESERVED rather than allocated: the mapping is private and anonymous, so the
 * operating system commits a page only where one is touched.  A coroutine that
 * nests shallowly costs the pages it uses, not this figure -- which is what
 * lets ten thousand of them exist at once.
 *
 * ⚠️ The guard page is UNDER the stack and is seen to fault.  A deliberate
 * hundred-thousand-frame recursion inside a coroutine dies at the guard rather
 * than writing into whatever the mapping sits above; on arm64 that arrives as
 * SIGBUS rather than SIGSEGV. Without it an overflow is silent corruption of
 * another execution's state, which is the worst failure in this file.
 *
 * ⚠️ IT MATCHES THE PROCESS STACK ON POSIX, so moving a recursion inside a
 * coroutine does not change how deep it may go.  At a megabyte it did: a
 * recursive walk measured 738 frames on the main stack and 90 inside a
 * coroutine, interpreted, and the 8x was this figure against the 8 MB the
 * operating system gives the main thread.  Reported by `algol24-library` as
 * H-4, whose own sweep is the proof that the two are independent -- the
 * coroutine figure does not move when `ulimit -s` is cut to an eighth, while
 * the main figure is linear in it and meets 90 exactly at a megabyte.  So the
 * tree walker spends about 11 KB of C stack per guest frame wherever it runs,
 * and a coroutine was not a worse place to recurse but a smaller one.  Eight
 * megabytes is the default `ulimit -s` on macOS and on Linux alike, which is
 * what makes one constant serve both.
 *
 * ⚠️ SO THE RULE IS "WHAT THE MAIN THREAD GETS" AND THE NUMBERS DIFFER BECAUSE
 * THE PLATFORMS DO.  macOS and Linux both default `ulimit -s` to 8 MB; a PE
 * image reserves 1 MB for its main thread unless the link says otherwise.
 * Matching each platform's own figure is what makes the PROPERTY portable
 * while the constant is not -- a recursion moved inside a coroutine keeps its
 * depth on all three platforms, which is the thing a program can rely on.
 *
 * ⚠️ AND MATCHING IT ALSO COSTS WINDOWS NOTHING IT WAS NOT ALREADY PAYING.
 * `coroutine_region_make` commits its whole region there rather than reserving
 * it -- its own comment is why -- so this figure per coroutine bounds how many
 * a Windows program may have, where on POSIX nothing does.  Eight megabytes
 * there would cut that bound eightfold; a megabyte on POSIX would cost depth
 * for a reservation that is free.  Measured free at scale: ten thousand
 * suspended coroutines read 440 MB resident at either figure, interleaved,
 * because an untouched page is never committed.
 *
 * The asymmetry no corpus case can see, and that is deliberate: how deep a
 * program may recurse is not a conformance question and nothing in the
 * language promises a figure -- only that an execution of its own gets as much
 * as the main one [RT-037]. */
#if defined(_WIN32)
#define ALG_STACK_ROOM (1024 * 1024)
#else
#define ALG_STACK_ROOM (8 * 1024 * 1024)
#endif

typedef enum {
    CO_FRESH,       /* made, and its body has not been entered */
    CO_SUSPENDED,   /* gave way, and can be resumed where it stopped */
    CO_RUNNING,     /* on the stack now */
    CO_DONE         /* its body returned, or it was closed */
} CoState;

typedef struct ObjCoroutine {
    Obj     obj;

    Value   body;         /* what to run: any callable [FUN-011] */
    Value   current;      /* what the last `Yield` handed over */
    Value   raised;       /* a raise that escaped the body, carried out */
    bool    blew;         /* whether `raised` holds one */
    bool    closing;      /* its next `Yield` unwinds rather than answers */
    int64_t counted;      /* what it has added to `heap_bytes` beside its body */

    CoState state;

    void   *region;       /* the whole mapping, guard page included */
    size_t  region_bytes;
    void   *sp;           /* where this execution resumes */
    void   *resume_sp;    /* where its RESUMER resumes, filled by Resume */

    /* The bounds the operating system is told the running stack has, exchanged
       with the thread's on every switch.  Meaningful on Windows alone and held
       unconditionally, two pointers being cheaper than an `#ifdef` inside a
       structure.  See `coroutine_bounds_swap`. */
    void   *stack_high;
    void   *stack_low;

    /* Its own roots, holds, frames, renders and scratch.  Held here while it
       is suspended, exchanged into the globals while it runs.
       ⚠️ WHILE THIS COROUTINE RUNS, `own` HOLDS ITS RESUMER'S STATE, the
       exchange having put this one's into the globals.  That is what makes
       marking it unconditionally correct: suspended, these are its own roots;
       running, they are the roots of whoever is waiting for it -- and both are
       live, and neither is reachable by any other path. */
    AlgExecution own;

    /* The four buffers this execution renders numbers into, inside the object
       so that making a coroutine is one allocation and a switch is one word
       rather than 256 bytes copied each way. */
    char scratch[TEXT_SCRATCH][TEXT_SCRATCH_ROOM];

    struct ObjCoroutine *resumer;   /* who to give way to; NULL is the main
                                       execution */
} ObjCoroutine;


/* Forward, because the collector releases a coroutine's stack and sits above
   the coroutine machinery in this file -- the sweep has to run before anything
   that allocates, and a coroutine's entry points call `alg_call`, which is
   most of the rest of the runtime. */
#ifdef ALG_COROUTINES
static void coroutine_stack_free(ObjCoroutine *co);
#endif

static bool coroutine_method(Value receiver, const char *name, Value *args,
                             int32_t count, Value *result);

/* ONE REGISTRY, PHYSICALLY A CHAIN OF SEGMENTS.  Every object is registered
   exactly once and the collector walks every segment, so this is the same
   logical structure the array was -- what changes is who may append.  A
   carrier appends to a segment of its own without a lock, where a single array
   would need one per allocation: `obj_register` runs on EVERY allocation, so a
   shared registry is a lock on the hottest path there is.
   `spike/carriers/` measured that at 0.53x the throughput of one carrier.

   ⚠️ SEGMENTED AND NOT PARTITIONED, which is the distinction the whole design
   turns on.  A registry PER CARRIER would make the invariant "each object
   exactly once PER CARRIER", and then a carrier handing a value back to
   another is an object one of them will sweep while the other still holds it
   -- demonstrated in `spike/carriers/handover.c`, where the main execution
   read [1999999, 2000000] for [11, 22].  One logical registry has no such
   question to answer.

   ⚠️ AND THE FREE LISTS ALREADY HAVE THIS SHAPE, bucketed by size class, so
   this is a second partition of a structure that had one rather than a new
   scheme. */
#define REGISTRY_ROOM 1024

typedef struct RegistrySegment {
    /* Whether some carrier is filling this one.  A carrier appends only to a
       segment nobody else is filling, or two of them write one `count` and the
       same slots.

       This named the carrier's SLOT, and a slot comes back: two threads that
       had held one number in turn could both think a segment theirs.  Whether
       anybody is filling it is the whole question. */
    bool                    filling;

    struct RegistrySegment *next;
    struct RegistrySegment *roomy;     /* the next with room; see `obj_roomy` */

    /* The next for a sweep to take.  A collection lists the segments it sweeps
       in its stop apart from those swept after it (`later_main`), so a sweep
       does not walk `next`, which a carrier making a segment meanwhile puts in
       front of. */
    struct RegistrySegment *sweep_link;
    size_t                  count;
    Obj                    *objects[REGISTRY_ROOM];
} RegistrySegment;

/* The heap state a CARRIER owns, reached through one pointer.

   ⚠️ ONE RECORD AND NOT THREE THREAD-LOCAL VARIABLES, for the reason
   `alg_stacks` gives in algol.h: a variable qualified `_Thread_local`
   costs a descriptor access per variable per use, and the bump pair is
   touched on EVERY allocation.  `spike/carriers/` measured the per-variable
   form at +16% and the record at nothing.

   ⚠️ THE CHUNK LIST AND THE SEGMENT LIST STAY SHARED, which is the whole
   design: a carrier bumps its own block and fills its own segment, while
   `arena_chunks` and `obj_segments` remain one list each so that the
   collector walks every object and the arena is freed once.  Segmented,
   not partitioned.

   Nothing creates a carrier yet, so with `ALG_CARRIERS` off this is the
   one heap and the generated code is what it was. */
typedef struct {
    char            *arena_next;   /* the bump pointer into its own block */
    size_t           arena_left;
    RegistrySegment *appending;    /* the registry segment it fills */
    int64_t          uncounted;    /* bytes not yet in `heap_bytes` */
    int64_t          counted;      /* all it has put in, for `swept_bytes` */
} AlgHeap;

#ifdef ALG_CARRIERS
static _Thread_local AlgHeap *alg_heap_of_carrier;
static _Thread_local AlgHeap  alg_heap_of_its_own;

/* A carrier that has not been given one uses its own, so that a carrier
   build RUNS rather than merely compiles -- every thread starts with a null
   pointer, the main execution included. */
static inline AlgHeap *alg_heap(void) {
    if (alg_heap_of_carrier == NULL) alg_heap_of_carrier = &alg_heap_of_its_own;

    return alg_heap_of_carrier;
}
#else
static AlgHeap alg_the_only_heap;

static inline AlgHeap *alg_heap(void) { return &alg_the_only_heap; }
#endif

/* Defined after the struct, or a macro over a field name expands inside the
   member declarations above. */
#define arena_next    (alg_heap()->arena_next)
#define arena_left    (alg_heap()->arena_left)
#define obj_appending (alg_heap()->appending)
#define heap_uncounted (alg_heap()->uncounted)

static void heap_count(void) {
    int64_t now = __atomic_add_fetch(&heap_bytes, heap_uncounted, __ATOMIC_RELAXED);

    alg_heap()->counted += heap_uncounted;
    heap_uncounted = 0;

    if (now >= __atomic_load_n(&heap_due, __ATOMIC_RELAXED)) collect_soon();
}

static inline void heap_grew(int64_t bytes) {
    heap_uncounted += bytes;

    if (heap_uncounted >= HEAP_BATCH || heap_uncounted <= -HEAP_BATCH) heap_count();
}

/* ── The carriers ─────────────────────────────────────────────────────────
 *
 * Every carrier, so that a collection can reach the roots of all of them.
 *
 * ⚠️ A THREAD-LOCAL CANNOT BE ENUMERATED, which is the whole reason this
 * exists.  A carrier's record and heap are reached through `alg_stacks` and
 * `alg_heap`, and no amount of asking the compiler will produce the set of
 * them -- so each carrier registers the ADDRESS of its own, once, when it
 * enters.  A thread-local's address is stable within its thread, so nothing
 * has to be published at a safe point and nothing has to be swapped.
 *
 * ⚠️ AND A COROUTINE IS NOT A CARRIER.  A suspended coroutine's record is
 * reached through its object, which the collector already marks; this is for
 * records no object owns.  Conflating them would mark a coroutine twice,
 * which is harmless, and would make `alg_carrier_leave` the wrong question to
 * ask about a yield, which is not.
 */
#define CARRIERS_MOST 64

/* How many units may declare per-carrier globals.  One span each. */
#define FILLERS_MOST 64

typedef struct {
    Value  **table;
    int32_t  count;
} RootSpan;

typedef struct {
    /* ⚠️ READ AND WRITTEN ATOMICALLY, because this field is PUBLICATION and
       the two sides hold different locks.  `alg_carrier_enter` and
       `alg_carrier_leave` write it under `heap_lock`, where `carriers_running`
       reads it under `world_lock` -- and that count is what a stop waits for,
       so a stale read is a collection that waits for one carrier fewer than
       exists.  Nothing orders one lock against the other, so the ordering has
       to be on the field: `carrier_published`/`carrier_publish` are the only
       way it is touched, and ThreadSanitizer named this as a write in
       `alg_carrier_enter` against a read in `alg_carrier_park`. */
    AlgExecution *stacks;
    AlgHeap      *heap;

    /* This carrier's own copies of every unit's per-carrier globals, filled as
       it enters.  One table per carrier rather than one for the process,
       because the ADDRESSES differ per thread.

       ⚠️ ONE SPAN PER UNIT AND NOT ONE TABLE PER CARRIER.  Each unit emits its
       own table, so a single slot would have the second unit's filler overwrite
       the first's -- a latent wrong answer the moment a second unit declares a
       `carrier var`, which nothing today would have caught. */
    RootSpan      spans[FILLERS_MOST];
    int32_t       span_count;

    /* Its fold cache, which a collection marks for every carrier: see
       `fold_marked`. */
    FoldSlot     *fold;
} AlgCarrier;

static AlgCarrier carriers[CARRIERS_MOST];
/* ⚠️ HOW MANY SLOTS HAVE EVER BEEN IN PLAY AT ONCE, and read atomically for
   the reason `stacks` is: written under `heap_lock`, read under `world_lock`
   as the bound of the walk that counts who must park.  A stale SMALLER value
   is a just-registered carrier the walk does not reach, which is the same
   collection-beside-a-carrier this release is about. */
static int32_t    carriers_known = 0;

static inline int32_t carriers_count(void) {
    return __atomic_load_n(&carriers_known, __ATOMIC_ACQUIRE);
}

static inline void carriers_count_set(int32_t many) {
    __atomic_store_n(&carriers_known, many, __ATOMIC_RELEASE);
}

/* The one pair that touches `stacks`, so the two sides cannot drift apart.
   Release on the way out and acquire on the way in: a carrier's record is
   fully written before the slot says so, and a reader that sees the slot sees
   the record. */
static inline AlgExecution *carrier_published(int32_t which) {
    return __atomic_load_n(&carriers[which].stacks, __ATOMIC_ACQUIRE);
}

static inline void carrier_publish(int32_t which, AlgExecution *what) {
    __atomic_store_n(&carriers[which].stacks, what, __ATOMIC_RELEASE);
}

/* Which slot this carrier took, or -1 for a thread that never entered --
   one the library made for its own purposes and never gave guest code to. */
static ALG_PER_CARRIER int32_t carrier_slot = -1;

/* How many times this thread has entered without leaving.
 *
 * ⚠️ ENTER AND LEAVE ARE A PAIR NOW, AND THE ASYMMETRY THEY HAD WAS A TRAP A
 * CONSUMER FELL INTO IMMEDIATELY.  The note that stood where this is used said
 * *"leaving is not symmetric with this and does not need to be: one `leave`
 * frees the slot, and a thread that entered twice asked for one thing"* --
 * which is true of the roster and false of the CALLER, because `enter` answers
 * the same slot whether it acquired one or found the thread already had one.
 * So the obvious shape, `enter` / use / `leave`, EVICTS a thread that was
 * already registered -- and on main, which `alg_set_arguments` registers,
 * that evicts carrier 0: the program runs on with its own roots unmarked and
 * the collector sweeps what main is holding.
 *
 * `algol24-library` wrote exactly that pair and shipped it: every program of
 * theirs that reached a carrier at all had main off the roster from its first
 * `Offload`, because the answer is cached per process.  Counting makes the
 * obvious shape correct instead of making it a documented hazard.
 *
 * ⚠️ AND `which != carrier_slot` IS NOT THE GUARD, which was offered as one
 * and measured before being believed.  The evicting call passes the caller's
 * OWN slot -- `which == carrier_slot == 0` -- so a test for leaving someone
 * else's would never have fired.  The fault is the pairing, not the argument. */
static ALG_PER_CARRIER int32_t carrier_depth = 0;

/* How many declared blocking spans this carrier is inside.
 *
 * ⚠️ A SPAN MUST BE LEFT ON EVERY WAY OUT, and a raise is one of them.  The
 * runtime's own I/O declares itself blocking so a collector does not wait for a
 * thread sitting in `fread`; a `file_error` from inside that `fread` then jumps
 * straight to a handler, and without this the count never comes back down and
 * the next collection waits for a carrier that is already running guest code.
 * `AlgFrame` records this depth and `alg_raise` unwinds to it, which is exactly
 * what it already does for the root and hold stacks. */
#ifdef ALG_CARRIERS
static ALG_PER_CARRIER int32_t blocking_depth = 0;

int32_t alg_blocking_depth(void) { return blocking_depth; }

/* Leaves every span opened since `to`, which is what a raise skipped past.
 *
 * It may WAIT, and that is correct rather than a hazard: leaving the last span
 * means this carrier is about to run guest code again, so a stop in progress
 * must finish first.  That is the same wait the next safe point would do. */
void alg_blocking_unwind(int32_t to) {
    while (blocking_depth > to) alg_carrier_blocking(0);
}
#endif

static RegistrySegment *obj_segments  = NULL;   /* every segment, for the walk */

#ifdef ALG_CARRIERS

/* The two places a carrier touches a SHARED list, and the only two locks on
 * the allocation path.
 *
 * ⚠️ PER CARRIER IS NOT THE SAME AS UNSHARED, which is what faulted: the bump
 * pointer and the registry segment are a carrier's own, but a refill links a
 * new chunk into `arena_chunks` and a full segment links a new one into
 * `obj_segments` -- both of them lists the collector walks.  The spike guarded
 * these and this runtime did not, so four carriers allocating faulted on the
 * first refill that raced.
 *
 * ⚠️ AND THEY ARE RARE BY CONSTRUCTION, which is why a lock is the right
 * answer here and the wrong one per allocation: a refill happens once per
 * ARENA_CHUNK and a segment once per REGISTRY_ROOM objects.
 * `spike/carriers/` measured a lock on every allocation at 0.53x the
 * throughput of one carrier; these two are off that path.
 */
/* ⚠️ NEITHER OF THIS AND `world_lock` IS EVER HELD ACROSS THE OTHER, and that
 * is a rule rather than an accident -- two locks taken in both orders is a
 * deadlock, and these two are taken by the same three functions.
 * `alg_carrier_enter` releases this one BEFORE it parks; `world_stop` releases
 * `world_lock` before the sweep begins, so the collector holds neither while it
 * walks; and every reader of the roster under `world_lock` reaches it through
 * `carrier_published`/`carriers_count`, which take no lock at all.  That last
 * one is why those accessors are atomic rather than guarded: guarding them
 * would be exactly the nesting this forbids. */
static pthread_mutex_t heap_lock = PTHREAD_MUTEX_INITIALIZER;

static void heap_enter(void) { pthread_mutex_lock(&heap_lock); }
static void heap_leave(void) { pthread_mutex_unlock(&heap_lock); }
#else
/* No carriers: nothing to exclude, and the calls fold away. */
static inline void heap_enter(void) { }
static inline void heap_leave(void) { }
#endif

/* The segments a sweep left at least half empty that no carrier is filling.
 * Each sweep lists them afresh, and `obj_register` takes one under `heap_lock`
 * before it makes another.
 *
 * ⚠️ WITHOUT IT THE REGISTRY GREW WITH EVERYTHING EVER ALLOCATED.  A sweep
 * moved its carrier back to one segment with room, and once that filled every
 * later segment was new, whatever the sweep had emptied -- and both walks of a
 * collection visit them all.  `prism` measured 185,000 segments over a steady
 * 105,000 live objects, and a stop of 49 ms that should have been 6.
 *
 * ⚠️ HALF EMPTY AND NOT MERELY ROOM, so that taking one is worth its lock: it
 * holds 512 objects or more before the next. */
static RegistrySegment *obj_roomy = NULL;

static void obj_register(Obj *obj) {
    if (obj_appending == NULL || obj_appending->count == REGISTRY_ROOM) {
        heap_enter();

        RegistrySegment *fresh = obj_roomy;

        if (fresh != NULL) {
            obj_roomy      = fresh->roomy;
            fresh->filling = true;
        }

        if (obj_appending != NULL) obj_appending->filling = false;

        heap_leave();

        obj_appending = fresh;

        if (fresh == NULL) {
            fresh = malloc(sizeof *fresh);

            /* Out of memory here is not fatal to the PROGRAM, only to
               collection: an unregistered object is simply one a sweep will
               never free, which is the behaviour every object had before this
               existed. */
            if (fresh == NULL) return;

            fresh->filling = true;
            fresh->roomy   = NULL;
            fresh->count   = 0;

            heap_enter();
            fresh->next  = obj_segments;
            obj_segments = fresh;
            heap_leave();

            obj_appending = fresh;
        }
    }

    obj_appending->objects[obj_appending->count++] = obj;
}

/* Allocates an object, tags it, and registers it.  The one door every object
   constructor goes through, so that nothing can be allocated and forgotten. */
static Obj *obj_spare(size_t bytes);

static const char *made_named(ObjType type);

static void *obj_alloc(size_t bytes, ObjType type) {
    /* An instance is counted where its class is known, a line below its call. */
    if (profiling() && type != OBJ_INSTANCE) profile_made(made_named(type));

    heap_grew((int64_t)bytes);

    /* A swept object of this size, if the collector left one -- which is the
       whole point of sweeping: the memory comes back here or nowhere. */
    Obj *obj = obj_spare(bytes);

    /* Made while a collection marks, it is this collection's: nothing could
       have been in it when the collection began. */
    uint8_t born = __atomic_load_n(&alg_marking, __ATOMIC_RELAXED) ? mark_now : 0;

    if (obj != NULL) {
        obj->type   = type;
        obj->marked = born;
        obj->dead   = false;

        /* Re-entered, because the sweep that released it also dropped it from
           the registry -- which is what keeps a collection proportional to
           what is alive rather than to everything ever allocated. */
        obj_register(obj);

        return obj;
    }

    obj = arena_alloc(bytes);

    obj->type   = type;
    obj->marked = born;
    obj->dead   = false;

    obj_register(obj);

    return obj;
}

/* What a profile calls a kind of object; an instance is called by its class. */
static const char *made_named(ObjType type) {
    switch (type) {
        case OBJ_LIST:      return "List";
        case OBJ_SET:       return "Set";
        case OBJ_STACK:     return "Stack";
        case OBJ_ARRAY:     return "Array";
        case OBJ_MAP:       return "Map";
        case OBJ_BUFFER:    return "Buffer";
        case OBJ_FILE:      return "TextFile";
        case OBJ_BIGINT:    return "Integer";
        case OBJ_CELL:      return "cell";
        case OBJ_CLOSURE:   return "closure";
        case OBJ_COROUTINE: return "Coroutine";
        default:            return "other";
    }
}

/* ── Roots ────────────────────────────────────────────────────────────────
   Every module-level variable of every unit, by address.

   A unit's globals are emitted as C statics -- `static Value v_top;` -- so the
   emitter can hand their addresses over in `init_<Unit>()` and the global root
   set is PRECISE.  No stack scanning for it, and no guessing.

   What this does not cover is a value living only in a C local.  That is why
   collection happens at a safe point chosen by the caller rather than
   whenever the arena grows: the VM collects at the top of its dispatch loop,
   where every live guest value is on `Slots` or in a global and no handler is
   part-way through. */
typedef struct {
    Value  **slots;
    int32_t  count;
} RootTable;

static RootTable *root_tables = NULL;
static int32_t    root_count  = 0;
static int32_t    root_room   = 0;

void alg_roots(Value **slots, int32_t count) {
    if (root_count == root_room) {
        int32_t    room  = root_room < 8 ? 8 : root_room * 2;
        RootTable *grown = realloc(root_tables, (size_t)room * sizeof(RootTable));

        /* Without room for the table a collection would not see these
           globals, so the safe answer is to refuse to collect at all rather
           than to collect without them. */
        if (grown == NULL) { collect_disabled = true; return; }

        root_tables = grown;
        root_room   = room;
    }

    root_tables[root_count].slots = slots;
    root_tables[root_count].count = count;
    root_count++;
}

/* Flushes and closes what the operating system will not tidy by itself, and
   frees nothing.

   ⚠️ The arena is NOT returned at exit, deliberately.  The kernel reclaims a
   process's address space whichever way it leaves, so walking the chunk list
   to hand it back was pure waste -- and `free_all_buffers` and
   `seq_forget_spares` went with it for the same reason.

   `close_open_files` stays, because a buffered write that never reaches the
   disk is a wrong answer rather than a tidiness question.  It is also where a
   twenty-six-minute exit spin lived, and the cause was not here: a released
   ObjFile stayed linked in `all_files` with its `next` overwritten.  The sweep
   exempts OBJ_FILE now, where the fix belongs. */
/* ── ALG_MEM_REPORT ───────────────────────────────────────────────────────
   What the text heap and the arena actually hold, written at exit.
   It earns its place: `Str` on something already text was copying rather
   than widening a tag, and this is what showed it -- 8,975 MB of chunks
   holding 21.7 MB of live text.  No cost but one counter per CHUNK. */
/* How many segments the registry has, counted only where somebody asks. */
static size_t registry_segments(void) {
    size_t many = 0;

    for (RegistrySegment *seg = obj_segments; seg != NULL; seg = seg->next) many++;

    return many;
}

/* ── What collections have cost ───────────────────────────────────────────
   Written by whoever collects, before anybody else runs again, and read by any
   thread at any time: a carrier inside a blocking call is not stopped. */
static int64_t collections_made     = 0;
static int64_t collections_nanos    = 0;    /* all of them together */
static int64_t collections_longest  = 0;
static int64_t collections_live     = 0;    /* objects the last one kept */

/* A clock that only goes forward, in nanoseconds from nowhere in particular. */
static int64_t nanos_now(void) {
#if defined(_WIN32)
    LARGE_INTEGER ticks, each;

    QueryPerformanceCounter(&ticks);
    QueryPerformanceFrequency(&each);

    return (int64_t)((double)ticks.QuadPart * 1e9 / (double)each.QuadPart);
#else
    struct timespec now;

    clock_gettime(CLOCK_MONOTONIC, &now);

    return (int64_t)now.tv_sec * 1000000000 + now.tv_nsec;
#endif
}

/* ── The profile ──────────────────────────────────────────────────────────
 *
 * What a run cost, written as text where it is asked for: `ALG_PROFILE=path`
 * profiles a whole run and writes at exit, and the five `alg_profile_*` entry
 * points give a program a window of one.  `finished/PROPOSAL-PROFILER.md` is
 * the design.
 *
 * This is its TIMELINE: a line per stop of the collector with what the stop
 * spent where, a line per sweep that ran outside one, and a line per mark a
 * program made.  It is what tells "the frame was slow because the world
 * stopped" from "the frame was slow because of the program".
 *
 * ⚠️ OFF COSTS ONE RELAXED LOAD PER STOP, and no clock is read.  Every site
 * asks `profiling ()` before it reads one.
 *
 * ⚠️ `profile_lock` IS A LEAF, as `handoff_lock` is.  A stop's line is written
 * by the collector with the world stopped, but a sweep's is written by the
 * sweeping thread and a mark's by whoever made it, at any time.  Nothing is
 * taken while holding it, and no raise happens under it.
 */
enum { PROFILE_STOP, PROFILE_SWEEP, PROFILE_TEXT, PROFILE_MARK };

/* What kind of stop a line is about: the one that took the snapshot of the
   roots, the one a collection ended in, both, or neither -- a slice between. */
enum { STOP_OPENING = 1, STOP_LAST = 2, STOP_ABANDONED = 4 };

typedef struct {
    int32_t kind;
    int32_t carrier;            /* -1 for a thread that is none */
    int32_t stop;               /* STOP_*, for a stop */
    int64_t at;                 /* when it began, from the profile's origin */
    int64_t took;
    int64_t wait, roots, mark, sweep, text;     /* a stop's parts */
    int64_t live, freed;
    char   *label;              /* a mark's, and ours */
} ProfileEvent;

/* A run that fills this has its answer already; what follows is counted. */
#define PROFILE_ROOM 1000000

static ProfileEvent *profile_events  = NULL;
static size_t        profile_count   = 0;
static size_t        profile_room    = 0;
static size_t        profile_dropped = 0;
static int64_t       profile_origin  = 0;   /* 0 until something starts one */
static int64_t       profile_counted = 0;   /* nanoseconds spent counting */
static int64_t       profile_began   = 0;   /* when the span now open began */
static char         *profile_path    = NULL;    /* ALG_PROFILE, or NULL */

#ifdef ALG_CARRIERS
static pthread_mutex_t profile_lock = PTHREAD_MUTEX_INITIALIZER;

static void profile_enter(void) { pthread_mutex_lock(&profile_lock); }
static void profile_leave(void) { pthread_mutex_unlock(&profile_lock); }

static int32_t profile_carrier(void) { return carrier_slot; }
#else
static inline void profile_enter(void) { }
static inline void profile_leave(void) { }

static int32_t profile_carrier(void) { return 0; }
#endif

/* Adds a line, whose `at` arrives as a clock reading.  malloc and not the
   arena, because a line may be written from inside a collection. */
static void profile_add(ProfileEvent event) {
    profile_enter();

    if (profile_count == profile_room && profile_room < PROFILE_ROOM) {
        size_t        wider = profile_room == 0 ? 256 : profile_room * 2;
        ProfileEvent *moved = realloc(profile_events, wider * sizeof(ProfileEvent));

        if (moved != NULL) { profile_events = moved; profile_room = wider; }
    }

    if (profile_count < profile_room) {
        event.at -= profile_origin;
        profile_events[profile_count++] = event;
    } else {
        profile_dropped++;
        free(event.label);
    }

    profile_leave();
}

/* One stop of the collector: `since` is where it began, `stopped` where the
   world was at rest, and the rest what each part took. */
static void profile_stop(int64_t since, int64_t stopped, int32_t stop, int64_t roots,
                         int64_t mark, int64_t sweep, int64_t text,
                         int64_t live, int64_t freed) {
    ProfileEvent event = { 0 };

    event.kind    = PROFILE_STOP;
    event.carrier = profile_carrier();
    event.stop    = stop;
    event.at      = since;
    event.took    = nanos_now() - since;
    event.wait    = stopped - since;
    event.roots   = roots;
    event.mark    = mark;
    event.sweep   = sweep;
    event.text    = text;
    event.live    = live;
    event.freed   = freed;

    profile_add(event);
}

#ifdef ALG_CARRIERS
/* A sweep of objects that ran after its stop, on a thread of the runtime's.
   Without carriers it goes in steps at safe points and has no line. */
static void profile_sweep(int64_t since, int64_t live, int64_t freed) {
    ProfileEvent event = { 0 };

    event.kind    = PROFILE_SWEEP;
    event.carrier = -1;
    event.at      = since;
    event.took    = nanos_now() - since;
    event.live    = live;
    event.freed   = freed;

    profile_add(event);
}
#endif

/* A carrier sweeping its own text, in a stop or at its next safe point. */
static void profile_text(int64_t since, size_t live) {
    ProfileEvent event = { 0 };

    event.kind    = PROFILE_TEXT;
    event.carrier = profile_carrier();
    event.at      = since;
    event.took    = nanos_now() - since;
    event.live    = (int64_t)live;

    profile_add(event);
}

/* ── Time samples ─────────────────────────────────────────────────────────
 *
 * Where a program's time goes, by its OWN call stack.  A native profiler sees
 * the machine's handlers and never the guest's functions, which only the
 * machine knows -- so a processor that interprets OFFERS a walker
 * (`alg_profile_offer`), and this counts what it answers.  Compiled code offers
 * none and has no samples: its subprograms are C functions, which a native
 * profiler names already [ERR-003].
 *
 * A thread of the runtime's own counts periods.  Each period it raises a bit in
 * `alg_carrier_stop` for a short WINDOW, and a carrier that meets it at a safe
 * point records its own stack: no thread reads another's, so a sample is exact
 * and takes no lock but the one the counts are kept under.
 *
 * ⚠️ IN THE WORD THE SAFE POINT ALREADY LOADS, so a run that does not profile
 * pays nothing new.  A flag of its own would be a load an instruction.
 *
 * ⚠️ A CARRIER COUNTS THE PERIODS IT MISSED, which is what makes time away
 * add up.  One inside a foreign call, a blocking span or a stop of the world
 * reaches no safe point, so on its way back it gives the periods it was gone to
 * its stack with a frame saying where: `[foreign: symbol]`, `[blocked]`,
 * `[stopped]` or `[collecting]`.  One that was simply inside a long instruction
 * gives them to the stack it has, which is where it was.
 *
 * ⚠️ WHAT A SAMPLE NAMES IS KEPT ALIVE, the counts being keyed on its address
 * and resolved to a name only when a report is written: `profile_marked` is a
 * root.  An address a sweep had handed to something else would be counted as
 * the function that used to be there.
 */
#ifdef ALG_CARRIERS

/* Deeper than this, the innermost are kept: they are where the time is. */
#define PROFILE_DEPTH 256

typedef struct {
    int32_t     parent;
    Obj        *where;          /* what the walker named, or NULL */
    const char *label;          /* ours, where there is no `where` */
    int64_t     self;           /* periods that ended exactly here */
    int64_t     total;          /* worked out for a report */
    int64_t     made;           /* objects made here, on a node that is a kind */
    bool        kind;           /* a kind of object under its maker, not a frame */
} ProfileNode;

typedef struct { Obj *where; int64_t at; int64_t count; } ProfileLine;

static ProfileNode *profile_nodes  = NULL;
static size_t       node_count     = 0, node_room = 0;
static int32_t     *node_slots     = NULL;      /* open addressing, -1 empty */
static size_t       node_slot_room = 0;

static ProfileLine *profile_lines  = NULL;      /* open addressing, where NULL empty */
static size_t       line_count     = 0, line_room = 0;

static Obj        **profile_held   = NULL;      /* each `where`, once */
static size_t       held_count     = 0, held_room = 0;

static char       **profile_labels = NULL;
static size_t       label_count    = 0, label_room = 0;

static int64_t      sample_tick    = 0;         /* periods counted */
static int64_t      samples_taken  = 0;         /* times a stack was walked */
static int64_t      sample_period  = 1000000;   /* nanoseconds, as asked for */
static int64_t      sample_nanos   = 0;         /* what the periods really took */
static bool         sampler_made   = false;

static AlgProfileWalk profile_walk = NULL;
static AlgProfileName profile_name = NULL;

/* The last period this carrier accounted for. */
static ALG_PER_CARRIER int64_t sampled_tick = 0;

static void mark_obj(Obj *obj);

/* Everything a sample named, for the collector.  With the world stopped. */
static void profile_marked(void) {
    profile_enter();
    for (size_t i = 0; i < held_count; i++) mark_obj(profile_held[i]);
    profile_leave();
}

static size_t node_hash(int32_t parent, const Obj *where, const char *label) {
    uintptr_t mixed = (uintptr_t)where ^ ((uintptr_t)label * 31u) ^ ((uintptr_t)parent * 0x9E3779B1u);

    mixed ^= mixed >> 17;
    mixed *= 0x85EBCA6Bu;
    mixed ^= mixed >> 13;

    return (size_t)mixed;
}

static void node_place(int32_t which) {
    const ProfileNode *node = &profile_nodes[which];
    size_t at = node_hash(node->parent, node->where, node->label) & (node_slot_room - 1);

    while (node_slots[at] >= 0) at = (at + 1) & (node_slot_room - 1);

    node_slots[at] = which;
}

/* A label of ours, one copy of each: nodes compare them by address. */
static const char *label_kept(const char *label) {
    for (size_t i = 0; i < label_count; i++)
        if (strcmp(profile_labels[i], label) == 0) return profile_labels[i];

    if (label_count == label_room) {
        size_t wider = label_room == 0 ? 32 : label_room * 2;
        char **moved = realloc(profile_labels, wider * sizeof(char *));

        if (moved == NULL) return NULL;

        profile_labels = moved;
        label_room     = wider;
    }

    char *copy = malloc(strlen(label) + 1);

    if (copy == NULL) return NULL;

    strcpy(copy, label);
    profile_labels[label_count++] = copy;

    return copy;
}

/* The child of `parent` for a frame, made where there is none; -1 where there
   is no memory for one.  Under the lock. */
static int32_t node_child(int32_t parent, Obj *where, const char *label) {
    if (node_slot_room > 0) {
        size_t at = node_hash(parent, where, label) & (node_slot_room - 1);

        for (; node_slots[at] >= 0; at = (at + 1) & (node_slot_room - 1)) {
            const ProfileNode *node = &profile_nodes[node_slots[at]];

            if (node->parent == parent && node->where == where && node->label == label)
                return node_slots[at];
        }
    }

    if (node_count == node_room) {
        size_t       wider = node_room == 0 ? 256 : node_room * 2;
        ProfileNode *moved = realloc(profile_nodes, wider * sizeof(ProfileNode));

        if (moved == NULL) return -1;

        profile_nodes = moved;
        node_room     = wider;
    }

    /* Half full at most, so a probe is short. */
    if ((node_count + 1) * 2 > node_slot_room) {
        size_t   wider = node_slot_room == 0 ? 1024 : node_slot_room * 2;
        int32_t *moved = realloc(node_slots, wider * sizeof(int32_t));

        if (moved == NULL) return -1;

        node_slots     = moved;
        node_slot_room = wider;

        for (size_t i = 0; i < wider; i++) node_slots[i] = -1;
        for (size_t i = 0; i < node_count; i++) node_place((int32_t)i);
    }

    if (where != NULL) {
        bool known = false;

        for (size_t i = 0; i < held_count && !known; i++) known = profile_held[i] == where;

        if (!known) {
            if (held_count == held_room) {
                size_t wider = held_room == 0 ? 64 : held_room * 2;
                Obj  **moved = realloc(profile_held, wider * sizeof(Obj *));

                if (moved == NULL) return -1;

                profile_held = moved;
                held_room    = wider;
            }

            profile_held[held_count++] = where;
        }
    }

    profile_nodes[node_count] = (ProfileNode){ parent, where, label, 0, 0, 0, false };
    node_place((int32_t)node_count);

    return (int32_t)node_count++;
}

static size_t line_hash(const Obj *where, int64_t at) {
    uintptr_t mixed = (uintptr_t)where ^ ((uintptr_t)at * 0x9E3779B1u);

    mixed ^= mixed >> 15;
    mixed *= 0x85EBCA6Bu;
    mixed ^= mixed >> 13;

    return (size_t)mixed;
}

/* Counts periods against one place in one function.  Under the lock. */
static void line_add(Obj *where, int64_t at, int64_t periods) {
    if ((line_count + 1) * 2 > line_room) {
        size_t       wider = line_room == 0 ? 1024 : line_room * 2;
        ProfileLine *moved = calloc(wider, sizeof(ProfileLine));

        if (moved == NULL) return;

        for (size_t i = 0; i < line_room; i++) {
            if (profile_lines[i].where == NULL) continue;

            size_t to = line_hash(profile_lines[i].where, profile_lines[i].at) & (wider - 1);

            while (moved[to].where != NULL) to = (to + 1) & (wider - 1);

            moved[to] = profile_lines[i];
        }

        free(profile_lines);
        profile_lines = moved;
        line_room     = wider;
    }

    size_t to = line_hash(where, at) & (line_room - 1);

    while (profile_lines[to].where != NULL
           && (profile_lines[to].where != where || profile_lines[to].at != at))
        to = (to + 1) & (line_room - 1);

    if (profile_lines[to].where == NULL) {
        profile_lines[to] = (ProfileLine){ where, at, 0 };
        line_count++;
    }

    profile_lines[to].count += periods;
}

/* Gives the periods this carrier has not accounted for to the stack it has,
   under `away` where it was somewhere no safe point reaches. */
static void profile_sample(const char *away) {
    if (carrier_slot < 0) return;

    int64_t now    = __atomic_load_n(&sample_tick, __ATOMIC_RELAXED);
    int64_t missed = now - sampled_tick;

    if (missed <= 0) return;

    sampled_tick = now;

    AlgProfileFrame frames[PROFILE_DEPTH];
    int32_t         count = profile_walk != NULL ? profile_walk(frames, PROFILE_DEPTH) : 0;
    char            named[32];

    snprintf(named, sizeof named, "carrier %d", (int)carrier_slot);

    profile_enter();

    int32_t  node  = node_child(-1, NULL, label_kept(named));
    Obj     *last  = NULL;
    int64_t  at    = 0;

    for (int32_t i = 0; i < count && node >= 0; i++) {
        if (frames[i].where.type != VAL_OBJ || frames[i].where.obj == NULL) continue;

        last = frames[i].where.obj;
        at   = frames[i].at;
        node = node_child(node, last, NULL);
    }

    if (node >= 0 && last == NULL)  node = node_child(node, NULL, label_kept("[no frame]"));
    if (node >= 0 && away != NULL)  node = node_child(node, NULL, label_kept(away));

    if (node >= 0) {
        profile_nodes[node].self += missed;
        samples_taken++;

        if (away == NULL && last != NULL) line_add(last, at, missed);
    }

    profile_leave();
}

/* ── Allocation samples ───────────────────────────────────────────────────
 *
 * Who makes the garbage.  Every Nth thing a carrier makes -- an object or a
 * piece of text -- is counted against the stack that made it and what kind it
 * was, and a report multiplies back up by N.  `ALG_PROFILE_ALLOC=N` sets it,
 * 4096 where nothing does and 0 for none.
 *
 * ⚠️ A KIND IS A NODE UNDER ITS MAKER'S STACK that carries `made` and no time,
 * so the two kinds of count share one tree and neither reads the other's:
 * every table of time skips a node that is a kind.
 *
 * ⚠️ AN INSTANCE IS NAMED BY THE CLASS THE RUNTIME KNOWS, which on the machine
 * is the machine's own: a guest object is a `VmInstance` whatever class the
 * program gave it.  The stack beside it names the function that made it.
 *
 * Off, an allocation pays the one relaxed load that asks. */
static int32_t alloc_every = 4096;

/* How many more this carrier makes before one is counted. */
static ALG_PER_CARRIER int32_t alloc_left = 0;

/* This carrier's own sequence of intervals. */
static ALG_PER_CARRIER uint32_t alloc_seed = 0;

static void profile_made(const char *kind) {
    if (alloc_every <= 0 || profile_walk == NULL || carrier_slot < 0) return;
    if (--alloc_left > 0) return;

    /* ⚠️ A RANDOM INTERVAL THAT AVERAGES N, never N itself.  A loop making a
       List and a piece of text each pass makes them in step, and every
       4096th thing was the text: 800,000 pieces of text and not one List,
       from a loop that made as many of each.  Anywhere from 1 to 2N - 1,
       evenly, so each count still stands for N. */
    if (alloc_seed == 0) alloc_seed = 0x9E3779B9u ^ ((uint32_t)carrier_slot + 1) * 2654435761u;

    alloc_seed ^= alloc_seed << 13;
    alloc_seed ^= alloc_seed >> 17;
    alloc_seed ^= alloc_seed << 5;

    alloc_left = alloc_every > 1 ? 1 + (int32_t)(alloc_seed % (uint32_t)(2 * alloc_every - 1)) : 1;

    AlgProfileFrame frames[PROFILE_DEPTH];
    int32_t         count = profile_walk(frames, PROFILE_DEPTH);
    char            named[32];

    snprintf(named, sizeof named, "carrier %d", (int)carrier_slot);

    profile_enter();

    int32_t node = node_child(-1, NULL, label_kept(named));

    for (int32_t i = 0; i < count && node >= 0; i++) {
        if (frames[i].where.type != VAL_OBJ || frames[i].where.obj == NULL) continue;

        node = node_child(node, frames[i].where.obj, NULL);
    }

    if (node >= 0) node = node_child(node, NULL, label_kept(kind != NULL ? kind : "?"));

    if (node >= 0) {
        profile_nodes[node].kind  = true;
        profile_nodes[node].made += alloc_every;
    }

    profile_leave();
}

#ifdef ALG_FFI
/* Back from a foreign call: the periods it took are the symbol's. */
static void profile_foreign(const char *symbol) {
    if (__atomic_load_n(&sample_tick, __ATOMIC_RELAXED) == sampled_tick) return;

    char named[96];

    snprintf(named, sizeof named, "[foreign: %s]", symbol != NULL ? symbol : "?");
    profile_sample(named);
}
#endif

static void nanos_sleep(int64_t nanos) {
#if defined(_WIN32)
    Sleep((DWORD)(nanos < 1000000 ? 1 : nanos / 1000000));
#else
    struct timespec rest = { (time_t)(nanos / 1000000000), (long)(nanos % 1000000000) };

    nanosleep(&rest, NULL);
#endif
}

static void *sampler_main(void *unused) {
    (void)unused;

    /* How long the bit stays up: long enough for a running carrier to reach a
       safe point, and short, since a carrier that has answered goes on asking
       until it comes down. */
    int64_t window = sample_period / 4 < 50000 ? sample_period / 4 : 50000;

    int64_t last = 0;

    for (;;) {
        /* Until a period after the last one began, not for a period: what
           the last sleep overslept comes off this one. */
        int64_t rest = sample_period - window;

        if (last != 0) {
            rest = last + sample_period - nanos_now();

            if (rest < sample_period / 8) rest = sample_period / 8;
        }

        nanos_sleep(rest);

        if (!profiling() || profile_walk == NULL) { last = 0; continue; }

        /* ⚠️ A SLEEP OVERSLEEPS, so a period is what the clock says it was:
           a millisecond asked for measured 1.3, and a report multiplying its
           counts by the millisecond would have read a quarter short. */
        int64_t now = nanos_now();

        __atomic_fetch_add(&sample_nanos, last != 0 ? now - last : sample_period,
                           __ATOMIC_RELAXED);
        last = now;

        __atomic_fetch_add(&sample_tick, 1, __ATOMIC_RELAXED);
        __atomic_fetch_or(&alg_carrier_stop, 2, __ATOMIC_RELAXED);

        nanos_sleep(window);

        __atomic_fetch_and(&alg_carrier_stop, ~2, __ATOMIC_RELAXED);
    }

    return NULL;
}

/* Makes the sampler once there is both something counting and something to
   walk.  Under the lock. */
static void sampler_wanted(void) {
    if (sampler_made || profile_walk == NULL || !profiling()) return;

    const char *period = getenv("ALG_PROFILE_PERIOD");
    const char *every  = getenv("ALG_PROFILE_ALLOC");

    if (every != NULL) alloc_every = (int32_t)strtol(every, NULL, 10);

    if (period != NULL && strtol(period, NULL, 10) >= 100)
        sample_period = (int64_t)strtol(period, NULL, 10) * 1000;

    pthread_t made;

    if (pthread_create(&made, NULL, sampler_main, NULL) != 0) return;

    pthread_detach(made);
    sampler_made = true;
}

void alg_profile_offer(AlgProfileWalk walk, AlgProfileName name) {
    profile_enter();

    profile_walk = walk;
    profile_name = name;

    sampler_wanted();
    profile_leave();
}

static void samples_forget(void) {
    node_count = 0;
    line_count = 0;
    held_count = 0;
    samples_taken = 0;

    for (size_t i = 0; i < node_slot_room; i++) node_slots[i] = -1;
    if (profile_lines != NULL) memset(profile_lines, 0, line_room * sizeof(ProfileLine));
}

/* What a function is called, asked of whoever offered the walker. */
static void named_of(Obj *where, int64_t at, char *name, char *place, int32_t room) {
    name[0]  = '\0';
    place[0] = '\0';

    if (profile_name != NULL) {
        Value held = { .type = VAL_OBJ, .obj = where };

        profile_name(held, at, name, place, room);
    }

    if (name[0] == '\0') snprintf(name, (size_t)room, "?");
}

typedef struct { const char *name; int64_t self, total; } ProfileRow;

static int row_order(const void *left, const void *right) {
    const ProfileRow *a = left, *b = right;

    if (a->self != b->self) return a->self < b->self ? 1 : -1;

    return strcmp(a->name, b->name);
}

static int line_order(const void *left, const void *right) {
    const ProfileLine *a = left, *b = right;

    return a->count < b->count ? 1 : a->count > b->count ? -1 : 0;
}

/* A report's own copy of each text it prints, one of each: rows compare them
   by address. */
typedef struct { char **items; size_t count, room; } ReportTexts;

static const char *report_kept(ReportTexts *texts, const char *text) {
    for (size_t i = 0; i < texts->count; i++)
        if (strcmp(texts->items[i], text) == 0) return texts->items[i];

    if (texts->count == texts->room) {
        size_t wider = texts->room == 0 ? 64 : texts->room * 2;
        char **moved = realloc(texts->items, wider * sizeof(char *));

        if (moved == NULL) return "?";

        texts->items = moved;
        texts->room  = wider;
    }

    char *copy = malloc(strlen(text) + 1);

    if (copy == NULL) return "?";

    strcpy(copy, text);
    texts->items[texts->count++] = copy;

    return copy;
}

/* The samples' half of a report.
 *
 * ⚠️ COPIED UNDER THE LOCK AND NAMED WITHOUT IT, because naming runs the
 * offering processor's own code.  That code allocates and reaches safe points:
 * a sample taken there would ask for the lock this thread held, and a
 * collection that stopped it there would wait for the same lock to mark what
 * the samples name.  What the copy names stays alive, `profile_held` being a
 * root until a reset. */
static void samples_report(FILE *out) {
    if (profile_walk == NULL) {
        fprintf(out, "\n## Samples\n# None: this processor offers no call stack to sample.\n");
        return;
    }

    profile_enter();

    size_t       many  = node_count, found = 0;
    ProfileNode *nodes = malloc((many + 1) * sizeof(ProfileNode));
    ProfileLine *lines = malloc((line_count + 1) * sizeof(ProfileLine));

    if (nodes != NULL && lines != NULL) {
        if (many > 0) memcpy(nodes, profile_nodes, many * sizeof(ProfileNode));

        for (size_t i = 0; i < line_room; i++)
            if (profile_lines[i].where != NULL) lines[found++] = profile_lines[i];
    }

    int64_t ticks  = __atomic_load_n(&sample_tick, __ATOMIC_RELAXED);
    int64_t nanos  = __atomic_load_n(&sample_nanos, __ATOMIC_RELAXED);
    int64_t walked = samples_taken;
    int32_t every  = alloc_every;

    profile_leave();

    char      **names = calloc(many + 1, sizeof(char *));
    ProfileRow *rows  = calloc(many + 1, sizeof(ProfileRow));
    int32_t    *path  = malloc((PROFILE_DEPTH + 8) * sizeof(int32_t));

    if (nodes == NULL || lines == NULL || names == NULL || rows == NULL || path == NULL) {
        free(nodes); free(lines); free(names); free(rows); free(path);
        return;
    }

    ReportTexts texts = { NULL, 0, 0 };
    char        name[256], place[256];

    /* A period as it was measured, where any were counted. */
    double each = ticks > 0 ? (double)nanos / 1e6 / (double)ticks : (double)sample_period / 1e6;

    /* Names are found afresh for each report: a nil asks them forgotten. */
    if (profile_name != NULL) profile_name(alg_nil(), -1, name, place, (int32_t)sizeof name);

    /* A name for each node, a `where` asked once. */
    for (size_t i = 0; i < many; i++) {
        nodes[i].total = nodes[i].self;

        if (nodes[i].where == NULL) { names[i] = (char *)report_kept(&texts, nodes[i].label); continue; }

        for (size_t j = 0; j < i && names[i] == NULL; j++)
            if (nodes[j].where == nodes[i].where) names[i] = names[j];

        if (names[i] != NULL) continue;

        named_of(nodes[i].where, -1, name, place, (int32_t)sizeof name);
        names[i] = (char *)report_kept(&texts, name);
    }

    /* A parent comes before its children, so one pass from the end sums each
       subtree into its root. */
    int64_t all = 0;

    for (size_t i = many; i-- > 0;) {
        if (nodes[i].parent >= 0) nodes[nodes[i].parent].total += nodes[i].total;
        else                      all += nodes[i].total;
    }

    fprintf(out, "\n## Samples\n");
    fprintf(out, "# period: %.3f ms asked, %.3f ms measured; periods counted: %lld; "
                 "stacks walked: %lld\n",
            (double)sample_period / 1e6, each, (long long)all, (long long)walked);

    if (all > 0) {
        fprintf(out, "\n## Carriers\n# ms and share of all periods\n");

        for (size_t i = 0; i < many; i++)
            if (nodes[i].parent < 0)
                fprintf(out, "%10.1f %5.1f%%  %s\n", (double)nodes[i].total * each,
                        100.0 * (double)nodes[i].total / (double)all, names[i]);

        /* By name: self where it is innermost, total where it is anywhere on
           the stack -- once a stack, however many times it recurs there. */
        size_t shown = 0;

        for (size_t i = 0; i < many; i++) {
            if (nodes[i].parent < 0 || nodes[i].kind) continue;

            size_t at = 0;

            while (at < shown && rows[at].name != names[i]) at++;

            if (at == shown) rows[shown++] = (ProfileRow){ names[i], 0, 0 };

            rows[at].self += nodes[i].self;

            bool above = false;

            for (int32_t up = nodes[i].parent; up >= 0 && !above; up = nodes[up].parent)
                above = names[up] == names[i];

            if (!above) rows[at].total += nodes[i].total;
        }

        qsort(rows, shown, sizeof(ProfileRow), row_order);

        fprintf(out, "\n## Functions\n# self ms, self share, total ms, total share\n");

        for (size_t i = 0; i < shown; i++)
            fprintf(out, "%10.1f %5.1f%% %10.1f %5.1f%%  %s\n",
                    (double)rows[i].self * each, 100.0 * (double)rows[i].self / (double)all,
                    (double)rows[i].total * each, 100.0 * (double)rows[i].total / (double)all,
                    rows[i].name);

        /* The hottest places.  Several offsets are one line, so each is named
           and they are summed by what they are called; `where` then holds
           the text, the report's own. */
        size_t merged = 0;

        for (size_t i = 0; i < found; i++) {
            named_of(lines[i].where, lines[i].at, name, place, (int32_t)sizeof name);

            char both[2 * sizeof name + 4];

            snprintf(both, sizeof both, "%s  %s", name, place);

            /* Read before a row is written: the row made may be this one. */
            const char *text  = report_kept(&texts, both);
            int64_t     count = lines[i].count;
            size_t      at    = 0;

            while (at < merged && (const char *)lines[at].where != text) at++;

            if (at == merged) { lines[merged].where = (Obj *)text; lines[merged++].count = 0; }

            lines[at].count += count;
        }

        qsort(lines, merged, sizeof(ProfileLine), line_order);

        fprintf(out, "\n## Lines\n# self ms, share, function and place; the hottest %d\n", 50);

        for (size_t i = 0; i < merged && i < 50; i++)
            fprintf(out, "%10.1f %5.1f%%  %s\n", (double)lines[i].count * each,
                    100.0 * (double)lines[i].count / (double)all, (const char *)lines[i].where);

        /* One line a distinct stack, as flame graph tools read them. */
        fprintf(out, "\n## Folded stacks\n");

        for (size_t i = 0; i < many; i++) {
            if (nodes[i].self == 0 || nodes[i].kind) continue;

            int32_t depth = 0;

            for (int32_t up = (int32_t)i; up >= 0 && depth < PROFILE_DEPTH + 8; up = nodes[up].parent)
                path[depth++] = up;

            while (depth-- > 0) fprintf(out, "%s%s", names[path[depth]], depth > 0 ? ";" : "");

            fprintf(out, " %lld\n", (long long)nodes[i].self);
        }
    }

    /* Who made what: a kind under the function that made it, summed over
       every stack that function was on. */
    int64_t made  = 0;
    size_t  kinds = 0;

    for (size_t i = 0; i < many; i++) {
        if (!nodes[i].kind || nodes[i].made == 0 || nodes[i].parent < 0) continue;

        snprintf(name, sizeof name, "%-12s %s", names[i], names[nodes[i].parent]);

        const char *text = report_kept(&texts, name);
        size_t      at   = 0;

        while (at < kinds && rows[at].name != text) at++;

        if (at == kinds) rows[kinds++] = (ProfileRow){ text, 0, 0 };

        rows[at].self += nodes[i].made;
        made          += nodes[i].made;
    }

    if (made > 0) {
        qsort(rows, kinds, sizeof(ProfileRow), row_order);

        fprintf(out, "\n## Allocation\n");
        fprintf(out, "# One in %d counted and multiplied back; text is each piece made.\n",
                (int)every);
        fprintf(out, "# made, share, kind, and the function that made it\n");

        for (size_t i = 0; i < kinds; i++)
            fprintf(out, "%12lld %5.1f%%  %s\n", (long long)rows[i].self,
                    100.0 * (double)rows[i].self / (double)made, rows[i].name);

        fprintf(out, "\n## Folded allocation stacks\n");

        for (size_t i = 0; i < many; i++) {
            if (!nodes[i].kind || nodes[i].made == 0) continue;

            int32_t depth = 0;

            for (int32_t up = (int32_t)i; up >= 0 && depth < PROFILE_DEPTH + 8; up = nodes[up].parent)
                path[depth++] = up;

            while (depth-- > 0) fprintf(out, "%s%s", names[path[depth]], depth > 0 ? ";" : "");

            fprintf(out, " %lld\n", (long long)nodes[i].made);
        }
    }

    for (size_t i = 0; i < texts.count; i++) free(texts.items[i]);

    free(texts.items);
    free(nodes); free(lines); free(names); free(rows); free(path);
}

#else

static inline void profile_made(const char *kind) { (void)kind; }

static inline void profile_marked(void) { }
static inline void profile_sample(const char *away) { (void)away; }
#ifdef ALG_FFI
static inline void profile_foreign(const char *symbol) { (void)symbol; }
#endif
static inline void sampler_wanted(void) { }
static inline void samples_forget(void) { }

static void samples_report(FILE *out) {
    fprintf(out, "\n## Samples\n# None: this build has no carriers, and so no sampler.\n");
}

void alg_profile_offer(AlgProfileWalk walk, AlgProfileName name) { (void)walk; (void)name; }

#endif

static const char *stop_named(int32_t stop) {
    if (stop & STOP_ABANDONED)                    return "abandoned";
    if ((stop & STOP_OPENING) && (stop & STOP_LAST)) return "whole";
    if (stop & STOP_OPENING)                      return "opening";
    if (stop & STOP_LAST)                         return "last";

    return "slice";
}

static double millis(int64_t nanos) { return (double)nanos / 1e6; }

static const char *program_named(void);

/* The report so far, to `path`.  False where the file could not be written. */
static bool profile_report(const char *path) {
    FILE *out = fopen(path, "w");

    if (out == NULL) return false;

    profile_enter();

    int64_t counted = profile_counted;

    if (profiling() && profile_began != 0) counted += nanos_now() - profile_began;

    size_t  stops = 0, sweeps = 0, texts = 0, marks = 0;
    int64_t stopped = 0, longest = 0;

    for (size_t i = 0; i < profile_count; i++) {
        const ProfileEvent *event = &profile_events[i];

        if (event->kind == PROFILE_SWEEP) sweeps++;
        if (event->kind == PROFILE_TEXT)  texts++;
        if (event->kind == PROFILE_MARK)  marks++;
        if (event->kind != PROFILE_STOP)  continue;

        stops++;
        stopped += event->took;

        if (event->took > longest) longest = event->took;
    }

    fprintf(out, "# Algol-24 profile\n");
    fprintf(out, "# program: %s\n", program_named());
    fprintf(out, "# runtime: %d\n", (int)ALG_RUNTIME_VERSION);
    fprintf(out, "# counted: %.3f ms\n", millis(counted));
    fprintf(out, "# stops: %zu, %.3f ms in all, %.3f ms the longest\n",
            stops, millis(stopped), millis(longest));
    fprintf(out, "# sweeps after a stop: %zu; text sweeps: %zu; marks: %zu\n",
            sweeps, texts, marks);

    if (profile_dropped > 0)
        fprintf(out, "# dropped: %zu line(s) past the first %d\n",
                profile_dropped, PROFILE_ROOM);

    fprintf(out, "\n## Timeline\n");
    fprintf(out, "# Times in ms; `at` from when the profile first started.\n");
    fprintf(out, "# stop: wait is reaching the stop, then its roots, marking,\n");
    fprintf(out, "#       sweeping of objects and sweeping of text.\n");

    for (size_t i = 0; i < profile_count; i++) {
        const ProfileEvent *event = &profile_events[i];

        switch (event->kind) {
            case PROFILE_STOP:
                fprintf(out, "stop  at=%.3f carrier=%d kind=%s took=%.3f wait=%.3f "
                             "roots=%.3f mark=%.3f sweep=%.3f text=%.3f",
                        millis(event->at), (int)event->carrier, stop_named(event->stop),
                        millis(event->took), millis(event->wait), millis(event->roots),
                        millis(event->mark), millis(event->sweep), millis(event->text));

                if ((event->stop & STOP_LAST) && event->live >= 0)
                    fprintf(out, " live=%lld freed=%lld",
                            (long long)event->live, (long long)event->freed);
                else if (event->stop & STOP_LAST)
                    fprintf(out, " swept=later");

                fprintf(out, "\n");
                break;

            case PROFILE_SWEEP:
                fprintf(out, "sweep at=%.3f took=%.3f live=%lld freed=%lld\n",
                        millis(event->at), millis(event->took),
                        (long long)event->live, (long long)event->freed);
                break;

            case PROFILE_TEXT:
                fprintf(out, "text  at=%.3f carrier=%d took=%.3f live_bytes=%lld\n",
                        millis(event->at), (int)event->carrier, millis(event->took),
                        (long long)event->live);
                break;

            default:
                fprintf(out, "mark  at=%.3f carrier=%d label=%s\n",
                        millis(event->at), (int)event->carrier,
                        event->label != NULL ? event->label : "");
                break;
        }
    }

    profile_leave();

    /* After the lock is given back: see `samples_report`. */
    samples_report(out);

    return fclose(out) == 0;
}

/* The entry points a library's unit is written over.  Each answers 1 where it
 * did something and 2 where it failed; 0 is kept for a build with no profiler,
 * which this is not.
 *
 * ⚠️ POSITIVE AND NOT NEGATIVE, by `alg_carrier_call`'s reasoning: a caller
 * testing the answer for truth must never read a failure as success.  And the
 * NAMES ARE FIXED, a unit finding them through `dlsym`, where a misspelling is
 * found by nobody. */
ALG_EXPORTED int32_t alg_profile_start(void) {
    profile_enter();

    if (!profiling()) {
        profile_began = nanos_now();

        if (profile_origin == 0) profile_origin = profile_began;

        __atomic_store_n(&alg_profiling, 1, __ATOMIC_RELAXED);
    }

    sampler_wanted();
    profile_leave();

    return 1;
}

ALG_EXPORTED int32_t alg_profile_stop(void) {
    profile_enter();

    if (profiling()) {
        __atomic_store_n(&alg_profiling, 0, __ATOMIC_RELAXED);

        profile_counted += nanos_now() - profile_began;
        profile_began    = 0;
    }

    profile_leave();

    return 1;
}

/* A labelled point in the timeline, whether or not anything is counting: a
   mark made just before a start is where the window began. */
ALG_EXPORTED int32_t alg_profile_mark(const char *label) {
    ProfileEvent event = { 0 };
    size_t       size  = label != NULL ? strlen(label) : 0;

    /* Ours, the caller's being promised for the call alone. */
    event.label = malloc(size + 1);

    if (event.label == NULL) return 2;

    memcpy(event.label, label != NULL ? label : "", size);
    event.label[size] = '\0';

    /* One line each, whatever the label holds. */
    for (size_t i = 0; i < size; i++)
        if (event.label[i] == '\n' || event.label[i] == '\r') event.label[i] = ' ';

    profile_enter();
    if (profile_origin == 0) profile_origin = nanos_now();
    profile_leave();

    event.kind    = PROFILE_MARK;
    event.carrier = profile_carrier();
    event.at      = nanos_now();

    profile_add(event);

    return 1;
}

ALG_EXPORTED int32_t alg_profile_write(const char *path) {
    if (path == NULL || path[0] == '\0') return 2;

    return profile_report(path) ? 1 : 2;
}

/* Forgets what was counted and goes on counting, if it was. */
ALG_EXPORTED int32_t alg_profile_reset(void) {
    profile_enter();

    for (size_t i = 0; i < profile_count; i++) free(profile_events[i].label);

    samples_forget();

    profile_count   = 0;
    profile_dropped = 0;
    profile_counted = 0;
    profile_origin  = profiling() ? nanos_now() : 0;
    profile_began   = profile_origin;

    profile_leave();

    return 1;
}

/* `ALG_PROFILE=path`, asked at start-up: the whole run, written at exit. */
static void profile_policy(void) {
    const char *path = getenv("ALG_PROFILE");

    if (path == NULL || path[0] == '\0') return;

    profile_path = malloc(strlen(path) + 1);

    if (profile_path == NULL) return;

    strcpy(profile_path, path);
    alg_profile_start();
}

static void profile_at_exit(void) {
    if (profile_path == NULL) return;

    if (!profile_report(profile_path))
        fprintf(stderr, "algol24: cannot write the profile to %s\n", profile_path);
}

/* A stop is over; `finished` where a collection ended in it.  A collection in
   slices is one collection and several stops, and the longest is a stop. */
static int64_t collections_stops = 0;

static void collection_over(int64_t since, bool finished) {
    int64_t took = nanos_now() - since;

    /* The periods a stop took are the collector's, under the stack that asked. */
    if (profiling()) profile_sample("[collecting]");

    if (took > collections_longest) collections_longest = took;

    __atomic_fetch_add(&collections_nanos, took, __ATOMIC_RELAXED);
    __atomic_fetch_add(&collections_stops, 1, __ATOMIC_RELAXED);
    if (finished) __atomic_fetch_add(&collections_made, 1, __ATOMIC_RELAXED);
}

ALG_EXPORTED int64_t alg_collection_stops(void) {
    return __atomic_load_n(&collections_stops, __ATOMIC_RELAXED);
}

ALG_EXPORTED int64_t alg_collections(void) {
    return __atomic_load_n(&collections_made, __ATOMIC_RELAXED);
}

ALG_EXPORTED int64_t alg_collection_micros(void) {
    return __atomic_load_n(&collections_nanos, __ATOMIC_RELAXED) / 1000;
}

ALG_EXPORTED int64_t alg_live_objects(void) {
    return __atomic_load_n(&collections_live, __ATOMIC_RELAXED);
}

ALG_EXPORTED int64_t alg_memory_bytes(void) {
    return __atomic_load_n(&memory_held, __ATOMIC_RELAXED);
}

static size_t report_chunks, report_room, report_used, report_live;

static void report_text(const TextChunk *first, size_t live) {
    report_live += live;

    for (const TextChunk *chunk = first; chunk != NULL; chunk = chunk->previous) {
        report_chunks++;
        report_room += chunk->room;
        report_used += chunk->used;
    }
}

#ifdef ALG_CARRIERS
static void estates_report(void);
#endif

static void text_report(void) {
    report_text(text_chunks, text_live_bytes);

#ifdef ALG_CARRIERS
    estates_report();
#endif

    fprintf(stderr, "[mem] text:  %zu chunk(s), %.1f MB room, %.1f MB used, "
                    "%.1f MB live, %zu sweep(s)\n",
            report_chunks, (double)report_room / 1048576.0,
            (double)report_used / 1048576.0, (double)report_live / 1048576.0,
            text_sweeps);
    fprintf(stderr, "[mem] arena: %.1f MB\n", (double)arena_total / 1048576.0);
    fprintf(stderr, "[mem] registry: %zu segment(s)\n", registry_segments());
    fprintf(stderr, "[mem] held: %.1f MB, Buffers included\n",
            (double)alg_memory_bytes() / 1048576.0);
    fprintf(stderr, "[gc] %lld collection(s) in %lld stop(s), %.1f ms stopped in all, "
                    "%.2f ms the longest, %lld live object(s) after the last\n",
            (long long)alg_collections(), (long long)alg_collection_stops(),
            (double)collections_nanos / 1e6,
            (double)collections_longest / 1e6, (long long)alg_live_objects());
}

static void alg_shutdown(void) {
    if (getenv("ALG_MEM_REPORT") != NULL) text_report();

    profile_at_exit();
    close_open_files();
}

static void *arena_alloc(size_t bytes) {

    bytes = (bytes + 7u) & ~(size_t)7u;

    if (bytes > arena_left) {
        size_t body  = bytes > ARENA_CHUNK ? bytes : ARENA_CHUNK;

        char *block = malloc(ARENA_HEADER + body);
        if (block == NULL) alg_error("Out of memory.");

        /* The shared chunk list, reached once per ARENA_CHUNK rather than
           once per allocation. */
        heap_enter();


        ((ArenaChunk *)block)->previous = arena_chunks;
        arena_chunks = (ArenaChunk *)block;

        arena_next = block + ARENA_HEADER;
        arena_left = body;

        arena_total += ARENA_HEADER + body;
        memory_took((int64_t)(ARENA_HEADER + body));
        heap_leave();
    }

    char *result = arena_next;
    arena_next += bytes;
    arena_left -= bytes;

    return result;
}

typedef struct {
    Obj     obj;
    Value  *items;
    int32_t count;
    int32_t capacity;
} ObjSeq;

typedef struct {
    Value key;
    Value value;
} MapEntry;

typedef struct {
    Obj       obj;
    MapEntry *entries;
    int32_t   count;
    int32_t   capacity;

    int32_t  *index;
    int32_t   index_mask;
} ObjMap;

typedef struct {
    Obj obj;

    const char *name;
    Value      *members;
    int32_t     count;
    int32_t     capacity;
} ObjEnumType;

typedef struct {
    Obj obj;

    const char *type;
    const char *name;

    int32_t     ordinal;
} ObjEnum;

static bool equals(Value a, Value b);
static bool strict_equals(Value a, Value b);
static const char *as_text(Value v);
static const char *as_text_len(Value v, int32_t *length);
static bool is_number(Value v);
static bool is_text(Value v);
static int32_t as_integer(Value v, const char *message);

static int32_t utf8_count(const char *text, int32_t bytes);
static int32_t utf8_offset(const char *text, int32_t bytes, int32_t index);
static int32_t utf8_chars_in(const char *text, int32_t bytes);
static int32_t utf8_decode(const char *at);
static int     utf8_span(unsigned char lead);
static int     text_order(Value a, Value b);
static int     method_order(Value a, Value b);
static int utf8_encode(int32_t code, char *out);
_Noreturn static void undefined(const char *what, const char *name);

static bool has_method(Value v, const char *name, int32_t arity);
static double as_double(Value v);

/* Declared early so every site that could meet a released object can say so;
   defined with the collector, which is where the poison is set. */
static void check_live(Value v, const char *where);

/* ── Blocks an object owns ─────────────────────────────────────────────────
   An instance's fields, a Map's index, the digits of a large Integer and the
   entries of an overload set.  `block_recycle` gives one back where the program
   drops it, `block_release` where a sweep does; both need the bytes it was
   asked for.  Defined with the free lists they draw on.

   ⚠️ THESE CAME FROM THE ARENA AND WERE NEVER GIVEN BACK, so an object's own
   body was used again and what it owned was not: 48 bytes for every instance of
   three fields a program ever discarded.  Anything an object owns must be
   released where the object is. */
static void *block_take(size_t bytes);
static void  block_recycle(void *block, size_t bytes);
static void  block_release(void *block, size_t bytes);

static bool is_obj(Value v, ObjType type) {
    return v.type == VAL_OBJ && v.obj->type == type;
}

static Value object(Obj *obj);

typedef struct {
    Obj obj;

    bool      negative;
    int32_t   count;
    int32_t   room;          /* limbs it was made with; `count` is trimmed */
    uint32_t *limbs;
} ObjBigInt;

static ObjBigInt *big_alloc(int32_t count) {
    ObjBigInt *b = obj_alloc(sizeof(ObjBigInt), OBJ_BIGINT);

    b->negative = false;
    b->count    = count;
    b->room     = count;
    b->limbs    = count == 0 ? NULL : block_take((size_t)count * sizeof(uint32_t));

    for (int32_t i = 0; i < count; i++) b->limbs[i] = 0;
    return b;
}

static void big_trim(ObjBigInt *b) {
    while (b->count > 0 && b->limbs[b->count - 1] == 0) b->count--;
    if (b->count == 0) b->negative = false;
}

static ObjBigInt *big_of_i64(int64_t n) {
    ObjBigInt *b = big_alloc(2);
    uint64_t   m;

    if (n < 0) {
        b->negative = true;
        m = (uint64_t)(-(n + 1)) + 1u;
    }
    else m = (uint64_t)n;

    b->limbs[0] = (uint32_t)(m & 0xFFFFFFFFu);
    b->limbs[1] = (uint32_t)(m >> 32);

    big_trim(b);
    return b;
}

static bool big_fits_i64(const ObjBigInt *b) {
    if (b->count < 2) return true;
    if (b->count > 2) return false;

    uint64_t m = ((uint64_t)b->limbs[1] << 32) | b->limbs[0];

    return b->negative ? m <= (uint64_t)INT64_MAX + 1u : m <= (uint64_t)INT64_MAX;
}

static int64_t big_to_i64(const ObjBigInt *b) {
    uint64_t m = 0;

    if (b->count > 1) m = (uint64_t)b->limbs[1] << 32;
    if (b->count > 0) m |= b->limbs[0];

    if (!b->negative) return (int64_t)m;
    if (m == (uint64_t)INT64_MAX + 1u) return INT64_MIN;

    return -(int64_t)m;
}

static Value big_value(ObjBigInt *b) {
    big_trim(b);

    if (big_fits_i64(b)) return alg_int(big_to_i64(b));
    return object((Obj *)b);
}

static int mag_cmp(const ObjBigInt *a, const ObjBigInt *b) {
    if (a->count != b->count) return a->count < b->count ? -1 : 1;

    for (int32_t i = a->count - 1; i >= 0; i--)
        if (a->limbs[i] != b->limbs[i]) return a->limbs[i] < b->limbs[i] ? -1 : 1;

    return 0;
}

static ObjBigInt *mag_add(const ObjBigInt *a, const ObjBigInt *b) {
    int32_t    n = (a->count > b->count ? a->count : b->count) + 1;
    ObjBigInt *r = big_alloc(n);
    uint64_t   carry = 0;

    for (int32_t i = 0; i < n; i++) {
        uint64_t sum = carry;

        if (i < a->count) sum += a->limbs[i];
        if (i < b->count) sum += b->limbs[i];

        r->limbs[i] = (uint32_t)sum;
        carry = sum >> 32;
    }
    big_trim(r);
    return r;
}

static ObjBigInt *mag_sub(const ObjBigInt *a, const ObjBigInt *b) {
    ObjBigInt *r = big_alloc(a->count);
    int64_t    borrow = 0;

    for (int32_t i = 0; i < a->count; i++) {
        int64_t d = (int64_t)a->limbs[i] - borrow - (i < b->count ? (int64_t)b->limbs[i] : 0);

        if (d < 0) {
            d += (int64_t)1 << 32;
            borrow = 1;
        }
        else borrow = 0;

        r->limbs[i] = (uint32_t)d;
    }
    big_trim(r);
    return r;
}

static ObjBigInt *big_add_signed(const ObjBigInt *a, const ObjBigInt *b) {
    ObjBigInt *r;

    if (a->negative == b->negative) {
        r = mag_add(a, b);
        r->negative = a->negative;
    }
    else {
        int c = mag_cmp(a, b);

        if (c == 0) return big_alloc(0);

        if (c > 0) { r = mag_sub(a, b); r->negative = a->negative; }
        else       { r = mag_sub(b, a); r->negative = b->negative; }
    }
    big_trim(r);
    return r;
}

static ObjBigInt *big_negate_of(const ObjBigInt *a) {
    ObjBigInt *r = big_alloc(a->count);

    for (int32_t i = 0; i < a->count; i++) r->limbs[i] = a->limbs[i];

    r->negative = !a->negative;
    big_trim(r);
    return r;
}

static ObjBigInt *big_sub_signed(const ObjBigInt *a, const ObjBigInt *b) {
    return big_add_signed(a, big_negate_of(b));
}

static ObjBigInt *big_mul(const ObjBigInt *a, const ObjBigInt *b) {
    if (a->count == 0 || b->count == 0) return big_alloc(0);

    ObjBigInt *r = big_alloc(a->count + b->count);

    for (int32_t i = 0; i < a->count; i++) {
        uint64_t carry = 0;

        for (int32_t j = 0; j < b->count; j++) {
            uint64_t cur = (uint64_t)r->limbs[i + j]
                         + (uint64_t)a->limbs[i] * b->limbs[j] + carry;

            r->limbs[i + j] = (uint32_t)cur;
            carry = cur >> 32;
        }

        for (int32_t k = i + b->count; carry != 0; k++) {
            uint64_t cur = (uint64_t)r->limbs[k] + carry;

            r->limbs[k] = (uint32_t)cur;
            carry = cur >> 32;
        }
    }
    r->negative = a->negative != b->negative;

    big_trim(r);
    return r;
}

static void mag_divmod(const ObjBigInt *a, const ObjBigInt *b,
                       ObjBigInt **quotient, ObjBigInt **remainder) {
    ObjBigInt *q = big_alloc(a->count == 0 ? 1 : a->count);
    ObjBigInt *r = big_alloc(a->count + 2);

    r->count = 0;

    for (int64_t bit = (int64_t)a->count * 32 - 1; bit >= 0; bit--) {
        uint32_t carry = 0;

        for (int32_t i = 0; i < r->count; i++) {
            uint32_t out = r->limbs[i] >> 31;

            r->limbs[i] = (r->limbs[i] << 1) | carry;
            carry = out;
        }
        if (carry != 0) {
            r->limbs[r->count] = carry;
            r->count++;
        }

        if ((a->limbs[bit / 32] >> (bit % 32)) & 1u) {
            if (r->count == 0) {
                r->limbs[0] = 1;
                r->count = 1;
            }
            else r->limbs[0] |= 1u;
        }

        if (mag_cmp(r, b) >= 0) {
            ObjBigInt *d = mag_sub(r, b);

            for (int32_t i = 0; i < d->count; i++)   r->limbs[i] = d->limbs[i];
            for (int32_t i = d->count; i < r->count; i++) r->limbs[i] = 0;

            r->count = d->count;
            q->limbs[bit / 32] |= 1u << (bit % 32);
        }
    }
    big_trim(q);
    big_trim(r);

    *quotient  = q;
    *remainder = r;
}

static uint32_t mag_divmod_small(ObjBigInt *b, uint32_t divisor) {
    uint64_t rem = 0;

    for (int32_t i = b->count - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | b->limbs[i];

        b->limbs[i] = (uint32_t)(cur / divisor);
        rem = cur % divisor;
    }
    big_trim(b);
    return (uint32_t)rem;
}

static double big_to_double(const ObjBigInt *b) {
    double d = 0.0;

    for (int32_t i = b->count - 1; i >= 0; i--) d = d * 4294967296.0 + b->limbs[i];

    return b->negative ? -d : d;
}

static ObjBigInt *big_copy(const ObjBigInt *a) {
    ObjBigInt *r = big_alloc(a->count);

    for (int32_t i = 0; i < a->count; i++) r->limbs[i] = a->limbs[i];

    r->negative = a->negative;
    return r;
}

static const char *big_to_text(const ObjBigInt *value) {
    if (value->count == 0) return "0";

    ObjBigInt *work   = big_copy(value);
    int32_t    room   = value->count * 2 + 2;
    size_t     bytes  = (size_t)room * sizeof(uint32_t);
    uint32_t  *chunk  = block_take(bytes);
    int32_t    chunks = 0;

    while (work->count > 0 && chunks < room)
        chunk[chunks++] = mag_divmod_small(work, 1000000000u);

    char   *text = render_alloc((size_t)chunks * 9 + 16);
    int32_t at   = 0;

    if (value->negative) text[at++] = '-';

    at += snprintf(text + at, 11, "%u", chunk[chunks - 1]);

    for (int32_t i = chunks - 2; i >= 0; i--)
        at += snprintf(text + at, 11, "%09u", chunk[i]);

    text[at] = '\0';
    block_recycle(chunk, bytes);
    return text;
}

static bool is_bigint(Value v)  { return is_obj(v, OBJ_BIGINT); }

static bool is_integer(Value v) { return v.type == VAL_INT || is_bigint(v); }

static ObjBigInt *as_big(Value v) {
    return v.type == VAL_INT ? big_of_i64(v.integer) : (ObjBigInt *)v.obj;
}

static int big_compare(Value a, Value b) {
    ObjBigInt *x = as_big(a);
    ObjBigInt *y = as_big(b);

    if (x->negative != y->negative) return x->negative ? -1 : 1;

    int c = mag_cmp(x, y);
    return x->negative ? -c : c;
}

static bool is_sequence(Value v) {
    if (v.type != VAL_OBJ) return false;

    return v.obj->type == OBJ_LIST
        || v.obj->type == OBJ_SET
        || v.obj->type == OBJ_STACK
        || v.obj->type == OBJ_ARRAY;
}

static Value object(Obj *obj) {
    Value v;
    v.type = VAL_OBJ;
    v.obj  = obj;
    return v;
}

typedef struct ObjBuffer {
    Obj obj;

    char  *bytes;
    size_t length;
    size_t capacity;
    bool   freed;
} ObjBuffer;


static void buffer_reserve(ObjBuffer *buffer, size_t needed) {
    if (needed <= buffer->capacity) return;

    size_t capacity = buffer->capacity < 32 ? 32 : buffer->capacity;
    while (capacity < needed) capacity *= 2;

    char *grown = realloc(buffer->bytes, capacity);
    if (grown == NULL) alg_error("Out of memory.");

    memory_took((int64_t)capacity - (int64_t)buffer->capacity);
    heap_grew((int64_t)capacity - (int64_t)buffer->capacity);

    buffer->bytes    = grown;
    buffer->capacity = capacity;
}

static ObjBuffer *as_buffer(Value v, const char *what) {
    if (!is_obj(v, OBJ_BUFFER)) {
        char message[96];
        snprintf(message, sizeof message, "Only a Buffer has '%s'.", what);
        alg_error(message);
    }

    ObjBuffer *buffer = (ObjBuffer *)v.obj;
    if (buffer->freed) alg_error("That Buffer has been freed.");

    return buffer;
}

Value *alg_array_slots(Value v) {
    if (!is_sequence(v)) return NULL;

    return ((ObjSeq *)v.obj)->items;
}

const unsigned char *alg_buffer_bytes(Value v) {
    if (!is_obj(v, OBJ_BUFFER)) return NULL;

    return (const unsigned char *)((ObjBuffer *)v.obj)->bytes;
}

Value alg_buffer(Value size) {
    int32_t length = as_integer(size, "A Buffer's size must be an Integer.");
    if (length < 0) alg_error("A Buffer's size cannot be negative.");

    ObjBuffer *buffer = obj_alloc(sizeof(ObjBuffer), OBJ_BUFFER);

    buffer->bytes    = NULL;
    buffer->length   = 0;
    buffer->capacity = 0;
    buffer->freed    = false;

    /* ⚠️ ZEROED BY calloc AND NOT BY memset, because clearing is not a safe
       point. A carrier writing zeros over 90 MB held every other carrier's
       collection for 70-100 ms, which `prism` caught with backtraces; calloc
       hands a large size pages the operating system has already zeroed, so
       nothing is written at all.  The capacity is buffer_reserve's, so a
       Buffer made with a size grows exactly as one that was appended to. */
    if (length > 0) {
        size_t capacity = 32;
        while (capacity < (size_t)length) capacity *= 2;

        buffer->bytes = calloc(capacity, 1);
        if (buffer->bytes == NULL) alg_error("Out of memory.");

        memory_took((int64_t)capacity);
        heap_grew((int64_t)capacity);

        buffer->capacity = capacity;
        buffer->length   = (size_t)length;
    }

    return object((Obj *)buffer);
}

/* Appending NOTHING returns before the copy, because an empty Buffer's bytes
   are NULL and both 'NULL + 0' and 'memcpy(NULL, p, 0)' are undefined -- which
   UndefinedBehaviorSanitizer's pointer-overflow check stops on, in six
   conformance cases, where no byte was going to be copied at all.  Reported by
   prism, P-16. */
static void buffer_append(ObjBuffer *buffer, const char *text, size_t added) {
    if (added == 0) return;

    buffer_reserve(buffer, buffer->length + added);

    memcpy(buffer->bytes + buffer->length, text, added);
    buffer->length += added;
}

static Value buffer_text(ObjBuffer *buffer) {
    for (size_t i = 0; i < buffer->length; i++) {
        if (buffer->bytes[i] == '\0') alg_error("A Buffer holding a zero byte has no Text.");
    }

    return alg_string_n((const char *)buffer->bytes, (int32_t)buffer->length);
}

static size_t buffer_offset(ObjBuffer *buffer, Value index, size_t width) {
    int32_t at    = as_integer(index, "A Buffer offset must be an Integer.");
    int32_t limit = (int32_t)buffer->length - (int32_t)width;

    if (at < 0 || at > limit) {
        char message[96];
        snprintf(message, sizeof message, "Offset %d out of range 0..%d.", at, limit);
        alg_error(message);
    }
    return (size_t)at;
}

static void buffer_put_int(ObjBuffer *buffer, size_t at, int32_t value) {
    uint32_t bits = (uint32_t)value;

    buffer->bytes[at]     = (char)(bits         & 0xFFu);
    buffer->bytes[at + 1] = (char)((bits >>  8) & 0xFFu);
    buffer->bytes[at + 2] = (char)((bits >> 16) & 0xFFu);
    buffer->bytes[at + 3] = (char)((bits >> 24) & 0xFFu);
}

static int32_t buffer_get_int(ObjBuffer *buffer, size_t at) {
    uint32_t bits = (uint32_t)(unsigned char)buffer->bytes[at]
                  | (uint32_t)(unsigned char)buffer->bytes[at + 1] <<  8
                  | (uint32_t)(unsigned char)buffer->bytes[at + 2] << 16
                  | (uint32_t)(unsigned char)buffer->bytes[at + 3] << 24;

    return (int32_t)bits;
}

static void buffer_resize(ObjBuffer *buffer, int32_t length) {
    if (length < 0) alg_error("A Buffer's size cannot be negative.");

    if ((size_t)length > buffer->length) {
        buffer_reserve(buffer, (size_t)length);
        memset(buffer->bytes + buffer->length, 0, (size_t)length - buffer->length);
    }
    buffer->length = (size_t)length;
}

static Value sequence(ObjType type) {
    ObjSeq *seq = obj_alloc(sizeof(ObjSeq), type);

    seq->items    = NULL;
    seq->count    = 0;
    seq->capacity = 0;

    return object((Obj *)seq);
}

static ObjSeq *as_sequence(Value v, const char *what) {
    check_live(v, "a collection");
    if (!is_sequence(v)) alg_error(what);
    return (ObjSeq *)v.obj;
}

/* Blocks a sequence has outgrown, kept by size so that the next sequence to
   grow can be given one instead of taking fresh ground.

   Growing used to be: allocate double, copy across, and walk away from the
   old block -- which in an arena means keeping it for the life of the
   process. A list of twenty built by appending therefore cost capacity
   8 + 16 + 32, of which the 8 and the 16 were immortal rubbish. A program
   that rebuilds its lists every frame leaks the whole staircase every frame,
   and that was two thirds of all the memory one game was losing.

   Recycling is safe here in a way that a general `Free` could never be, and
   the reason is worth stating: an `items` block never leaves its ObjSeq.
   Every reader in this file indexes it and copies a Value out; the pointer
   itself is assigned nowhere but in this function. So once the copy below has
   run, the old block is unreachable by construction rather than by promise,
   and nothing anywhere can be holding a pointer into it.

   The free list is threaded through the blocks themselves -- a spare block is
   at least eight Values, so its first Value's union carries the link -- which
   keeps the bookkeeping from needing any allocation of its own.

   Capacities are always 8 doubled some number of times, so the size class is
   just how many times. */
#define SEQ_CLASSES 28

static ALG_PER_CARRIER Value *seq_spares[SEQ_CLASSES];

/* ── What a sweep frees is everybody's ────────────────────────────────────
 *
 * The lists a carrier takes from are its own, so that taking needs no lock.
 * What a SWEEP frees goes round in batches instead.  It used to go on the lists
 * of whoever collected, which is one carrier holding what all of them threw
 * away while the rest took fresh ground: half a megabyte for every carrier that
 * made three thousand small lists and ended.
 *
 * A batch is a chain through the freed blocks, as a spare list is.  A carrier
 * with none of a size takes a whole batch, so the lock is paid once for many. */
typedef struct {
    void  **heads;
    int32_t count;
    int32_t room;
} SparePool;

typedef struct {
    void   *head;
    int32_t count;
} SpareBatch;

#define POOL_BATCH (16 * 1024)      /* bytes in a batch, roughly */

#ifdef ALG_CARRIERS
/* A leaf: nothing else is taken while it is held. */
static pthread_mutex_t pool_lock = PTHREAD_MUTEX_INITIALIZER;
#define POOL_ENTER() pthread_mutex_lock(&pool_lock)
#define POOL_LEAVE() pthread_mutex_unlock(&pool_lock)
#else
#define POOL_ENTER() ((void)0)
#define POOL_LEAVE() ((void)0)
#endif

/* Whether it was taken.  Without the memory to note it down it is not, and
   whoever offered goes on holding it. */
static bool pool_put(SparePool *pool, void *head) {
    POOL_ENTER();

    if (pool->count == pool->room) {
        int32_t room  = pool->room < 16 ? 16 : pool->room * 2;
        void  **moved = realloc(pool->heads, (size_t)room * sizeof *moved);

        if (moved == NULL) { POOL_LEAVE(); return false; }

        pool->heads = moved;
        pool->room  = room;
    }

    pool->heads[pool->count] = head;
    __atomic_store_n(&pool->count, pool->count + 1, __ATOMIC_RELAXED);

    POOL_LEAVE();
    return true;
}

static void *pool_take(SparePool *pool) {
    void *head = NULL;

    if (__atomic_load_n(&pool->count, __ATOMIC_RELAXED) == 0) return NULL;

    POOL_ENTER();

    if (pool->count > 0) {
        __atomic_store_n(&pool->count, pool->count - 1, __ATOMIC_RELAXED);
        head = pool->heads[pool->count];
    }

    POOL_LEAVE();
    return head;
}

static SparePool                  seq_pool[SEQ_CLASSES];
static ALG_PER_CARRIER SpareBatch seq_batch[SEQ_CLASSES];

static int seq_class(int32_t capacity) {
    int     band = 0;
    int32_t size  = 8;

    while (size < capacity && band < SEQ_CLASSES - 1) { size *= 2; band++; }

    return size == capacity ? band : -1;
}

static void seq_recycle(Value *block, int32_t capacity) {
    int band = seq_class(capacity);
    if (band < 0) return;

    block[0].pointer = seq_spares[band];
    seq_spares[band] = block;
}

/* The same, from a sweep. */
static void seq_release(Value *block, int32_t capacity) {
    int band = seq_class(capacity);
    if (band < 0) return;

    SpareBatch *batch = &seq_batch[band];

    block[0].pointer = batch->head;
    batch->head      = block;
    batch->count++;

    if ((size_t)batch->count * (size_t)capacity * sizeof(Value) >= POOL_BATCH
        && pool_put(&seq_pool[band], batch->head)) *batch = (SpareBatch){ NULL, 0 };
}

static Value *seq_spare(int32_t capacity) {
    int band = seq_class(capacity);
    if (band < 0) return NULL;

    if (seq_spares[band] == NULL) {
        seq_spares[band] = pool_take(&seq_pool[band]);

        /* Then what this carrier's own last sweep had left over. */
        if (seq_spares[band] == NULL) {
            seq_spares[band] = seq_batch[band].head;
            seq_batch[band]  = (SpareBatch){ NULL, 0 };
        }

        if (seq_spares[band] == NULL) return NULL;
    }

    Value *block = seq_spares[band];
    seq_spares[band] = (Value *)block[0].pointer;
    return block;
}


static void seq_append(ObjSeq *seq, Value item) {
    if (seq->count == seq->capacity) {
        int32_t capacity = seq->capacity < 8 ? 8 : seq->capacity * 2;
        size_t  had      = (size_t)seq->capacity * sizeof(Value);
        size_t  wants    = (size_t)capacity * sizeof(Value);

        heap_grew((int64_t)(wants - had));

        /* If this block is the last thing the arena handed out, it can be made
           longer where it stands: no copy, and nothing left behind. The same
           bargain `concat` strikes when a string is extended in place. */
        if (seq->items != NULL
            && (char *)seq->items + had == arena_next
            && wants - had <= arena_left) {

            arena_next += wants - had;
            arena_left -= wants - had;

            seq->capacity = capacity;
            seq->items[seq->count++] = item;
            return;
        }

        Value *items = seq_spare(capacity);
        if (items == NULL) items = arena_alloc(wants);

        if (seq->count > 0) memcpy(items, seq->items, (size_t)seq->count * sizeof(Value));

        /* After the copy, never before: the old block is read above. */
        if (seq->items != NULL) seq_recycle(seq->items, seq->capacity);

        seq->items    = items;
        seq->capacity = capacity;
    }
    seq->items[seq->count++] = item;
}

static int32_t seq_index_of(ObjSeq *seq, Value item) {
    for (int32_t i = 0; i < seq->count; i++) {
        if (strict_equals(seq->items[i], item)) return i;
    }
    return -1;
}

static void seq_remove_at(ObjSeq *seq, int32_t at) {
    alg_losing(seq->items[at]);
    memmove(&seq->items[at], &seq->items[at + 1],
            (size_t)(seq->count - at - 1) * sizeof(Value));
    seq->count--;
}

Value alg_list(void)  { return sequence(OBJ_LIST); }
Value alg_set(void)   { return sequence(OBJ_SET); }
Value alg_stack(void) { return sequence(OBJ_STACK); }

Value alg_array(Value size) {
    if (size.type != VAL_INT || size.integer < 0) alg_error("Array size must be a non-negative Integer.");

    Value  value = sequence(OBJ_ARRAY);
    ObjSeq *seq  = (ObjSeq *)value.obj;

    for (int64_t i = 0; i < size.integer; i++) seq_append(seq, alg_nil());

    return value;
}

Value alg_set_of(Value items) {
    Value   value = alg_set();
    ObjSeq *from  = as_sequence(items, "Set expects a List.");

    for (int32_t i = 0; i < from->count; i++) {
        if (seq_index_of((ObjSeq *)value.obj, from->items[i]) < 0) {
            seq_append((ObjSeq *)value.obj, from->items[i]);
        }
    }
    return value;
}

Value alg_map(void) {
    ObjMap *map = obj_alloc(sizeof(ObjMap), OBJ_MAP);

    map->entries   = NULL;
    map->count     = 0;
    map->capacity  = 0;
    map->index     = NULL;
    map->index_mask = 0;

    return object((Obj *)map);
}

static ObjMap *as_map(Value v, const char *what) {
    check_live(v, "a Map");
    if (!is_obj(v, OBJ_MAP)) alg_error(what);
    return (ObjMap *)v.obj;
}

#define MAP_INDEX_AT   8
#define MAP_INDEX_SLOTS 32

static int alg_stricmp(const char *a, const char *b) {
    for (;; a++, b++) {
        unsigned char x = (unsigned char)*a;
        unsigned char y = (unsigned char)*b;

        if (x >= 'A' && x <= 'Z') x += 32;
        if (y >= 'A' && y <= 'Z') y += 32;

        if (x != y) return (int)x - (int)y;
        if (x == 0)  return 0;
    }
}

static uint32_t hash_folded(const char *name) {
    uint32_t hash = 2166136261u;

    for (const unsigned char *p = (const unsigned char *)name; *p; p++) {
        unsigned char c = *p;
        if (c >= 'A' && c <= 'Z') c += 32;

        hash ^= c;
        hash *= 16777619u;
    }
    return hash;
}

static uint32_t hash_bytes(uint32_t hash, const void *data, size_t length) {
    const unsigned char *bytes = data;

    for (size_t i = 0; i < length; i++) {
        hash ^= bytes[i];
        hash *= 16777619u;
    }
    return hash;
}

static uint32_t hash_value(Value v) {

    ValueType tag = v.type;

    if (tag == VAL_INT || is_bigint(v)) tag = VAL_DOUBLE;

    /* And a Char hashes as the one-character String it equals [VAL-010], for
       the reason the numeric tags fold: a Map and a Set bucket by hash, so two
       values that compare equal must reach the same slot or the collection
       disagrees with `=`. The bytes below are already identical. */
    if (tag == VAL_CHAR) tag = VAL_STRING;

    uint32_t hash = hash_bytes(2166136261u, &tag, sizeof tag);

    switch (v.type) {
        case VAL_NIL:    return hash;
        case VAL_BOOL:   return hash_bytes(hash, &v.boolean, sizeof v.boolean);

        case VAL_POINTER: return hash_bytes(hash, &v.pointer, sizeof v.pointer);

        case VAL_INT: {
            double widened = (double)v.integer;
            return hash_bytes(hash, &widened, sizeof widened);
        }

        case VAL_DOUBLE: {

            if (isnan(v.number)) return hash_bytes(hash, "NaN", 3);

            double bits = v.number;
            if (bits == 0.0) bits = 0.0;

            return hash_bytes(hash, &bits, sizeof bits);
        }
        case VAL_STRING:
        case VAL_CHAR:   return hash_bytes(hash, v.string, (size_t)v.length);

        case VAL_OBJ: {
            if (v.obj->type == OBJ_BIGINT) {
                double widened = big_to_double((ObjBigInt *)v.obj);
                return hash_bytes(hash, &widened, sizeof widened);
            }

            void *address = v.obj;
            return hash_bytes(hash, &address, sizeof address);
        }
    }
    return hash;
}

static void map_index_drop(ObjMap *map) {
    if (map->index != NULL)
        block_recycle(map->index, (size_t)(map->index_mask + 1) * sizeof(int32_t));

    map->index      = NULL;
    map->index_mask = 0;
}

static void map_reindex(ObjMap *map, int32_t slots) {

    if (map->index == NULL || slots != map->index_mask + 1) {
        map_index_drop(map);
        map->index = block_take((size_t)slots * sizeof(int32_t));
    }
    map->index_mask = slots - 1;

    for (int32_t i = 0; i < slots; i++) map->index[i] = -1;

    for (int32_t i = 0; i < map->count; i++) {
        uint32_t slot = hash_value(map->entries[i].key) & (uint32_t)map->index_mask;

        while (map->index[slot] != -1) slot = (slot + 1) & (uint32_t)map->index_mask;
        map->index[slot] = i;
    }
}

static int32_t map_index(ObjMap *map, Value key) {

    if (map->index == NULL) {
        for (int32_t i = 0; i < map->count; i++) {
            if (strict_equals(map->entries[i].key, key)) return i;
        }
        return -1;
    }

    uint32_t slot = hash_value(key) & (uint32_t)map->index_mask;

    for (;;) {
        int32_t at = map->index[slot];

        if (at == -1) return -1;
        if (strict_equals(map->entries[at].key, key)) return at;

        slot = (slot + 1) & (uint32_t)map->index_mask;
    }
}

static void map_put(ObjMap *map, Value key, Value item) {

    int32_t found = map_index(map, key);
    if (found >= 0) {
        alg_losing(map->entries[found].value);
        map->entries[found].value = item;
        return;
    }

    if (map->count == map->capacity) {
        int32_t capacity = map->capacity < 8 ? 8 : map->capacity * 2;
        size_t  had      = (size_t)map->capacity * sizeof(MapEntry);
        size_t  wants    = (size_t)capacity * sizeof(MapEntry);

        heap_grew((int64_t)(wants - had));

        /* If this table is the last thing the arena handed out, it can be made
           longer where it stands -- no copy, and nothing left behind. The same
           bargain `seq_append` strikes for a List's backing array, and for the
           same reason: a table that grows by doubling otherwise abandons every
           earlier size, so a Map that reaches N entries has left 2N behind. */
        if (map->entries != NULL
            && (char *)map->entries + had == arena_next
            && wants - had <= arena_left) {

            arena_next += wants - had;
            arena_left -= wants - had;

            map->capacity = capacity;
        }
        else {
            /* A MapEntry is exactly two Values, so a table of capacity N is a
               block of 2N of them -- which is a size class `seq_spares`
               already keeps, because a Map's capacity is 8 doubled and twice
               that is 8 doubled again. One free list serves both. */
            int32_t   values  = capacity <= INT32_MAX / 2 ? capacity * 2 : -1;
            MapEntry *entries = values > 0 ? (MapEntry *)seq_spare(values) : NULL;

            if (entries == NULL) entries = arena_alloc(wants);

            if (map->count > 0)
                memcpy(entries, map->entries, (size_t)map->count * sizeof(MapEntry));

            /* After the copy, never before: the old block is read above. */
            if (map->entries != NULL && map->capacity <= INT32_MAX / 2)
                seq_recycle((Value *)map->entries, map->capacity * 2);

            map->entries  = entries;
            map->capacity = capacity;
        }
    }
    map->entries[map->count].key   = key;
    map->entries[map->count].value = item;
    map->count++;

    if (map->index == NULL) {
        if (map->count >= MAP_INDEX_AT) map_reindex(map, MAP_INDEX_SLOTS);
        return;
    }
    if (map->count * 2 > map->index_mask + 1) {
        map_reindex(map, (map->index_mask + 1) * 2);
        return;
    }

    uint32_t slot = hash_value(key) & (uint32_t)map->index_mask;

    while (map->index[slot] != -1) slot = (slot + 1) & (uint32_t)map->index_mask;
    map->index[slot] = map->count - 1;
}

Value alg_list_keep(Value list, Value item) {
    seq_append(as_sequence(list, "Expected a List."), item);
    return list;
}

Value alg_map_keep(Value map, Value key, Value item) {
    map_put(as_map(map, "Expected a Map."), key, item);
    return map;
}

static int32_t bounded(Value index, int32_t count, bool inclusive) {
    if (index.type != VAL_INT) alg_error("Index must be an Integer.");

    int64_t at    = index.integer;
    int64_t limit = inclusive ? count : count - 1;

    if (at < 0 || at > limit) {

        char message[96];
        snprintf(message, sizeof message, "Index %lld out of range 0..%lld.",
                 (long long)at, (long long)limit);
        alg_error(message);
    }
    return (int32_t)at;
}

Value alg_add_item(Value receiver, Value item) {
    ObjSeq *seq = as_sequence(receiver, "Only a List or a Set has 'Add'.");

    if (seq->obj.type == OBJ_ARRAY) alg_error("An Array has a fixed size.");

    if (seq->obj.type == OBJ_SET && seq_index_of(seq, item) >= 0) return alg_nil();

    seq_append(seq, item);
    return alg_nil();
}

Value alg_put(Value receiver, Value key, Value item) {
    map_put(as_map(receiver, "Only a Map has 'Put'."), key, item);
    return alg_nil();
}

Value alg_get(Value receiver, Value key) {
    if (is_obj(receiver, OBJ_MAP)) {
        ObjMap *map   = (ObjMap *)receiver.obj;
        int32_t found = map_index(map, key);

        return found < 0 ? alg_nil() : map->entries[found].value;
    }
    ObjSeq *seq = as_sequence(receiver, "Only a collection has 'Get'.");

    return seq->items[bounded(key, seq->count, false)];
}

Value alg_set_at(Value receiver, Value index, Value item) {
    ObjSeq *seq = as_sequence(receiver, "Only an Array or a List has 'Set'.");
    int32_t at  = bounded(index, seq->count, false);

    alg_losing(seq->items[at]);
    seq->items[at] = item;
    return item;
}

Value alg_remove(Value receiver, Value key) {
    if (is_obj(receiver, OBJ_MAP)) {
        ObjMap *map   = (ObjMap *)receiver.obj;
        int32_t found = map_index(map, key);

        if (found < 0) return alg_nil();

        Value removed = map->entries[found].value;

        alg_losing(map->entries[found].key);
        alg_losing(removed);
        memmove(&map->entries[found], &map->entries[found + 1],
                (size_t)(map->count - found - 1) * sizeof(MapEntry));
        map->count--;

        if (map->index != NULL) map_reindex(map, map->index_mask + 1);

        return removed;
    }
    ObjSeq *seq = as_sequence(receiver, "Only a Map or a Set has 'Remove'.");

    int32_t found = seq_index_of(seq, key);
    if (found < 0) return alg_bool(false);

    seq_remove_at(seq, found);
    return alg_bool(true);
}

Value alg_remove_at(Value receiver, Value index) {
    ObjSeq *seq = as_sequence(receiver, "Only a List has 'RemoveAt'.");

    int32_t at      = bounded(index, seq->count, false);
    Value   removed = seq->items[at];

    seq_remove_at(seq, at);
    return removed;
}

Value alg_insert(Value receiver, Value index, Value item) {
    ObjSeq *seq = as_sequence(receiver, "Only a List has 'Insert'.");

    int32_t at = bounded(index, seq->count, true);

    seq_append(seq, alg_nil());
    memmove(&seq->items[at + 1], &seq->items[at],
            (size_t)(seq->count - at - 1) * sizeof(Value));
    seq->items[at] = item;

    return alg_nil();
}

Value alg_contains(Value receiver, Value item) {
    if (is_obj(receiver, OBJ_MAP)) {
        return alg_bool(map_index((ObjMap *)receiver.obj, item) >= 0);
    }
    return alg_bool(seq_index_of(as_sequence(receiver, "Only a collection has 'Contains'."), item) >= 0);
}

Value alg_index_of(Value receiver, Value item) {

    return alg_int(seq_index_of(as_sequence(receiver, "Only a sequence has 'IndexOf'."), item));
}

Value alg_clear(Value receiver) {
    if (is_obj(receiver, OBJ_MAP)) {
        ObjMap *map = (ObjMap *)receiver.obj;

        for (int32_t i = 0; i < map->count; i++) {
            alg_losing(map->entries[i].key);
            alg_losing(map->entries[i].value);
        }

        map->count = 0;
        map_index_drop(map);

        return alg_nil();
    }
    ObjSeq *seq = as_sequence(receiver, "Only a collection has 'Clear'.");

    for (int32_t i = 0; i < seq->count; i++) alg_losing(seq->items[i]);

    seq->count = 0;
    return alg_nil();
}

Value alg_fill(Value receiver, Value item) {
    ObjSeq *seq = as_sequence(receiver, "Only an Array has 'Fill'.");

    for (int32_t i = 0; i < seq->count; i++) {
        alg_losing(seq->items[i]);
        seq->items[i] = item;
    }
    return alg_nil();
}

Value alg_push(Value receiver, Value item) {
    seq_append(as_sequence(receiver, "Only a Stack has 'Push'."), item);
    return item;
}

Value alg_pop(Value receiver) {
    ObjSeq *seq = as_sequence(receiver, "Only a Stack has 'Pop'.");

    if (seq->count == 0) alg_error("Pop from an empty Stack.");

    alg_losing(seq->items[seq->count - 1]);
    return seq->items[--seq->count];
}

Value alg_peek(Value receiver) {
    ObjSeq *seq = as_sequence(receiver, "Only a Stack has 'Peek'.");

    if (seq->count == 0) alg_error("Peek at an empty Stack.");
    return seq->items[seq->count - 1];
}

static int compare(Value a, Value b) {
    if (is_number(a) && is_number(b)) {
        double left  = as_double(a);
        double right = as_double(b);

        return left < right ? -1 : (left > right ? 1 : 0);
    }

    if (is_text(a) && is_text(b)) return text_order(a, b);

    alg_error("Can only sort numbers against numbers, or text against text.");
    return 0;
}

Value alg_sort(Value receiver) {
    ObjSeq *seq = as_sequence(receiver, "Only a List or an Array has 'Sort'.");

    for (int32_t i = 1; i < seq->count; i++) {
        Value   item = seq->items[i];
        int32_t j    = i - 1;

        while (j >= 0 && compare(seq->items[j], item) > 0) {
            seq->items[j + 1] = seq->items[j];
            j--;
        }
        seq->items[j + 1] = item;
    }
    return alg_nil();
}

Value alg_keys(Value receiver) {
    ObjMap *map  = as_map(receiver, "Only a Map has 'Keys'.");
    Value   keys = alg_list();

    for (int32_t i = 0; i < map->count; i++) seq_append((ObjSeq *)keys.obj, map->entries[i].key);
    return keys;
}

Value alg_values(Value receiver) {
    ObjMap *map    = as_map(receiver, "Only a Map has 'Values'.");
    Value   values = alg_list();

    for (int32_t i = 0; i < map->count; i++) seq_append((ObjSeq *)values.obj, map->entries[i].value);
    return values;
}

Value alg_to_list(Value receiver) {
    ObjSeq *seq   = as_sequence(receiver, "Only a Set has 'ToList'.");
    Value   items = alg_list();

    for (int32_t i = 0; i < seq->count; i++) seq_append((ObjSeq *)items.obj, seq->items[i]);
    return items;
}

static int32_t count_of(Value v) {
    if (is_obj(v, OBJ_MAP))    return ((ObjMap *)v.obj)->count;
    if (is_sequence(v))        return ((ObjSeq *)v.obj)->count;
    if (is_text(v))            return utf8_count(v.string, v.length);

    if (is_obj(v, OBJ_BUFFER)) return (int32_t)as_buffer(v, "Length")->length;

    alg_error("Only a collection or a String has 'Length'.");
    return 0;
}

Value alg_length(Value v)   { return alg_int(count_of(v)); }
Value alg_is_empty(Value v) { return alg_bool(count_of(v) == 0); }

Value alg_text_length(Value v) {
    if (is_sequence(v) || is_obj(v, OBJ_MAP))
        alg_error("Length expects text; use .Length for a collection.");

    Value text = is_text(v) ? v : alg_str(v);

    return alg_int(utf8_count(text.string, text.length));
}

Value alg_subscript_get(Value target, Value index) {
    if (is_obj(target, OBJ_MAP)) return alg_get(target, index);

    if (is_obj(target, OBJ_BUFFER)) {
        ObjBuffer *buffer = as_buffer(target, "[]");
        return alg_int((unsigned char)buffer->bytes[buffer_offset(buffer, index, 1)]);
    }

    if (is_obj(target, OBJ_SET)) alg_error("Subscript target should be an ordinal.");

    if (is_sequence(target)) {
        ObjSeq *seq = (ObjSeq *)target.obj;
        return seq->items[bounded(index, seq->count, false)];
    }
    if (is_text(target)) {

        int32_t at = bounded(index, utf8_count(target.string, target.length), false);

        return alg_char_value(utf8_decode(target.string
                                          + utf8_offset(target.string, target.length, at)));
    }

    if (has_method(target, "Get", 1)) {
        Value args[1];
        args[0] = index;

        return alg_invoke(target, "Get", args, 1);
    }

    alg_error("Subscript target should be an ordinal.");
    return alg_nil();
}

Value alg_subscript_set(Value target, Value index, Value value) {
    if (is_obj(target, OBJ_MAP)) {
        map_put((ObjMap *)target.obj, index, value);
        return value;
    }
    if (is_obj(target, OBJ_BUFFER)) {
        ObjBuffer *buffer = as_buffer(target, "[]");
        size_t     at     = buffer_offset(buffer, index, 1);

        int32_t byte = as_integer(value, "A Buffer holds bytes, so the value must be an Integer.");
        if (byte < 0 || byte > 255) alg_error("A byte must be in 0..255.");

        buffer->bytes[at] = (char)byte;
        return value;
    }

    if (is_obj(target, OBJ_SET)) alg_error("Subscript target should be an ordinal.");

    if (is_sequence(target)) {
        ObjSeq *seq = (ObjSeq *)target.obj;
        int32_t at  = bounded(index, seq->count, false);

        alg_losing(seq->items[at]);
        seq->items[at] = value;
        return value;
    }

    if (has_method(target, "Put", 2)) {
        Value args[2];
        args[0] = index;
        args[1] = value;

        return alg_invoke(target, "Put", args, 2);
    }

    if (is_text(target)) alg_error("Strings are immutable.");

    alg_error("Subscript target should be an ordinal.");
    return alg_nil();
}

Value alg_in(Value needle, Value haystack) {
    if (is_obj(haystack, OBJ_MAP) || is_sequence(haystack)) return alg_contains(haystack, needle);

    if (is_text(haystack)) {
        if (!is_text(needle)) alg_error("Can only test a String against a String.");
        return alg_bool(strstr(as_text(haystack), as_text(needle)) != NULL);
    }

    if (has_method(haystack, "Contains", 1)) {
        return alg_bool(alg_truthy(alg_invoke(haystack, "Contains", &needle, 1)));
    }

    alg_error("Right operand of 'in' must be a collection or a String.");
    return alg_nil();
}

/* Whether a value is walked LAZILY rather than snapshotted [TYP-018].
   Forward, because it asks about a class and the layout is declared below. */
static bool walks_lazily(Value v);

Value alg_iterable(Value v) {
    /* A lazy source IS its own cursor, which is what lets one loop shape serve
       both: there is no snapshot to take and nothing to hold but the value. */
    if (walks_lazily(v)) return v;

    if (is_obj(v, OBJ_MAP)) return alg_keys(v);

    if (is_obj(v, OBJ_ENUM_TYPE)) {
        ObjEnumType *type     = (ObjEnumType *)v.obj;
        Value        snapshot = alg_list();

        for (int32_t i = 0; i < type->count; i++) seq_append((ObjSeq *)snapshot.obj, type->members[i]);
        return snapshot;
    }

    Value snapshot = alg_list();

    if (is_sequence(v)) {
        ObjSeq *seq = (ObjSeq *)v.obj;
        for (int32_t i = 0; i < seq->count; i++) seq_append((ObjSeq *)snapshot.obj, seq->items[i]);

        return snapshot;
    }
    if (is_text(v)) {
        /* By CHARACTER, not by byte. Walking bytes made 'for var C in ''café'''
           visit five elements compiled where the interpreter visits four, and
           handed the body the halves of a character rather than the character.
           Bounded by v.length rather than by a NUL, because a String may hold
           a zero byte [RT-008]. */
        for (int32_t at = 0; at < v.length; at += utf8_span((unsigned char)v.string[at]))
            seq_append((ObjSeq *)snapshot.obj, alg_char_value(utf8_decode(v.string + at)));

        return snapshot;
    }

    if (has_method(v, "Elements", 0)) {
        return alg_iterable(alg_invoke(v, "Elements", NULL, 0));
    }

    alg_error("Can only iterate a collection or a String.");
    return alg_nil();
}

/* Whether the walk has another element, ADVANCING a lazy one to it.
 *
 * ⚠️ IT REPLACED A COUNT, because a lazy source has none to answer.  The
 * emitted loop asks this once an iteration where it asked
 * `at < alg_iterable_count (S)`, so the shape and the cost are what they were
 * and a snapshot is still indexed.  Which kind it is is one tag compare: a
 * snapshot is always a List, and a value that walks lazily is a coroutine or
 * an instance.
 */
bool alg_iterable_more(Value walk, int32_t at) {
    if (is_sequence(walk)) return at < ((ObjSeq *)walk.obj)->count;

    if (is_obj(walk, OBJ_COROUTINE)) return alg_coroutine_resume(walk);

    return alg_truthy(alg_invoke(walk, "Next", NULL, 0));
}

Value alg_iterable_at(Value walk, int32_t at) {
    if (is_sequence(walk)) return ((ObjSeq *)walk.obj)->items[at];

    if (is_obj(walk, OBJ_COROUTINE)) return alg_coroutine_current(walk);

    /* Read without parentheses, which is what the protocol asks for: a field
       or a property, never a method of the name [TYP-018]. */
    return alg_property(walk, "Current");
}

typedef struct {
    const char *name;
    AlgMethod   fn;
    int32_t     arity;

    const char **types;

    bool        is_property;

    uint32_t    hash;
} MethodEntry;

typedef struct ObjClass {
    Obj obj;

    const char      *name;
    struct ObjClass *super;

    const char **fields;

    /* ⚠️ A PARALLEL ARRAY RATHER THAN A STRUCT, because the two readers of
       `fields` index it by position -- a field's SLOT is its index [CLS-006]
       -- and widening the element would touch both for nothing.  A declared
       type is `""` where none was written, which a gradually typed language
       has a great many of in principle and almost none of in practice. */
    const char **field_types;

    int32_t      field_count;

    int32_t total_fields;

    MethodEntry *methods;
    int32_t      method_count;
    int32_t      method_capacity;

    AlgMethod initializer;

    bool  is_object;

    /* A synthetic class standing for a built-in type, which TypeOf answers and
       nothing constructs.  Without the guard `TypeOf (42) ()` would make an
       "Integer instance" -- a wrong answer rather than a refusal. */
    bool  is_type;

    bool  built;
    Value instance;
} ObjClass;

typedef struct {
    Obj       obj;
    ObjClass *klass;
    Value    *slots;
} ObjInstance;

/* What a coroutine counts for toward the next collection: its body, the arrays
   beside it and the pages of its stack it is likely to have touched. */
#define COROUTINE_BYTES ((int64_t)48 * 1024)

static ObjClass *as_class(Value v, const char *what) {
    if (!is_obj(v, OBJ_CLASS)) alg_error(what);
    return (ObjClass *)v.obj;
}

Value alg_class(const char *name, Value super) {
    ObjClass *klass = obj_alloc(sizeof(ObjClass), OBJ_CLASS);

    klass->name            = name;
    klass->super           = super.type == VAL_NIL ? NULL : as_class(super, "Superclass must be a class.");
    klass->fields          = NULL;
    klass->field_types     = NULL;
    klass->field_count     = 0;
    klass->methods         = NULL;
    klass->method_count    = 0;
    klass->method_capacity = 0;
    klass->initializer     = NULL;
    klass->is_object       = false;
    klass->is_type         = false;
    klass->built           = false;
    klass->total_fields    = -1;

    return object((Obj *)klass);
}

void alg_class_declared(Value klass, const char *name) {
    if (klass.type != VAL_NIL) return;

    char message[256];
    snprintf(message, sizeof message, "Undefined variable '%s'.", name);

    alg_error(message);
}

void alg_class_super(Value value, Value super) {
    ObjClass *klass  = as_class(value, "Expected a class.");
    ObjClass *parent = as_class(super, "Superclass must be a class.");

    if (klass->super != NULL) alg_losing(object((Obj *)klass->super));

    klass->super        = parent;
    klass->total_fields = -1;
}

static int32_t total_fields(ObjClass *klass) {
    if (klass->total_fields < 0)
        klass->total_fields = klass->field_count
                            + (klass->super == NULL ? 0 : total_fields(klass->super));

    return klass->total_fields;
}

void alg_class_field(Value value, const char *name, const char *type) {
    ObjClass *klass = as_class(value, "Expected a class.");

    size_t room = (size_t)(klass->field_count + 1) * sizeof(char *);

    const char **fields = arena_alloc(room);
    const char **types  = arena_alloc(room);

    if (klass->field_count > 0) {
        memcpy(fields, klass->fields,      (size_t)klass->field_count * sizeof(char *));
        memcpy(types,  klass->field_types, (size_t)klass->field_count * sizeof(char *));
    }

    fields[klass->field_count] = name;
    types[klass->field_count]  = type == NULL ? "" : type;

    klass->fields      = fields;
    klass->field_types = types;
    klass->field_count++;
}

/* ── Reading a class at run time ──────────────────────────────────────────
   The fields a value's class declares, as a Map from name to the type written
   on it -- `""` where none was.

   ⚠️ PARENT-FIRST, which is the order a serializer needs and the order the
   language already seeds in [CLS-005].  A subclass's own fields follow what it
   inherited, and [COL-007] specifies that a Map iterates in insertion order --
   so declaration order is a GUARANTEE here rather than an accident of the
   implementation.

   ⚠️ A VALUE THAT IS NOT AN INSTANCE OR A CLASS ANSWERS AN EMPTY MAP, which
   is the same bargain `5 is Dog` makes: a question about a value that simply
   has no fields is a fair question with a boring answer, not a fault.  A
   generic walker over arbitrary values wants exactly that. */
static void class_fields_into(ObjClass *klass, Value into) {
    if (klass == NULL) return;

    class_fields_into(klass->super, into);

    for (int32_t i = 0; i < klass->field_count; i++)
        alg_map_keep(into,
                     alg_string(klass->fields[i]),
                     alg_string(klass->field_types[i] == NULL ? "" : klass->field_types[i]));
}

/* ── A type, as a value ───────────────────────────────────────────────────
   A class is already one, so a class answers ITSELF and an instance answers
   its class.  Everything else needs a stand-in, and the cheapest honest one
   is a synthetic class carrying the type's name: it is marked, rendered,
   compared and asked about exactly as a real class is, which is four
   behaviours not written twice.

   ⚠️ INTERNED, or `TypeOf (1) = TypeOf (2)` is false.  These compare by
   identity [VAL-011], so a fresh one per call would make two Integers answer
   two different types -- the same trap the interned built-in values record.

   ⚠️ AND THE TABLE IS A ROOT.  It is a C static holding Values, which the
   collector cannot see, and an ObjClass is marked and recycled by size class
   like any other object.  Marking it is necessary by construction rather than
   demonstrated by a probe, which is what the interned built-in table records
   about itself.

   ⚠️ `nil` HAS NO TYPE, so it answers nil rather than a type named "nil".
   `nil is X` is false for every X, and a type value for it would be a thing
   to compare that the language says is not there. */
/* Declared here because the type table is defined with the class machinery
   and the renderer that names a value's type sits further down. */
static const char *type_name(Value v);

/* ⚠️ ONE TABLE FOR THE PROCESS, where it was one per carrier and wrong twice.
 * A type asked for on two carriers was two objects, so `TypeOf (5)` from an
 * offloaded body was not equal to main's.  And only the COLLECTING carrier's
 * copy was marked, so any other's types were released while it still held them.
 *
 * Entries are only ever added at the head and never change, so a reader needs
 * no lock; and a list has no ceiling, where the array answered a fresh type --
 * equal to nothing -- for every name past its twenty-fourth. */
/* Guards this table and the built-in values', both of which intern. */
#ifdef ALG_CARRIERS
static pthread_mutex_t builtin_lock = PTHREAD_MUTEX_INITIALIZER;
#  define builtin_enter() pthread_mutex_lock (&builtin_lock)
#  define builtin_leave() pthread_mutex_unlock (&builtin_lock)
#else
#  define builtin_enter() ((void)0)
#  define builtin_leave() ((void)0)
#endif

typedef struct TypeEntry {
    const char       *name;
    Value             held;
    struct TypeEntry *next;
} TypeEntry;

static TypeEntry *type_entries = NULL;

static TypeEntry *type_known(const char *name) {
    for (TypeEntry *at = __atomic_load_n(&type_entries, __ATOMIC_ACQUIRE); at != NULL; at = at->next)
        if (alg_stricmp(at->name, name) == 0) return at;

    return NULL;
}

static Value type_for(const char *name) {
    TypeEntry *known = type_known(name);

    if (known != NULL) return known->held;

    /* Made outside the lock, so no two locks nest; see alg_builtin. */
    Value      made  = alg_class(name, alg_nil());
    TypeEntry *entry = malloc(sizeof *entry);

    if (entry == NULL) alg_error("Out of memory.");

    ((ObjClass *)made.obj)->is_type = true;

    entry->name = name;
    entry->held = made;

    builtin_enter();

    known = type_known(name);

    if (known == NULL) {
        entry->next = type_entries;
        __atomic_store_n(&type_entries, entry, __ATOMIC_RELEASE);
    }

    builtin_leave();

    if (known == NULL) return made;

    free(entry);

    return known->held;
}

/* The methods a class declares ITSELF, name -> a List of signatures, each a
   List of the parameter type names written on it.

   ⚠️ ITS OWN, WHERE FIELDS ANSWERS THE WHOLE CHAIN, and the asymmetry is the
   point rather than an oversight: an instance holds every inherited field as
   its own state, so a serializer needs all of them -- while an overridden
   method REPLACES the one above it, so merging the chain would put an
   override and an overload under one name with no way to tell them apart.
   `Parent` walks.

   ⚠️ A NAME HOLDS SEVERAL, because two methods of one name are an overload
   set [FUN-013].  The answer is a List per name for that reason and not for
   tidiness. */
/* Declared here because selection, which owns it, sits further down. */
static const char *split_type(const char *declared, char *base, size_t size);

static Value class_methods(ObjClass *klass, bool properties) {
    Value into = alg_map();

    if (klass == NULL) return into;

    for (int32_t i = 0; i < klass->method_count; i++) {
        MethodEntry *entry = &klass->methods[i];

        if (entry->is_property != properties) continue;

        Value name = alg_string(entry->name);
        Value held = alg_get(into, name);

        if (held.type == VAL_NIL) {
            held = alg_list();
            alg_map_keep(into, name, held);
        }

        Value signature = alg_list();

        /* ⚠️ THE BARE TYPE, which is neither what this table holds nor the
           obvious reading of it.  A types entry is the whole parameter as
           written -- "Items : List of Integer" -- because selection and named
           arguments both read the name from it.  Two things had to be cut:
           the parameter's NAME, since the machine carries the type alone and
           two processors must not disagree about one question; and the
           ELEMENT type, since a FIELD of that type already answers "List"
           -- the tree walker keeps a parameter's generic beside its type
           rather than in it, so "List of Integer" here against "List" there
           would be one answer in two shapes.  split_type cuts both. */
        for (int32_t at = 0; at < entry->arity; at++) {
            char base[64];

            split_type(entry->types == NULL ? NULL : entry->types[at],
                       base, sizeof base);

            alg_list_keep(signature, alg_string(base));
        }

        alg_list_keep(held, signature);
    }

    return into;
}

Value alg_methods(Value v) {
    if (is_obj(v, OBJ_INSTANCE)) return class_methods(((ObjInstance *)v.obj)->klass, false);
    if (is_obj(v, OBJ_CLASS))    return class_methods((ObjClass *)v.obj, false);

    return alg_map();
}

Value alg_properties(Value v) {
    if (is_obj(v, OBJ_INSTANCE)) return class_methods(((ObjInstance *)v.obj)->klass, true);
    if (is_obj(v, OBJ_CLASS))    return class_methods((ObjClass *)v.obj, true);

    return alg_map();
}

/* Declared here because the text helpers sit below the class machinery. */
static const char *as_string(Value v, const char *what);
static int32_t field_slot_typed(ObjClass *klass, const char *name,
                                const char **declared);
static int32_t candidate_count(ObjClass *klass, const char *name);
_Noreturn static void no_match(const char *owner, const char *name,
                               int32_t candidates, int32_t expected,
                               int32_t given);

/* Whether a class, or anything it inherits from, declares this name as a
   PROPERTY rather than a method. */
static bool names_a_property(ObjClass *klass, const char *name) {
    for (ObjClass *at = klass; at != NULL; at = at->super)
        for (int32_t i = 0; i < at->method_count; i++)
            if (at->methods[i].is_property && alg_stricmp(at->methods[i].name, name) == 0)
                return true;

    return false;
}

/* Reads a member by a name a program computed -- a field, or a property,
   which answers by being called [CLS-017].  The same answer the written form
   gives, including its diagnostic for a name the class has not got. */
Value alg_member(Value receiver, Value name) {
    return alg_property(receiver, as_string(name, "Member expects a name."));
}

/* Calls a method by a name a program computed.
   ⚠️ A PROPERTY IS NOT REACHED, because its read IS its call [CLS-017] -- so
   calling one through here would be a second way to do what Member does, and
   a generic writer could "call" something there is nothing to write back
   through.  The guard is explicit because find_method would otherwise answer
   a property of arity 0 for a call of no arguments. */
Value alg_invoke_by_name(Value receiver, Value name, Value args) {
    const char *called = as_string(name, "Invoke expects a member name.");

    if (is_obj(receiver, OBJ_INSTANCE)
     && names_a_property(((ObjInstance *)receiver.obj)->klass, called)) {
        char message[128];

        snprintf(message, sizeof message,
                 "'%s' is a property; read it rather than calling it.", called);
        alg_error(message);
    }

    Value *items = alg_array_slots(args);

    if (items == NULL && !is_obj(args, OBJ_LIST))
        alg_error("Invoke expects a List of arguments.");

    return alg_invoke(receiver, called, items, (int32_t)alg_length(args).integer);
}

/* Constructs an instance of a type a program computed, selecting among the
   constructors exactly as a written construction does -- so a declared
   parameter type is checked and a final `list of T` absorbs, both of which
   are alg_new's business rather than this one's.  A built-in type's value is
   refused there too: it names a type and has no constructor to reach. */
Value alg_construct(Value type, Value args) {
    Value *items = alg_array_slots(args);

    if (items == NULL && !is_obj(args, OBJ_LIST))
        alg_error("New expects a List of arguments.");

    return alg_new(type, items, (int32_t)alg_length(args).integer);
}

/* Writes a field by a name a program computed, honouring the type its
   declaration wrote: an assignment is an assignment context [VAL-001], so
   alg_widen is asked exactly what a written assignment asks it -- an Integer
   into a Double field widens, and a value outside a subrange is refused.
   Nothing stricter: the gradual check that would refuse a String here is the
   TypeChecker's, and it has no text to look at.

   ⚠️ A PROPERTY CANNOT BE WRITTEN, and the written form is refused by the
   TypeChecker [CLS-017] -- which has nothing to say about a name that arrives
   as a value, so the same sentence is raised here instead. */
Value alg_set_member(Value receiver, Value name, Value value) {
    const char *written = as_string(name, "SetMember expects a name.");

    if (!is_obj(receiver, OBJ_INSTANCE)) alg_error("Only instances have fields.");

    ObjInstance *instance = (ObjInstance *)receiver.obj;

    if (names_a_property(instance->klass, written)) {
        char message[160];

        snprintf(message, sizeof message,
                 "'%s' is a property of %s and cannot be assigned.",
                 written, instance->klass->name);
        alg_error(message);
    }

    const char *declared = "";
    int32_t     slot     = field_slot_typed(instance->klass, written, &declared);

    if (slot < 0) undefined("property", written);

    Value widened = alg_widen(value, declared);

    alg_losing(instance->slots[slot]);
    instance->slots[slot] = widened;

    return instance->slots[slot];
}

Value alg_type_of(Value v) {
    if (v.type == VAL_NIL) return alg_nil();

    if (is_obj(v, OBJ_CLASS))    return v;
    if (is_obj(v, OBJ_INSTANCE)) return object((Obj *)((ObjInstance *)v.obj)->klass);

    return type_for(type_name(v));
}

Value alg_fields(Value v) {
    Value into = alg_map();

    if (is_obj(v, OBJ_INSTANCE)) class_fields_into(((ObjInstance *)v.obj)->klass, into);
    else if (is_obj(v, OBJ_CLASS)) class_fields_into((ObjClass *)v.obj, into);

    return into;
}

void alg_class_method(Value value, const char *name, AlgMethod fn, int32_t arity,
                      const char **types) {
    ObjClass *klass = as_class(value, "Expected a class.");

    if (klass->method_count == klass->method_capacity) {
        int32_t      capacity = klass->method_capacity < 8 ? 8 : klass->method_capacity * 2;
        MethodEntry *methods  = arena_alloc((size_t)capacity * sizeof(MethodEntry));

        if (klass->method_count > 0) {
            memcpy(methods, klass->methods, (size_t)klass->method_count * sizeof(MethodEntry));
        }
        klass->methods         = methods;
        klass->method_capacity = capacity;
    }
    klass->methods[klass->method_count].name  = name;
    klass->methods[klass->method_count].fn    = fn;
    klass->methods[klass->method_count].arity = arity;
    klass->methods[klass->method_count].types = types;
    klass->methods[klass->method_count].hash  = hash_folded(name);
    klass->methods[klass->method_count].is_property = false;
    klass->method_count++;
}

void alg_class_property(Value value, const char *name, AlgMethod fn) {
    alg_class_method(value, name, fn, 0, NULL);

    ObjClass *klass = as_class(value, "Expected a class.");
    klass->methods[klass->method_count - 1].is_property = true;
}

void alg_class_is_object(Value value) {
    as_class(value, "Expected a class.")->is_object = true;
}

void alg_class_initializer(Value value, AlgMethod fn) {
    as_class(value, "Expected a class.")->initializer = fn;
}

/* The slot a field occupies, and the type its declaration wrote.  One walk
   answers both because they are settled at the same match -- asking them
   separately would be two walks that could disagree about which class in the
   chain a name came from. `declared` may be NULL where only the slot is
   wanted, and is left alone when the name is not found. */
static int32_t field_slot_typed(ObjClass *klass, const char *name,
                                const char **declared) {
    for (ObjClass *at = klass; at != NULL; at = at->super) {
        int32_t base = at->super == NULL ? 0 : total_fields(at->super);

        for (int32_t i = 0; i < at->field_count; i++) {

            if (alg_stricmp(at->fields[i], name) == 0) {
                if (declared != NULL) *declared = at->field_types[i];
                return base + i;
            }
        }
    }
    return -1;
}

static int32_t field_slot(ObjClass *klass, const char *name) {
    return field_slot_typed(klass, name, NULL);
}

static bool has_method(Value v, const char *name, int32_t arity);

static MethodEntry *find_method(ObjClass *klass, const char *name, int32_t arity, Value *args, bool strict);
static Value alg_bound(Value receiver, MethodEntry *method);
static const char *type_name(Value v);

typedef struct {
    const char *name;
    int32_t     arity;
} Member;

static const Member *member_of(Value receiver, const char *name);
static Value builtin_bound(Value receiver, const char *name, int32_t arity);

static bool has_method(Value v, const char *name, int32_t arity) {
    if (!is_obj(v, OBJ_INSTANCE)) return false;

    for (ObjClass *at = ((ObjInstance *)v.obj)->klass; at != NULL; at = at->super)
        for (int32_t i = 0; i < at->method_count; i++)
            if (at->methods[i].arity == arity
             && alg_stricmp(at->methods[i].name, name) == 0)
                return true;

    return false;
}

/* Whether a value is walked LAZILY rather than snapshotted [TYP-018].
 *
 * ⚠️ BOTH MEMBERS, AND A REAL CLASS IS WHY THAT IS THE RULE RATHER THAN AN
 * ASSUMPTION.  The walk is `while B.Next () do begin X := B.Current; S end`,
 * so a class offering `Next` alone satisfies nothing -- there is no element to
 * bind.  Keying on `Next` by itself would be a SILENT WRONG ANSWER: the
 * library's `Directory` declares `function Next () : String` and no `Current`,
 * so it would become iterable and hand the loop a String where it wants a
 * Boolean, every non-empty name being truthy and the walk ending only at the
 * empty one.
 *
 * ⚠️ AND `Elements` WINS WHERE A CLASS DECLARES BOTH, so [STM-009]'s snapshot
 * keeps its own meaning and nothing that walks today walks differently.  A
 * class with only this protocol is `Can only iterate a collection or a
 * String.` as it stands, so this turns an error into a walk and changes no
 * working program.
 */
static bool walks_lazily(Value v) {
    if (is_obj(v, OBJ_COROUTINE)) return true;

    if (!is_obj(v, OBJ_INSTANCE)) return false;

    if (has_method(v, "Elements", 0)) return false;
    if (!has_method(v, "Next", 0))    return false;

    /* ⚠️ A FIELD OR A PROPERTY, and NOT a method of the name.  `Current` is
       read without parentheses, and a method read that way answers the method
       itself [FUN-011] -- so a walk keyed on one would bind a subprogram as
       each element rather than refusing. */
    ObjClass *klass = ((ObjInstance *)v.obj)->klass;

    return field_slot(klass, "Current") >= 0 || names_a_property(klass, "Current");
}

static bool is_a(Value v, const char *name) {
    if (!is_obj(v, OBJ_INSTANCE)) return false;

    for (ObjClass *at = ((ObjInstance *)v.obj)->klass; at != NULL; at = at->super) {
        if (alg_stricmp(at->name, name) == 0) return true;
    }
    return false;
}

typedef struct {
    const char *name;
    Value       low;
    Value       high;
} Subrange;

#define ALG_SUBRANGE_MAX 64

static Subrange declared_subranges[ALG_SUBRANGE_MAX];
static int32_t  declared_count = 0;

void alg_subrange(const char *name, const char *low, const char *high) {
    Value from = alg_integer(low);
    Value to   = alg_integer(high);

    for (int32_t i = 0; i < declared_count; i++)
        if (alg_stricmp(name, declared_subranges[i].name) == 0) {
            declared_subranges[i].low  = from;
            declared_subranges[i].high = to;
            return;
        }

    if (declared_count == ALG_SUBRANGE_MAX) alg_error("Too many subrange declarations.");

    declared_subranges[declared_count].name = name;
    declared_subranges[declared_count].low  = from;
    declared_subranges[declared_count].high = to;
    declared_count++;
}

static const Subrange *subrange_of(const char *name) {
    if (name == NULL) return NULL;

    for (int32_t i = 0; i < declared_count; i++)
        if (alg_stricmp(name, declared_subranges[i].name) == 0) return &declared_subranges[i];

    return NULL;
}

static bool in_subrange(Value v, const Subrange *range) {
    if (!is_integer(v)) return false;

    return alg_truthy(alg_greater_equal(v, range->low))
        && alg_truthy(alg_less_equal(v, range->high));
}

static const char *underlying_type(const char *name) {
    return subrange_of(name) != NULL ? "Integer" : name;
}

_Noreturn static void out_of_subrange(Value v, const char *name) {
    char message[128];
    snprintf(message, sizeof message, "%s is not in %s.", as_text(v), name);

    alg_error(message);
}

static bool widens_to(const char *actual, const char *declared) {
    if (alg_stricmp(declared, "Double") == 0 && alg_stricmp(actual, "Integer") == 0) return true;
    if (alg_stricmp(declared, "String") == 0 && alg_stricmp(actual, "Char") == 0)    return true;

    return false;
}

Value alg_widen(Value argument, const char *declared) {
    if (declared == NULL || *declared == '\0') return argument;

    const Subrange *range = subrange_of(declared);
    if (range != NULL) {
        if (argument.type == VAL_INT && !in_subrange(argument, range))
            out_of_subrange(argument, declared);

        return argument;
    }

    const char *actual = type_name(argument);
    if (!widens_to(actual, declared)) return argument;

    if (alg_stricmp(declared, "Double") == 0) return alg_double((double)argument.integer);

    Value widened = argument;
    widened.type  = VAL_STRING;
    return widened;
}

Value alg_param_of(Value argument, const char *declared, const char *called) {
    if (declared == NULL || *declared == '\0') return argument;
    if (alg_stricmp(declared, "Any") == 0)      return argument;

    if (subrange_of(declared) != NULL) return alg_widen(argument, declared);

    const char *actual = type_name(argument);
    if (alg_stricmp(actual, "nil") == 0) return argument;
    if (alg_stricmp(actual, "Any") == 0) return argument;
    if (alg_stricmp(actual, declared) == 0) return argument;

    if (widens_to(actual, declared)) return alg_widen(argument, declared);
    if (is_a(argument, declared)) return argument;

    /* ⚠️ THE SUBPROGRAM'S NAME IS PASSED IN, because this is the one place a
       selection failure is reported with nothing else to hand: a lone
       subprogram binds its parameters one at a time, so there is no candidate
       list and no receiver here.  The emitter knows whose body it is writing
       and says so, which is what keeps this agreeing with the interpreter's
       `No matching signature for <Name>.` */
    no_match(NULL, called, 0, -1, -1);
}

static const char *param_name(const char *declared, char *out, size_t size) {
    if (declared == NULL) return NULL;

    const char *colon = strstr(declared, " : ");
    if (colon == NULL) return NULL;

    size_t head = (size_t)(colon - declared);
    if (head >= size) head = size - 1;

    memcpy(out, declared, head);
    out[head] = '\0';

    return out;
}

static const char *type_part(const char *declared) {
    if (declared == NULL) return NULL;

    const char *colon = strstr(declared, " : ");

    return (colon != NULL) ? colon + 3 : declared;
}

static const char *split_type(const char *declared, char *base, size_t size) {
    declared = type_part(declared);

    if (declared == NULL) {
        base[0] = '\0';
        return NULL;
    }

    const char *of = strstr(declared, " of ");
    size_t head = (of != NULL) ? (size_t)(of - declared) : strlen(declared);

    if (head >= size) head = size - 1;

    memcpy(base, declared, head);
    base[head] = '\0';

    return (of != NULL) ? of + 4 : NULL;
}

static bool type_fits(const char *declared, Value argument, bool widening) {

    const char *wanted = underlying_type(declared);
    if (wanted == NULL || alg_stricmp(wanted, "Any") == 0) return true;

    const char *actual = type_name(argument);
    if (alg_stricmp(actual, "Any") == 0) return true;
    if (alg_stricmp(actual, "nil") == 0) return true;
    if (alg_stricmp(wanted, actual) == 0) return true;

    if (is_a(argument, wanted)) return true;

    return widening && widens_to(actual, wanted);
}

static bool types_match(const char **types, Value *args, int32_t count, bool widening) {
    if (args == NULL || types == NULL) return true;

    for (int32_t i = 0; i < count; i++) {
        char base[64];

        split_type(types[i], base, sizeof base);
        if (!type_fits(base, args[i], widening)) return false;
    }
    return true;
}

static const char *variadic_element(const char **types, int32_t arity) {
    if (types == NULL || arity <= 0) return NULL;

    /* Not `static`: every carrier selects overloads, and the answer points into
       the signature rather than into this. */
    char base[64];
    const char *element = split_type(types[arity - 1], base, sizeof base);

    if (element == NULL) return NULL;
    if (alg_stricmp(base, "List") != 0) return NULL;

    return element;
}

static bool types_absorb(const char **types, int32_t arity, Value *args, int32_t count) {
    const char *element = variadic_element(types, arity);
    if (element == NULL) return false;

    int32_t fixed = arity - 1;
    if (count < fixed) return false;

    if (!types_match(types, args, fixed, true)) return false;

    for (int32_t i = fixed; i < count; i++)
        if (!type_fits(element, args[i], true)) return false;

    return true;
}

static bool any_named(const char **names, int32_t count) {
    if (names == NULL) return false;

    for (int32_t i = 0; i < count; i++)
        if (names[i] != NULL && names[i][0] != '\0') return true;

    return false;
}

static int32_t parameter_at(const char **types, int32_t arity, const char *name) {
    if (types == NULL) return -1;

    for (int32_t i = 0; i < arity; i++) {
        char declared[64];

        if (param_name(types[i], declared, sizeof declared) == NULL) continue;
        if (alg_stricmp(declared, name) == 0) return i;
    }

    return -1;
}

/* ── Arguments put in another order, or gathered ─────────────────────────────
   Each helper below fills an array its CALLER declares, with room for what
   `ARGS_ROOM` answers, so the array goes when the call does, raise or not.
   They took it from the arena, which never frees: every named, variadic and
   extension call in a compiled program left its arguments behind for good. */
#define ARGS_ROOM(count) ((count) > 0 ? (count) : 1)

static Value *arrange_args(Value *slots, const char **types, int32_t arity,
                           Value *args, int32_t count, const char **names) {
    if (arity < 0 || arity > 255) return NULL;

    bool   filled[256];

    for (int32_t i = 0; i < arity; i++) filled[i] = false;

    for (int32_t i = 0; i < count; i++) {
        const char *name = (names != NULL) ? names[i] : NULL;

        int32_t at = i;
        if (name != NULL && name[0] != '\0') at = parameter_at(types, arity, name);

        if (at < 0 || at >= arity) return NULL;
        if (filled[at]) return NULL;

        slots[at]  = args[i];
        filled[at] = true;
    }

    for (int32_t i = 0; i < arity; i++)
        if (!filled[i]) return NULL;

    return slots;
}

static bool should_absorb(const char **types, int32_t arity, Value *args, int32_t count) {
    if (arity == count && types_match(types, args, count, true)) return false;

    return types_absorb(types, arity, args, count);
}

static Value *absorb_args(Value *gathered, int32_t arity, Value *args, int32_t count) {
    int32_t fixed = arity - 1;

    for (int32_t i = 0; i < fixed; i++) gathered[i] = args[i];

    Value rest = alg_list();
    for (int32_t i = fixed; i < count; i++) rest = alg_list_keep(rest, args[i]);

    gathered[fixed] = rest;

    return gathered;
}

static bool signature_matches(MethodEntry *entry, Value *args, int32_t count, bool widening) {
    return types_match(entry->types, args, count, widening);
}

static MethodEntry *find_method(ObjClass *klass, const char *name, int32_t arity, Value *args, bool strict) {
    MethodEntry *named    = NULL;
    MethodEntry *by_arity = NULL;

    uint32_t want = hash_folded(name);

    for (int pass = 0; pass < 3; pass++) {
        for (ObjClass *at = klass; at != NULL; at = at->super) {
            for (int32_t i = 0; i < at->method_count; i++) {
                if (at->methods[i].hash != want) continue;
                if (alg_stricmp(at->methods[i].name, name) != 0) continue;

                if (pass == 2) {
                    if (types_absorb(at->methods[i].types, at->methods[i].arity, args, arity))
                        return &at->methods[i];

                    continue;
                }

                if (at->methods[i].arity == arity) {
                    if (signature_matches(&at->methods[i], args, arity, pass == 1)) {
                        return &at->methods[i];
                    }
                    if (by_arity == NULL) by_arity = &at->methods[i];
                }
                if (named == NULL) named = &at->methods[i];
            }
        }
    }

    if (by_arity != NULL) {
        /* The count is RIGHT here -- by_arity matched on it -- so the fault is
           a type and the member is what to name. */
        if (strict) no_match(klass->name, name, candidate_count(klass, name), -1, arity);

        return by_arity;
    }

    return named;
}

_Noreturn static void arity_error(int32_t expected, int32_t got) {
    char message[64];
    snprintf(message, sizeof message, "Expected %d arguments but got %d.", (int)expected, (int)got);

    alg_error(message);
}

/* How many methods of a name the class and its parents declare.
   Asked only once selection has FAILED, to decide what to report: one
   candidate makes the count the whole fault, several make it ambiguous.  The
   chain is walked because an inherited overload is a candidate the call could
   have reached [EXP-014]. */
static int32_t candidate_count(ObjClass *klass, const char *name) {
    int32_t   found = 0;
    uint32_t  want  = hash_folded(name);

    for (ObjClass *at = klass; at != NULL; at = at->super)
        for (int32_t i = 0; i < at->method_count; i++)
            if (at->methods[i].hash == want
             && alg_stricmp(at->methods[i].name, name) == 0) found++;

    return found;
}

/* The report for a call that selected nothing -- the C runtime's copy of the
   interpreter's NoMatch, and held to it by the corpus.

   Names the member and, where there is one, its class, which a selection
   failure never did: `No matching signature for function.` named nothing at
   all.  COUNTS WHERE THE NAME IS UNAMBIGUOUS -- one candidate of fixed arity
   called with the wrong number has the count as its whole fault.  `candidates`
   of 1 with `expected` >= 0 is what says so; anything else names the member,
   and `name` of NULL keeps the old sentence for a site that knows neither. */
_Noreturn static void no_match(const char *owner, const char *name,
                               int32_t candidates, int32_t expected,
                               int32_t given) {
    char message[256];

    if (candidates == 1 && expected >= 0 && expected != given)
        arity_error(expected, given);

    if (name == NULL || *name == '\0')
        alg_error("No matching signature for function.");

    /* ⚠️ A CONSTRUCTOR NAMES THE CLASS ALONE, because `Init` is not a name a
       call site writes: a construction is `C (...)`, so `C.Init` would name
       something the program never said.  This answered `Holder.Init` where
       both other processors answered `Holder`. */
    if (alg_stricmp(name, "Init") == 0 && owner != NULL && *owner != '\0') {
        snprintf(message, sizeof message, "No matching signature for %s.", owner);
        alg_error(message);
    }

    if (owner != NULL && *owner != '\0')
        snprintf(message, sizeof message,
                 "No matching signature for %s.%s.", owner, name);
    else
        snprintf(message, sizeof message, "No matching signature for %s.", name);

    alg_error(message);
}

void alg_arity(int32_t got, int32_t expected) {
    if (got != expected) arity_error(expected, got);
}

void alg_declared(bool defined, const char *name) {
    if (defined) return;

    char message[256];
    snprintf(message, sizeof message, "Undefined variable '%s'.", name);

    alg_error(message);
}

static void initialize_fields(ObjClass *klass, Value self) {
    if (klass->super != NULL) initialize_fields(klass->super, self);

    if (klass->initializer != NULL) klass->initializer(self, NULL, 0);
}

Value alg_new(Value value, Value *args, int32_t count) {
    ObjClass *klass = as_class(value, "Can only construct a class.");

    if (klass->is_type) {
        char message[128];

        snprintf(message, sizeof message,
                 "%s is a type rather than a class, and cannot be constructed.",
                 klass->name);
        alg_error(message);
    }

    if (profiling()) profile_made(klass->name);

    ObjInstance *instance = obj_alloc(sizeof(ObjInstance), OBJ_INSTANCE);
    instance->klass    = klass;
    int32_t slots = total_fields(klass);

    if (slots > UINT16_MAX) alg_error("A class may have at most 65535 fields.");

    instance->obj.fields = (uint16_t)slots;
    instance->slots      = slots == 0 ? NULL : block_take((size_t)slots * sizeof(Value));

    for (int32_t i = 0; i < slots; i++) instance->slots[i] = alg_nil();

    Value self = object((Obj *)instance);

    initialize_fields(klass, self);

    /* STRICT, as an invoke and a super call are: a constructor's declared
       parameter types are checked like any other subprogram's, since
       [EXP-013] puts even a lone candidate through selection.

       This passed false, and that one argument was the whole of why a
       constructor went unchecked -- in every processor, since the interpreter
       fell through to a type-blind lookup and the machine was made lenient to
       match. compiler/Expr.a24 carried a field declared `Expr` that held a
       literal's VALUE, and nothing could catch it. */
    MethodEntry *init = find_method(klass, "Init", count, args, true);
    if (init != NULL) {
        /* GATHERING, as a method call and a plain call do: a constructor is a
           member, and a final `list of T` parameter absorbs on the same terms
           [FUN-005].  Without it a variadic constructor was the one subprogram
           in the language that did not gather -- `C ('a', 1, 2, 3)` where Init
           declares `Rest : list of Integer` reported
           `Expected 2 arguments but got 4.` while the identical signature on a
           method and on a top-level function gathered. */
        if (should_absorb(init->types, init->arity, args, count)) {

            Value gathered[ARGS_ROOM(init->arity)];

            init->fn(self, absorb_args(gathered, init->arity, args, count), init->arity);
        }
        /* A VARIADIC constructor at the WRONG count that did not absorb
           reports a SELECTION failure and not a count, because its element
           type replaced the arity check and is stricter than it: the stray
           argument is of the wrong TYPE rather than one too many
           [FUN-005, 0158].

           The count guard is what keeps `C ('a', [1, 2, 3])` running -- a
           list passed WHOLE fits exactly, so should_absorb declines by
           design rather than by failure, and raising on that alone refused a
           perfectly good call. */
        else if (variadic_element(init->types, init->arity) != NULL
                     && count != init->arity) {

            /* A VARIADIC candidate makes the count ambiguous, so this names
               the class rather than reporting counts [FUN-005, 0158]. */
            no_match(NULL, klass->name, 0, -1, count);
        }
        else {

            /* THE COUNT, where the name is UNAMBIGUOUS.  Several constructors
               make it ambiguous and name the class instead [EXP-014] -- this
               was a bare alg_arity, which reported
               `Expected 1 arguments but got 3.` for a class with two
               constructors of arity 1, naming one candidate's arity as though
               it were the only one.  The machine answered the class, and both
               spellings of the construction answer alike now. */
            if (count != init->arity)
                no_match(NULL, klass->name, candidate_count(klass, "Init"),
                         init->arity, count);

            init->fn(self, args, count);
        }
    }
    else if (count != 0) {

        arity_error(0, count);
    }
    return self;
}

Value alg_singleton(Value value) {
    ObjClass *klass = as_class(value, "Expected an object.");

    if (!klass->built) {

        Value made = alg_new(value, NULL, 0);

        alg_losing(klass->instance);
        klass->built    = true;
        klass->instance = made;
    }
    return klass->instance;
}

Value alg_enum_type(const char *name) {
    ObjEnumType *type = obj_alloc(sizeof(ObjEnumType), OBJ_ENUM_TYPE);

    type->name     = name;
    type->members  = NULL;
    type->count    = 0;
    type->capacity = 0;

    return object((Obj *)type);
}

Value alg_enum_member(Value value, const char *name) {
    if (!is_obj(value, OBJ_ENUM_TYPE)) alg_error("Expected an enum type.");

    ObjEnumType *type = (ObjEnumType *)value.obj;

    ObjEnum *member = obj_alloc(sizeof(ObjEnum), OBJ_ENUM);
    member->type     = type->name;
    member->name     = name;
    member->ordinal  = type->count;

    if (type->count == type->capacity) {
        int32_t capacity = type->capacity < 8 ? 8 : type->capacity * 2;
        Value  *members  = arena_alloc((size_t)capacity * sizeof(Value));

        if (type->count > 0) memcpy(members, type->members, (size_t)type->count * sizeof(Value));

        type->members  = members;
        type->capacity = capacity;
    }

    Value bound = object((Obj *)member);
    type->members[type->count++] = bound;

    return bound;
}

typedef struct ObjFile {
    Obj obj;

    const char *name;
    FILE       *handle;
    bool        reading;

    struct ObjFile *next;

    char       *lookahead;
    bool        looked;

    char       *line;
    size_t      line_room;
} ObjFile;

static ObjFile *all_files = NULL;

static void file_forget_line(ObjFile *file) {
    free(file->line);

    file->line      = NULL;
    file->line_room = 0;
    file->lookahead = NULL;
    file->looked    = false;
}

Value alg_text_file(void) {
    ObjFile *file = obj_alloc(sizeof(ObjFile), OBJ_FILE);

    file->name      = "";
    file->handle    = NULL;
    file->reading   = false;
    file->lookahead = NULL;
    file->looked    = false;
    file->line      = NULL;
    file->line_room = 0;

    heap_enter();
    file->next  = all_files;
    all_files   = file;
    heap_leave();

    return object((Obj *)file);
}

static void close_open_files(void) {
    for (ObjFile *file = all_files; file != NULL; file = file->next) {
        if (file->handle != NULL) {
            fclose(file->handle);
            file->handle = NULL;
        }
        file_forget_line(file);
    }
    all_files = NULL;
}

_Noreturn static void file_error(const char *what, const char *detail, const char *name) {
    char message[512];
    snprintf(message, sizeof message, "%s failed: %s'%s'.", what, detail, name);
    alg_error(message);
}

static void file_closed(ObjFile *file, const char *what) {
    if (file->handle != NULL) {
        char message[128];
        snprintf(message, sizeof message, "%s failed: the file is already open.", what);
        alg_error(message);
    }
}

static void file_named(ObjFile *file, const char *what) {
    if (file->name[0] == '\0') {
        char message[128];
        snprintf(message, sizeof message, "%s failed: no file has been assigned.", what);
        alg_error(message);
    }
}

static void file_reading(ObjFile *file, const char *what) {
    if (file->handle == NULL || !file->reading) {
        char message[128];
        snprintf(message, sizeof message, "%s failed: the file is not open for reading.", what);
        alg_error(message);
    }
}

static void file_writing(ObjFile *file, const char *what) {
    if (file->handle == NULL || file->reading) {
        char message[128];
        snprintf(message, sizeof message, "%s failed: the file is not open for writing.", what);
        alg_error(message);
    }
}

static void file_open(ObjFile *file, const char *what, const char *mode, bool reading) {
    file_closed(file, what);
    file_named(file, what);

    file->handle = host_fopen(file->name, mode);
    if (file->handle == NULL) file_error(what, "cannot open ", file->name);

    file->reading   = reading;
    file->lookahead = NULL;
    file->looked    = false;
}

/* ⚠️ READ INTO A BUFFER THAT IS REUSED, and copy out at the length the line
   actually had.  This took 128 bytes of never-freed arena per line however
   short the line was -- and a growing line took 128 and then 256 and then 512
   and kept all three, because the arena has no way to take one back.  A game
   reading a few files a frame leaked about 12 KB a frame through here.

   ⚠️ THE BUFFER BELONGS TO THE FILE, not to this function and not to the
   caller.  A shared one could not be returned, because `lookahead` holds the
   line until a later statement consumes it -- so a copy per line was the
   price of sharing, and a program reading a large file paid it per line and
   never got it back.  Per file, the copy goes away entirely: nothing points
   at the buffer while `looked` is false, and `realloc` grows it to the
   longest line the file has. */
static char *file_read_line(ObjFile *file) {
    size_t length = 0;

    bool any = false;
    int  c;

    if (file->line == NULL) {
        file->line_room = 128;
        file->line      = malloc(file->line_room);

        if (file->line == NULL) alg_error("Out of memory reading a line.");
    }

    /* The whole loop, not each `fgetc`: a declaration per character would cost
       two mutex operations a byte.  An out-of-memory raise from inside is what
       the frame's recorded depth is for. */
    blocking_enter();

    while ((c = fgetc(file->handle)) != EOF) {
        any = true;

        if (c == '\n') break;

        if (length + 1 >= file->line_room) {

            size_t bigger = file->line_room * 2;
            char  *moved  = realloc(file->line, bigger);

            if (moved == NULL) alg_error("Out of memory reading a line.");

            file->line      = moved;
            file->line_room = bigger;
        }
        file->line[length++] = (char)c;
    }

    blocking_leave();

    if (!any) return NULL;

    if (length > 0 && file->line[length - 1] == '\r') length--;

    file->line[length] = '\0';

    return file->line;
}

static char *file_peek(ObjFile *file) {
    if (!file->looked) {
        file->lookahead = file_read_line(file);
        file->looked    = true;
    }
    return file->lookahead;
}

static Value file_eof(ObjFile *file) {

    if (file->handle != NULL && !file->reading) return alg_bool(true);

    file_reading(file, "Eof");
    return alg_bool(file_peek(file) == NULL);
}

/* ⚠️ COPIED OUT OF THE TEXT HEAP, because an ObjFile keeps this for as long
   as it is open and the Value it came from may be swept long before.  The
   arena is the right home for it: a handful per program, and a file's name
   must outlive every collection while the file does. */
static const char *file_name_argument(Value value) {
    if (value.type != VAL_STRING && value.type != VAL_CHAR) {
        alg_error("A file name must be a String.");
    }

    char *kept = arena_alloc((size_t)value.length + 1);

    memcpy(kept, value.string, (size_t)value.length);
    kept[value.length] = '\0';

    return kept;
}

static bool file_method(Value receiver, const char *name, Value *args, int32_t count, Value *result) {
    if (!is_obj(receiver, OBJ_FILE)) return false;

    ObjFile *file = (ObjFile *)receiver.obj;
    (void)count;

    if (alg_stricmp(name, "Assign") == 0) {
        file_closed(file, "Assign");
        file->name = file_name_argument(args[0]);
        *result = alg_nil();
        return true;
    }
    if (alg_stricmp(name, "Reset") == 0) {
        file_open(file, "Reset", "r", true);
        *result = alg_nil();
        return true;
    }
    if (alg_stricmp(name, "Rewrite") == 0) {
        file_open(file, "Rewrite", "w", false);
        *result = alg_nil();
        return true;
    }
    if (alg_stricmp(name, "Append") == 0) {
        file_open(file, "Append", "a", false);
        *result = alg_nil();
        return true;
    }
    if (alg_stricmp(name, "Close") == 0) {

        blocking_enter();

        int closed = file->handle != NULL ? fclose(file->handle) : 0;

        blocking_leave();

        if (file->handle != NULL && closed != 0) {
            file->handle = NULL;
            file_error("Close", "", file->name);
        }
        file->handle = NULL;
        file_forget_line(file);

        *result = alg_nil();
        return true;
    }
    if (alg_stricmp(name, "ReadLn") == 0) {
        file_reading(file, "ReadLn");

        char *line = file_peek(file);
        if (line == NULL) alg_error("ReadLn failed: at end of file.");

        file->lookahead = NULL;
        file->looked    = false;

        *result = alg_string(line);
        return true;
    }
    if (alg_stricmp(name, "Write") == 0) {
        file_writing(file, "Write");
        blocking_enter();
        fputs(as_text(alg_str(args[0])), file->handle);
        blocking_leave();

        *result = alg_nil();
        return true;
    }
    if (alg_stricmp(name, "WriteLn") == 0) {
        file_writing(file, "WriteLn");
        blocking_enter();
        fputs(as_text(alg_str(args[0])), file->handle);
        blocking_leave();
        fputc('\n', file->handle);

        *result = alg_nil();
        return true;
    }
    if (alg_stricmp(name, "Flush") == 0) {
        file_writing(file, "Flush");
        blocking_enter();

        int flushed = fflush(file->handle);

        blocking_leave();

        if (flushed != 0) file_error("Flush", "", file->name);

        *result = alg_nil();
        return true;
    }
    if (alg_stricmp(name, "Erase") == 0) {
        file_closed(file, "Erase");
        file_named(file, "Erase");

        if (host_remove(file->name) != 0) file_error("Erase", "cannot delete ", file->name);

        *result = alg_nil();
        return true;
    }
    if (alg_stricmp(name, "Rename") == 0) {
        file_closed(file, "Rename");
        file_named(file, "Rename");

        const char *to = file_name_argument(args[0]);
        if (host_rename(file->name, to) != 0) {
            char message[512];
            snprintf(message, sizeof message,
                     "Rename failed: cannot rename '%s' to '%s'.", file->name, to);
            alg_error(message);
        }

        file->name = to;

        *result = alg_nil();
        return true;
    }

    undefined("property", name);
    return false;
}

Value alg_is(Value v, const char *name) {

    const Subrange *range = subrange_of(name);
    if (range != NULL) return alg_bool(in_subrange(v, range));

    if (v.type == VAL_NIL) return alg_bool(false);

    if (alg_stricmp(type_name(v), name) == 0) return alg_bool(true);

    return alg_bool(is_a(v, name));
}

/* Whether an instance's class chain reaches exactly this class.
 *
 * A handle that is still nil answers false, which cannot be reached by a true
 * test: the value has to be an instance of the class for the answer to be
 * true, and making one builds the class first. */
static bool chain_reaches(Value v, Value klass) {
    if (!is_obj(v, OBJ_INSTANCE)) return false;
    if (!is_obj(klass, OBJ_CLASS)) return false;

    ObjClass *wanted = (ObjClass *)klass.obj;

    for (ObjClass *at = ((ObjInstance *)v.obj)->klass; at != NULL; at = at->super)
        if (at == wanted) return true;

    return false;
}

Value alg_is_class(Value v, Value klass) {
    return alg_bool(chain_reaches(v, klass));
}

Value alg_cast_class(Value v, Value klass, const char *name) {
    if (v.type == VAL_NIL) return v;

    if (chain_reaches(v, klass)) return v;

    return alg_cast_failed(v, name);
}

/* The message alg_cast gives, reached from alg_cast_kind's inline fast path as
   well as from alg_cast itself, so the two cannot word it differently. */
Value alg_cast_failed(Value v, const char *name) {
    char message[256];
    snprintf(message, sizeof message, "Cannot cast %s to %s.", type_name(v), name);

    alg_error(message);
    return alg_nil();
}

Value alg_cast(Value v, const char *name) {
    if (v.type == VAL_NIL) return v;

    const Subrange *range = subrange_of(name);
    if (range != NULL) {
        if (in_subrange(v, range)) return v;

        char message[128];
        snprintf(message, sizeof message, "Cannot cast %s to %s.", type_name(v), name);

        alg_error(message);
    }

    if (alg_stricmp(type_name(v), name) == 0) return v;
    if (is_a(v, name)) return v;

    return alg_cast_failed(v, name);
}

/* The four directory built-ins [RT-026]. Each reports through file_error, so a
   directory that cannot be made reads like a file that cannot be opened.
   None of them takes a mode or a recursive flag: MkDir makes ONE directory and
   RmDir removes an empty one, which is what the names say and what keeps RmDir
   from being able to take a tree with it. */
Value alg_mkdir(Value name) {
    const char *path = file_name_argument(name);

    /* 0777 masked by the process umask, as the shell's mkdir does -- so the
       directory lands with whatever permissions the user's environment says,
       rather than with something this runtime picked. */
    if (host_mkdir(path) != 0) file_error("MkDir", "cannot create ", path);

    return alg_nil();
}

Value alg_rmdir(Value name) {
    const char *path = file_name_argument(name);

    if (host_rmdir(path) != 0) file_error("RmDir", "cannot remove ", path);

    return alg_nil();
}

Value alg_chdir(Value name) {
    const char *path = file_name_argument(name);

    if (host_chdir(path) != 0) file_error("ChDir", "cannot change to ", path);

    return alg_nil();
}

/* Takes nothing. Turbo Pascal's GetDir selects a drive, and this runs where
   there are none -- an argument that could never change the answer would only
   read as though it might. */
Value alg_getdir(void) {
    char here[4096];

    if (host_getcwd(here, sizeof here) == NULL)
        alg_error("GetDir failed: cannot read the working directory.");

#if defined(_WIN32)
    /* ⚠️ '/' IS THE LANGUAGE'S SEPARATOR, so GetDir answers in it on Windows
       too.  getcwd says 'C:\work\here', and every program joining a name on
       -- `GetDir () + '/' + Name`, which 0183 does and which the library's
       FullPath is built on -- then held two separators in one path and
       compared unequal to a path it had built itself.  Every Windows API
       this runtime calls accepts '/', so nothing is lost: 'C:/work/here'
       still opens, changes to and lists exactly as before. */
    for (char *at = here; *at != '\0'; at++)
        if (*at == '\\') *at = '/';
#endif

    return alg_string_n(here, (int32_t)strlen(here));
}

/* The fifth, and the only one that READS a directory rather than acting on
   one.  Answers a List of the names in it, each name alone and not a path.

   '.' and '..' are left out, which is the one place this is not readdir.
   They are the directory and its parent rather than anything in it, every
   caller would filter them, and the caller that forgot would recurse forever
   -- so leaving them in would be a hazard dressed as fidelity.  It is also
   what the library's own Directory already does, which is what lets this
   replace three foreign calls without changing an answer.

   The order is the FILESYSTEM'S, which is neither sorted nor stable between
   runs.  Sorting would be a decision the name does not imply, and a caller
   wanting one sorts the List it was given. */
Value alg_entries(Value name) {
    const char *path = file_name_argument(name);
    Value       into = alg_list();

#if defined(_WIN32)
    /* FindFirstFile wants a PATTERN rather than a directory, and the
       separator must not be doubled: 'C:\' ends in one already. */
    char   pattern[4096];
    size_t length = strlen(path);
    bool   ends   = length > 0 && (path[length - 1] == '\\' || path[length - 1] == '/');

    snprintf(pattern, sizeof pattern, "%s%s*", path, ends ? "" : "\\");

    /* Wide in and wide out: a name comes back as UTF-16 and goes to the
       program as UTF-8, rather than through a code page it cannot read. */
    wchar_t *wide_pattern = host_wide(pattern);

    WIN32_FIND_DATAW found;
    HANDLE           search = wide_pattern != NULL ? FindFirstFileW(wide_pattern, &found)
                                                   : INVALID_HANDLE_VALUE;
    free(wide_pattern);

    if (search == INVALID_HANDLE_VALUE) file_error("Entries", "cannot open ", path);

    do {
        if (wcscmp(found.cFileName, L".") == 0 || wcscmp(found.cFileName, L"..") == 0)
            continue;

        char *entry = host_utf8(found.cFileName);
        if (entry == NULL) continue;

        alg_list_keep(into, alg_string_n(entry, (int32_t)strlen(entry)));
        free(entry);
    } while (FindNextFileW(search, &found));

    FindClose(search);
#else
    DIR *reading = opendir(path);

    if (reading == NULL) file_error("Entries", "cannot open ", path);

    for (struct dirent *entry = readdir(reading); entry != NULL;
         entry = readdir(reading)) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        alg_list_keep(into, alg_string_n(entry->d_name,
                                        (int32_t)strlen(entry->d_name)));
    }

    closedir(reading);
#endif

    return into;
}

Value alg_file_exists(Value name) {
    const char *path = file_name_argument(name);

    FILE *probe = host_fopen(path, "r");
    if (probe == NULL) return alg_bool(false);

    blocking_enter();
    fclose(probe);
    blocking_leave();
    return alg_bool(true);
}

static int    argument_count  = 0;
static char **argument_values = NULL;
static char  *program_path    = NULL;

/* The command line as a profile's header gives it: the machine's own name says
   nothing about which program it ran, so the arguments go with it. */
static const char *program_named(void) {
    static char line[1024];
    size_t      used = 0;

    line[0] = '\0';

    for (int i = 0; i < argument_count && used + 2 < sizeof line; i++) {
        int wrote = snprintf(line + used, sizeof line - used, "%s%s",
                             i > 0 ? " " : "", argument_values[i]);

        if (wrote < 0) break;

        used += (size_t)wrote < sizeof line - used ? (size_t)wrote : sizeof line - used - 1;
    }

    return line;
}

static char *resolve_program(char *argv0) {
    char buffer[4096];

#if defined(__APPLE__)
    uint32_t size = (uint32_t)sizeof buffer;
    if (_NSGetExecutablePath(buffer, &size) == 0) {
        char *real = realpath(buffer, NULL);
        if (real != NULL) return real;
    }
#elif defined(__linux__)
    ssize_t used = readlink("/proc/self/exe", buffer, sizeof buffer - 1);
    if (used > 0) {
        buffer[used] = '\0';
        char *real = realpath(buffer, NULL);
        if (real != NULL) return real;
    }
#elif defined(_WIN32)
    /* Wide, so an install under a non-ASCII folder still finds the `lib`
       beside it [MOD-002]; the A forms would answer that folder's name in
       the ANSI code page. */
    (void)buffer;
    wchar_t module[4096];
    DWORD   used = GetModuleFileNameW(NULL, module, 4096);
    if (used > 0 && used < 4096) {
        wchar_t *full = _wfullpath(NULL, module, 0);
        char    *utf8 = full != NULL ? host_utf8(full) : NULL;
        free(full);
        if (utf8 != NULL) return utf8;
    }
#endif

#if defined(_WIN32)
    if (argv0 != NULL && (strchr(argv0, '/') != NULL || strchr(argv0, '\\') != NULL)) {
        wchar_t *wide = host_wide(argv0);
        wchar_t *full = wide != NULL ? _wfullpath(NULL, wide, 0) : NULL;
        char    *utf8 = full != NULL ? host_utf8(full) : NULL;
        free(wide);
        free(full);
        if (utf8 != NULL) return utf8;
    }
#else
    if (argv0 != NULL && strchr(argv0, '/') != NULL) {
        char *real = realpath(argv0, NULL);
        if (real != NULL) return real;
    }
#endif

    return argv0;
}

#if defined(_WIN32)
/* The command line as UTF-8 arguments, or `argv` unchanged if that cannot be
 * had.
 *
 * ⚠️ main's argv is already DECODED BY THE ANSI CODE PAGE on Windows, so
 * `algc café.a24` asked for a file that did not exist and ParamStr answered
 * text the program never received. The wide command line is the truth, and
 * CommandLineToArgvW splits it as every Windows program's runtime does.
 *
 * ⚠️ Reached through LoadLibrary rather than linked, because it lives in
 * shell32 -- and naming shell32 would add a library to every link line this
 * project documents, `cc -std=c11 -O2 -o prog *.c` included, and break each
 * one that exists. shell32.dll is on every Windows there is. Where it is not
 * found, or splits into a different count than the C runtime did, the narrow
 * argv stands: no worse than before, and never a wrong count. */
static char **wide_arguments(int argc, char **argv) {
    typedef LPWSTR *(WINAPI *Splitter)(LPCWSTR, int *);

    HMODULE  shell = LoadLibraryW(L"shell32.dll");
    Splitter split = shell != NULL ? (Splitter)(void (*)(void))GetProcAddress(shell, "CommandLineToArgvW")
                                   : NULL;
    if (split == NULL) return argv;

    int      count = 0;
    LPWSTR  *wide  = split(GetCommandLineW(), &count);
    if (wide == NULL) return argv;

    char **utf8 = count == argc ? calloc((size_t)argc + 1, sizeof *utf8) : NULL;

    for (int i = 0; utf8 != NULL && i < argc; i++) {
        utf8[i] = host_utf8(wide[i]);
        if (utf8[i] == NULL) {
            for (int j = 0; j < i; j++) free(utf8[j]);
            free(utf8);
            utf8 = NULL;
        }
    }

    LocalFree(wide);

    return utf8 != NULL ? utf8 : argv;
}
#endif

#ifdef ALG_FFI
/* ⚠️ THE RUNTIME HOLDS A REFERENCE TO libm SO THAT A BARE-NAMED external CAN
   REACH IT, and without one `external 'atan'` answered
   `No foreign symbol 'atan'.` on Linux alone.  A name with no `in` clause is
   resolved from the running program [FUN-017], which on macOS means libSystem
   and has always had math in it; on Linux libm is a library of its own, and
   nothing in this runtime called it -- so --as-needed, the default on Ubuntu,
   dropped an unreferenced -lm and left the symbol in no loaded object at all.
   `ldd` showed libc alone.  The library's whole suite failed at its first unit
   for this, and `math` is 78 tests of it.

   An undefined reference is what makes a dependency NEEDED, so this is C
   rather than a flag: -Wl,--no-as-needed says the same thing and is GNU-only,
   which would mean probing for a spelling the language can state portably.

   ⚠️ IT HAS TO BE A REFERENCE THE COMPILER MAY NOT DROP.  A file-scope
   `double (*const anchor)(double) = atan;` is not one: LTO sees the whole
   program, finds nothing that reads it, internalizes it and discards it, and
   `ldd` read libc alone a second time.  The volatile local's initialization is
   an access, which the compiler must keep however little it accomplishes.

   Guarded by ALG_FFI because a build without it opens no library and resolves
   no symbol, so the documented plain `cc` over an emitted directory is
   unchanged and still needs a C compiler and nothing else.  A build passing
   -DALG_FFI already passes -lffi and now passes -lm beside it.

   (That sentence named the emitted glob until the glob's own slash-star was
   read as a nested comment opener: a block comment holding a shell pattern is
   -Wcomment's business, and algol.c must build clean under -Wall -Wextra.) */
static void libm_anchor(void) {
    double (*volatile reached)(double) = atan;

    (void)reached;
}
#endif

/* Installing the stack-overflow handler, defined with the coroutine stacks it
   has to recognise the guard page of. */
static void fault_install(void);

static void tick_policy(void);

void alg_set_arguments(int argc, char **argv) {
#ifdef ALG_FFI
    libm_anchor();
#endif

    /* ⚠️ FIRST, AND BEFORE ANY GUEST CODE RUNS, because it records where this
       frame sits as the main execution's stack base -- every generated `main`
       calls this before anything else, which is what makes that address the
       right one to measure from. */
    fault_install();
    tick_policy();
    profile_policy();

    /* ⚠️ AND THE MAIN EXECUTION IS A CARRIER LIKE ANY OTHER, which it was not
       until a carrier collected while main held something.  The roster is the
       set of executions the collector must walk, and main was in none of it:
       `mark_roots` marks the RUNNING execution's roots plus every REGISTERED
       carrier's, so a collection on a carrier's thread reached neither of
       main's.  A local of main's came back holding another value's bytes --
       a wrong answer, not a crash, and `ALG_POISON=1` does not name it.

       A top-level `var` hid this completely: it is a global, and globals live
       in `alg_roots`, which is process-wide and marked whichever thread
       collects.  Only a FRAME's locals are in an execution's own record, so
       the test that finds this has to put main's values in a subprogram.

       The same omission is why a carrier's collection did not stop the world:
       `carriers_running()` counted one where there were two, so a stop waited
       for nobody and an undeclared blocking call could not hang.  One missing
       registration, two symptoms, and the second is what made the first hard
       to see -- the harness built to catch it could not go red.

       ⚠️ AND IT IS GUARDED, because `alg_carrier_enter` ANSWERS -2 in a build
       without carriers and once RAISED there.  While it raised, calling it
       unguarded here made every plainly-built program die at `main` --
       `Uncaught: Carriers are not available in this build.` before a statement
       ran -- which took eleven collector cases, eleven defect cases and the
       fixed point with it.  It no longer raises, because the natural caller is
       a thread a shim just created and a raise there longjmps onto MAIN's
       jmp_buf; the guard stays because registering the main execution is not
       the same as asking for a carrier, and -2 is not a slot. */
#ifdef ALG_CARRIERS
    alg_carrier_enter();
#endif

#if defined(_WIN32)
    argv = wide_arguments(argc, argv);
#endif

    argument_count  = argc;
    argument_values = argv;

    if (argc > 0) program_path = resolve_program(argv[0]);

#if defined(_WIN32)
    /* ⚠️ A program's OUTPUT is the bytes it wrote, and Windows' text mode
       makes it something else: every '\n' leaves as "\r\n".  WriteLn and
       ErrorLn end a line with #10 and "never the host's line separator"
       [RT-015, RT-030], so the stream adding a '\r' was the C library
       overriding a rule, and the same program printed different bytes on
       Windows than everywhere else.  Seen as
       defects.sh's CE-2 'reproducing' on output that was right but for a
       '\r' per line.  Both streams, because a raise goes to stderr and a
       harness compares it too.  stdin is LEFT in text mode: there the
       translation turns a Windows "\r\n" into the '\n' ReadLn splits on. */
    _setmode(_fileno(stdout), _O_BINARY);
    _setmode(_fileno(stderr), _O_BINARY);
#endif

    atexit(alg_shutdown);
}

Value alg_param_count(void) {

    return alg_int(argument_count > 0 ? argument_count - 1 : 0);
}

Value alg_param_str(Value index) {
    int32_t at = as_integer(index, "ParamStr expects an Integer.");

    if (at < 0 || at >= argument_count) return alg_string("");

    if (at == 0 && program_path != NULL) return alg_string(program_path);

    return alg_string(argument_values[at]);
}

_Noreturn static void undefined(const char *what, const char *name) {
    char message[256];
    snprintf(message, sizeof message, "Undefined %s '%s'.", what, name);
    alg_error(message);
}

static Value builtin_member(Value receiver, const char *name) {
    const Member *found = member_of(receiver, name);
    if (found == NULL) undefined("property", name);

    return builtin_bound(receiver, name, found->arity);
}

Value alg_property(Value receiver, const char *name) {
    if (is_obj(receiver, OBJ_FILE)) {
        if (alg_stricmp(name, "Eof") == 0) return file_eof((ObjFile *)receiver.obj);

        return builtin_member(receiver, name);
    }

    /* ⚠️ `Current` AND `Done` ARE PROPERTIES AND SO COME THROUGH HERE, not
       through `alg_invoke`, which is a separate chain -- a member read without
       parentheses and a member CALL are two dispatches, and a kind added to
       one is not added to the other.  Putting the members in only `alg_invoke`
       made `Resume` and `Close` work while reading `C.Done` answered
       `Only instances have properties.` */
    if (is_obj(receiver, OBJ_COROUTINE)) {
        if (alg_stricmp(name, "Current") == 0) return alg_coroutine_current(receiver);
        if (alg_stricmp(name, "Done")    == 0) return alg_bool(alg_coroutine_done(receiver));

        undefined("property", name);
    }

    if (is_obj(receiver, OBJ_BUFFER)) {
        if (alg_stricmp(name, "Text") == 0) return buffer_text(as_buffer(receiver, "Text"));

        if (alg_stricmp(name, "Address") == 0) {
            ObjBuffer *buffer = as_buffer(receiver, "Address");

            return alg_pointer(buffer->bytes);
        }

        if (alg_stricmp(name, "Length") == 0)  return alg_length(receiver);
        if (alg_stricmp(name, "IsEmpty") == 0) return alg_is_empty(receiver);

        return builtin_member(receiver, name);
    }

    if (is_obj(receiver, OBJ_INSTANCE)) {
        ObjInstance *instance = (ObjInstance *)receiver.obj;

        if (alg_stricmp(name, "ClassName") == 0) return alg_string(instance->klass->name);

        int32_t slot = field_slot(instance->klass, name);
        if (slot >= 0) return instance->slots[slot];

        for (ObjClass *at = instance->klass; at != NULL; at = at->super)
            for (int32_t i = 0; i < at->method_count; i++)
                if (at->methods[i].is_property
                 && alg_stricmp(at->methods[i].name, name) == 0)
                    return at->methods[i].fn(receiver, NULL, 0);

        MethodEntry *method = find_method(instance->klass, name, -1, NULL, false);
        if (method == NULL) undefined("property", name);

        return alg_bound(receiver, method);
    }

    /* ── A CLASS, ASKED ABOUT ITSELF ──────────────────────────────────────
       A class is already a value -- it can be held, compared by identity and
       called -- and until now it answered nothing, so `T.Name` was
       `Only instances have properties.`  These three are the runtime's, not
       the program's: a class declares fields for its INSTANCES, so there is
       no member of a class a program could write that one of these shadows. */
    if (is_obj(receiver, OBJ_CLASS)) {
        ObjClass *klass = (ObjClass *)receiver.obj;

        if (alg_stricmp(name, "Name") == 0)   return alg_string(klass->name);
        if (alg_stricmp(name, "Fields") == 0)     return alg_fields(receiver);
        if (alg_stricmp(name, "Methods") == 0)    return alg_methods(receiver);
        if (alg_stricmp(name, "Properties") == 0) return alg_properties(receiver);

        if (alg_stricmp(name, "Parent") == 0)
            return klass->super == NULL ? alg_nil() : object((Obj *)klass->super);

        /* The one member of the surface that takes an argument, so it answers
           a bound member here and is decided in alg_invoke [RT-035] -- which
           is what makes `T.Accepts` held as a value and `T.Accepts (X)` the
           same one decision, since a bound built-in is called back through
           alg_invoke. */
        if (alg_stricmp(name, "Accepts") == 0)
            return builtin_bound(receiver, "Accepts", 1);

        undefined("property", name);
    }

    if (is_obj(receiver, OBJ_ENUM)) {
        if (alg_stricmp(name, "Ordinal") == 0) return alg_int(((ObjEnum *)receiver.obj)->ordinal);

        undefined("property", name);
    }

    if (is_obj(receiver, OBJ_ENUM_TYPE)) {
        ObjEnumType *type = (ObjEnumType *)receiver.obj;

        for (int32_t i = 0; i < type->count; i++) {

            if (alg_stricmp(((ObjEnum *)type->members[i].obj)->name, name) == 0)
                return type->members[i];
        }
        undefined("enum member", name);
    }

    /* A String answers 'Length' and nothing else [RT-017]. A Char answers
       nothing at all: a one-character literal is a Char and never a String, so
       it falls through to the message below rather than borrowing a String's
       one property. */
    if (receiver.type == VAL_STRING) {
        if (alg_stricmp(name, "Length") == 0) return alg_length(receiver);

        undefined("property", name);
    }

    /* Only a collection answers both [COL-003]. Asking any other value is a
       question about a property it does not have, not a complaint about
       'Length' in particular -- so it goes through the same two messages every
       other receiver uses. */
    if (is_sequence(receiver) || is_obj(receiver, OBJ_MAP)) {
        if (alg_stricmp(name, "Length") == 0)  return alg_length(receiver);
        if (alg_stricmp(name, "IsEmpty") == 0) return alg_is_empty(receiver);

        return builtin_member(receiver, name);
    }

    if (is_number(receiver)) return builtin_member(receiver, name);

    check_live(receiver, "a property read");
    alg_error("Only instances have properties.");
    return alg_nil();
}

Value alg_set_property(Value receiver, const char *name, Value value) {
    if (!is_obj(receiver, OBJ_INSTANCE)) alg_error("Only instances have fields.");

    ObjInstance *instance = (ObjInstance *)receiver.obj;

    int32_t slot = field_slot(instance->klass, name);

    if (slot < 0) undefined("property", name);

    alg_losing(instance->slots[slot]);
    instance->slots[slot] = value;
    return value;
}

/* The same four bytes as buffer_get_int, read unsigned.

   A packed colour or a flag word is written as unsigned and had to be read back
   by hand -- 'if X < 0 then X := X + 4294967296' -- which is a fixup a program
   should not have to know. */
static uint32_t buffer_get_word(ObjBuffer *buffer, size_t at) {
    return (uint32_t)(unsigned char)buffer->bytes[at]
         | (uint32_t)(unsigned char)buffer->bytes[at + 1] <<  8
         | (uint32_t)(unsigned char)buffer->bytes[at + 2] << 16
         | (uint32_t)(unsigned char)buffer->bytes[at + 3] << 24;
}

static uint32_t as_word(Value v) {
    if (v.type != VAL_INT || v.integer < 0 || v.integer > 4294967295LL)
        alg_error("A word must be in 0..4294967295.");

    return (uint32_t)v.integer;
}

/* Eight bytes of IEEE 754 binary64, least significant first.

   The byte order is WRITTEN rather than inherited: memcpy lifts the bits in the
   machine's own order and the loop lays them out little-endian whatever that
   order was, so a buffer written on one machine and read on another agrees.
   That is the whole point of putting a record in one, and it is why this does
   not memcpy the eight bytes straight out.

   memcpy rather than a union or a cast through double*, because that is the one
   spelling with no aliasing question in it; every compiler this runtime is
   built with turns it into the move it is. */
static void buffer_put_double(ObjBuffer *buffer, size_t at, double value) {
    uint64_t bits;
    memcpy(&bits, &value, sizeof bits);

    for (int i = 0; i < 8; i++)
        buffer->bytes[at + i] = (char)((bits >> (8 * i)) & 0xFFu);
}

static double buffer_get_double(ObjBuffer *buffer, size_t at) {
    uint64_t bits = 0;

    for (int i = 0; i < 8; i++)
        bits |= (uint64_t)(unsigned char)buffer->bytes[at + i] << (8 * i);

    double value;
    memcpy(&value, &bits, sizeof value);

    return value;
}

/* Four bytes of IEEE 754 binary32, least significant first -- written out byte
   by byte for the reason buffer_put_double is, so that a record written on one
   machine reads the same on another. */
static void buffer_put_single(ObjBuffer *buffer, size_t at, float value) {
    uint32_t bits;
    memcpy(&bits, &value, sizeof bits);

    for (int i = 0; i < 4; i++)
        buffer->bytes[at + i] = (char)((bits >> (8 * i)) & 0xFFu);
}

static float buffer_get_single(ObjBuffer *buffer, size_t at) {
    uint32_t bits = 0;

    for (int i = 0; i < 4; i++)
        bits |= (uint32_t)(unsigned char)buffer->bytes[at + i] << (8 * i);

    float value;
    memcpy(&value, &bits, sizeof value);

    return value;
}

/* A Double narrowed to binary32: rounded to nearest, ties to even, by the
   cast the hardware already does.

   ⚠️ OVERFLOW REFUSES WHERE UNDERFLOW DOES NOT, and the asymmetry is the rule
   rather than an omission.  A value too small for binary32 becomes zero, which
   is the precision loss the rounding does anyway; a FINITE value becoming
   Infinity is a change of KIND, and turning a mistake into a value is what
   this language declines to do elsewhere.  The sentence is as_integer's own,
   because refusing a number that will not fit a machine width is one rule and
   should read as one.

   Infinity and NaN pass through as themselves: they are exactly representable
   in binary32, so they are not out of range. */
static float as_single(Value v, const char *what) {
    if (!is_number(v)) alg_error(what);

    /* as_double widens an Integer, as every other assignment context does. */
    double value = as_double(v);

    if (isfinite(value) && (value > (double)FLT_MAX || value < -(double)FLT_MAX)) {
        char message[128];
        snprintf(message, sizeof message, "Double %s is too large to use here.",
                 as_text(alg_double(value)));
        alg_error(message);
    }
    return (float)value;
}

/* ⚠️ READ STRAIGHT INTO THE BUFFER, and keep no block of one's own.  The first
   version of this read into a `char block[65536]` and appended, which put a 64
   KB frame on `buffer_method` -- a function generated code calls for EVERY
   member of a Buffer, so the emitter's own recursion overflowed the stack and
   `algc` segfaulted compiling itself.  A large local in a runtime entry point
   is paid by every nested call, whether or not that call is the one that
   wanted it.

   The file's size is asked for so a regular file is one realloc and one read,
   and the loop is still what copies: `ftell` answers nothing useful for a pipe
   and a file may grow between the two calls. */
static void buffer_read_all(ObjBuffer *buffer, FILE *handle) {
    size_t room = 65536;

    buffer->length = 0;

    if (fseek(handle, 0, SEEK_END) == 0) {
        long size = ftell(handle);

        if (size > 0) room = (size_t)size;
        rewind(handle);
    }

    buffer_reserve(buffer, room);

    blocking_enter();

    for (;;) {
        if (buffer->length == buffer->capacity)
            buffer_reserve(buffer, buffer->capacity * 2);

        size_t got = fread(buffer->bytes + buffer->length, 1,
                           buffer->capacity - buffer->length, handle);

        if (got == 0) break;

        buffer->length += got;
    }

    blocking_leave();
}

static bool buffer_method(Value receiver, const char *name, Value *args, int32_t count, Value *result) {
    if (!is_obj(receiver, OBJ_BUFFER)) return false;
    (void)count;

    if (alg_stricmp(name, "Free") == 0) {
        ObjBuffer *buffer = (ObjBuffer *)receiver.obj;

        free(buffer->bytes);
        memory_took(-(int64_t)buffer->capacity);
        heap_grew(-(int64_t)buffer->capacity);
        buffer->bytes    = NULL;
        buffer->length   = 0;
        buffer->capacity = 0;
        buffer->freed    = true;

        *result = alg_nil();
        return true;
    }

    if (alg_stricmp(name, "Append") == 0) {
        ObjBuffer  *buffer = as_buffer(receiver, "Append");
        int32_t     length;
        const char *text   = as_text_len(args[0], &length);

        buffer_append(buffer, text, (size_t)length);

        *result = alg_nil();
        return true;
    }
    if (alg_stricmp(name, "PutInt") == 0) {
        ObjBuffer *buffer = as_buffer(receiver, "PutInt");
        size_t     at     = buffer_offset(buffer, args[0], 4);

        buffer_put_int(buffer, at, as_integer(args[1], "PutInt takes an Integer."));

        *result = alg_nil();
        return true;
    }
    if (alg_stricmp(name, "GetInt") == 0) {
        ObjBuffer *buffer = as_buffer(receiver, "GetInt");

        *result = alg_int(buffer_get_int(buffer, buffer_offset(buffer, args[0], 4)));
        return true;
    }
    if (alg_stricmp(name, "PutWord") == 0) {
        ObjBuffer *buffer = as_buffer(receiver, "PutWord");
        size_t     at     = buffer_offset(buffer, args[0], 4);

        /* Through the signed writer, because the bytes are the same bytes. */
        buffer_put_int(buffer, at, (int32_t)as_word(args[1]));

        *result = alg_nil();
        return true;
    }
    if (alg_stricmp(name, "GetWord") == 0) {
        ObjBuffer *buffer = as_buffer(receiver, "GetWord");

        /* Into an int64, which always holds it -- and an Integer is unbounded
           anyway, so nothing here has to be narrowed. */
        *result = alg_int((int64_t)buffer_get_word(buffer,
                                                   buffer_offset(buffer, args[0], 4)));
        return true;
    }
    if (alg_stricmp(name, "PutDouble") == 0) {
        ObjBuffer *buffer = as_buffer(receiver, "PutDouble");
        size_t     at     = buffer_offset(buffer, args[0], 8);

        if (!is_number(args[1])) alg_error("PutDouble takes a Double.");

        /* as_double widens an Integer, as every other context does. */
        buffer_put_double(buffer, at, as_double(args[1]));

        *result = alg_nil();
        return true;
    }
    if (alg_stricmp(name, "GetDouble") == 0) {
        ObjBuffer *buffer = as_buffer(receiver, "GetDouble");

        *result = alg_double(buffer_get_double(buffer,
                                               buffer_offset(buffer, args[0], 8)));
        return true;
    }
    if (alg_stricmp(name, "PutSingle") == 0) {
        ObjBuffer *buffer = as_buffer(receiver, "PutSingle");
        size_t     at     = buffer_offset(buffer, args[0], 4);

        buffer_put_single(buffer, at, as_single(args[1], "PutSingle takes a Double."));

        *result = alg_nil();
        return true;
    }
    /* Exact, and needing no rounding of its own: every binary32 is a Double. */
    if (alg_stricmp(name, "GetSingle") == 0) {
        ObjBuffer *buffer = as_buffer(receiver, "GetSingle");

        *result = alg_double((double)buffer_get_single(buffer,
                                                       buffer_offset(buffer, args[0], 4)));
        return true;
    }
    /* ⚠️ NO ZERO-BYTE GUARD HERE, unlike `Text`, and that is the point of it.
       A String carries its own length and holds a zero byte perfectly well --
       the specification says so where it explains that it was the Buffer in
       the middle that could not -- so a span of bytes is answered whatever is
       in it.  `Text` keeps its refusal because every recorded case compares
       the message. */
    if (alg_stricmp(name, "GetText") == 0) {
        ObjBuffer *buffer = as_buffer(receiver, "GetText");
        int32_t    width  = as_integer(args[1], "A GetText length must be an Integer.");

        if (width < 0) alg_error("A GetText length cannot be negative.");

        size_t at = buffer_offset(buffer, args[0], (size_t)width);

        *result = alg_string_n(buffer->bytes + at, width);
        return true;
    }
    if (alg_stricmp(name, "Resize") == 0) {
        ObjBuffer *buffer = as_buffer(receiver, "Resize");

        buffer_resize(buffer, as_integer(args[0], "A Buffer's size must be an Integer."));

        *result = alg_nil();
        return true;
    }

    /* ⚠️ THE WHOLE FILE IN ONE CALL, because the caller has nowhere to put a
       part of one.  A Buffer is the language's record of bytes and holds all
       of them, so a position, a record size and a partial read would be three
       pieces of state for a thing that has none. */
    if (alg_stricmp(name, "Load") == 0) {
        ObjBuffer  *buffer = as_buffer(receiver, "Load");
        const char *path   = file_name_argument(args[0]);

        /* "rb", which matters on Windows and is harmless everywhere else: a
           bytecode image holds every byte there is, #13 and #26 among them. */
        FILE *handle = host_fopen(path, "rb");
        if (handle == NULL) file_error("Load", "cannot open ", path);

        buffer_read_all(buffer, handle);

        blocking_enter();

        int broken = ferror(handle);

        fclose(handle);

        blocking_leave();

        if (broken) file_error("Load", "cannot read ", path);

        *result = alg_nil();
        return true;
    }
    if (alg_stricmp(name, "Save") == 0) {
        ObjBuffer  *buffer = as_buffer(receiver, "Save");
        const char *path   = file_name_argument(args[0]);

        FILE *handle = host_fopen(path, "wb");
        if (handle == NULL) file_error("Save", "cannot open ", path);

        if (buffer->length > 0
                && fwrite(buffer->bytes, 1, buffer->length, handle) != buffer->length) {
            fclose(handle);
            file_error("Save", "cannot write ", path);
        }

        /* ⚠️ THE CLOSE IS WHERE A FULL DISK REPORTS, so its status is read.
           fwrite answers from the stream's own buffer and succeeds for bytes
           that never reach the file. */
        if (fclose(handle) != 0) file_error("Save", "cannot write ", path);

        *result = alg_nil();
        return true;
    }

    undefined("property", name);
    return false;
}

static const Member *row_in(const char *name, const Member *members) {
    for (int32_t i = 0; members[i].name != NULL; i++)
        if (alg_stricmp(name, members[i].name) == 0) return &members[i];

    return NULL;
}

static const Member *member_of(Value receiver, const char *name) {
    static const Member list[]  = { {"Get", 1}, {"Add", 1}, {"Insert", 2}, {"RemoveAt", 1},
                                    {"IndexOf", 1}, {"Sort", 0}, {"Clear", 0}, {NULL, 0} };
    static const Member array[] = { {"Get", 1}, {"Set", 2}, {"Fill", 1},
                                    {"IndexOf", 1}, {"Sort", 0}, {NULL, 0} };
    static const Member map[]   = { {"Get", 1}, {"Put", 2}, {"Remove", 1},
                                    {"Keys", 0}, {"Values", 0}, {"Clear", 0}, {NULL, 0} };
    static const Member set[]   = { {"Add", 1}, {"Remove", 1}, {"ToList", 0},
                                    {"Clear", 0}, {NULL, 0} };
    static const Member stack[] = { {"Push", 1}, {"Pop", 0}, {"Peek", 0},
                                    {"Clear", 0}, {NULL, 0} };

    static const Member buffer[] = { {"Append", 1}, {"PutInt", 2}, {"GetInt", 1},
                                     {"PutWord", 2}, {"GetWord", 1},
                                     {"PutDouble", 2}, {"GetDouble", 1},
                                     {"PutSingle", 2}, {"GetSingle", 1},
                                     {"GetText", 2}, {"Load", 1}, {"Save", 1},
                                     {"Resize", 1}, {"Free", 0}, {NULL, 0} };
    static const Member file[]   = { {"Assign", 1}, {"Reset", 0}, {"Rewrite", 0},
                                     {"Append", 0}, {"ReadLn", 0}, {"Write", 1},
                                     {"WriteLn", 1}, {"Flush", 0}, {"Close", 0},
                                     {"Erase", 0}, {"Rename", 1}, {NULL, 0} };

    static const Member shared[] = { {"Contains", 1}, {NULL, 0} };

    static const Member number[] = { {"ToString", 0}, {NULL, 0} };

    if (is_number(receiver) && !is_bigint(receiver)) return row_in(name, number);

    if (receiver.type != VAL_OBJ) return NULL;

    if (is_bigint(receiver)) return row_in(name, number);

    if (is_sequence(receiver) || is_obj(receiver, OBJ_MAP)) {
        const Member *found = row_in(name, shared);
        if (found != NULL) return found;
    }

    switch (receiver.obj->type) {
        case OBJ_LIST:   return row_in(name, list);
        case OBJ_ARRAY:  return row_in(name, array);
        case OBJ_MAP:    return row_in(name, map);
        case OBJ_SET:    return row_in(name, set);
        case OBJ_STACK:  return row_in(name, stack);
        case OBJ_BUFFER: return row_in(name, buffer);
        case OBJ_FILE:   return row_in(name, file);

        default: return NULL;
    }
}

/* Whether a receiver answers a member of this name, asked by NAME alone.

   [EXP-022] decides a call that way: a receiver carrying an 'f' of some other
   arity still takes the member, so a miscounted argument list reports its arity
   instead of quietly reaching an extension instead.  member_of is therefore
   asked for the row and not for its arity.

   An instance is asked of its CLASS -- the methods in its chain and the fields
   the chain declares -- rather than by reading the member, because reading a
   property runs the program's own code and a question must not do that.  The
   interpreter's Responds is the same function, arrived at for the same reason;
   the two are compared by the corpus running every case under both. */
bool alg_responds(Value receiver, const char *name) {
    if (is_obj(receiver, OBJ_INSTANCE)) {
        ObjInstance *instance = (ObjInstance *)receiver.obj;

        if (alg_stricmp(name, "ClassName") == 0) return true;

        for (ObjClass *at = instance->klass; at != NULL; at = at->super) {
            for (int32_t i = 0; i < at->method_count; i++)
                if (alg_stricmp(at->methods[i].name, name) == 0) return true;

            for (int32_t i = 0; i < at->field_count; i++)
                if (alg_stricmp(at->fields[i], name) == 0) return true;
        }

        return false;
    }

    /* A CLASS VALUE'S SURFACE IS A MEMBER LIST LIKE ANY OTHER, so a member
       wins over an extension of the name [EXP-022].  Without this an
       extension called `Name` or `Accepts` captured the call, since member_of
       below knows nothing about a class. */
    if (is_obj(receiver, OBJ_CLASS))
        return alg_stricmp(name, "Name") == 0
            || alg_stricmp(name, "Fields") == 0
            || alg_stricmp(name, "Methods") == 0
            || alg_stricmp(name, "Properties") == 0
            || alg_stricmp(name, "Parent") == 0
            || alg_stricmp(name, "Accepts") == 0;

    /* A COROUTINE'S FOUR, for the reason a class's surface is listed above: a
       member wins over an extension of the name [EXP-022], and `member_of`
       below knows nothing about one.  Without this an extension called
       `Resume` or `Done` would capture the call. */
    if (is_obj(receiver, OBJ_COROUTINE))
        return alg_stricmp(name, "Resume")  == 0
            || alg_stricmp(name, "Close")   == 0
            || alg_stricmp(name, "Current") == 0
            || alg_stricmp(name, "Done")    == 0;

    /* A String has the one property and no methods at all. */
    if (receiver.type == VAL_STRING) return alg_stricmp(name, "Length") == 0;

    if (receiver.type != VAL_OBJ && !is_number(receiver)) return false;

    return member_of(receiver, name) != NULL;
}

typedef struct {
    Obj obj;

    Value receiver;
    Value target;
} ObjExtension;

Value alg_extension(Value receiver, Value target) {
    ObjExtension *bound = obj_alloc(sizeof(ObjExtension), OBJ_EXTENSION);

    bound->receiver = receiver;
    bound->target   = target;

    return object((Obj *)bound);
}

/* The receiver in front, and the arguments after it.

   One array, built here, so that the receiver expression is evaluated once
   however many arguments follow [EXP-022] -- it arrives as a Value and cannot
   be evaluated again. */
static Value *with_receiver(Value *all, Value receiver, Value *args, int32_t count) {
    all[0] = receiver;
    for (int32_t i = 0; i < count; i++) all[i + 1] = args[i];

    return all;
}

static const char **with_no_name(const char **all, const char **names, int32_t count) {
    all[0] = "";
    for (int32_t i = 0; i < count; i++) all[i + 1] = names[i];

    return all;
}

Value alg_invoke_or(Value receiver, const char *name, Value *args, int32_t count,
                    Value extension) {

    if (alg_responds(receiver, name)) return alg_invoke(receiver, name, args, count);

    Value all[ARGS_ROOM(count + 1)];

    return alg_call(extension, with_receiver(all, receiver, args, count), count + 1);
}

Value alg_invoke_or_named(Value receiver, const char *name, Value *args, int32_t count,
                          const char **names, Value extension) {

    if (alg_responds(receiver, name))
        return alg_invoke_named(receiver, name, args, count, names);

    Value       all[ARGS_ROOM(count + 1)];
    const char *named[ARGS_ROOM(count + 1)];

    return alg_call_named(extension, with_receiver(all, receiver, args, count), count + 1,
                          with_no_name(named, names, count));
}

Value alg_property_or(Value receiver, const char *name, Value extension) {
    if (alg_responds(receiver, name)) return alg_property(receiver, name);

    return alg_extension(receiver, extension);
}

static bool number_method(Value receiver, const char *name, Value *args, int32_t count, Value *result) {
    (void)args;
    (void)count;

    if (!is_number(receiver)) return false;

    if (member_of(receiver, name) == NULL) undefined("property", name);

    /* Through alg_str, because as_text may answer a rotating scratch buffer
       and this makes a Value that outlives it. */
    *result = alg_str(receiver);
    return true;
}

static bool collection_method(Value receiver, const char *name, Value *args, int32_t count, Value *result) {
    (void)count;

    if (!is_sequence(receiver) && !is_obj(receiver, OBJ_MAP)) return false;

    if (member_of(receiver, name) == NULL) undefined("property", name);

    if (alg_stricmp(name, "Add") == 0)       { *result = alg_add_item(receiver, args[0]); return true; }
    if (alg_stricmp(name, "Put") == 0)       { *result = alg_put(receiver, args[0], args[1]); return true; }
    if (alg_stricmp(name, "Get") == 0)       { *result = alg_get(receiver, args[0]); return true; }
    if (alg_stricmp(name, "Set") == 0)       { *result = alg_set_at(receiver, args[0], args[1]); return true; }
    if (alg_stricmp(name, "Remove") == 0)    { *result = alg_remove(receiver, args[0]); return true; }
    if (alg_stricmp(name, "RemoveAt") == 0)  { *result = alg_remove_at(receiver, args[0]); return true; }
    if (alg_stricmp(name, "Insert") == 0)    { *result = alg_insert(receiver, args[0], args[1]); return true; }
    if (alg_stricmp(name, "Contains") == 0)  { *result = alg_contains(receiver, args[0]); return true; }
    if (alg_stricmp(name, "IndexOf") == 0)   { *result = alg_index_of(receiver, args[0]); return true; }
    if (alg_stricmp(name, "Clear") == 0)     { *result = alg_clear(receiver); return true; }
    if (alg_stricmp(name, "Fill") == 0)      { *result = alg_fill(receiver, args[0]); return true; }
    if (alg_stricmp(name, "Push") == 0)      { *result = alg_push(receiver, args[0]); return true; }
    if (alg_stricmp(name, "Pop") == 0)       { *result = alg_pop(receiver); return true; }
    if (alg_stricmp(name, "Peek") == 0)      { *result = alg_peek(receiver); return true; }
    if (alg_stricmp(name, "Sort") == 0)      { *result = alg_sort(receiver); return true; }
    if (alg_stricmp(name, "Keys") == 0)      { *result = alg_keys(receiver); return true; }
    if (alg_stricmp(name, "Values") == 0)    { *result = alg_values(receiver); return true; }
    if (alg_stricmp(name, "ToList") == 0)    { *result = alg_to_list(receiver); return true; }

    return false;
}

static Value invoke_found(MethodEntry *method, Value receiver, Value *args, int32_t count) {

    if (should_absorb(method->types, method->arity, args, count)) {
        Value gathered[ARGS_ROOM(method->arity)];

        return method->fn(receiver, absorb_args(gathered, method->arity, args, count), method->arity);
    }

    /* A METHOD REPORTS THE COUNTS WHERE IT IS UNAMBIGUOUS, which is what a
       subprogram and a constructor already did [0049].  find_method answers
       any method of the name once no arity matched, so this is the count
       failure and the candidate walk is what says whether the count is the
       whole story. */
    if (method->arity != count) {
        ObjClass *klass = is_obj(receiver, OBJ_INSTANCE)
                            ? ((ObjInstance *)receiver.obj)->klass : NULL;

        no_match(klass == NULL ? NULL : klass->name, method->name,
                 klass == NULL ? 0 : candidate_count(klass, method->name),
                 method->arity, count);
    }

    return method->fn(receiver, args, count);
}

/* `T.Accepts (X)`: whether a value satisfies a type held as a VALUE.
   ⚠️ IT ANSWERS THROUGH alg_is, BY NAME, and that is deliberate.  `X is T`
   written out is resolved where the C is emitted -- a kind code, or an
   ObjClass pointer -- which a computed type cannot be, so this takes the one
   path that works from a name.  Answering by name also keeps it agreeing with
   the other two processors, which match a class by name throughout. */
static Value class_accepts(Value receiver, Value *args, int32_t count) {
    if (count != 1) {
        char message[96];

        snprintf(message, sizeof message,
                 "Expected 1 arguments but got %d.", count);
        alg_error(message);
    }

    return alg_is(args[0], ((ObjClass *)receiver.obj)->name);
}

Value alg_invoke(Value receiver, const char *name, Value *args, int32_t count) {
    check_live(receiver, "a method call");

    /* A TYPE VALUE answers ONE method, and a program's own are not among them:
       a method wants an instance, so a class value's surface is the runtime's
       alone [RT-032] and nothing a program declares can be shadowed by it. */
    if (is_obj(receiver, OBJ_CLASS)) {
        if (alg_stricmp(name, "Accepts") == 0)
            return class_accepts(receiver, args, count);

        undefined("property", name);
    }

    if (is_obj(receiver, OBJ_INSTANCE)) {
        ObjInstance *instance = (ObjInstance *)receiver.obj;

        MethodEntry *method = find_method(instance->klass, name, count, args, true);

        /* A FIELD HOLDING A CALLABLE is reached when no method answers, which
           is what reading the member and calling the answer does -- and that
           is what both other processors do, since neither has a call path
           separate from a read.  A method still wins where a class declares
           both [CLS-007], which is why this is the fallback rather than the
           first question.  A field holding something uncallable then reports
           "Can only call functions and classes." from alg_call, naming the
           fault rather than the name. */
        if (method == NULL) {
            int32_t slot = field_slot(instance->klass, name);
            if (slot >= 0) return alg_call(instance->slots[slot], args, count);

            undefined("property", name);
        }

        return invoke_found(method, receiver, args, count);
    }

    /* A String has no methods at all, only the 'Length' property, so a call
       through one is an undefined property and says so -- the same message
       reading it would give. */
    if (receiver.type == VAL_STRING) undefined("property", name);

    Value result;
    if (number_method(receiver, name, args, count, &result)) return result;
    if (file_method(receiver, name, args, count, &result)) return result;
    if (buffer_method(receiver, name, args, count, &result)) return result;
    if (coroutine_method(receiver, name, args, count, &result)) return result;
    if (collection_method(receiver, name, args, count, &result)) return result;

    check_live(receiver, "a property read");
    alg_error("Only instances have properties.");
    return alg_nil();
}

Value alg_bound_from(Value value, Value receiver, const char *name) {
    ObjClass *klass = as_class(value, "Expected a class.");

    if (klass->super == NULL) alg_error("No superclass.");

    /* [CLS-010] unqualified, rather than a message of its own: a name the
       parent chain does not declare is a member the class does not have, and
       naming it is what the reader needs. "Undefined method on the
       superclass." said neither which member nor which class, and the three
       processors each had a different sentence for one fault. */
    MethodEntry *method = find_method(klass->super, name, -1, NULL, false);
    if (method == NULL) undefined("property", name);

    return alg_bound(receiver, method);
}

Value alg_invoke_from(Value value, Value receiver, const char *name, Value *args, int32_t count) {
    ObjClass *klass = as_class(value, "Expected a class.");

    if (klass->super == NULL) alg_error("No superclass.");

    MethodEntry *method = find_method(klass->super, name, count, args, true);
    if (method == NULL) undefined("property", name);

    return invoke_found(method, receiver, args, count);
}

typedef struct {
    Obj obj;

    Value        receiver;
    MethodEntry *method;
} ObjBound;

typedef struct {
    Obj obj;

    Value       receiver;
    const char *name;
    int32_t     arity;
} ObjBuiltinBound;

static Value alg_bound(Value receiver, MethodEntry *method) {
    ObjBound *bound = obj_alloc(sizeof(ObjBound), OBJ_BOUND);

    bound->receiver = receiver;
    bound->method   = method;

    return object((Obj *)bound);
}

static Value builtin_bound(Value receiver, const char *name, int32_t arity) {
    ObjBuiltinBound *bound = obj_alloc(sizeof(ObjBuiltinBound), OBJ_BUILTIN_BOUND);

    bound->receiver = receiver;
    bound->name     = name;
    bound->arity    = arity;

    return object((Obj *)bound);
}

typedef struct {
    Obj obj;

    const char *name;
    AlgFunction fn;
    Value      *cells;
    int32_t     cell_count;
    int32_t     arity;

    const char **types;
} ObjClosure;

Value alg_cell(Value initial) {
    ObjCell *cell = obj_alloc(sizeof(ObjCell), OBJ_CELL);

    cell->held = initial;

    return object((Obj *)cell);
}

/* The interned built-in values, one per name ever read as a value.  Thirty-four
   names exist [RT-001] and a program reads very few of them this way, so a
   linear scan over a fixed table is the whole of it. */
#define ALG_MAX_BUILTIN_VALUES 64

static struct {
    const char *name;
    Value       held;
} builtin_values[ALG_MAX_BUILTIN_VALUES];

static int32_t builtin_value_count = 0;

/* Answers the ONE value a built-in's name holds, interning it on first ask.
 *
 * ⚠️ THE TABLE IS SHARED AND THE INSERTION IS DOUBLE-CHECKED, because two
 * carriers reading a built-in as a value at once would otherwise append the same
 * name twice or lose a count -- and a second value for one name makes
 * `Length = Length` FALSE, these comparing by identity [VAL-011], which is the
 * whole reason the table exists.  Found by sweeping for shared mutable statics
 * after one of them -- the render scratch -- cost a wrong answer on carriers.
 *
 * ⚠️ AND THE CLOSURE IS MADE OUTSIDE THE LOCK, which is what keeps this free of
 * a lock order.  `alg_closure` registers an object and so takes the heap lock;
 * holding this one across it would be the only place in the runtime where two
 * locks nest, and the second ask then discards its own closure and answers the
 * winner's -- so identity holds and the loser's closure is ordinary garbage. */
Value alg_builtin(const char *name, AlgFunction fn, int32_t arity, const char **types) {
    builtin_enter();
    for (int32_t i = 0; i < builtin_value_count; i++)
        if (alg_stricmp(builtin_values[i].name, name) == 0) {
            Value found = builtin_values[i].held;

            builtin_leave();
            return found;
        }
    builtin_leave();

    Value held = alg_closure(name, fn, NULL, 0, arity, types);

    builtin_enter();
    for (int32_t i = 0; i < builtin_value_count; i++)
        if (alg_stricmp(builtin_values[i].name, name) == 0) {
            Value won = builtin_values[i].held;

            builtin_leave();
            return won;
        }

    if (builtin_value_count < ALG_MAX_BUILTIN_VALUES) {
        builtin_values[builtin_value_count].name = name;
        builtin_values[builtin_value_count].held = held;
        builtin_value_count++;
    }
    builtin_leave();

    return held;
}

void alg_arity_counts(int32_t got, const char *expected) {
    char message[128];

    snprintf(message, sizeof message, "Expected %s arguments but got %d.", expected, got);

    alg_error(message);
}

Value alg_closure(const char *name, AlgFunction fn, Value *cells, int32_t cell_count, int32_t arity,
                  const char **types) {
    ObjClosure *closure = obj_alloc(sizeof(ObjClosure), OBJ_CLOSURE);

    closure->name       = name;
    closure->fn         = fn;
    closure->arity      = arity;
    closure->cell_count = cell_count;
    closure->types      = types;

    if (cell_count == 0) {
        closure->cells = NULL;
    }
    else {
        /* ⚠️ MALLOC'D AND FREED BY `obj_release`, because the array was the
           other half of DEF-40: one per closure, from an arena that never
           frees, held for the life of the process.  It is not a spare-list
           block: those are banded by capacity and a capture COUNT is whatever
           the program captured, so `seq_class` would decline most of them and
           recycle nothing.  A Buffer's bytes are owned exactly this way and
           for exactly this reason. */
        closure->cells = malloc((size_t)cell_count * sizeof(Value));

        if (closure->cells == NULL) alg_error("Out of memory making a closure.");

        memcpy(closure->cells, cells, (size_t)cell_count * sizeof(Value));
        heap_grew((int64_t)cell_count * (int64_t)sizeof(Value));
    }
    return object((Obj *)closure);
}

typedef struct {
    AlgFunction  fn;
    int32_t      arity;
    const char **types;
} OverloadEntry;

typedef struct {
    Obj obj;

    const char    *name;
    OverloadEntry *entries;
    int32_t        count;
    int32_t        capacity;
} ObjOverloads;

/* ── Mark ─────────────────────────────────────────────────────────────────
   Depth-first from the roots, following every Value an object can hold.

   The VM's own structures need no case of their own: `Chunk`, `VmFunction` and
   `VmClass` are ordinary Algol-24 classes, so they arrive here as
   OBJ_INSTANCE and the generic slot walk covers them.  That is what writing
   the VM in Algol-24 buys the collector. */
static void mark_value(Value v);
static void mark_obj(Obj *obj);

/* Every value an execution that is NOT the running one is holding.
 *
 * A suspended coroutine and a parked carrier are the same situation: their
 * state is in a record nothing on the C stack reaches, so the collector has to
 * walk it by hand.  One function, so the two cannot drift -- which they would,
 * the reasons below having been learned one at a time.
 *
 * ⚠️ THE OPEN `try` FRAMES CARRY A RAISE IN FLIGHT, which a yield or a park
 * across it would otherwise lose.
 *
 * ⚠️ AND THE UNFINISHED RENDERS, which exchanging them was not enough to
 * protect.  A render is text no Value owns, so nothing marks it and
 * `text_sweep` frees every block it does not reach: the one execution whose
 * renders are safe is the RUNNING one, whose `renders_forget` releases them a
 * line before the sweep.  A suspended execution's were simply swept.  `Str` of
 * a collection whose element's `ToString` gives way holds a PARTIAL render
 * across the resumer's safe point, and the resumer collecting there took it --
 * exit 139 on the machine, and under ALG_POISON=1 the render came back with
 * its first byte poisoned: `rendered: ?<one>, <two>]`.
 */
static void mark_execution(AlgExecution *own) {
    for (int32_t i = 0; i < own->root_top; i++) {
        AlgRoots entry = own->root_stack[i];

        for (int32_t at = 0; at < entry.count; at++)
            mark_value(((Value *)entry.slots)[at]);
    }

    for (int32_t i = 0; i < own->hold_top; i++) mark_value(own->holds[i]);

    for (AlgFrame *at = own->frames; at != NULL; at = at->previous) {
        mark_value(at->raised);
    }

    for (size_t i = 0; i < own->render_count; i++) text_mark(own->renders[i]);

    /* The coroutine whose record this is.  For a suspended one that is the
       coroutine itself, already marked; for one standing in for a resumer it
       is the resumer, which nothing else may reach. */
    mark_obj(own->coroutine);

    /* ⚠️ AND ITS CONCAT TAIL IS DROPPED RATHER THAN MARKED, which is what
       `text_sweep` does with the running execution's.  The tail is an
       optimization -- the block repeated `+` may extend in place -- and
       after a sweep the block may be on a free list, so extending it would
       write into released text.  Dropping it costs one allocation on this
       execution's next `+`; marking it would keep a block alive for a
       Value that may be gone. Done in the MARK phase because the sweep
       runs immediately after it and has no list of executions to walk. */
    own->text_tail_text = NULL;
}

/* What has been marked and not yet looked inside.
 *
 * ⚠️ A STACK OF OUR OWN AND NOT THE C STACK'S RECURSION, which ended the
 * program with `The call stack overflowed.` at a chain of 100,000 objects, each
 * holding the next.  A linked list is an ordinary thing to build, and whether
 * it survived a collection depended on which thread ran one.
 *
 * ⚠️ RUNNING OUT OF ROOM FOR IT ABANDONS THE COLLECTION.  Objects still to be
 * looked inside would reach others unmarked, and sweeping those frees what the
 * program holds; freeing nothing this time is always safe. */
static ALG_PER_CARRIER Obj   **mark_waiting = NULL;
static ALG_PER_CARRIER size_t  mark_base    = 0;   /* below it was given away */
static ALG_PER_CARRIER size_t  mark_count   = 0;
static ALG_PER_CARRIER size_t  mark_room    = 0;
static bool                    mark_short   = false;


static void check_reach(Obj *obj);

static void mark_obj(Obj *obj) {
    if (obj == NULL) return;

    if (checking) { check_reach(obj); return; }

    /* ⚠️ ONE MARKER WINS EACH OBJECT, by the exchange: looked inside twice it
       would only cost time, but two of them would both be writing to a
       suspended execution.  The read before it is what makes an object many
       things hold cheap. */
    if (__atomic_load_n(&obj->marked, __ATOMIC_RELAXED) == mark_now) return;
    if (__atomic_exchange_n(&obj->marked, mark_now, __ATOMIC_RELAXED) == mark_now) return;

    if (mark_count == mark_room) {
        size_t  wider = mark_room == 0 ? 4096 : mark_room * 2;
        Obj   **moved = realloc(mark_waiting, wider * sizeof *moved);

        if (moved == NULL) { __atomic_store_n(&mark_short, true, __ATOMIC_RELAXED); return; }

        mark_waiting = moved;
        mark_room    = wider;
    }

    mark_waiting[mark_count++] = obj;
}

/* Marks what one object holds. */
static void mark_inside(Obj *obj) {
    switch (obj->type) {
    case OBJ_LIST: case OBJ_SET: case OBJ_STACK: case OBJ_ARRAY: {
        ObjSeq *seq = (ObjSeq *)obj;
        for (int32_t i = 0; i < seq->count; i++) mark_value(seq->items[i]);
        break;
    }
    case OBJ_MAP: {
        ObjMap *map = (ObjMap *)obj;
        for (int32_t i = 0; i < map->count; i++) {
            mark_value(map->entries[i].key);
            mark_value(map->entries[i].value);
        }
        break;
    }
    case OBJ_INSTANCE: {
        ObjInstance *instance = (ObjInstance *)obj;
        mark_obj((Obj *)instance->klass);
        if (instance->slots != NULL && instance->klass != NULL)
            for (int32_t i = 0; i < instance->klass->total_fields; i++)
                mark_value(instance->slots[i]);
        break;
    }
    case OBJ_CLASS: {
        ObjClass *klass = (ObjClass *)obj;
        mark_obj((Obj *)klass->super);
        mark_value(klass->instance);
        break;
    }
    case OBJ_ENUM_TYPE: {
        ObjEnumType *type = (ObjEnumType *)obj;
        for (int32_t i = 0; i < type->count; i++) mark_value(type->members[i]);
        break;
    }
    case OBJ_CLOSURE: {
        ObjClosure *closure = (ObjClosure *)obj;

        /* Each entry IS the cell now, so marking it reaches the cell object and
           the OBJ_CELL case below reaches what the cell holds. */
        for (int32_t i = 0; i < closure->cell_count; i++)
            mark_value(closure->cells[i]);
        break;
    }
    case OBJ_CELL: mark_value(((ObjCell *)obj)->held); break;
    case OBJ_BOUND:         mark_value(((ObjBound *)obj)->receiver);        break;
    case OBJ_BUILTIN_BOUND: mark_value(((ObjBuiltinBound *)obj)->receiver); break;
    case OBJ_EXTENSION:
        mark_value(((ObjExtension *)obj)->receiver);
        mark_value(((ObjExtension *)obj)->target);
        break;

    /* ⚠️ A SUSPENDED EXECUTION'S ROOTS ARE ITS OWN, AND NOTHING ELSE CAN SEE
       THEM.  The shadow stack the collector normally walks is the RUNNING
       execution's; a coroutine waiting mid-call holds its locals on a stack of
       its own and its registrations in its own arrays, so without this a
       collection releases everything a suspended coroutine is holding.
       `own` is correct whichever state it is in -- see the comment on the
       field -- and the held temporaries matter for the same reason the roots
       do: a coroutine suspended inside an expression has intermediates there
       and nowhere else. */
    case OBJ_COROUTINE: {
        ObjCoroutine *co = (ObjCoroutine *)obj;

        mark_value(co->body);
        mark_value(co->current);
        mark_value(co->raised);

        mark_execution(&co->own);
        co->own.text_tail_len  = 0;

        break;
    }

    /* No Values inside: an enum member is three scalars, an overload set's
       entries are function pointers and arities, a BigInt is digits, a file is
       a handle, and a Buffer's bytes are malloc'd and explicitly managed. */
    case OBJ_ENUM: case OBJ_OVERLOADS: case OBJ_BIGINT:
    case OBJ_FILE: case OBJ_BUFFER:
        break;

    /* Reachable only if something live points at a released object, which is
       the bug poisoning exists to find.  Marking it would hide that. */
    case OBJ_RELEASED:
        break;
    }
}

/* Looks inside what this marker has waiting, and what that finds. */
static void mark_mine(int32_t most) {
    while (mark_count > mark_base && most-- > 0) mark_inside(mark_waiting[--mark_count]);
}

/* Room in this marker's own list for `more`, or false having said the
   collection cannot go on. */
static bool mark_room_for(size_t more) {
    if (mark_count + more <= mark_room) return true;

    size_t wider = mark_room == 0 ? 4096 : mark_room;

    while (wider < mark_count + more) wider *= 2;

    Obj **moved = realloc(mark_waiting, wider * sizeof *moved);

    if (moved == NULL) { __atomic_store_n(&mark_short, true, __ATOMIC_RELAXED); return false; }

    mark_waiting = moved;
    mark_room    = wider;

    return true;
}

/* What a slice left to mark, for the next: whoever's stop it is, its markers'
   own lists are thread-locals the next collector cannot reach. */
static Obj   **mark_carry       = NULL;
static size_t  mark_carry_count = 0;
static size_t  mark_carry_room  = 0;

/* Under `share_lock` where several mark. */
static void carry_put(Obj **objs, size_t many) {
    if (many == 0) return;

    if (mark_carry_count + many > mark_carry_room) {
        size_t room = mark_carry_room == 0 ? 4096 : mark_carry_room;

        while (room < mark_carry_count + many) room *= 2;

        Obj **moved = realloc(mark_carry, room * sizeof *moved);

        if (moved == NULL) { __atomic_store_n(&mark_short, true, __ATOMIC_RELAXED); return; }

        mark_carry      = moved;
        mark_carry_room = room;
    }

    memcpy(mark_carry + mark_carry_count, objs, many * sizeof *objs);
    mark_carry_count += many;
}

/* Into the collector's own list, at the start of a slice.  Already stamped,
   so not through `mark_obj`, which would pass them over. */
static void carry_take(void) {
    if (mark_carry_count == 0 || !mark_room_for(mark_carry_count)) return;

    memcpy(mark_waiting + mark_count, mark_carry, mark_carry_count * sizeof *mark_carry);
    mark_count      += mark_carry_count;
    mark_carry_count = 0;
}

/* When a slice must end, as nanos_now() tells it, or 0 for none. */
static int64_t mark_deadline = 0;
static bool    mark_expired  = false;

static bool mark_late(void) {
    int64_t deadline = __atomic_load_n(&mark_deadline, __ATOMIC_RELAXED);

    if (deadline == 0) return false;
    if (__atomic_load_n(&mark_expired, __ATOMIC_RELAXED)) return true;
    if (nanos_now() < deadline) return false;

    __atomic_store_n(&mark_expired, true, __ATOMIC_RELAXED);
    return true;
}

/* What the carriers lost between slices, one log a thread.  Only its own
   thread writes a log, and only a stop reads one. */
typedef struct LostLog {
    struct LostLog *next;
    Obj           **items;
    size_t          count;
    size_t          room;
    bool            taken;
} LostLog;

static LostLog                 *lost_logs  = NULL;     /* all ever made; under the heap lock */
static ALG_PER_CARRIER LostLog *lost_mine  = NULL;
static bool                     lost_short = false;    /* one could not grow */

static void lost_add(Obj *obj) {
    LostLog *log = lost_mine;

    if (log == NULL) {
        heap_enter();

        for (log = lost_logs; log != NULL && log->taken; log = log->next) { }

        if (log == NULL && (log = calloc(1, sizeof *log)) != NULL) {
            log->next = lost_logs;
            lost_logs = log;
        }

        if (log != NULL) log->taken = true;

        heap_leave();

        /* Abandoning the collection is always safe: it frees nothing. */
        if (log == NULL) { __atomic_store_n(&lost_short, true, __ATOMIC_RELAXED); return; }

        lost_mine = log;
    }

    if (log->count == log->room) {
        size_t room  = log->room == 0 ? 1024 : log->room * 2;
        Obj  **moved = realloc(log->items, room * sizeof *moved);

        if (moved == NULL) { __atomic_store_n(&lost_short, true, __ATOMIC_RELAXED); return; }

        log->items = moved;
        log->room  = room;
    }

    log->items[log->count++] = obj;
}

/* Text has nothing inside to follow, so it is marked where it is lost; an
   object is told to the next slice, which looks inside it. */
void alg_remember(Value lost) {
    if (is_text(lost)) { text_mark(lost.string); return; }

    if (lost.type != VAL_OBJ || lost.obj == NULL) return;
    if (__atomic_load_n(&lost.obj->marked, __ATOMIC_RELAXED) == mark_now) return;

    lost_add(lost.obj);
}

/* Everything an execution's record holds, as `alg_remember` takes it: the
   record about to become a carrier's running one, whose roots no slice will
   read again. */
static void remember_execution(AlgExecution *own) {
    for (int32_t i = 0; i < own->root_top; i++) {
        AlgRoots entry = own->root_stack[i];

        if (entry.slots == NULL) continue;

        for (int32_t at = 0; at < entry.count; at++)
            alg_remember(((Value *)entry.slots)[at]);
    }

    for (int32_t i = 0; i < own->hold_top; i++) alg_remember(own->holds[i]);

    for (AlgFrame *at = own->frames; at != NULL; at = at->previous) alg_remember(at->raised);

    for (size_t i = 0; i < own->render_count; i++) text_mark(own->renders[i]);

    if (own->coroutine != NULL) alg_remember(object(own->coroutine));

    /* Its block may be one nothing marks; see `mark_execution`. */
    own->text_tail_text = NULL;
}

/* In a stop: what the logs hold, for this slice to look inside. */
static void lost_drain(void) {
    heap_enter();

    for (LostLog *log = lost_logs; log != NULL; log = log->next) {
        for (size_t i = 0; i < log->count; i++) mark_obj(log->items[i]);

        log->count = 0;
    }

    heap_leave();
}

#ifdef ALG_CARRIERS

/* ── Helpers ──────────────────────────────────────────────────────────────
 *
 * Marking, and then sweeping, shared between the collector and a few threads of
 * the runtime's own, because between them they are the whole time a program is
 * stopped for.
 *
 * ⚠️ NOT THE CARRIERS THAT ARE STOPPED, which was the first design.  A program
 * with one busy carrier is the ordinary one, and everybody else in it is inside
 * a blocking call where nothing can ask them.  These run no guest code, are on
 * no roster, and own nothing but the stack they mark with.
 *
 * ⚠️ FOUR AT MOST, COUNTING THE COLLECTOR.  Past that it gained a few percent
 * on one heap and lost half on another, once the slow cores had joined.
 *
 * Work goes between them in blocks, and a marker gives some away only while
 * another has none.  It gives the OLDEST it has, which are nearest the roots
 * and lead to the most.
 *
 * ⚠️ A HELPER IS NEVER WAITED FOR UNTIL IT HAS JOINED.  One the system is slow
 * to wake finds the round over and goes back to sleep. */
#define MARKERS_MOST 4
#define MARK_BLOCK   128
#define MARK_BLOCKS  256

/* A heap with fewer objects than this is marked before anyone could wake. */
#define MARK_ALONE   20000

static pthread_mutex_t share_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  share_wake = PTHREAD_COND_INITIALIZER;

static Obj     *share_blocks[MARK_BLOCKS][MARK_BLOCK];
static int32_t  share_count   = 0;       /* blocks waiting to be taken */
static int32_t  share_joined  = 0;       /* markers in this round */
static int32_t  share_idle    = 0;       /* of them, how many have nothing */
static bool     share_open    = false;
static uint64_t share_round   = 0;
static bool     share_sweeps  = false;   /* what the round is for */
static int32_t  share_helpers = -1;      /* threads made, or -1 for not asked */

/* What the last collection kept, which is how big this one will be. */
static size_t mark_kept = 0;

/* Gives the oldest block away.  Called with more than a block in hand. */
static void share_give(void) {
    pthread_mutex_lock(&share_lock);

    if (share_count < MARK_BLOCKS) {
        memcpy(share_blocks[share_count], mark_waiting + mark_base, sizeof share_blocks[0]);
        mark_base += MARK_BLOCK;
        __atomic_store_n(&share_count, share_count + 1, __ATOMIC_RELAXED);
    }

    pthread_mutex_unlock(&share_lock);
}

/* Marks until there is nothing left anywhere, in a round already joined.
 *
 * The round is asked for by number because one can end and the next begin while
 * a marker is looking for work with the lock put down.  Going on into a round
 * it never joined would come out right, its idling and its working cancelling,
 * but only by an argument nobody should have to make again. */
static void mark_round(uint64_t round) {
    for (;;) {
        while (mark_count > mark_base) {
            if (mark_count - mark_base > 2 * MARK_BLOCK
                && __atomic_load_n(&share_idle, __ATOMIC_RELAXED)
                       > __atomic_load_n(&share_count, __ATOMIC_RELAXED)) share_give();

            mark_mine(64);

            /* Out of time: what is left waits for the next slice. */
            if (mark_late()) {
                pthread_mutex_lock(&share_lock);
                carry_put(mark_waiting + mark_base, mark_count - mark_base);
                pthread_mutex_unlock(&share_lock);
                break;
            }
        }

        mark_base = mark_count = 0;

        /* Nothing in hand: take a block, or find that nobody has any.  Both are
           settled under the lock; the reads outside it only say when to ask. */
        pthread_mutex_lock(&share_lock);
        __atomic_store_n(&share_idle, share_idle + 1, __ATOMIC_RELAXED);

        for (int32_t spins = 0;; spins++) {
            if (!share_open || share_round != round) { pthread_mutex_unlock(&share_lock); return; }

            if (share_count > 0 && !__atomic_load_n(&mark_expired, __ATOMIC_RELAXED)) {
                if (mark_room < MARK_BLOCK) {
                    Obj **moved = realloc(mark_waiting, 4096 * sizeof *moved);

                    /* Left for somebody who has room, the collector if nobody
                       else.  Having none itself, it abandons the round. */
                    if (moved == NULL) {
                        __atomic_store_n(&mark_short, true, __ATOMIC_RELAXED);
                        __atomic_store_n(&share_count, 0, __ATOMIC_RELAXED);
                        continue;
                    }

                    mark_waiting = moved;
                    mark_room    = 4096;
                }

                __atomic_store_n(&share_count, share_count - 1, __ATOMIC_RELAXED);
                __atomic_store_n(&share_idle, share_idle - 1, __ATOMIC_RELAXED);
                memcpy(mark_waiting, share_blocks[share_count], sizeof share_blocks[0]);
                mark_count = MARK_BLOCK;
                break;
            }

            if (share_idle == share_joined) {
                __atomic_store_n(&share_open, false, __ATOMIC_RELAXED);
                pthread_mutex_unlock(&share_lock);
                return;
            }

            pthread_mutex_unlock(&share_lock);

            /* Off the processor before long: whoever has the work may be
               waiting for this one. */
            for (int32_t i = 0; i < 2000; i++) {
                if (__atomic_load_n(&share_count, __ATOMIC_RELAXED) > 0
                    || !__atomic_load_n(&share_open, __ATOMIC_RELAXED)
                    || __atomic_load_n(&share_idle, __ATOMIC_RELAXED)
                           == __atomic_load_n(&share_joined, __ATOMIC_RELAXED)) break;
            }

            if (spins > 4) sched_yield();

            pthread_mutex_lock(&share_lock);
        }

        pthread_mutex_unlock(&share_lock);
    }
}

static void sweep_part(void);

static void *mark_helper(void *unused) {
    uint64_t seen = 0;

    (void)unused;

#ifdef __APPLE__
    /* Or the scheduler may put it on a slow core, and the pause waits. */
    pthread_set_qos_class_self_np(QOS_CLASS_USER_INTERACTIVE, 0);
#endif

    pthread_mutex_lock(&share_lock);

    for (;;) {
        while (!share_open || share_round == seen) pthread_cond_wait(&share_wake, &share_lock);

        seen = share_round;
        __atomic_store_n(&share_joined, share_joined + 1, __ATOMIC_RELAXED);

        bool sweeps = share_sweeps;

        pthread_mutex_unlock(&share_lock);
        if (sweeps) sweep_part(); else mark_round(seen);
        pthread_mutex_lock(&share_lock);

        /* The collector waits for every sweeper that joined. */
        if (sweeps) __atomic_store_n(&share_idle, share_idle + 1, __ATOMIC_RELAXED);
    }

    return NULL;
}

/* Makes the helpers, the first time a heap is worth them.  ALG_MARKERS says how
   many may mark, the collector included: 1 for it alone. */
static void share_start(void) {
    const char *set  = getenv("ALG_MARKERS");
    long        want = set != NULL ? strtol(set, NULL, 10) : MARKERS_MOST;

#if defined(_WIN32)
    SYSTEM_INFO about;
    GetSystemInfo(&about);
    long have = (long)about.dwNumberOfProcessors;
#else
    long have = sysconf(_SC_NPROCESSORS_ONLN);
#endif

    if (want > have) want = have;
    if (want > 16)   want = 16;

    share_helpers = 0;

    /* ⚠️ NO SIGNAL IS FOR THESE.  A program's handler, or the runtime's own,
       must run on a thread that is the program's. */
#if !defined(_WIN32)
    sigset_t all, before;
    sigfillset(&all);
    pthread_sigmask(SIG_SETMASK, &all, &before);
#endif

    for (long i = 1; i < want; i++) {
        pthread_t made;

        if (pthread_create(&made, NULL, mark_helper, NULL) != 0) break;

        pthread_detach(made);
        share_helpers++;
    }

#if !defined(_WIN32)
    pthread_sigmask(SIG_SETMASK, &before, NULL);
#endif
}

/* Opens a round to the helpers, with the lock held, and answers its number.
   The counts are written atomically because a marker late out of the last round
   may still be looking at them. */
static uint64_t share_open_round(bool sweeps) {
    __atomic_store_n(&share_count, 0, __ATOMIC_RELAXED);
    __atomic_store_n(&share_idle, 0, __ATOMIC_RELAXED);
    __atomic_store_n(&share_joined, 1, __ATOMIC_RELAXED);
    __atomic_store_n(&share_open, true, __ATOMIC_RELAXED);

    share_sweeps = sweeps;
    share_round++;

    pthread_cond_broadcast(&share_wake);

    return share_round;
}

static void mark_drain(void) {
    if (mark_kept >= MARK_ALONE && share_helpers < 0) share_start();

    if (mark_kept < MARK_ALONE || share_helpers == 0) {
        while (mark_count > mark_base) {
            mark_mine(256);

            if (mark_late()) {
                carry_put(mark_waiting + mark_base, mark_count - mark_base);
                mark_base = mark_count = 0;
                return;
            }
        }
        return;
    }

    pthread_mutex_lock(&share_lock);
    uint64_t round = share_open_round(false);

    pthread_mutex_unlock(&share_lock);

    mark_round(round);

    /* Every marker has gone idle; the blocks nobody took wait too. */
    if (__atomic_load_n(&mark_expired, __ATOMIC_RELAXED)) {
        pthread_mutex_lock(&share_lock);

        for (int32_t b = 0; b < share_count; b++) carry_put(share_blocks[b], MARK_BLOCK);

        __atomic_store_n(&share_count, 0, __ATOMIC_RELAXED);
        pthread_mutex_unlock(&share_lock);
    }
}
#else
static void mark_drain(void) {
    while (mark_count > mark_base) {
        mark_mine(256);

        if (mark_late()) {
            carry_put(mark_waiting + mark_base, mark_count - mark_base);
            mark_base = mark_count = 0;
            return;
        }
    }
}
#endif

static void mark_value(Value v) {
    /* ⚠️ TEXT IS NOT VAL_OBJ AND STILL OWNS MEMORY, so it has to be named
       here.  Its bytes are a heap payload whose header sits four bytes
       before them -- which holds for every String and Char because a literal
       is copied into the heap rather than pointed at. */
    if (is_text(v)) { text_mark(v.string); return; }

    if (v.type == VAL_OBJ) mark_obj(v.obj);
}

/* ── Sweep ────────────────────────────────────────────────────────────────
   Everything unmarked goes back, and so does the block it owned.

   The owned block is where the memory actually is: a List's `items` is 392 MB
   of the compiler's arena against 183 MB for the ObjSeq headers, so returning
   the array matters more than returning the object.  `seq_recycle` already
   keeps those, per size class, so a swept List hands its array straight to the
   list a growing List draws from.

   Object BODIES get their own classes, by eight-byte step. They are small and
   few in size, so a flat table indexed by size/8 is enough and needs no
   search.

   ⚠️ A BODY PAST THE LAST CLASS IS NEVER HANDED BACK OUT, and one kind grew
   past it in silence.  `obj_class_of` answers -1 above the cap and
   `obj_release` then drops the body on the floor: it keeps its arena bytes for
   the life of the process.  24 classes is 192 bytes, which every object here
   fitted until `ObjCoroutine` arrived carrying its four render buffers inline
   -- about 450 bytes, so every coroutine a program made cost one body
   permanently.  Making and abandoning ten thousand of them read 6.0 MB of
   arena against 1.0 for a thousand, where a scale case asks for the same
   figure at both; it reads 1.0 either way now.  Raising the cap is purely
   additive, a band being size/8 and nothing else: 40 more pointers of static
   table, and the assertion below is what stops the next large body falling
   out quietly. */
#define OBJ_CLASSES 64

static ALG_PER_CARRIER Obj       *obj_spares[OBJ_CLASSES];
static SparePool                  obj_pool[OBJ_CLASSES];
static ALG_PER_CARRIER SpareBatch obj_batch[OBJ_CLASSES];

static int obj_class_of(size_t bytes) {
    size_t step = (bytes + 7u) / 8u;

    return step < OBJ_CLASSES ? (int)step : -1;
}

static size_t obj_size_of(const Obj *obj) {
    switch (obj->type) {
    case OBJ_LIST: case OBJ_SET: case OBJ_STACK: case OBJ_ARRAY:
                            return sizeof(ObjSeq);
    case OBJ_MAP:           return sizeof(ObjMap);
    case OBJ_INSTANCE:      return sizeof(ObjInstance);
    case OBJ_CLASS:         return sizeof(ObjClass);
    case OBJ_ENUM_TYPE:     return sizeof(ObjEnumType);
    case OBJ_ENUM:          return sizeof(ObjEnum);
    case OBJ_CLOSURE:       return sizeof(ObjClosure);
    case OBJ_CELL:          return sizeof(ObjCell);
    case OBJ_BOUND:         return sizeof(ObjBound);
    case OBJ_BUILTIN_BOUND: return sizeof(ObjBuiltinBound);
    case OBJ_EXTENSION:     return sizeof(ObjExtension);
    case OBJ_OVERLOADS:     return sizeof(ObjOverloads);
    case OBJ_BIGINT:        return sizeof(ObjBigInt);
    case OBJ_FILE:          return sizeof(ObjFile);
    case OBJ_BUFFER:        return sizeof(ObjBuffer);
    case OBJ_COROUTINE:     return sizeof(ObjCoroutine);

    /* No size, so `obj_class_of` answers -1 and a poisoned body is never put
       on a free list -- which is the point of poisoning, stated once here
       rather than special-cased at the call. */
    case OBJ_RELEASED:      return 0;
    }

    return 0;
}

/* ⚠️ EVERY OBJECT BODY MUST BAND, or the sweep silently stops reclaiming that
   kind.  `ObjCoroutine` is the largest by a long way -- the others all fit in
   192 bytes -- so holding it is holding the rule.  A kind added above the cap
   fails to COMPILE here rather than leaking one body per object for the life
   of the process, which is how this one was found: by a scale case, several
   releases after it was introduced. */
_Static_assert(sizeof(ObjCoroutine) <= OBJ_CLASSES * 8,
               "an object body past the last size class is never reused");

/* Hands an object's owned block back and then the object itself.

   A Buffer is never swept: its bytes are malloc'd and `Free` already releases
   them explicitly.  An object the language can already release is not the
   collector's business, and what is still held when the process ends goes with
   the process.

   An instance's `slots` is allocated at exactly its field count rather than a
   size class, so `seq_recycle` declines it and those bytes stay lost -- 206 MB
   of the compiler's arena, and the next thing worth doing here. */
/* ── Poisoning ────────────────────────────────────────────────────────────
   ALG_POISON=1 makes a released object fault at its first use.

   Without it a collector that frees something live corrupts quietly: the block
   is handed to a new owner, and the program fails somewhere else entirely --
   the Dew Drop Inn reported `Only instances have properties.` once and simply
   blocked the next time.  With it, the object keeps its grave: retagged
   OBJ_RELEASED, never reused, and remembering what it was. */
static bool poisoning = false;

/* What a kind of object is called in a diagnostic. */
static const char *kind_named(ObjType type) {
    switch (type) {
    case OBJ_LIST:          return "a List";
    case OBJ_SET:           return "a Set";
    case OBJ_STACK:         return "a Stack";
    case OBJ_ARRAY:         return "an Array";
    case OBJ_MAP:           return "a Map";
    case OBJ_INSTANCE:      return "an instance";
    case OBJ_CLASS:         return "a class";
    case OBJ_ENUM_TYPE:     return "an enumeration";
    case OBJ_ENUM:          return "an enumeration member";
    case OBJ_CLOSURE:       return "a closure";
    case OBJ_CELL:          return "a boxed local";
    case OBJ_BOUND:         return "a bound method";
    case OBJ_BUILTIN_BOUND: return "a bound built-in";
    case OBJ_EXTENSION:     return "a bound extension";
    case OBJ_OVERLOADS:     return "an overload set";
    case OBJ_BIGINT:        return "a big integer";
    case OBJ_FILE:          return "a file";
    case OBJ_BUFFER:        return "a Buffer";
    case OBJ_COROUTINE:     return "a Coroutine";
    default:                return "an object";
    }
}

static const char *released_kind(const Obj *obj) {
    /* The former type is kept where the free-list link would have gone, which
       is free under poisoning because nothing is ever relinked. */
    return kind_named(*(const ObjType *)((const char *)obj + sizeof(Obj)));
}

/* Faults if this value is a released object, naming what it was. */
static void check_live(Value v, const char *where) {
    /* The flag FIRST, because this sits in `as_sequence` and `as_text`, which
       are as hot as the runtime gets.  Off, it is a load of a static and a
       branch that always goes the same way; testing the value first would
       dereference `v.obj` and risk a cache miss on every collection access. */
    if (!poisoning) return;

    if (v.type != VAL_OBJ || v.obj == NULL) return;
    if (v.obj->type != OBJ_RELEASED)        return;

    static char said[160];

    snprintf(said, sizeof said, "The collector released %s that %s still needs.",
             released_kind(v.obj), where);

    alg_error(said);
}

/* Puts a body, or a block of the same size, with what this sweep has freed. */
static void body_release(Obj *obj, int band) {
    SpareBatch *batch = &obj_batch[band];

    *(Obj **)((char *)obj + sizeof(Obj)) = batch->head;
    batch->head = obj;
    batch->count++;

    if ((size_t)batch->count * (size_t)band * 8 >= POOL_BATCH
        && pool_put(&obj_pool[band], batch->head)) *batch = (SpareBatch){ NULL, 0 };
}

/* The room a block of so many bytes has: an object's size class up to the last,
   and past it a sequence's, which doubles. */
static size_t block_room(size_t bytes) {
    if (bytes < 2 * sizeof(Obj)) bytes = 2 * sizeof(Obj);      /* for its link */

    if (obj_class_of(bytes) >= 0) return (bytes + 7u) & ~(size_t)7u;

    size_t room = 8 * sizeof(Value);
    while (room < bytes) room *= 2;

    return room;
}

static void *block_take(size_t bytes) {
    size_t room  = block_room(bytes);

    heap_grew((int64_t)room);

    void  *block = obj_class_of(room) >= 0 ? (void *)obj_spare(room)
                 : room / sizeof(Value) <= INT32_MAX
                     ? (void *)seq_spare((int32_t)(room / sizeof(Value))) : NULL;

    return block != NULL ? block : arena_alloc(room);
}

static void block_recycle(void *block, size_t bytes) {
    size_t room = block_room(bytes);
    int    band = obj_class_of(room);

    heap_grew(-(int64_t)room);

    if (band >= 0) {
        *(Obj **)((char *)block + sizeof(Obj)) = obj_spares[band];
        obj_spares[band] = block;
    }
    else if (room / sizeof(Value) <= INT32_MAX) seq_recycle(block, (int32_t)(room / sizeof(Value)));
}

static void block_release(void *block, size_t bytes) {
    size_t room = block_room(bytes);
    int    band = obj_class_of(room);

    heap_grew(-(int64_t)room);

    /* Withheld as a body is, and filled, so that a stale reader sees neither
       what was there nor something plausible. */
    if (poisoning) { memset(block, 0xDD, room); return; }

    if (band >= 0) body_release(block, band);
    else if (room / sizeof(Value) <= INT32_MAX) seq_release(block, (int32_t)(room / sizeof(Value)));
}

static void obj_release(Obj *obj) {

    /* Set FIRST, and whatever follows.  The owned block is handed back below,
       and if the object's own body turns out to have no size class the
       function returns early -- leaving an object whose block is already on a
       free list.  Without the bit set by then, the next collection would hand
       that same block back a second time and two owners would share it. */
    obj->dead = true;
    heap_grew(-(int64_t)obj_size_of(obj));

    switch (obj->type) {
    case OBJ_LIST: case OBJ_SET: case OBJ_STACK: case OBJ_ARRAY: {
        ObjSeq *seq = (ObjSeq *)obj;
        if (seq->items != NULL) seq_release(seq->items, seq->capacity);
        heap_grew(-(int64_t)seq->capacity * (int64_t)sizeof(Value));
        break;
    }
    case OBJ_MAP: {
        ObjMap *map = (ObjMap *)obj;
        if (map->entries != NULL && map->capacity <= INT32_MAX / 2)
            seq_release((Value *)map->entries, map->capacity * 2);
        heap_grew(-(int64_t)map->capacity * (int64_t)sizeof(MapEntry));
        if (map->index != NULL)
            block_release(map->index, (size_t)(map->index_mask + 1) * sizeof(int32_t));
        break;
    }
    case OBJ_INSTANCE: {
        ObjInstance *instance = (ObjInstance *)obj;

        if (instance->slots != NULL)
            block_release(instance->slots, (size_t)instance->obj.fields * sizeof(Value));
        break;
    }
    case OBJ_BIGINT: {
        ObjBigInt *big = (ObjBigInt *)obj;

        if (big->limbs != NULL)
            block_release(big->limbs, (size_t)big->room * sizeof(uint32_t));
        break;
    }
    case OBJ_OVERLOADS: {
        ObjOverloads *set = (ObjOverloads *)obj;

        if (set->entries != NULL)
            block_release(set->entries, (size_t)set->count * sizeof(OverloadEntry));
        break;
    }
    case OBJ_ENUM_TYPE: {
        ObjEnumType *type = (ObjEnumType *)obj;
        if (type->members != NULL) seq_release(type->members, type->capacity);
        break;
    }

    /* ⚠️ A CLOSURE'S CELL ARRAY IS MALLOC'D, for the reason a Buffer's bytes
       are: a capture COUNT is whatever the program captured, so the spare
       lists -- banded by capacity -- would decline most of them.  Freeing it
       here is the other half of DEF-40; the cells it names are ordinary
       objects and the sweep reaches each on its own. */
    case OBJ_CLOSURE: {
        ObjClosure *closure = (ObjClosure *)obj;

        if (closure->cells != NULL) {
            heap_grew(-(int64_t)closure->cell_count * (int64_t)sizeof(Value));
            free(closure->cells);
            closure->cells      = NULL;
            closure->cell_count = 0;
        }
        break;
    }

    /* ⚠️ A BUFFER'S BYTES ARE MALLOC'D, so an abandoned one is reclaimed
       here rather than by the sweep's spare lists.  It used to be EXEMPT
       from sweeping entirely, for being on `all_buffers` -- a list that was
       written and never read, its one reader deleted when the arena stopped
       being freed at exit.  So the exemption outlived its reason and cost a
       body per Buffer forever: a program accumulating text the way this
       language recommends grew by 48 bytes an iteration.  `Free` is still
       how a program releases one EARLY, and the guard is what makes the two
       safe together. */
    case OBJ_BUFFER: {
        ObjBuffer *buffer = (ObjBuffer *)obj;

        if (buffer->bytes != NULL) {
            free(buffer->bytes);
            memory_took(-(int64_t)buffer->capacity);
            heap_grew(-(int64_t)buffer->capacity);
        }

        buffer->bytes    = NULL;
        buffer->capacity = 0;
        buffer->length   = 0;
        buffer->freed    = true;
        break;
    }

    /* ⚠️ A COROUTINE COLLECTED WHILE SUSPENDED DOES NOT RUN ITS `finally`
       BLOCKS, and that is the design rather than an omission.  Nothing of the
       program's may run inside a collection -- it would raise, allocate or
       give way, none of which a sweep can survive -- so an abandoned
       execution's stack is simply unmapped.  A program that wants its cleanups
       run closes it, which is what `Close` is for.
       The mapping is the whole cost of a coroutine and comes back here; the
       arrays beside it are its own roots, holds and renders, which no other
       execution can reach once this object is gone. */
    case OBJ_COROUTINE: {
        ObjCoroutine *co = (ObjCoroutine *)obj;

#ifdef ALG_COROUTINES
        coroutine_stack_free(co);
#endif
        heap_grew(-co->counted);
        co->counted = 0;

        if (co->own.root_stack != NULL) free(co->own.root_stack);
        if (co->own.holds      != NULL) free(co->own.holds);
        if (co->own.renders    != NULL) free(co->own.renders);

        co->own.root_stack = NULL;
        co->own.holds      = NULL;
        co->own.renders    = NULL;
        co->state          = CO_DONE;
        break;
    }
    default:
        break;
    }

    /* Under poisoning the object keeps its grave: the former type goes where
       the link would have, the tag becomes OBJ_RELEASED, and nothing is
       relinked -- so the next use of it faults instead of finding a plausible
       object of some other kind. */
    if (poisoning) {
        ObjType was = obj->type;

        *(ObjType *)((char *)obj + sizeof(Obj)) = was;

        obj->type = OBJ_RELEASED;

        return;
    }

    int band = obj_class_of(obj_size_of(obj));
    if (band < 0) return;

    /* The link lives AFTER the header, never over it.

       ⚠️ Writing it at the object's first word -- which is what seq_recycle
       does with a dead block, where there is no header to protect -- put it
       straight over `type`, `marked` and `dead`.  The flag set two lines above
       was destroyed by the line that followed it, so the next collection read
       a garbage `dead` byte, released the same object a second time, and the
       free list came to hold one block twice.  It surfaced in the Dew Drop Inn
       as `Only instances have properties.`

       Every object has at least one pointer after its header, so there is
       always room here. */
    body_release(obj, band);
}

static Obj *obj_spare(size_t bytes) {
    int band = obj_class_of(bytes);
    if (band < 0) return NULL;

    if (obj_spares[band] == NULL) {
        obj_spares[band] = pool_take(&obj_pool[band]);

        if (obj_spares[band] == NULL) {
            obj_spares[band] = obj_batch[band].head;
            obj_batch[band]  = (SpareBatch){ NULL, 0 };
        }

        if (obj_spares[band] == NULL) return NULL;
    }

    Obj *obj = obj_spares[band];
    obj_spares[band] = *(Obj **)((char *)obj + sizeof(Obj));

    return obj;
}

/* ── The sweep ────────────────────────────────────────────────────────────
Sweep AND compact, in one pass.  A released object leaves the registry
       and is re-entered by obj_alloc if it is ever handed out again.

       ⚠️ Keeping dead objects registered made every collection cost O(all
       objects ever allocated) rather than O(live): clearing marks and sweeping
       both walked the whole history, so collection grew steadily slower and
       the Dew Drop Inn could not finish 120 frames.  Compacting is what makes
       the cost proportional to what is alive. */
#ifdef ALG_CARRIERS
static pthread_mutex_t sweep_lock = PTHREAD_MUTEX_INITIALIZER;
#endif

static RegistrySegment *sweep_next  = NULL;   /* the next nobody has taken */
static int32_t          sweep_freed = 0;
static size_t           sweep_kept  = 0;

/* Sweeps segments until there are none left to take.  Any number may be at it,
   a segment being one sweeper's from the moment it is taken. */
/* Sweeps segments from `sweep_next` until there are none, or `most` of them. */
static void sweep_some(size_t most) {
    RegistrySegment *roomy = NULL, *roomy_last = NULL;
    int32_t          freed = 0;
    size_t           kept_here = 0;

    for (; most > 0; most--) {
        RegistrySegment *seg = __atomic_load_n(&sweep_next, __ATOMIC_ACQUIRE);

        while (seg != NULL
               && !__atomic_compare_exchange_n(&sweep_next, &seg, seg->sweep_link, true,
                                               __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) { }

        if (seg == NULL) break;

        size_t kept = 0;

        for (size_t i = 0; i < seg->count; i++) {
            Obj *obj = seg->objects[i];

            /* A TextFile is never swept, because it is on `all_files` -- a list
               `close_open_files` WALKS at exit -- and `obj_release` writes its
               free-list link over the body, `next` included.  Releasing one left
               it linked into a list whose `next` then said whatever the body's
               new owner wrote there, so `close_open_files` walked in a circle:
               every pass found the handle already NULL, did nothing, and went
               round again.  Twenty-six minutes of spin on one run, and invisible
               under `ALG_POISON=1`, where a body is never handed back out and
               the list stays intact.

               The price is that an abandoned TextFile is not reclaimed until the
               process ends.  Unlinking it on release instead would both reclaim
               it and close it early, which wants a predecessor pointer and is a
               change to WHEN a file is closed -- observable, since an unflushed
               write is lost if the close is skipped.

               ⚠️ A BUFFER USED TO BE EXEMPT HERE TOO AND IS NOT ANY MORE.  Its
               list had no reader, so there was nothing to walk into a circle --
               see `obj_release`, which frees its bytes. */
            if (obj->marked == mark_now || obj->type == OBJ_FILE) {
                obj->marked = mark_now;
                seg->objects[kept++] = obj;
                continue;
            }

            /* Dropped from the registry whether or not there was anything left to
               do, which is what keeps it holding each object exactly once.

               ⚠️ Keeping a DEAD one -- it was in this condition, next to the
               Buffer -- was the registry's slow leak: `obj_spare` hands a released
               body back out and `obj_alloc` registers it again, so one body
               accumulated an entry per reuse.  Clearing marks and sweeping both
               walk the registry, so the cost crept back to O(every allocation
               ever) by a different road than the one already fixed here. */
            if (!obj->dead) {
                obj_release(obj);
                freed++;
            }
        }

        seg->count = kept;
        kept_here += kept;

        /* Every carrier goes on filling the segment it was filling, the
           collecting one included, and takes its next from here. */
        if (!seg->filling && kept <= REGISTRY_ROOM / 2) {
            seg->roomy = roomy;
            roomy      = seg;
            if (roomy_last == NULL) roomy_last = seg;
        }
    }

    /* A helper's count is lost with the sweep if it is not handed in. */
    heap_count();

#ifdef ALG_CARRIERS
    pthread_mutex_lock(&sweep_lock);
#endif
    sweep_freed += freed;
    sweep_kept  += kept_here;

    /* Under the heap lock, which `obj_register` takes from it under: a sweep
       after the stop hands its segments over with the carriers running. */
    if (roomy != NULL) {
        heap_enter();
        roomy_last->roomy = obj_roomy;
        obj_roomy         = roomy;
        heap_leave();
    }
#ifdef ALG_CARRIERS
    pthread_mutex_unlock(&sweep_lock);
#endif
}

static void sweep_part(void) {
    sweep_some(SIZE_MAX);
}

static void sweep_all(void) {
#ifdef ALG_CARRIERS
    bool shared = mark_kept >= MARK_ALONE && share_helpers > 0;

    if (shared) {
        pthread_mutex_lock(&share_lock);
        share_open_round(true);
        pthread_mutex_unlock(&share_lock);
    }
#endif

    sweep_part();

#ifdef ALG_CARRIERS
    if (shared) {
        pthread_mutex_lock(&share_lock);

        /* Closed first, so that nobody joins one that is nearly over. */
        __atomic_store_n(&share_open, false, __ATOMIC_RELAXED);

        while (share_idle < share_joined - 1) {
            pthread_mutex_unlock(&share_lock);
            sched_yield();
            pthread_mutex_lock(&share_lock);
        }

        pthread_mutex_unlock(&share_lock);
    }

    mark_kept = sweep_kept;
#endif
}

/* ── Collect ──────────────────────────────────────────────────────────────
   Mark from every registered root, then release everything unmarked.

   The registry is compacted rather than rebuilt: a swept object keeps its
   place in the arena and may be handed out again by `obj_spare`, so it has to
   stay registered exactly once.  Dropping it from the registry and letting
   `obj_alloc` re-enter it would be the same thing, slower.

   Answers how many objects it released, so a caller can tell a collection
   that did something from one that did not. */
/* `Collect`'s value form, for the emitter to call: the built-in answers an
   Integer and alg_collect answers a count. */
Value alg_collected(void) {
    return alg_int(alg_collect());
}

/* How many iterations between looks at whether a collection is due.  What is due
   puts the tick at its end and is seen at the next safe point, so this is only a
   long stop; see `collect_soon`.  Under ALG_COLLECT_EVERY it is the interval. */
#define ALG_TICK_DEFAULT 100000

int32_t alg_tick_every = ALG_TICK_DEFAULT;

/* Takes the interval from ALG_COLLECT_EVERY, once, before any guest code.

   ⚠️ AT START-UP AND NOT AT THE FIRST TICK, which came a whole DEFAULT interval
   late: a program of fewer than 100,000 iterations ignored the setting, and two
   carriers reaching their first tick together raced to read it. */
static void tick_policy(void) {
    const char *set = getenv("ALG_COLLECT_EVERY");

    if (set != NULL) {
        alg_tick_every = (int32_t)strtol(set, NULL, 10);

        if (alg_tick_every < 0) alg_tick_every = 0;

        collect_by_growth = false;
    }

    const char *least       = getenv("ALG_COLLECT_FLOOR");

    if (least != NULL && strtoll(least, NULL, 10) > 0) {
        collect_floor = strtoll(least, NULL, 10);
        heap_due      = collect_floor;
        text_due      = collect_floor;
    }

    const char *incremental = getenv("ALG_INCREMENTAL");
    const char *budget      = getenv("ALG_SLICE_US");
    const char *gap         = getenv("ALG_SLICE_GAP_US");

    if (incremental != NULL && strcmp(incremental, "0") == 0) slicing = false;
    if (budget != NULL) slice_budget = (int64_t)strtol(budget, NULL, 10) * 1000;
    if (gap    != NULL) slice_gap    = (int64_t)strtol(gap, NULL, 10) * 1000;
    if (slice_budget < 1000) slice_budget = 1000;
    if (slice_gap    < 0)    slice_gap    = 0;
}

static bool collect_due(void) {
    return (int64_t)text_live_bytes >= text_due
        || __atomic_load_n(&heap_bytes, __ATOMIC_RELAXED)
           >= __atomic_load_n(&heap_due, __ATOMIC_RELAXED);
}

/* Set while a carrier collects only because it found one due. */
static ALG_PER_CARRIER bool only_if_due = false;

static void later_step(void);

void alg_tick_over(void) {
    alg_tick = 0;

    later_step();

    /* A collection has finished since this carrier swept its own text. */
    if (!__atomic_load_n(&alg_marking, __ATOMIC_RELAXED)
        && text_swept_at != __atomic_load_n(&text_cycle, __ATOMIC_RELAXED)) text_sweep();

    if (!collect_by_growth) { alg_collect(); return; }

    if (__atomic_load_n(&alg_marking, __ATOMIC_RELAXED)) {
        if (!slice_due() && !heap_far()) return;
    }
    else if (!collect_due()) return;

    only_if_due = true;
    alg_collect();
    only_if_due = false;
}

/* THE CALLER OWNS COLLECTION FROM HERE, which the machine says where somebody
   asked it for an interval with `--collect`, and not otherwise.

   Growth decides for all three processors, and an interval replaces it: with
   both on there are two drivers, and the schedule is not the one asked for.

   ⚠️ AN EXPLICIT `ALG_COLLECT_EVERY` STANDS, and that is what keeps every
   instrument working.  Debugging this class means sweeping the interval --
   `DEF-42` was found that way and confirmed that way -- so a request from
   outside is honoured and this answers 0 to say it was.

   ⚠️ AND THE CALLER MUST HAVE A POLICY OF ITS OWN BEFORE SAYING THIS.  With
   the tick off and no interval stated, nothing collects at all: it is a
   hand-over and not an off switch. */

/* Records the calling carrier's own copies, for the collector to walk.
 *
 * ⚠️ WITHOUT CARRIERS THEY ARE ORDINARY ROOTS, AND THIS IS WHAT MAKES THEM
 * SO.  This said they were "already in `alg_roots`" and did nothing, but the
 * emitter keeps a `carrier var` out of the unit's own table whatever the build
 * -- it cannot know -- so nothing marked one and the collector freed what it
 * held.  `carrier var Held := [1, 2, 3];` printed `[, 1.0E-323, ]` after a few
 * collections.  The released binaries define ALG_CARRIERS and never showed it;
 * a program compiled by hand does not. */
void alg_carrier_roots(Value **table, int32_t count) {
#ifdef ALG_CARRIERS
    if (carrier_slot < 0) return;

    AlgCarrier *mine = &carriers[carrier_slot];

    /* A collection that cannot see every root must not run. */
    if (mine->span_count == FILLERS_MOST) { collect_disabled = true; return; }

    mine->spans[mine->span_count].table = table;
    mine->spans[mine->span_count].count = count;

    mine->span_count++;
#else
    alg_roots(table, count);
#endif
}

/* The per-unit fillers, each registering one unit's per-carrier globals for
 * whichever carrier is calling.
 *
 * ⚠️ A LIST RATHER THAN ONE CALL, because a carrier may enter long after the
 * units initialized: the roots are known at start-up and the carrier is not, so
 * the registration has to be replayable per carrier. */
static void  (*root_fillers[FILLERS_MOST])(void);
static int32_t root_fillers_known = 0;

void alg_carrier_roots_filler(void (*fill)(void)) {
    if (fill == NULL) return;

    if (root_fillers_known == FILLERS_MOST) { collect_disabled = true; return; }

    root_fillers[root_fillers_known++] = fill;
}

/* ── Handing guest work to a carrier ──────────────────────────────────────
 *
 * A carrier is made by a shim and registers itself; what it cannot do is hold
 * the work.  The values that cross the foreign boundary are numbers, text,
 * Buffers and Pointers [FUN-014], and a coroutine is none of them -- so a shim
 * has no legal way to receive a body, and `alg_invoke` being reachable would
 * not have helped, because what is missing is a REPRESENTATION rather than a
 * symbol.
 *
 * ⚠️ NO BUILT-IN REACHES THIS YET, AND THAT IS A MEASUREMENT RATHER THAN AN
 * OVERSIGHT.  Parking needs a guest-side name, because the work is a callable
 * and no `external` can take one -- and a built-in that WORKED compiled while
 * REFUSING under the machine and the tree walker is the divergence this corpus
 * exists to refuse: `conform.sh` reads a back end that cannot answer a case as a
 * compiler gap, which is a failure and not a report.
 *
 * What blocks the other two is state of their own, one set per process: the
 * machine's ten arrays, exchanged in `Vm.a24`'s `Resume`, and the tree walker's
 * environment, exchanged in `Switching`/`Switched`.  Guest code on a second
 * carrier would use the first's.  When each owns a set per carrier the built-in
 * can be added and all three will answer it alike; until then this half is
 * measured, correct for compiled work, and deliberately unreachable.
 * `spike/carriers/HANDOFF.md` has the measurements.
 *
 * So the work is parked here and named by an opaque integer.  `Handoff` puts a
 * coroutine in this table and answers its handle; a carrier's thread calls
 * `alg_carrier_call` with that handle and the work runs on that thread.
 * Nothing about `Value` crosses, which is the point: giving C a stable name to
 * call froze the `Value **cells, Value *args, int32_t count` convention once
 * already, and the representation itself has to stay movable.
 *
 * ⚠️ THE TABLE IS A COLLECTOR ROOT, AND THAT IS THE HALF NOBODY ELSE CAN DO.  A
 * parked coroutine is named by an integer a shim holds and by nothing a guest
 * variable can reach, so without marking it the sweep takes the work out from
 * under the queue waiting to run it.
 *
 * ⚠️ AND A RAISE OUT OF A PARKED BODY CANNOT BE RE-RAISED.  `alg_coroutine_
 * resume` carries an escaped raise into its resumer's guest context; a
 * carrier's resume has no such context, so it REPORTS that the body raised and
 * leaves the value on the coroutine, where `Failure` reads it afterwards -- on
 * whichever carrier later asks, which is what a `WaitFor` running elsewhere
 * needs. */

#define HANDOFF_MOST 4096

static Value   handoff_work[HANDOFF_MOST];
static bool    handoff_live[HANDOFF_MOST];
static int32_t handoff_known = 0;

#ifdef ALG_CARRIERS
static pthread_mutex_t handoff_lock = PTHREAD_MUTEX_INITIALIZER;
#  define handoff_enter() pthread_mutex_lock (&handoff_lock)
#  define handoff_leave() pthread_mutex_unlock (&handoff_lock)
#else
#  define handoff_enter() ((void)0)
#  define handoff_leave() ((void)0)
#endif

/* ⚠️ `handoff_lock` IS A LEAF: nothing is taken while holding it, and it is
 * taken while holding neither `heap_lock` nor `world_lock`.  Every holder
 * below releases it before running guest code or raising, which is what keeps
 * that true -- and `alg_error` must stay OUTSIDE it, since a raise longjmps and
 * would leave the mutex held for the life of the process.
 *
 * ⚠️ AND IT WAS TAKEN BY HALF OF THEM.  `alg_handoff` and `handoff_forget`
 * locked; `alg_carrier_call`, `alg_carrier_runnable` and `alg_handed` read the
 * table and cleared slots with no lock at all -- so a carrier clearing a slot
 * raced the scan in `alg_handoff` looking for a free one, and two carriers
 * could be handed the same slot.  ThreadSanitizer named it as `alg_handoff`
 * against `alg_carrier_call` on seven reports, and `algol24-library` sent them
 * as data without diagnosing them; the mutex column in their output is the
 * finding, one side showing a lock and the other showing none.
 *
 * The pair below is the whole of the table's access, so the sites cannot drift
 * apart again. */

/* Copies out the work a handle names, leaving the slot LIVE.  Answers false
   where the handle names nothing, and raises nowhere: the caller reports that
   once the lock is back. */
static bool handoff_claimed (int32_t slot, Value *work) {
    bool live;

    handoff_enter ();

    live = slot >= 0 && slot < handoff_known && handoff_live[slot];
    if (live) *work = handoff_work[slot];

    handoff_leave ();

    return live;
}

/* Gives a slot back once its work is over, so `alg_handoff` may reuse it. */
static void handoff_release (int32_t slot) {
    handoff_enter ();

    if (slot >= 0 && slot < handoff_known) handoff_live[slot] = false;

    handoff_leave ();
}

/* Parks `work` and answers its handle, raising where the table is full.
 *
 * ⚠️ IT ANSWERS A `Value` AND NOT AN `int64_t`, because every built-in's call is
 * wrapped in `alg_hold` by the emitter and that takes a Value -- a raw integer
 * here is a compile error in the GENERATED file rather than in the emitter,
 * which is the same shape as `CEmitter.VoidCall`'s list. */
Value alg_handoff (Value work) {
    /* Any callable [FUN-011], not a coroutine: the work a carrier runs is the
       library's own loop, which pulls from its queue and resumes coroutines IN
       GUEST CODE.  Nothing is checked here -- `alg_call` answers
       `Can only call functions and classes.` where the value is not one, which
       is the right sentence and saves this from keeping a second opinion. */

    handoff_enter ();

    int32_t slot = -1;

    for (int32_t i = 0; i < handoff_known; i++) {
        if (!handoff_live[i]) { slot = i; break; }
    }

    if (slot < 0 && handoff_known < HANDOFF_MOST) slot = handoff_known++;

    if (slot >= 0) {
        handoff_work[slot] = work;
        handoff_live[slot] = true;
    }

    handoff_leave ();

    if (slot < 0) alg_error ("Too many coroutines are handed off at once.");

    /* One past the index, so 0 is never a handle and a zeroed cell cannot name
       the first parked body. */
    return alg_int ((int64_t)slot + 1);
}

/* A processor's own way in, offered at start-up.  NULL where none was offered,
 * which is every compiled program. */
static int32_t (*vm_enters_handoff)(int64_t) = NULL;

void alg_vm_handoff_entry(int32_t (*enters)(int64_t)) { vm_enters_handoff = enters; }

/* Forgets parked work that will never be run, by handle.
 *
 * ⚠️ IT EXISTS BECAUSE PARKING IS A ROOT.  A handle parked and never called is a
 * permanent entry in a collector root, which is EVERY handle on a processor that
 * cannot run work -- including a test that parks only in order to ask
 * `alg_carrier_runnable` and then skip.  `algol24-library` measured that and
 * asked; it is bounded and small, and it is also avoidable.
 *
 * No built-in is needed: a handle is an Integer, so a shim or a program reaches
 * this as an ordinary no-library `external`. */
ALG_EXPORTED void alg_handoff_discard(int64_t handle) {
    int32_t slot = (int32_t)handle - 1;

    handoff_enter ();

    if (slot >= 0 && slot < handoff_known) handoff_live[slot] = false;

    handoff_leave ();
}

/* Whether parked work can be RUN on this processor, asked before running it.
 *
 * ⚠️ A PREDICATE AND NOT A THIRD STATUS CODE, which `algol24-library` asked for
 * and argued better than I would have.  A status is read AFTER the call, and a
 * test that has already called has no honest verdict left: it cannot separate
 * "this processor declined" from "the work did not run", which is the thing it
 * was asserting.  The three shapes without this are a suite that goes red for
 * something that is not a fault, a `try` that passes on either branch -- a green
 * that cannot fail -- or no test at all.
 *
 * With it a test branches and SAYS IT SKIPPED, which is a measurement where a
 * pass on either branch is not. */
ALG_EXPORTED int32_t alg_carrier_runnable(int64_t handle) {
    int32_t slot = (int32_t)handle - 1;

    Value work;

    if (!handoff_claimed (slot, &work)) return 0;

    /* Compiled work the host can call needs no processor of its own; anything
       else needs the processor that owns it to have offered a way in. */
    if (!is_obj (work, OBJ_INSTANCE)) return 1;

    return vm_enters_handoff != NULL ? 1 : 0;
}

/* The work a handle names, for a processor that must run it itself.
 *
 * ⚠️ IT IS C AND NOT A BUILT-IN, deliberately.  The machine needs the parked
 * value in order to enter it, and a built-in would be language surface added for
 * one processor's plumbing -- where the value never has to reach a program at
 * all.  It crosses from this table to the machine's own entry point through the
 * emitted calling convention, which is already how `vm/dispatch.c` reaches every
 * handler. */
Value alg_handed(int64_t handle) {
    int32_t slot = (int32_t)handle - 1;
    Value   work;

    /* Outside the lock, because `alg_error` longjmps. */
    if (!handoff_claimed (slot, &work))
        alg_error("That handle names no handed-off work.");

    return work;
}

/* Forgets a parked coroutine, by VALUE rather than by handle.
 *
 * ⚠️ CALLED FROM `alg_coroutine_close` AND NOT BY THE PROGRAM, which is a rule
 * rather than a fourth primitive, and the reason is a raise.  A cleanup may
 * raise during a close [STM-025] and that raise REPLACES the close, so a
 * release the program had to make separately would be jumped past in exactly
 * the case where the program is already in trouble -- leaking a root and
 * leaving a closed coroutine resumable, which is the shape of the defect this
 * runtime spent three releases on.  A release that happens only on the happy
 * path is not a release. */
static void handoff_forget (Value work) {
    handoff_enter ();

    for (int32_t i = 0; i < handoff_known; i++) {
        if (handoff_live[i] && handoff_work[i].obj == work.obj) {
            handoff_live[i] = false;
            break;
        }
    }

    handoff_leave ();
}

#ifdef ALG_CARRIERS

/* ── Stopping the world ───────────────────────────────────────────────────
 *
 * A collection must see every carrier's roots, and reading another carrier's
 * record while it runs is what this exists to prevent.  The safe points are
 * the ones that already exist -- the top of a compiled loop body, the
 * machine's instruction boundary -- so nothing new has to be placed.
 *
 * ⚠️ A STOP IS A PARK AND NOT A COLLECTION, which is the rule the experiment
 * produced by getting it wrong.  The safe point's whole purpose is to COLLECT,
 * so adopting it for carriers means changing what it does: park and RETURN.
 * A version that parked and then fell through to the collection faulted --
 * several carriers swept the shared registry at once and one body was freed
 * twice.
 *
 * ⚠️ AND ONLY THE REQUESTER COLLECTS.  That follows from the roots being per
 * carrier: a thread that collects can see only its own unless the others are
 * stopped, so a carrier reaching its own interval asks for a stop and the one
 * that gets it does the work.
 *
 * ⚠️ A CARRIER THAT CANNOT REACH A SAFE POINT WOULD HANG THIS.  One inside a
 * foreign call reaches none until the call returns, so `alg_carrier_blocking`
 * is what makes that safe and is not written yet: until it is, a carrier must
 * not block.  Said here rather than discovered, because the symptom is a stop
 * that never completes.
 */
static pthread_mutex_t world_lock  = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  world_wake  = PTHREAD_COND_INITIALIZER;
static pthread_cond_t  world_still = PTHREAD_COND_INITIALIZER;

static int32_t world_stopping = 0;   /* a stop has been asked for */
static int32_t world_parked   = 0;   /* carriers waiting at a safe point */

static int32_t world_blocking = 0;   /* carriers inside a call that cannot park */

/* How many carriers are RUNNING -- slots with a record, which is not the same
   as slots ever taken.
 *
 * ⚠️ `carriers_known` IS THE HIGH-WATER MARK AND NOT THE COUNT, which is the
 * first way this deadlocked: a carrier that had left still counted toward the
 * number a stop waited for, so every stop after the first carrier finished
 * waited for a parker that no longer existed. */
static int32_t carriers_running(void) {
    int32_t running = 0;

    for (int32_t i = 0; i < carriers_count(); i++) {
        if (carrier_published(i) != NULL) running++;
    }

    return running;
}

/* How many carriers OTHER THAN THIS THREAD a stop must wait for.
 *
 * ⚠️ THE CALLER IS NOT ALWAYS ONE OF THEM, and subtracting one
 * unconditionally is a collection running beside a carrier.  `alg_collect` can
 * be reached from a thread that is on no roster -- one the library made and
 * never registered, one that was refused a slot, or one between a `leave` and
 * its next `enter` -- and such a thread is not counted by `carriers_running`,
 * so `running - 1` waited for one fewer carrier than exists and swept while
 * the last of them ran.  Every wait and every signal reads this, so the four
 * sites cannot drift apart. */
static int32_t carriers_to_park(void) {
    return carriers_running() - (carrier_slot >= 0 ? 1 : 0);
}

/* Says this carrier is inside a call that will not reach a safe point, so a
 * stop need not wait for it.
 *
 * ⚠️ WITHOUT THIS THE BARRIER DEADLOCKS ON ITS FIRST BLOCKING CALL, which is
 * the second way this deadlocked and the more instructive: a carrier in a
 * foreign call, or one the library has parked on a condition of its own,
 * reaches no safe point until it returns -- so a stop waited for a carrier
 * that was never going to arrive.  A thread in `pthread_join` is exactly such
 * a carrier, which is how the probe for this found it.
 *
 * ⚠️ AND LEAVING THE CALL MUST WAIT OUT A STOP IN PROGRESS, or a carrier
 * returning from one would touch objects while the collector is sweeping them.
 * That is the half a flag alone would miss.
 */
ALG_EXPORTED void alg_carrier_blocking(int32_t entering) {
    if (carrier_slot < 0) return;

    /* Counted per carrier as well as globally, because a raise out of a
       blocking span has to know how many spans it skipped. */
    blocking_depth += entering ? 1 : -1;

    pthread_mutex_lock(&world_lock);

    if (entering) {
        world_blocking++;

        if (world_parked + world_blocking >= carriers_to_park()) {
            pthread_cond_signal(&world_still);
        }
    } else {
        world_blocking--;

        /* ⚠️ COUNTED AS PARKED WHILE WAITING HERE, or the stop being waited for
           can never finish.  Leaving the span drops `world_blocking`, and a
           collector already waiting on `parked + blocking` would then be
           waiting for a thread that is itself waiting for that collector --
           a two-thread deadlock with neither side able to move.

           It was in this function from the day it was written and nothing
           reached it: the only declarations were in a library's shims, whose
           carrier never collected.  The runtime declaring its OWN I/O is what
           made it reachable, and `thread backtrace all` named both sides in one
           run -- `file_peek` waiting in one thread and `alg_collect` in the
           other.  This is the same shape `world_stop` already handles for a
           collector that arrives while another stop is running. */
        while (world_stopping) {
            world_parked++;

            if (world_parked + world_blocking >= carriers_to_park())
                pthread_cond_signal(&world_still);

            pthread_cond_wait(&world_wake, &world_lock);

            world_parked--;
        }
    }

    pthread_mutex_unlock(&world_lock);

    /* What a span took is neither the program's nor a foreign symbol's. */
    if (!entering && profiling()) profile_sample("[blocked]");
}

/* Which slot on the roster this carrier took, or -1 for a thread that has
   never entered -- a thread the library made for its own purposes and never
   gave guest code to. */

volatile int32_t alg_carrier_stop = 0;

/* Parks at a safe point until the stop is over.  Reached only when
   `alg_carrier_stop` is set, so the fast path is the test in the caller. */
ALG_EXPORTED void alg_carrier_park(void) {
    if (carrier_slot < 0) return;   /* not a carrier: nothing to wait for */

    /* The word carries two requests.  A sample is this carrier's own stack,
       taken here; and without a stop there is nothing to park for.  Read
       relaxed, as the caller read it: a stop missed is met at the next safe
       point, and the decision to park is made under the lock below. */
    int32_t asked = __atomic_load_n(&alg_carrier_stop, __ATOMIC_RELAXED);

    if (asked & 2) profile_sample(NULL);
    if (!(asked & 1)) return;

    pthread_mutex_lock(&world_lock);

    world_parked++;

    if (world_parked + world_blocking >= carriers_to_park()) pthread_cond_signal(&world_still);

    while (world_stopping) pthread_cond_wait(&world_wake, &world_lock);

    world_parked--;

    pthread_mutex_unlock(&world_lock);

    if (profiling()) profile_sample("[stopped]");
}

/* Asks every other carrier to stop and returns once they all have.  One
   collector at a time: a carrier arriving while another is collecting waits
   for it rather than starting a second collection. */
static void world_stop(void) {
    pthread_mutex_lock(&world_lock);

    /* ⚠️ A CARRIER QUEUED TO COLLECT IS A CARRIER THAT HAS STOPPED, and not
       counting it here is a deadlock the thread states name exactly: with four
       carriers, two waiting for their turn to collect were neither parked nor
       blocking, so the one that got the turn waited for four and saw two.  A
       carrier waiting here cannot touch the heap, which is the whole of what
       being stopped means. */
    while (world_stopping) {
        world_parked++;

        if (world_parked + world_blocking >= carriers_to_park()) {
            pthread_cond_signal(&world_still);
        }

        pthread_cond_wait(&world_wake, &world_lock);

        world_parked--;
    }

    world_stopping   = 1;
    __atomic_fetch_or(&alg_carrier_stop, 1, __ATOMIC_RELAXED);    /* bit 2 is the sampler's */

    while (world_parked + world_blocking < carriers_to_park()) {
        pthread_cond_wait(&world_still, &world_lock);
    }

    pthread_mutex_unlock(&world_lock);
}

static void world_go(void) {
    pthread_mutex_lock(&world_lock);

    world_stopping   = 0;
    __atomic_fetch_and(&alg_carrier_stop, ~1, __ATOMIC_RELAXED);

    pthread_cond_broadcast(&world_wake);
    pthread_mutex_unlock(&world_lock);
}
#endif


/* ── Interlocked ──────────────────────────────────────────────────────────
 *
 * The two operations the language cannot express, which is the whole of why
 * they are here: `PLAN-THREADS.md`'s rule is that the core must do what nobody
 * else can and should not do what somebody else can, and a compare-exchange is
 * unwritable in Algol-24 at any length.
 *
 * ⚠️ THEY TAKE A POINTER AND NOT A BUFFER, because a Buffer is not a foreign
 * type [TYP-017] and these are reached by a no-library `external`.  The
 * library allocates the cell through a shim of its own -- which it may, the
 * FFI being an ordinary part of the language -- and hands the address here.
 * The core needs to know nothing about where the cell lives.
 *
 * ⚠️ AND THE CELL MUST BE ALIGNED, which the caller owns.  `malloc` answers
 * memory aligned for any type, so a cell from a shim is aligned by
 * construction; a byte offset into something else may not be, and a
 * misaligned atomic is undefined rather than slow.
 *
 * ⚠️ SEQUENTIALLY CONSISTENT, deliberately.  A queue built on a weaker order
 * needs its own fences to be correct, and the library writing those in
 * Algol-24 is not possible -- so the strong order is the only one that can be
 * offered to a caller who cannot add fences.  It costs a barrier per
 * operation, which is the price of the operation existing at all.
 */
ALG_EXPORTED int64_t alg_interlocked_add(void *cell, int64_t delta) {
    return __atomic_add_fetch((int64_t *)cell, delta, __ATOMIC_SEQ_CST);
}

ALG_EXPORTED int64_t alg_interlocked_read(void *cell) {
    return __atomic_load_n((int64_t *)cell, __ATOMIC_SEQ_CST);
}

/* Answers 1 where the cell held `expect` and now holds `want`, 0 otherwise --
   a Boolean, because the caller's next question is always whether it won. */
ALG_EXPORTED int32_t alg_interlocked_swap(void *cell, int64_t expect, int64_t want) {
    int64_t seen = expect;

    return __atomic_compare_exchange_n((int64_t *)cell, &seen, want, 0,
                                       __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST) ? 1 : 0;
}

#ifdef ALG_CARRIERS


/* ── Entering and leaving a carrier ───────────────────────────────────────
 *
 * The library makes the thread; the core accepts it.  That division is
 * PLAN-THREADS.md's rule applied: creating an operating-system thread is
 * something the library's shim can do, so the core must not, and giving that
 * thread a record the collector can reach is something nobody else can, so the
 * core must.
 *
 * ⚠️ EXPORTED BY NAME, because a bare `external` resolves against the running
 * program and `-flto` on MinGW otherwise answers an address that is not the
 * function.  `vm/dispatch.sh` audits every `external 'alg_*'` against this
 * annotation, which is the gate that caught `alg_own_collection` shipping
 * without it.
 */
/* A carrier's own place to report running out of stack from, defined with the
   handler. */
static void fault_carrier_enter(void);
static void fault_carrier_leave(void);

/* ── What a carrier leaves behind ─────────────────────────────────────────
 *
 * A carrier allocates from memory of its own: a block it bumps through, the
 * chunks its text is in, and the lists of what has been freed back to it.  All
 * of it is named by thread-locals, so a thread that ended took the names with
 * it and the memory stayed -- about a megabyte each.  A thousand carriers, one
 * after another, read 1001 MB of arena.
 *
 * So one that leaves puts the lot aside, and the next to arrive takes it up.  A
 * program then holds as many as it ever had carriers at once, however many come
 * and go.  The lists of freed objects go to the pools, which are everybody's.
 * Text stays with the chunks it is in, which are swept by whoever owns them and,
 * put aside, by whoever collects: a carrier that does one short job never gets
 * as far as a collection of its own, nor does the next to take them up. */
typedef struct Estate {
    struct Estate *next;

    char      *bump;
    size_t     bump_left;
    TextChunk *chunks;
    size_t     live_bytes;
    TextLists  texts;
} Estate;

static Estate *estates = NULL;      /* under the heap lock */

/* ⚠️ UNDER THE LOCK THOUGH THE WORLD IS STOPPED, because a carrier arriving is
   not on the roster yet and takes one of these up before it parks. */
static void estates_sweep(void) {
    heap_enter();

    for (Estate *left = estates; left != NULL; left = left->next)
        left->live_bytes = text_sweep_chunks(left->chunks, &left->texts);

    heap_leave();
}

static void estates_report(void) {
    heap_enter();

    for (Estate *left = estates; left != NULL; left = left->next)
        report_text(left->chunks, left->live_bytes);

    heap_leave();
}

/* Both with the heap lock held. */
static void estate_leave(void) {
    AlgStacks *mine = alg_stacks();

    /* ⚠️ THE FOLD CACHE GOES WHOLE, because its text is in the chunks put aside
       and nothing marks it once this thread is off the roster.  The thread may
       come back, and would read freed memory out of it.  While marking, what
       it held is marked first, as `folded` does for one slot. */
    if (__atomic_load_n(&alg_marking, __ATOMIC_RELAXED)) fold_marked(fold_cache);
    memset(fold_cache, 0, sizeof fold_cache);
    mine->text_tail_text = NULL;

    for (int band = 0; band < SEQ_CLASSES; band++) {
        if (seq_spares[band] != NULL && pool_put(&seq_pool[band], seq_spares[band])) seq_spares[band] = NULL;
        if (seq_batch[band].head != NULL && pool_put(&seq_pool[band], seq_batch[band].head))
            seq_batch[band] = (SpareBatch){ NULL, 0 };
    }

    for (int band = 0; band < OBJ_CLASSES; band++) {
        if (obj_spares[band] != NULL && pool_put(&obj_pool[band], obj_spares[band])) obj_spares[band] = NULL;
        if (obj_batch[band].head != NULL && pool_put(&obj_pool[band], obj_batch[band].head))
            obj_batch[band] = (SpareBatch){ NULL, 0 };
    }

    Estate *left = malloc(sizeof *left);
    if (left == NULL) return;           /* it keeps what it has */

    left->bump       = arena_next;
    left->bump_left  = arena_left;
    left->chunks     = text_chunks;
    left->live_bytes = text_live_bytes;
    heap_count();

    left->texts      = text_lists;

    left->next = estates;
    estates    = left;

    arena_next      = NULL;
    arena_left      = 0;
    text_chunks     = NULL;
    text_live_bytes = 0;

    memset(&text_lists, 0, sizeof text_lists);

    /* Its stacks of roots and temporaries, if nothing is using them: a thread
       may leave with a caller's frames still on them, and then they stay. */
    if (mine->root_top == 0) { free(mine->root_stack); mine->root_stack = NULL; mine->root_room = 0; }
    if (mine->hold_top == 0) { free(mine->holds);      mine->holds      = NULL; mine->hold_room = 0; }

    mine->render_count = 0;
    free(mine->renders);
    mine->renders     = NULL;
    mine->render_room = 0;
}

static void estate_take(void) {
    Estate *left = estates;

    /* One that allocated before it registered has its own already. */
    if (left == NULL || text_chunks != NULL || arena_left != 0) return;

    estates = left->next;

    arena_next      = left->bump;
    arena_left      = left->bump_left;
    text_chunks     = left->chunks;
    text_live_bytes = left->live_bytes;
    text_due        = due_after((int64_t)text_live_bytes);

    text_lists      = left->texts;

    /* Its text was made by a carrier that has gone, before or during a
       collection still to finish; that one's marks will be true of it, and an
       older one's need not be.  So this carrier owes nothing yet. */
    text_swept_at   = __atomic_load_n(&text_cycle, __ATOMIC_RELAXED);

    free(left);
}

ALG_EXPORTED int32_t alg_carrier_enter(void) {
    int32_t mine;

    /* ⚠️ UNDER THE HEAP LOCK, because four carriers arriving at once otherwise
       take the SAME slot: each reads `carriers_known`, each writes its own
       record over the last one's, and the carriers that lost are on no roster
       at all -- so a collection never marks their roots and their objects are
       swept while they hold them.  That is exactly how this faulted: a List
       read NULL in `alg_subscript_get` on the third thread.

       The note that stood here said the roster "wants the heap lock the arena
       refill already takes -- which does not exist yet", and then the lock
       arrived and this was not revisited.  A note about a missing dependency
       is worth nothing if nothing rereads it when the dependency lands. */
    /* Fillers run on the way OUT, below, once the slot is this thread's. */

    /* ⚠️ IDEMPOTENT PER THREAD, and it was not until the main execution started
       registering itself.  A thread already on the roster answers the slot it
       has rather than taking a second: `alg_set_arguments` registers main, so a
       program that ALSO enters explicitly -- which `carriers.sh`'s own probe
       does, and a library's shim reasonably might -- counted one carrier more
       than exists.  `carriers_running()` then waited for a carrier that was
       never going to park, and the gate HUNG where it had passed.

       Leaving is not symmetric with this and does not need to be: one `leave`
       frees the slot, and a thread that entered twice asked for one thing. */
    if (carrier_slot >= 0) { carrier_depth++; return carrier_slot; }

    heap_enter();

    /* ⚠️ A SLOT A CARRIER LEFT IS TAKEN AGAIN, because the roster holds
       how many carriers are HERE and not how many have ever been.  This took
       `mine = carriers_known` unconditionally and never looked for a slot that
       had been given back, so matched pairs of enter and leave exhausted it:
       64 registrations per process, ever, and the 65th answered -1 while the
       roster held nothing at all.  A pool that starts ten carriers a phase
       refused at its seventh, after which work falls back to the calling
       execution -- right answers at a fraction of the speed, silently.
       `algol24-library`'s L-14, measured as a slot that CLIMBED by ten a
       round where a roster that reuses answers the same small number.

       ⚠️ AND THE FACT WAS WRITTEN DOWN TWICE IN THIS FILE, which is what
       makes it worth saying here.  `carriers_running` carries "`carriers_known`
       IS THE HIGH-WATER MARK AND NOT THE COUNT" and `alg_carrier_call` carries
       "`alg_carrier_enter` and `alg_carrier_leave` are the only writers of it,
       so nothing else puts it back".  Both are true, both were written about a
       stop that waited for a departed carrier, and neither was ever read as
       the other question: what happens to the SLOT. */
    mine = -1;

    for (int32_t i = 0; i < carriers_count(); i++) {
        if (carrier_published(i) == NULL) { mine = i; break; }
    }

    if (mine < 0) {
        if (carriers_count() == CARRIERS_MOST) { heap_leave(); return -1; }

        mine = carriers_count();
    }

    carrier_slot  = mine;
    sampled_tick  = __atomic_load_n(&sample_tick, __ATOMIC_RELAXED);
    carriers[mine].fold = fold_cache;
    carrier_depth = 1;

    estate_take();

    /* ⚠️ `stacks` IS WRITTEN LAST, because it is what PUBLISHES the slot.
       `carriers_running` tests exactly that field and reads it under
       `world_lock` where this writes under `heap_lock` -- two different locks,
       so a reader may arrive between any two of these stores.  With `stacks`
       first, a reused slot counts toward a stop while its heap and its span
       count still belong to the carrier that left. */
    carriers[mine].heap = alg_heap();

    /* Its span count is zero already, `alg_carrier_leave` having cleared it,
       and is not written here: a collection may be reading this slot's, nobody
       being stopped who is not on the roster yet. */

    carrier_publish(mine, alg_stacks());

    if (mine == carriers_count()) carriers_count_set(mine + 1);

    heap_leave();

    fault_carrier_enter();

    /* ⚠️ A CARRIER THAT ARRIVES DURING A STOP PARKS BEFORE IT RUNS ANYTHING,
       and without this it ran guest code beside a sweep.  What makes a
       collection safe is that it waits for every other carrier to park -- and
       the wait counts the roster as it stood when the wait finished, so a
       carrier registering after that point is one the collector never waited
       for.  It then allocates while the sweep is walking the registry, and a
       brand-new object is born `marked = false`: the sweep frees it under the
       carrier that is holding it.  Measured as `Index 59 out of range 0..0` for
       a 60-element list and `Uncaught: The program faulted.`

       ⚠️ PARKED UNCONDITIONALLY RATHER THAN ON THE FLAG, because the flag is
       written under `world_lock` and the registration above under `heap_lock`,
       and testing one against the other orders nothing.  `alg_carrier_park`
       takes `world_lock` and re-reads `world_stopping` there, which is what
       makes this airtight in both directions: a collector that arrives first
       is seen by this park, and a collector that arrives second sees this
       carrier's registration, because releasing `world_lock` here orders that
       write before the collector's read of the roster.  With no stop in
       progress the park is a mutex taken and released -- paid once per
       registration, which is rare by construction.

       ⚠️ AND ALLOCATING BETWEEN SAFE POINTS IS ALREADY SAFE, which is what
       bounds this to one park.  A carrier on the roster is one the collector
       waits for, so a sweep cannot begin while it runs.  Being absent from
       that count was the whole hole.

       ⚠️ THE SLOT LEAK WAS HIDING IT, which is why it arrives with L-14 and
       not before.  While a slot was never given back, a program churning
       carriers got 64 registrations and then `alg_carrier_enter` answered -1
       for ever -- so the probe for this raced for a fraction of a second and
       then tested nothing, exiting 0 with "63 carriers came and went".  A
       check that cannot fail reads exactly like a passing one.
       `algol24-library` saw this as a fault once in three runs and recorded it
       unexplained beside L-14; it is the same report's other half. */
    alg_carrier_park();

    /* ⚠️ AFTER THE LOCK, because a filler calls `alg_carrier_roots`, which
       writes this carrier's own record -- and because a filler is generated
       code that may allocate.  Holding the heap lock across it would deadlock
       against its own arena refill. */
    for (int32_t f = 0; f < root_fillers_known; f++) root_fillers[f]();

    return mine;
}

/* Takes a carrier off the roster, freeing its slot for the next one to take.
 *
 * Its objects stay registered in the segments it filled, which is where they
 * belong: the collector walks every segment whoever owns it, so they are
 * marked and swept exactly as before.  The segment it was filling is given up,
 * for the next sweep to list if it is half empty.
 *
 * ⚠️ WHAT DOES NOT COME BACK IS THE DEPARTED THREAD'S OWN HEAP: its free
 * lists and the unused tail of its arena block are `ALG_PER_CARRIER`, so they
 * belong to the thread rather than to the slot and a new thread starts with
 * empty ones.  That is a cost and not a fault -- the memory is reachable and
 * reclaimable -- and it is bounded by one part-used block per thread the
 * library ever made, where the slot leak this replaces was bounded by nothing.
 *
 * ⚠️ A CARRIER LEAVES ITS OWN SLOT.  Leaving someone else's takes that
 * thread off the roster while it is still running, so a collection stops
 * reaching its roots and sweeps objects it holds -- and now that a slot is
 * reused, a later carrier takes the one it is still using.  Leaving slot 0 is
 * the worst of them, because that is the MAIN execution: the program carries
 * on with its own roots unmarked.
 *
 * ⚠️ AND THE CLAIM THAT STOOD HERE -- "nothing here can detect it: `which`
 * is a number and the caller is whoever calls" -- IS FALSE, which is worth
 * saying rather than quietly deleting.  `carrier_slot` is the CALLER's own
 * slot and is thread-local, so `which != carrier_slot` names this exactly, at
 * the cost of one integer compare on a path taken once per carrier.  The
 * sentence was written while thinking about what the ARGUMENT carries and
 * never re-read against what the callee already knows.
 *
 * Not guarded here yet, because refusing or reporting changes a shipped API's
 * behaviour and wants a decision rather than a comment -- but it is a
 * DECISION now and no longer a limit. */
ALG_EXPORTED void alg_carrier_leave(int32_t which) {
    heap_enter();

    if (which < 0 || which >= carriers_count()) { heap_leave(); return; }

    if (which == carrier_slot) {
        /* One `leave` per `enter`: the slot comes back when the last one does.
           A thread that entered twice and leaves once still holds its slot,
           which is the half of the pairing that keeps main registered. */
        if (carrier_depth > 1) { carrier_depth--; heap_leave(); return; }

        carrier_depth = 0;
        carrier_slot  = -1;

        /* ⚠️ AND IT GIVES UP THE SEGMENT IT WAS FILLING, so that the next
           sweep can list it for anyone.  Keeping it was a use-after-free while
           a segment was stamped with a SLOT: the slot came back, and two
           threads appended to one segment. */
        if (obj_appending != NULL) obj_appending->filling = false;

        obj_appending = NULL;

        /* What it marked with, if it ever collected. */
        free(mark_waiting);
        mark_waiting = NULL;
        mark_room    = 0;

        /* Its log stays listed, for the next slice to read, and for the next
           thread to take up. */
        if (lost_mine != NULL) lost_mine->taken = false;

        lost_mine = NULL;

        estate_leave();

        fault_carrier_leave();
    }

    /* ⚠️ ITS SPANS GO BEFORE THE SLOT DOES.  They name this thread's own copies
       of every `carrier var`, in storage the system frees when the thread ends,
       and a collection walks the spans of every slot -- an empty one included.
       Left to the next carrier to take the slot, as it once was, each
       collection until then read freed memory. */
    carriers[which].span_count = 0;
    carriers[which].fold       = NULL;

    carrier_publish(which, NULL);

    carriers[which].heap = NULL;

    heap_leave();

    /* ⚠️ LEAVING FINISHES A STOP AS PARKING DOES, so it has to say so.  A
       collector waits until nobody else is running, and where the last carrier
       it was waiting for left instead of parking, nothing woke it: it slept for
       good, with every other carrier gone or parked behind it.  Seven runs in
       120 of four carriers that collect and end, on 0.8.7.

       AFTER THE HEAP LOCK, because neither lock is ever held across the other.
       The collector counts the roster under `world_lock`, so it has either
       seen this slot empty or is waiting when the signal comes. */
    pthread_mutex_lock(&world_lock);
    if (world_stopping) pthread_cond_signal(&world_still);
    pthread_mutex_unlock(&world_lock);
}

#else

/* ⚠️ THE API IS PRESENT AND HONEST IN A BUILD WITHOUT CARRIERS, which is the
 * shape v0.7.6 got wrong.  There, `alg_carrier_enter` sat outside the guard and
 * SUCCEEDED: it handed out slots while `ALG_PER_CARRIER` expanded to nothing, so
 * every carrier shared one record, one arena bump, one registry segment and one
 * set of caches -- an API reporting success and silently sharing state, which is
 * worse than one that is missing.
 *
 * It raises for the reason a coroutine does in a build without a stack switch
 * [INI-008]: a program asking for something this binary cannot do is told so by
 * name rather than left to find out.  `./bootstrap/build.sh` and `./vm/build.sh`
 * both define ALG_CARRIERS, so only a hand-built program reaches this -- and an
 * emitted program wanting carriers adds `-DALG_CARRIERS -lpthread`, exactly as
 * one wanting foreign calls adds `-DALG_FFI -lffi -lm`.
 */
ALG_EXPORTED int32_t alg_carrier_enter(void) {
    /* ⚠️ ANSWERED RATHER THAN RAISED, AND THIS IS THE ONE THAT CORRUPTS.  A raise
     * here reads `alg_stacks()->frames` -- and without carriers that record is
     * ONE SHARED STRUCT for the whole process, so a thread a shim created
     * longjmps onto MAIN's jmp_buf: it resumes main's continuation on its own
     * stack while main stays blocked in `pthread_join` for ever.  The program
     * then runs to completion on a thread with an eighth of the stack
     * (measured 524 KB against 8176), so it faults arbitrarily later wherever
     * something recurses -- which is why a suite dies a few tests in and a
     * minimal program survives.  `algol24-library` measured all three rows.
     *
     * And registering from a newly created thread is the NATURAL shape: the
     * call exists to ask whether carriers are available, and the thread that
     * wants one is the thread that asks.  So the one place this is called from
     * is the one place a raise cannot be delivered.
     *
     * -2 rather than -1 so a caller can tell "not in this build" from "no room"
     * [INI-008]; both are negative, so a caller testing `>= 0` needs no change,
     * and `alg_carrier_enter` could never be tested for truth in any case --
     * main is slot 0. */
    return -2;
}

ALG_EXPORTED void alg_carrier_leave(int32_t which) { (void)which; }

/* ⚠️ AND THE OTHERS ARE SILENT NO-OPS RATHER THAN RAISING, WHICH IS THE
 * ASYMMETRY ON PURPOSE.  `alg_carrier_blocking` is mandatory for a carrier --
 * skipping it is a HANG and not an error -- so it goes into a library's shims
 * unconditionally, with no ifdef and no cached dlsym.  Were it to raise here,
 * every shim wrapping a blocking call would have to ask first whether this
 * build has carriers, and a library's C would break a consumer's hand-built
 * program.  Only `enter` can lie about what it did, so only `enter` refuses.
 *
 * `algol24-library` depends on this: the wrapper is unconditional in five of
 * its shims.  Do not symmetrise it. */
ALG_EXPORTED void alg_carrier_blocking(int32_t entering) { (void)entering; }

int32_t alg_blocking_depth(void) { return 0; }

void alg_blocking_unwind(int32_t to) { (void)to; }

ALG_EXPORTED void alg_carrier_park(void) { }

#endif

ALG_EXPORTED int32_t alg_own_collection(void) {
    if (getenv("ALG_COLLECT_EVERY") != NULL) return 0;

    alg_tick_every = 0;

    return 1;
}
/* Lists what every root reaches, for marking to follow: what the collection
   that begins here will keep.  Read again by `incremental_check`, then to find
   what it should have kept. */
static void mark_roots(void) {
    for (int32_t t = 0; t < root_count; t++)
        for (int32_t i = 0; i < root_tables[t].count; i++)
            if (root_tables[t].slots[i] != NULL) {
                CHECK_AT("slot %d of the module variables registered %dth", (int)i, (int)t + 1);
                mark_value(*root_tables[t].slots[i]);
            }

    CHECK_AT("the built-in values");

    /* And from the INTERNED BUILT-IN VALUES.  The table keeps a Value per name
       for as long as the program runs, so each is a root: swept, the next read
       of that name would answer a released closure, and the table would hand
       the same dead object to every later reader.  Identity is the reason the
       table exists [VAL-011] and the reason it must be marked. */
    for (int32_t i = 0; i < builtin_value_count; i++)
        mark_value(builtin_values[i].held);

    /* And from the locals of every frame on the C stack.  A range may be a
       subprogram's argument array, which is NULL when it takes none. */
    CHECK_AT("a local of the checking carrier");
    for (int32_t i = 0; i < alg_root_top; i++)
        if (alg_root_stack[i].slots != NULL)
            for (int32_t j = 0; j < alg_root_stack[i].count; j++)
                mark_value(alg_root_stack[i].slots[j]);

    /* And from the HELD TEMPORARIES of every expression part way through. */
    CHECK_AT("a temporary of the checking carrier");
    for (int32_t i = 0; i < alg_hold_top; i++) mark_value(alg_holds[i]);

    /* And its renders, as `mark_execution` marks every other carrier's.  Its
       own `renders_forget` frees them and no mark does, so this changes what
       nothing frees; but left out, the carrier that began a collection in
       slices had renders a check from another carrier found unmarked. */
    CHECK_AT("a render of the checking carrier");
    for (size_t i = 0; i < alg_stacks()->render_count; i++) text_mark(alg_stacks()->renders[i]);

    CHECK_AT("the checking carrier's coroutine, or the type table");

    /* And from the COROUTINE RUNNING HERE, whose object holds its resumer's
       record -- the resumer's locals reachable through nothing else, and the
       coroutine often reachable only through them.  Marking it follows the
       whole chain of resumers, each record naming its own. */
    mark_obj(alg_stacks()->coroutine);

    /* And from the TYPE TABLE, a C static holding one synthetic class per
       built-in type name -- invisible to the collector, and an ObjClass is
       recycled by size class like anything else. */
    for (TypeEntry *at = type_entries; at != NULL; at = at->next) mark_value(at->held);

    /* And from every OTHER carrier's record.  The running one's roots and
       holds are marked above, where they always were; this reaches the ones
       no C stack here can see.

       ⚠️ THE RUNNING EXECUTION IS MARKED EITHER WAY, which is deliberate
       rather than redundant: if a carrier ever failed to register, this walk
       would find nothing and the failure would be the whole heap freed.
       Marking the running one first means the worst a broken roster can do is
       behave as this runtime did before carriers existed.  Marking an object
       twice sets a bool twice. */
    for (int32_t c = 0; c < carriers_count(); c++) {
        AlgExecution *theirs = carrier_published(c);

        /* Read ONCE into a local: three reads of a field another carrier may
           be publishing could answer differently, and the third is the one
           handed to `mark_execution`. */
        if (theirs == NULL || theirs == alg_stacks()) continue;

        CHECK_AT("the execution of carrier %d", (int)c);
        mark_execution(theirs);
    }

    /* ⚠️ AND FROM EVERY CARRIER'S OWN COPIES OF THE PER-CARRIER GLOBALS.  A
       `carrier var` has one address per thread [VAR-019], so it cannot be in
       the static table `alg_roots` takes -- each carrier registers its own as
       it enters and the walk below is what marks them.  Without this a second
       carrier's machine state is swept while it is running on it. */
    for (int32_t cc = 0; cc < carriers_count(); cc++) {
        for (int32_t sp = 0; sp < carriers[cc].span_count; sp++) {
            RootSpan *span = &carriers[cc].spans[sp];

            for (int32_t i = 0; i < span->count; i++) {
                CHECK_AT("carrier %d's copy of carrier var %d of span %d", (int)cc, (int)i, (int)sp);
                if (span->table[i] != NULL) mark_value (*span->table[i]);
            }
        }
    }

    /* ⚠️ AND FROM THE HANDED-OFF WORK, WHICH NOTHING ELSE CAN REACH.  A parked
       coroutine is named by an integer a shim holds, so it is in no guest
       variable, on no stack and in no carrier's record until the moment a
       carrier resumes it -- and a coroutine that is RUNNING is reached through
       its carrier's record instead.  Marking it here is what makes a queue of
       pending work safe to hold across a collection. */
    /* ⚠️ UNDER THE LOCK EVEN THOUGH THE WORLD IS STOPPED, because "nobody
       touches the table during a stop" is a reasoned invariant across two
       locks, and reasoning like that is what produced every carrier defect
       this release closed. One uncontended mutex per collection. */
    handoff_enter ();
    CHECK_AT("handed-off work");

    for (int32_t i = 0; i < handoff_known; i++) {
        if (handoff_live[i]) mark_value (handoff_work[i]);
    }

    handoff_leave ();

    /* ⚠️ AND FROM EVERY CARRIER'S FOLD CACHE, not only this one's.  A hit hands
       out its answer as a Value, so text reachable through nothing else at the
       snapshot may be stored anywhere after it; and the slot may then be
       overwritten before the owner's sweep marks what is left.  Only this
       carrier's was marked, which was enough while only the collector's text
       was swept: `prism`'s game, on 4684765, read member names out of freed
       text on its works carriers.  `text_sweep` still marks its own, and
       `folded` marks what it overwrites while marking. */
    CHECK_AT("what a profile's samples name");
    profile_marked();

    CHECK_AT("a fold cache");
    fold_marked(fold_cache);

    for (int32_t cc = 0; cc < carriers_count(); cc++) {
        FoldSlot *theirs = carriers[cc].fold;

        if (theirs != NULL && theirs != fold_cache) fold_marked(theirs);
    }


    /* Its block may be one nothing marks; see `mark_execution`. */
    alg_stacks()->text_tail_text = NULL;
}

/* One slice: what the logs hold and what the last slice left, followed until
   the deadline or until there is nothing left -- answering which. */
static bool mark_slice(int64_t deadline) {
    lost_drain();
    carry_take();

    __atomic_store_n(&mark_expired, false, __ATOMIC_RELAXED);
    __atomic_store_n(&mark_deadline, deadline, __ATOMIC_RELAXED);

    mark_drain();

    __atomic_store_n(&mark_deadline, 0, __ATOMIC_RELAXED);

    return !__atomic_load_n(&mark_expired, __ATOMIC_RELAXED);
}

/* A collection that cannot go on, having run out of room to mark in, frees
   nothing.  Half the heap has its stamp and half the last one's, which the
   next would take for its own, so every stamp goes back to 0; marked text
   only lives a collection longer. */
static void collect_abandon(void) {
    for (RegistrySegment *seg = obj_segments; seg != NULL; seg = seg->next) {
        for (size_t i = 0; i < seg->count; i++) seg->objects[i]->marked = 0;
    }

    heap_enter();
    for (LostLog *log = lost_logs; log != NULL; log = log->next) log->count = 0;
    heap_leave();

    mark_carry_count = 0;
    mark_base = mark_count = 0;

    __atomic_store_n(&mark_short, false, __ATOMIC_RELAXED);
    __atomic_store_n(&lost_short, false, __ATOMIC_RELAXED);

    marking_open = false;
    __atomic_store_n(&alg_marking, 0, __ATOMIC_RELAXED);
}

/* ── Checking a collection made in slices ─────────────────────────────────
 *
 * ALG_INCREMENTAL_CHECK=1 walks everything reachable once marking has
 * finished, before the sweep, and faults naming the first thing it reaches
 * unmarked -- and what held it.  Such a thing is a store that lost a value and
 * did not say so (`alg_losing`), which output shows only when the memory is
 * used again, and arbitrarily later.  It costs a walk of the live heap per
 * collection, so it is for running a corpus under, not for a program. */
static bool    incremental_checking = false;
static Obj   **check_seen       = NULL;   /* open addressing, by address */
static size_t  check_seen_room  = 0;
static size_t  check_seen_count = 0;
static Obj   **check_todo       = NULL;
static size_t  check_todo_count = 0;
static size_t  check_todo_room  = 0;
static Obj    *check_from       = NULL;

static void check_fail(const char *what) {
    fflush(stdout);
    fprintf(stderr, "[gc] A collection in slices did not mark %s held by %s.\n", what,
            check_from != NULL ? kind_named(check_from->type) : check_where);
    exit(71);
}

static size_t check_slot(Obj *obj, size_t mask) {
    return (size_t)(((uintptr_t)obj >> 3) * (uintptr_t)0x9E3779B97F4A7C15ull) & mask;
}

/* True the first time this object is seen. */
static bool check_first(Obj *obj) {
    if (check_seen_count * 2 >= check_seen_room) {
        size_t room  = check_seen_room == 0 ? (size_t)1 << 16 : check_seen_room * 2;
        Obj  **wider = calloc(room, sizeof *wider);

        if (wider == NULL) { fprintf(stderr, "[gc] Out of memory to check in.\n"); exit(71); }

        for (size_t i = 0; i < check_seen_room; i++) {
            if (check_seen[i] == NULL) continue;

            size_t at = check_slot(check_seen[i], room - 1);

            while (wider[at] != NULL) at = (at + 1) & (room - 1);
            wider[at] = check_seen[i];
        }

        free(check_seen);
        check_seen      = wider;
        check_seen_room = room;
    }

    size_t at = check_slot(obj, check_seen_room - 1);

    while (check_seen[at] != NULL) {
        if (check_seen[at] == obj) return false;
        at = (at + 1) & (check_seen_room - 1);
    }

    check_seen[at] = obj;
    check_seen_count++;

    return true;
}

static void check_reach(Obj *obj) {
    if (!check_first(obj)) return;

    if (obj->marked != mark_now) check_fail(kind_named(obj->type));

    if (check_todo_count == check_todo_room) {
        size_t room  = check_todo_room == 0 ? 4096 : check_todo_room * 2;
        Obj  **moved = realloc(check_todo, room * sizeof *moved);

        if (moved == NULL) { fprintf(stderr, "[gc] Out of memory to check in.\n"); exit(71); }

        check_todo      = moved;
        check_todo_room = room;
    }

    check_todo[check_todo_count++] = obj;
}

static void check_text(const char *payload) {
    TextHead *head = text_head(payload);

    if ((head->flags & (TEXT_MARK | TEXT_PERM)) != 0) return;

    /* Its first bytes and its flags, which say what it was for. */
    char shown[48];
    size_t n = 0;

    for (; n < sizeof shown - 1 && n < head->size && payload[n] != 0; n++)
        shown[n] = (payload[n] >= 32 && payload[n] < 127) ? payload[n] : '?';
    shown[n] = 0;

    char what[96];
    snprintf(what, sizeof what, "a text '%s' (flags %u, %u bytes)", shown,
             (unsigned)head->flags, (unsigned)head->size);
    check_fail(what);
}

static void incremental_check(void) {
    checking   = true;
    check_from = NULL;
    snprintf(check_where, sizeof check_where, "a root");

    mark_roots();

    while (check_todo_count > 0) {
        check_from = check_todo[--check_todo_count];
        mark_inside(check_from);
    }

    checking = false;

    free(check_seen);
    check_seen       = NULL;
    check_seen_room  = 0;
    check_seen_count = 0;
}

/* ── The sweep after the stop ─────────────────────────────────────────────
 *
 * A collection that came due as the heap grew sweeps in its stop only the
 * segments a carrier is filling; the rest are swept on a thread of the
 * runtime's own once every carrier runs again.  `prism` wrote this (its
 * edit 17) and measured a third of each stop going to the sweep.
 *
 * What it frees, nothing reaches: it was unmarked when marking finished.  What
 * it keeps it does not change.  The segments it walks nobody else touches: a
 * carrier appends only to the one it is filling, which was swept in the stop,
 * and takes another from `obj_roomy`, which is empty until this hands its own
 * over.  Until it has ended no growth makes another collection due; one asked
 * for, or due by text, waits for it first thing in its stop.
 * ALG_SWEEP_LATER=0 sweeps every collection in its stop. */
/* Segments swept at a time after the stop: 64 of a thousand objects each is
   about half a millisecond. */
#define LATER_STEP 64

/* What the heap held when the stop ended, and what the later sweep has freed
   of it since: the next collection is due from their difference, which is
   what is alive.  Read from the heap as it stands when the sweep ends, the
   due point counted what the program made meanwhile as alive, and `growth`
   held 265 MB where a sweep in the stop held 143. */
static int64_t later_alive = 0;

/* Sweeps up to `most` segments, answering the bytes they gave back, which is
   negative. */
static int64_t swept_bytes(size_t most) {
    heap_count();

    int64_t was = alg_heap()->counted;

    sweep_some(most);
    heap_count();

    return alg_heap()->counted - was;
}

#ifdef ALG_CARRIERS
static pthread_mutex_t  later_lock  = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t   later_cond  = PTHREAD_COND_INITIALIZER;
static RegistrySegment *later_work  = NULL;
static bool             later_busy  = false;
static int              later_state = 0;    /* 0 not asked, 1 its thread runs, -1 none */

/* The batches a sweep left this thread holding, put where every carrier takes from. */
static void spares_hand_in(void) {
    for (int band = 0; band < OBJ_CLASSES; band++)
        if (obj_batch[band].head != NULL && pool_put(&obj_pool[band], obj_batch[band].head))
            obj_batch[band] = (SpareBatch){ NULL, 0 };

    for (int band = 0; band < SEQ_CLASSES; band++)
        if (seq_batch[band].head != NULL && pool_put(&seq_pool[band], seq_batch[band].head))
            seq_batch[band] = (SpareBatch){ NULL, 0 };
}

static void *later_main(void *unused) {
    (void)unused;

    for (;;) {
        pthread_mutex_lock(&later_lock);
        while (later_work == NULL) pthread_cond_wait(&later_cond, &later_lock);
        RegistrySegment *work = later_work;
        pthread_mutex_unlock(&later_lock);

        /* In pieces, handing what each frees to the carriers at once: held to
           the end, a program allocating fast took fresh memory meanwhile, and
           `growth` held 277 MB where a sweep in the stop held 142. */
        __atomic_store_n(&sweep_next, work, __ATOMIC_RELEASE);

        int64_t alive = later_alive;
        int64_t began = profiling() ? nanos_now() : 0;

        while (__atomic_load_n(&sweep_next, __ATOMIC_ACQUIRE) != NULL) {
            alive += swept_bytes(LATER_STEP);
            spares_hand_in();
        }

        mark_kept = sweep_kept;
        __atomic_store_n(&collections_live, (int64_t)sweep_kept, __ATOMIC_RELAXED);
        __atomic_store_n(&heap_due, due_after(alive), __ATOMIC_RELAXED);

        if (began != 0) profile_sweep(began, (int64_t)sweep_kept, (int64_t)sweep_freed);

        pthread_mutex_lock(&later_lock);
        later_work = NULL;
        later_busy = false;
        pthread_cond_broadcast(&later_cond);
        pthread_mutex_unlock(&later_lock);
    }

    return NULL;
}

/* Whether a later sweep can be had: its thread made the first time asked. */
static bool later_can(void) {
    if (later_state == 0) {
        const char *set = getenv("ALG_SWEEP_LATER");

        later_state = -1;

        if (set == NULL || strcmp(set, "0") != 0) {
#if !defined(_WIN32)
            /* No signal is for it, as for the helpers (`share_start`). */
            sigset_t all, before;
            sigfillset(&all);
            pthread_sigmask(SIG_SETMASK, &all, &before);
#endif
            pthread_t made;

            if (pthread_create(&made, NULL, later_main, NULL) == 0) {
                pthread_detach(made);
                later_state = 1;
            }
#if !defined(_WIN32)
            pthread_sigmask(SIG_SETMASK, &before, NULL);
#endif
        }
    }

    return later_state > 0;
}

static void later_start(RegistrySegment *work) {
    pthread_mutex_lock(&later_lock);
    later_work = work;
    later_busy = true;
    pthread_cond_broadcast(&later_cond);
    pthread_mutex_unlock(&later_lock);
}

/* Until the later sweep, if one is going, has ended. */
static void later_wait(void) {
    if (later_state <= 0) return;

    pthread_mutex_lock(&later_lock);
    while (later_busy) pthread_cond_wait(&later_cond, &later_lock);
    pthread_mutex_unlock(&later_lock);
}

static void later_step(void) { }
#else
/* With no carriers there is no thread to sweep on, so the program's own sweeps
   `LATER_STEP` segments at each safe point until none are left. */
static bool later_busy  = false;
static int  later_state = 0;

static bool later_can(void) {
    if (later_state == 0) {
        const char *set = getenv("ALG_SWEEP_LATER");

        later_state = set != NULL && strcmp(set, "0") == 0 ? -1 : 1;
    }

    return later_state > 0;
}

static void later_start(RegistrySegment *work) {
    sweep_next = work;
    later_busy = true;
    collect_soon();
}

static void later_end(void) {
    later_busy = false;
    collections_live = (int64_t)sweep_kept;
    heap_due   = due_after(later_alive);
}

static void later_wait(void) {
    if (!later_busy) return;

    later_alive += swept_bytes(SIZE_MAX);
    later_end();
}

/* At a safe point. */
static void later_step(void) {
    if (!later_busy) return;

    later_alive += swept_bytes(LATER_STEP);

    if (sweep_next == NULL) later_end();
    else                    collect_soon();
}
#endif

int32_t alg_collect(void) {
    static bool asked = false;

    if (collect_disabled) return 0;

    int64_t since = nanos_now();

    /* What a profile's line for this stop is made of; no clock is read for it
       unless one is counting. */
    bool    counts  = profiling();
    int64_t p_at    = since, p_stopped = since;
    int64_t p_roots = 0, p_mark = 0, p_sweep = 0, p_text = 0;
    int32_t p_stop  = 0;

#ifdef ALG_CARRIERS
    /* Every other carrier is parked at a safe point from here to `world_go`,
       which is what makes reading their records below sound.

       ⚠️ ASKED FOR UNCONDITIONALLY, because "is anyone else here" CANNOT BE
       ANSWERED AT THIS MOMENT -- somebody can arrive during the answer.  This
       read `carriers_known > 1` and skipped the stop where it was 1, which is
       right until a carrier registers while the sweep is already walking the
       registry: no stop was asked for, so `alg_carrier_stop` is clear, so the
       arriving carrier has nothing to park on and runs beside the collector.
       Its brand-new objects are born `marked = false` and the sweep frees them
       under it.  ThreadSanitizer names it as `alg_collect` writing a mark
       while `alg_list_keep` reads the object.

       What makes the stop cheap rather than the test is `world_stop` itself:
       with nobody else on the roster its wait is already satisfied, so this is
       two uncontended mutex operations against a walk of the whole registry.
       Measured at nothing: `algc --compile compiler/Main.a24` reads
       4.62/4.42/4.43 s before and 4.60/4.40/4.40 after, interleaved.

       ⚠️ AND IT IS WHAT MAKES `alg_carrier_stop` MEAN WHAT ITS NAME SAYS: a
       collection is in progress.  `alg_carrier_enter` parks on it, and a flag
       that is set only when the collector guessed that company existed is a
       flag an arriving carrier cannot trust. */
    world_stop();
#endif

    /* A sweep still going from the last collection ends first: it reads the
       stamps this one is about to move or add to. */
    later_wait();

    if (counts) p_stopped = nanos_now();

    /* Several carriers find one due together, and the rest wait out the
       first's: then it has been done -- or, while one marks, its next slice is
       not due yet. */
    if (only_if_due) {
        bool due = marking_open
                 ? slice_due() || heap_far()
                 : collect_due();

        if (!due) {
#ifdef ALG_CARRIERS
            world_go();
#endif
            return 0;
        }
    }

    /* ⚠️ ASKED HERE RATHER THAN AT THE TOP, because every allocation READS
       these and only this point excludes one.  Above the stop it was a write
       racing every carrier's `obj_spare` -- ThreadSanitizer named `poisoning`
       against `alg_list_keep` -- where here the other carriers are parked.
       It answers the same value every time, so the race could only ever cost
       a withheld body rather than a wrong answer; it is closed because a
       known race that is argued harmless is the one that turns out not to
       be. */
    if (!asked) {
        poisoning      = getenv("ALG_POISON") != NULL;
        text_poisoning = poisoning;
        incremental_checking = getenv("ALG_INCREMENTAL_CHECK") != NULL;
        asked          = true;
    }

    /* ⚠️ A PROGRAM WITH NO OBJECTS STILL HAS TEXT, and gating the whole
       collection on the object registry meant it kept all of it.  Two million
       discarded strings and not one collection: `obj_registry == NULL` was
       the early return, and a program doing nothing but build text allocates
       no object at all. */
    if (!marking_open) {
        mark_now = mark_now == 1 ? 2 : 1;

        if (counts) p_at = nanos_now();

        mark_roots();

        if (counts) p_roots = nanos_now() - p_at;

        p_stop |= STOP_OPENING;

        marking_open = true;
        marking_from = __atomic_load_n(&heap_bytes, __ATOMIC_RELAXED);
        __atomic_store_n(&alg_marking, 1, __ATOMIC_RELAXED);
    }

    /* A slice where growth asked for this one, unless the heap has grown so
       far meanwhile that it should finish now; one stop where a program or an
       interval asked. */
    int64_t deadline = only_if_due && slicing && !heap_far() ? since + slice_budget : 0;
    if (counts) p_at = nanos_now();

    bool    done     = mark_slice(deadline);

    if (counts) p_mark = nanos_now() - p_at;

    if (__atomic_load_n(&mark_short, __ATOMIC_RELAXED)
        || __atomic_load_n(&lost_short, __ATOMIC_RELAXED)) {
        collect_abandon();

        if (counts) profile_stop(since, p_stopped, p_stop | STOP_ABANDONED,
                                 p_roots, p_mark, 0, 0, 0, 0);

        collection_over(since, false);

#ifdef ALG_CARRIERS
        world_go();
#endif

        return 0;
    }

    if (!done) {
        /* What it might make before this was due is the larger of the floor
           and what was alive, which is half of what was due. */
        int64_t room = __atomic_load_n(&heap_due, __ATOMIC_RELAXED) / 2;

        room = (room > collect_floor ? room : collect_floor) / 4;

        __atomic_store_n(&slice_after, nanos_now() + slice_gap, __ATOMIC_RELAXED);
        __atomic_store_n(&slice_grown, __atomic_load_n(&heap_bytes, __ATOMIC_RELAXED) + room,
                         __ATOMIC_RELAXED);

        if (counts) profile_stop(since, p_stopped, p_stop, p_roots, p_mark, 0, 0, 0, 0);

        collection_over(since, false);

#ifdef ALG_CARRIERS
        world_go();
#endif

        return 0;
    }

    /* Nothing left to mark: what is unmarked now is garbage for good.

       What was made while it marked was born marked and lives until the next,
       but most of it is garbage already, and the next is due from what was
       alive when this one began: counted alive, it put each due point further
       out, and `growth` held 208 MB where a collection in one stop held 142. */
    heap_count();

    int64_t born = __atomic_load_n(&heap_bytes, __ATOMIC_RELAXED) - marking_from;

    if (born < 0) born = 0;

    marking_open = false;
    __atomic_store_n(&alg_marking, 0, __ATOMIC_RELAXED);

    if (incremental_checking) incremental_check();

    if (counts) p_at = nanos_now();

    obj_roomy   = NULL;         /* listed again by the sweep */
    sweep_freed = 0;
    sweep_kept  = 0;

    /* Due by growth, the segments no carrier is filling are swept after the
       stop; the rest, and all of one asked for, in it. */
    RegistrySegment *now = NULL, *later = NULL;
    bool sweeps_later = only_if_due && later_can();

    for (RegistrySegment *seg = obj_segments; seg != NULL; seg = seg->next) {
        if (sweeps_later && !seg->filling) { seg->sweep_link = later; later = seg; }
        else                               { seg->sweep_link = now;   now   = seg; }
    }

    sweep_next = now;

    /* What is left to the stop then is a few: swept here alone, not in a round
       the helpers must wake for. */
    if (later != NULL) sweep_part();
    else               sweep_all();

    /* Text is swept after the objects, because an object's slots are what
       marked much of it, and each carrier sweeps its own at its next safe
       point (`text_swept_at`) -- this one included, where growth asked for
       the collection, because its text was 5 to 7 ms of a 9 ms stop with
       1.5 million objects alive.  One asked for is swept here, so `Collect`
       answers with everything of this carrier's swept. */
    if (counts) { p_sweep = nanos_now() - p_at; p_at = nanos_now(); }

    __atomic_fetch_add(&text_cycle, 1, __ATOMIC_RELAXED);
    if (!only_if_due) text_sweep();

#ifdef ALG_CARRIERS
    estates_sweep();
#endif

    if (counts) p_text = nanos_now() - p_at;

    /* What the stop freed, read before a later sweep adds to it. */
    int32_t freed = sweep_freed;

    if (later != NULL) {
        /* No growth makes the next due until the later sweep says where it is. */
        __atomic_store_n(&heap_due, INT64_MAX, __ATOMIC_RELAXED);
        heap_count();
        later_alive = __atomic_load_n(&heap_bytes, __ATOMIC_RELAXED) - born;
        later_start(later);
    } else {
        __atomic_store_n(&collections_live, (int64_t)sweep_kept, __ATOMIC_RELAXED);
        __atomic_store_n(&heap_due,
                         due_after(__atomic_load_n(&heap_bytes, __ATOMIC_RELAXED) - born),
                         __ATOMIC_RELAXED);
    }

    /* Where a sweep goes on after the stop, the counts are its line's: what
       this stop kept and freed is a part of the heap and reads as all of it. */
    if (counts) profile_stop(since, p_stopped, p_stop | STOP_LAST, p_roots, p_mark,
                             p_sweep, p_text,
                             later != NULL ? -1 : (int64_t)sweep_kept, (int64_t)freed);

    collection_over(since, true);

#ifdef ALG_CARRIERS
    world_go();
#endif

    return freed;
}


Value alg_overloads(const char *name) {
    ObjOverloads *set = obj_alloc(sizeof(ObjOverloads), OBJ_OVERLOADS);

    set->name     = name;
    set->entries  = NULL;
    set->count    = 0;
    set->capacity = 0;

    return object((Obj *)set);
}

void alg_overload(Value value, AlgFunction fn, int32_t arity, const char **types) {
    if (!is_obj(value, OBJ_OVERLOADS)) alg_error("Expected an overload set.");

    ObjOverloads *set = (ObjOverloads *)value.obj;

    OverloadEntry *entries = block_take((size_t)(set->count + 1) * sizeof(OverloadEntry));

    if (set->count > 0) {
        memcpy(entries, set->entries, (size_t)set->count * sizeof(OverloadEntry));
        block_recycle(set->entries, (size_t)set->count * sizeof(OverloadEntry));
    }

    entries[set->count].fn    = fn;
    entries[set->count].arity = arity;
    entries[set->count].types = types;

    set->entries = entries;
    set->count++;
    set->capacity = set->count;
}

static Value call_overload(ObjOverloads *set, Value *args, int32_t count) {
    for (int pass = 0; pass < 3; pass++)
        for (int32_t i = 0; i < set->count; i++) {
            OverloadEntry *entry = &set->entries[i];

            if (pass == 2) {
                if (types_absorb(entry->types, entry->arity, args, count)) {
                    Value gathered[ARGS_ROOM(entry->arity)];

                    return entry->fn(NULL, absorb_args(gathered, entry->arity, args, count), entry->arity);
                }

                continue;
            }

            if (entry->arity == count && types_match(entry->types, args, count, pass == 1))
                return entry->fn(NULL, args, count);
        }

    /* COUNTS ONLY WHERE THE SET HOLDS ONE FIXED-ARITY CANDIDATE.  A variadic
       one makes the count ambiguous, since its element type replaced the arity
       check [FUN-005, 0158], and an arity of -1 is a candidate that checks its
       own count. */
    int32_t expected = -1;

    if (set->count == 1 && set->entries[0].arity >= 0
     && variadic_element(set->entries[0].types, set->entries[0].arity) == NULL)
        expected = set->entries[0].arity;

    no_match(NULL, set->name, set->count, expected, count);
}

Value alg_call(Value callee, Value *args, int32_t count) {

    if (is_obj(callee, OBJ_CLASS)) return alg_new(callee, args, count);

    if (is_obj(callee, OBJ_BOUND)) {
        ObjBound *bound = (ObjBound *)callee.obj;

        return invoke_found(bound->method, bound->receiver, args, count);
    }

    if (is_obj(callee, OBJ_OVERLOADS))
        return call_overload((ObjOverloads *)callee.obj, args, count);

    if (is_obj(callee, OBJ_BUILTIN_BOUND)) {
        ObjBuiltinBound *bound = (ObjBuiltinBound *)callee.obj;

        alg_arity(count, bound->arity);
        return alg_invoke(bound->receiver, bound->name, args, count);
    }

    /* An extension call is an ordinary call with the receiver in front, so it
       is taken apart here and everything below applies to it unchanged --
       including selecting among several of one name. */
    if (is_obj(callee, OBJ_EXTENSION)) {
        ObjExtension *bound = (ObjExtension *)callee.obj;

        Value all[ARGS_ROOM(count + 1)];

        return alg_call(bound->target, with_receiver(all, bound->receiver, args, count),
                        count + 1);
    }

    if (!is_obj(callee, OBJ_CLOSURE)) alg_error("Can only call functions and classes.");

    ObjClosure *closure = (ObjClosure *)callee.obj;

    if (should_absorb(closure->types, closure->arity, args, count)) {
        Value gathered[ARGS_ROOM(closure->arity)];

        return closure->fn(closure->cells, absorb_args(gathered, closure->arity, args, count), closure->arity);
    }

    /* An arity of -1 means ANY count, and the callee checks for itself.  It is
       the interpreter's own convention -- Native ('Str', -1) -- and it exists
       here for the same reason: a BUILT-IN held as a value may answer several
       counts, and which ones is the built-in's business rather than this
       function's.  Gathering cannot stand in for it, because a gathered list
       and a single List argument arrive identically and the callee could not
       tell 'Str ([1, 2])' from 'Str (1, 2)'.

       Nothing else emits -1: a subprogram's arity is its parameter count, and a
       variadic one is a gathering TYPE rather than an absent count [FUN-005]. */
    if (closure->arity >= 0) alg_arity(count, closure->arity);

    return closure->fn(closure->cells, args, count);
}

Value alg_call_named(Value callee, Value *args, int32_t count, const char **names) {
    if (!any_named(names, count)) return alg_call(callee, args, count);

    if (is_obj(callee, OBJ_CLASS)) return alg_new_named(callee, args, count, names);

    if (is_obj(callee, OBJ_OVERLOADS)) {
        ObjOverloads *set = (ObjOverloads *)callee.obj;

        for (int32_t i = 0; i < set->count; i++) {
            OverloadEntry *entry = &set->entries[i];
            Value  room[ARGS_ROOM(entry->arity)];
            Value *arranged = arrange_args(room, entry->types, entry->arity, args, count, names);

            if (arranged != NULL) return alg_call(callee, arranged, entry->arity);
        }

        /* AN ARRANGEMENT HAS EXACTLY THE DECLARED ARITY, so a failure here is
           a name no parameter has, one named twice, or a half-filled call --
           never a count.  The name is what to add. */
        no_match(NULL, set->name, 0, -1, count);
    }

    if (is_obj(callee, OBJ_CLOSURE)) {
        ObjClosure *closure = (ObjClosure *)callee.obj;
        Value  room[ARGS_ROOM(closure->arity)];
        Value *arranged = arrange_args(room, closure->types, closure->arity, args, count, names);

        if (arranged == NULL) no_match(NULL, closure->name, 0, -1, count);

        return alg_call(callee, arranged, closure->arity);
    }

    alg_error("A built-in has no named parameters.");
    return alg_nil();
}

Value alg_invoke_named(Value receiver, const char *name, Value *args, int32_t count,
                       const char **names) {
    if (!any_named(names, count)) return alg_invoke(receiver, name, args, count);

    if (is_obj(receiver, OBJ_INSTANCE)) {
        ObjInstance *instance = (ObjInstance *)receiver.obj;

        for (ObjClass *at = instance->klass; at != NULL; at = at->super) {
            for (int32_t i = 0; i < at->method_count; i++) {
                if (alg_stricmp(at->methods[i].name, name) != 0) continue;

                Value  room[ARGS_ROOM(at->methods[i].arity)];
                Value *arranged = arrange_args(room, at->methods[i].types, at->methods[i].arity,
                                               args, count, names);

                if (arranged != NULL)
                    return alg_invoke(receiver, name, arranged, at->methods[i].arity);
            }
        }

        /* A field holding a callable keeps the names, as alg_invoke lets it
           keep the arguments: the parameter names belong to whatever the field
           holds [FUN-016], and only that value can arrange them. */
        int32_t slot = field_slot(instance->klass, name);
        if (slot >= 0) return alg_call_named(instance->slots[slot], args, count, names);

        no_match(((ObjInstance *)receiver.obj)->klass->name, name, 0, -1, count);
    }

    alg_error("A built-in has no named parameters.");
    return alg_nil();
}

Value alg_new_named(Value klass, Value *args, int32_t count, const char **names) {
    if (!any_named(names, count)) return alg_new(klass, args, count);

    if (!is_obj(klass, OBJ_CLASS)) alg_error("Can only call functions and classes.");

    for (ObjClass *at = (ObjClass *)klass.obj; at != NULL; at = at->super) {
        for (int32_t i = 0; i < at->method_count; i++) {
            if (alg_stricmp(at->methods[i].name, "init") != 0) continue;

            Value  room[ARGS_ROOM(at->methods[i].arity)];
            Value *arranged = arrange_args(room, at->methods[i].types, at->methods[i].arity,
                                           args, count, names);

            if (arranged != NULL) return alg_new(klass, arranged, at->methods[i].arity);
        }
    }

    no_match(NULL, ((ObjClass *)klass.obj)->name, 0, -1, count);
}


void alg_push_frame(AlgFrame *frame) {
    frame->previous = alg_stacks()->frames;
    frame->raised   = alg_nil();
    frame->roots    = alg_root_top;
    frame->holds    = alg_hold_top;
    frame->blocking = alg_blocking_depth();
    alg_stacks()->frames          = frame;
}

void alg_pop_frame(void) {
    if (alg_stacks()->frames != NULL) alg_stacks()->frames = alg_stacks()->frames->previous;
}

/* Reports an uncaught raise and stops, with status 70 [ERR-009].
 *
 * STDOUT IS FLUSHED FIRST.  The diagnostic goes to stderr, which is unbuffered,
 * while the program's own output goes to stdout, which is block-buffered the
 * moment it is redirected -- so without this the output was still in its buffer
 * when the diagnostic was written and `exit` flushed it afterwards.  At a
 * terminal nothing looked wrong, because stdout is line-buffered there; piped
 * or redirected, every program appeared to fail BEFORE it had printed
 * anything, and a program's last output before dying is the most useful thing
 * it has.
 *
 * The tree walker and the machine do not reach here for a runtime error -- each
 * has a driver that catches it and reports through ErrorLn [RT-030], which
 * flushes for the same reason and adds the location [ERR-003].  This is the
 * path a COMPILED program takes, and `algc`'s own escaping raises.
 *
 * One function rather than the two sites that used to do this, so a later
 * addition cannot be the one that forgets. */
_Noreturn static void report_uncaught(const char *message) {
    fflush(stdout);

    fprintf(stderr, "Uncaught: %s\n", message);

    exit(70);
}

_Noreturn void alg_raise(Value value) {
    if (alg_stacks()->frames == NULL) {
        /* Rendered BEFORE the flush, because a guest ToString [CLS-009] may
           print on its way to answering -- and what it printed belongs before
           the diagnostic like any other output of the program. */
        const char *text = as_text(value);

        report_uncaught(text);
    }

    AlgFrame *frame = alg_stacks()->frames;
    alg_stacks()->frames = frame->previous;

    frame->raised = value;

    /* Truncated before the jump, because every block between the raise and
       this handler is about to be skipped past and would otherwise leave the
       stack pointing at locals whose frames no longer exist. */
    alg_root_top = frame->roots;
    alg_hold_top = frame->holds;

    /* And every blocking span the raise skipped, for the same reason: a
       `file_error` out of a wrapped `fread` would otherwise leave this carrier
       declared blocking for ever, and the next collection would wait on a
       thread that is already running guest code again. */
    alg_blocking_unwind(frame->blocking);

    ALG_LONGJMP(frame->jump, 1);
}

_Noreturn void alg_error(const char *message) {

    if (alg_stacks()->frames != NULL) {

        alg_raise(alg_string(message));
    }

    report_uncaught(message);
}

static const char *type_name(Value v) {
    switch (v.type) {
        case VAL_NIL:    return "nil";
        case VAL_BOOL:   return "Boolean";
        case VAL_INT:    return "Integer";
        case VAL_DOUBLE: return "Double";
        case VAL_STRING: return "String";
        case VAL_CHAR:   return "Char";
        case VAL_POINTER: return "Pointer";
        case VAL_OBJ:    break;
    }
    switch (v.obj->type) {
        case OBJ_INSTANCE: return ((ObjInstance *)v.obj)->klass->name;

        case OBJ_ENUM:     return ((ObjEnum *)v.obj)->type;

        case OBJ_BIGINT:   return "Integer";

        case OBJ_LIST:     return "List";
        case OBJ_SET:      return "Set";
        case OBJ_STACK:    return "Stack";
        case OBJ_ARRAY:    return "Array";
        case OBJ_MAP:      return "Map";
        case OBJ_FILE:     return "TextFile";
        case OBJ_BUFFER:   return "Buffer";
        case OBJ_COROUTINE: return "Coroutine";

        default: break;
    }
    return "Any";
}

int32_t alg_handler(Value raised, const char **names, int32_t count) {

    if (raised.type == VAL_OBJ && raised.obj->type == OBJ_INSTANCE) {
        for (ObjClass *at = ((ObjInstance *)raised.obj)->klass; at != NULL; at = at->super) {
            for (int32_t i = 0; i < count; i++) {
                if (strcmp(names[i], at->name) == 0) return i;
            }
        }
        return -1;
    }

    const char *name = type_name(raised);
    for (int32_t i = 0; i < count; i++) {
        if (strcmp(names[i], name) == 0) return i;
    }
    return -1;
}

Value alg_nil(void)              { Value v; v.type = VAL_NIL;    v.length = 0; v.integer = 0; return v; }
Value alg_bool(bool b)           { Value v; v.type = VAL_BOOL;   v.length = 0; v.boolean = b; return v; }
Value alg_int(int64_t i)         { Value v; v.type = VAL_INT;    v.length = 0; v.integer = i; return v; }

Value alg_integer(const char *digits) {
    Value       value = alg_int(0);
    const char *at    = digits;
    bool        negative = false;

    if (*at == '-') {
        negative = true;
        at++;
    }

    for (; *at != '\0'; at++)
        value = alg_add(alg_multiply(value, alg_int(10)), alg_int(*at - '0'));

    return negative ? alg_negate(value) : value;
}
Value alg_double(double d)       { Value v; v.type = VAL_DOUBLE; v.length = 0; v.number  = d; return v; }

Value alg_pointer(void *address) {
    Value v;
    v.type    = VAL_POINTER;
    v.length  = 0;
    v.pointer = address;
    return v;
}

/* A Value over a payload this heap already holds. */
static Value text_value(const char *payload, int32_t n, ValueType type) {
    Value v;
    v.type   = type;
    v.length = n;
    v.string = payload;
    return v;
}

/* Copies into the heap, which is where every String the language makes lives.
   The caller's bytes may be scratch, arena, a C literal or another Value's --
   this owes nothing to where they came from. */
static Value text_copy(const char *s, int32_t n, ValueType type) {
    char *payload = text_take(n + 1, 0);

    memcpy(payload, s, (size_t)n);
    payload[n] = '\0';

    return text_value(payload, n, type);
}

Value alg_string_n(const char *s, int32_t n) { return text_copy(s, n, VAL_STRING); }

Value alg_string(const char *s) { return alg_string_n(s, (int32_t)strlen(s)); }

/* ── A literal is interned by its ADDRESS ─────────────────────────────────
   Generated code calls this with a C static whose address is stable for the
   run, so one permanent copy serves every call.  Copying per call would
   replace the leak this heap exists to fix with a worse one, and pointing at
   the compiler's own bytes would put a Value outside the heap, where the
   eight bytes before them are not a header and marking would corrupt
   whatever is there. */
typedef struct { const char *at; const char *payload; int32_t length; } TextLiteral;

static TextLiteral *text_literals = NULL;
static size_t       text_literal_room  = 0;
static size_t       text_literal_count = 0;

/* ⚠️ THE HASH MIXES THE LOW BITS, because that is where the information is.
   Shifting them away assumes distinct literals are eight-byte aligned, and
   `ascii_one` is a [128][2] array whose rows are two bytes apart: every four
   of them collided, and the fallback then answered the wrong TYPE for a
   Char.  Both halves of that cost an afternoon in an earlier attempt. */
static size_t text_literal_slot(const char *s, size_t room) {
    uintptr_t mixed = (uintptr_t)s * (uintptr_t)0x9E3779B97F4A7C15ULL;

    return (size_t)(mixed >> 32) & (room - 1);
}

/* ⚠️ THE TABLE GROWS, and a fixed one was a quiet per-call allocation rather
   than a limit.  A program with more literals than slots fell back to a
   collectable copy at every evaluation of the ones that collided -- correct,
   and paying the cost this table exists to remove.  The compiler has
   thousands of them. */
static void text_literals_grow(void) {
    size_t       room  = text_literal_room < 1024 ? 1024 : text_literal_room * 2;
    TextLiteral *moved = calloc(room, sizeof(TextLiteral));

    if (moved == NULL) alg_error("Out of memory for text.");

    for (size_t at = 0; at < text_literal_room; at++) {
        if (text_literals[at].at == NULL) continue;

        size_t slot = text_literal_slot(text_literals[at].at, room);

        while (moved[slot].at != NULL) slot = (slot + 1) & (room - 1);

        moved[slot] = text_literals[at];
    }

    free(text_literals);

    text_literals     = moved;
    text_literal_room = room;
}

#ifdef ALG_CARRIERS
static pthread_mutex_t literal_lock = PTHREAD_MUTEX_INITIALIZER;
#  define literal_enter() pthread_mutex_lock (&literal_lock)
#  define literal_leave() pthread_mutex_unlock (&literal_lock)
#else
#  define literal_enter() ((void)0)
#  define literal_leave() ((void)0)
#endif

/* ⚠️ THE WHOLE LOOKUP IS UNDER A LOCK, because this table REALLOCS: two carriers
 * meeting a literal neither has interned would otherwise have one grow the array
 * while the other reads it, which is a use-after-free rather than a wrong
 * answer.  The insertion writes three fields, so a reader could also see `.at`
 * matched with `.payload` still NULL and answer a String pointing at nothing.
 *
 * The window is only a literal's FIRST encounter, which is exactly the shape that survives ordinary testing and then
 * fails when several carriers start at once.
 *
 * Holding it across `text_take` is safe and deliberate: the text heap is per
 * carrier and takes no lock of its own, so nothing nests. */
static const char *text_interned_shared(const char *s, int32_t n) {
    literal_enter();

    if (text_literal_count * 2 >= text_literal_room) text_literals_grow();

    size_t slot = text_literal_slot(s, text_literal_room);

    while (text_literals[slot].at != NULL) {
        if (text_literals[slot].at == s && text_literals[slot].length == n) {
            const char *found = text_literals[slot].payload;

            literal_leave();
            return found;
        }

        slot = (slot + 1) & (text_literal_room - 1);
    }

    char *payload = text_take(n + 1, TEXT_PERM);

    memcpy(payload, s, (size_t)n);
    payload[n] = '\0';

    text_literals[slot].at      = s;
    text_literals[slot].payload = payload;
    text_literals[slot].length  = n;
    text_literal_count++;

    literal_leave();

    return payload;
}

/* ⚠️ EACH CARRIER ASKS ITS OWN TABLE FIRST, because the lock above is taken for
 * every literal EVALUATED and not only for one nobody has seen: it made four
 * carriers of string work slower than two.  A payload is permanent and the
 * address a C static's, so an entry never goes stale and a collision only
 * costs the lock it used to cost. */
#define LITERALS_MINE 2048

static ALG_PER_CARRIER TextLiteral literals_mine[LITERALS_MINE];

static const char *text_interned(const char *s, int32_t n) {
    TextLiteral *mine = &literals_mine[text_literal_slot(s, LITERALS_MINE)];

    if (mine->at == s && mine->length == n) return mine->payload;

    const char *payload = text_interned_shared(s, n);

    mine->at      = s;
    mine->length  = n;
    mine->payload = payload;
    return payload;
}

Value alg_literal(const char *s) {
    int32_t n = (int32_t)strlen(s);

    return text_value(text_interned(s, n), n, VAL_STRING);
}

/* The hundred and twenty-eight one-character strings, made once by the
   compiler rather than two bytes at a time forever.

   A Char is a degenerate String -- `is_text` answers true for both, and every
   reader goes through `v.string` -- so a Char has to point at NUL-terminated
   bytes. Nothing says those bytes have to be fresh ones. Two Chars are
   compared with `memcmp` on their bytes and never by the identity of the
   pointer, so every 'a' in a program sharing one pointer cannot be told from
   every 'a' having its own.

   This matters because walking a string is the commonest thing a program does
   and it used to allocate per character: drawing one screen of a game took
   two and a quarter thousand of these a frame, better than three quarters of
   every allocation the process made, none of which the arena ever gave back.

   Non-ASCII still allocates. It is rare, the span varies, and correctness
   there is worth more than the two bytes. */
#define ALG_ONE8(n) {(char)(n),0},   {(char)(n)+1,0}, {(char)(n)+2,0}, {(char)(n)+3,0}, \
                    {(char)(n)+4,0}, {(char)(n)+5,0}, {(char)(n)+6,0}, {(char)(n)+7,0}

static const char ascii_one[128][2] = {
    ALG_ONE8(0),   ALG_ONE8(8),   ALG_ONE8(16),  ALG_ONE8(24),
    ALG_ONE8(32),  ALG_ONE8(40),  ALG_ONE8(48),  ALG_ONE8(56),
    ALG_ONE8(64),  ALG_ONE8(72),  ALG_ONE8(80),  ALG_ONE8(88),
    ALG_ONE8(96),  ALG_ONE8(104), ALG_ONE8(112), ALG_ONE8(120)
};

#undef ALG_ONE8

Value alg_char_value(int32_t code) {

    /* ascii_one is static, so this is the literal path: one permanent block
       per code point, and `ascii_one[code]` is the address it interns on. */
    if (code >= 0 && code < 0x80) {
        return text_value(text_interned(ascii_one[code], 1), 1, VAL_CHAR);
    }

    char one[8];
    int  span = utf8_encode(code, one);

    one[span] = '\0';

    return text_copy(one, span, VAL_CHAR);
}

static bool is_number(Value v) {
    return v.type == VAL_INT || v.type == VAL_DOUBLE || is_obj(v, OBJ_BIGINT);
}

static bool is_text(Value v) {
    return v.type == VAL_STRING || v.type == VAL_CHAR;
}

static int utf8_span(unsigned char lead) {
    if (lead < 0x80)           return 1;
    if ((lead & 0xE0) == 0xC0) return 2;
    if ((lead & 0xF0) == 0xE0) return 3;
    if ((lead & 0xF8) == 0xF0) return 4;
    return 1;
}

static int32_t utf8_decode(const char *at) {
    const unsigned char *p = (const unsigned char *)at;
    int span = utf8_span(*p);

    if (span == 1) return *p;
    if (span == 2) return ((p[0] & 0x1F) << 6)  |  (p[1] & 0x3F);
    if (span == 3) return ((p[0] & 0x0F) << 12) | ((p[1] & 0x3F) << 6)  |  (p[2] & 0x3F);

    return ((p[0] & 0x07) << 18) | ((p[1] & 0x3F) << 12) | ((p[2] & 0x3F) << 6) | (p[3] & 0x3F);
}

static int utf8_encode(int32_t code, char *out) {
    if (code < 0x80)    { out[0] = (char)code; return 1; }

    if (code < 0x800)   { out[0] = (char)(0xC0 | (code >> 6));
                          out[1] = (char)(0x80 | (code & 0x3F)); return 2; }

    if (code < 0x10000) { out[0] = (char)(0xE0 | (code >> 12));
                          out[1] = (char)(0x80 | ((code >> 6) & 0x3F));
                          out[2] = (char)(0x80 | (code & 0x3F)); return 3; }

    out[0] = (char)(0xF0 | (code >> 18));
    out[1] = (char)(0x80 | ((code >> 12) & 0x3F));
    out[2] = (char)(0x80 | ((code >> 6) & 0x3F));
    out[3] = (char)(0x80 | (code & 0x3F));
    return 4;
}

typedef struct {
    const char *text;

    int32_t     bytes;

    int32_t     chars;
    int         ascii;

    int32_t     at_char;
    int32_t     at_byte;
} TextInfo;

#define TEXT_CACHE_SLOTS 64
static ALG_PER_CARRIER TextInfo text_cache[TEXT_CACHE_SLOTS];

/* ⚠️ A LARGE TEXT HAS A TABLE OF ITS OWN, because a small one evicted it. The
   table above is chosen by address, so in a loop reading a big text line by
   line, one Copy in 64 landed in the big text's slot, and the next call
   measured all of it again -- a cost proportional to the lines times the text,
   which is what reading a file with Pos and Copy measured (`prism`'s P-109).
   Measuring a small text again is cheap, and measuring a large one is the cost
   the cache exists to avoid, so small ones cannot reach this table. It is
   searched whole and replaced in turn, since a large text's address is aligned
   by the heap's banding and would map many of them to one slot. */
#define TEXT_LARGE_BYTES 4096
#define TEXT_LARGE_SLOTS 8
static ALG_PER_CARRIER TextInfo text_cache_large[TEXT_LARGE_SLOTS];
static ALG_PER_CARRIER int      text_large_next = 0;

/* The slot an address maps to.  One function, so the cache and the thing that
   invalidates it cannot disagree about where an entry lives -- which they would
   silently, since a wrong slot here is a cache miss rather than a failure. */
static size_t text_info_slot(const char *text) {
    return ((uintptr_t)text >> 4) & (TEXT_CACHE_SLOTS - 1);
}

/* ⚠️ ANY CACHE KEYED ON A TEXT ADDRESS MUST BE DROPPED BY A COLLECTION, which is
   the one thing the text heap changed about an address: while text came from an
   arena that never freed, a pointer identified its bytes for the life of the
   process.  A recycled block breaks that -- a different string of the same byte
   length arrives at the same address and inherits the old one's `ascii`,
   `chars` and resume cursor.

   It surfaced as `algol24.com` D-3: one line in 27,875, a 41-byte ASCII string
   landing where a 41-byte string with two multi-byte characters had been, so
   `Copy` came back exactly two characters short.

   ⚠️ AND BY EVERYBODY'S COLLECTION, NOT ONLY ONE'S OWN.  The entry used to be
   dropped where the block was released, which reaches the cache of the carrier
   doing the releasing and no other: one carrier measured a text another had
   made, the owner collected and used the block again, and the first went on
   answering the old length.  `spike/carriers/lengths.a24`.  So each carrier
   compares a count of collections instead and drops its whole table, which is
   64 entries and refills in as many lookups. */
static ALG_PER_CARRIER size_t text_cache_sweeps = 0;

static void text_cache_renew(void) {
    if (text_cache_sweeps == text_sweeps) return;

    memset(text_cache, 0, sizeof text_cache);
    memset(text_cache_large, 0, sizeof text_cache_large);
    text_cache_sweeps = text_sweeps;
}

/* ── ALG_TEXT_CHECK ───────────────────────────────────────────────────────
   Recomputes what the cache answered and faults where the two disagree.

   ⚠️ IT EXISTS BECAUSE THE WRONG ANSWER IS OTHERWISE INVISIBLE, which is what
   made D-3 cost three wrong guesses.  A stale character count is a plausible
   number: it truncates one line in a megabyte, nothing crashes, and the
   program that notices has to be rendering enough text to hit the
   coincidence.  This turns the class into a fault at the moment the cache
   lies, which is the same thing `ALG_POISON=1` does for a released object
   body -- and it is what printed `cached(ascii=0 chars=39)
   real(ascii=1 chars=41)` in one run after reading had failed.

   It costs nothing when off: one `getenv` per cache HIT, which is already the
   path that does no work. */
static bool text_checking = false;
static bool text_checking_asked = false;

static void text_info_check(const TextInfo *entry, const char *text, int32_t bytes) {
    int     ascii = 1;
    int32_t chars = 0;

    for (int32_t at = 0; at < bytes; at++)
        if ((unsigned char)text[at] >= 0x80) { ascii = 0; break; }

    if (ascii) chars = bytes;
    else {
        size_t at = 0;
        while (at < (size_t)bytes) { at += (size_t)utf8_span((unsigned char)text[at]); chars++; }
    }

    if (ascii == entry->ascii && chars == entry->chars) return;

    fprintf(stderr,
            "[text] A CACHED LENGTH IS STALE: %p, %d bytes -- cached "
            "(ascii=%d chars=%d), really (ascii=%d chars=%d).\n"
            "       A recycled block kept an earlier string's answer.\n",
            (const void *)text, bytes, entry->ascii, entry->chars, ascii, chars);
    abort();
}

static TextInfo *text_info(const char *text, int32_t bytes) {
    TextInfo *entry = &text_cache[text_info_slot(text)];

    text_cache_renew();

    if (bytes >= TEXT_LARGE_BYTES) {
        entry = NULL;

        for (int i = 0; i < TEXT_LARGE_SLOTS && entry == NULL; i++)
            if (text_cache_large[i].text == text && text_cache_large[i].bytes == bytes)
                entry = &text_cache_large[i];

        if (entry == NULL) {
            entry = &text_cache_large[text_large_next];
            text_large_next = (text_large_next + 1) % TEXT_LARGE_SLOTS;
            entry->text = NULL;
        }
    }

    if (entry->text == text && entry->bytes == bytes) {
        if (!text_checking_asked) {
            text_checking       = getenv("ALG_TEXT_CHECK") != NULL;
            text_checking_asked = true;
        }

        if (text_checking) text_info_check(entry, text, bytes);

        return entry;
    }

    int ascii = 1;

    const unsigned char *p = (const unsigned char *)text;
    size_t at = 0;

    for (; at + 8 <= (size_t)bytes; at += 8) {
        uint64_t chunk;
        memcpy(&chunk, p + at, 8);

        if (chunk & 0x8080808080808080ULL) { ascii = 0; break; }
    }
    if (ascii) {
        for (; at < (size_t)bytes; at++) if (p[at] >= 0x80) { ascii = 0; break; }
    }

    int32_t chars;

    if (ascii) chars = bytes;
    else {
        chars = 0;
        for (size_t i = 0; i < (size_t)bytes; chars++) i += (size_t)utf8_span(p[i]);
    }

    entry->text    = text;
    entry->bytes   = bytes;
    entry->chars   = chars;
    entry->ascii   = ascii;
    entry->at_char = 0;
    entry->at_byte = 0;
    return entry;
}

static int32_t utf8_count(const char *text, int32_t bytes) {
    return text_info(text, bytes)->chars;
}

/* The byte where character `index` starts.

   ⚠️ THE CURSOR MOVES FROM WHICHEVER OF THREE PLACES IS NEAREST: the start, the
   end, or where the last answer was. It used to walk forward from the cursor or
   else from the start, so `Copy (Text, From, 50)` -- which leaves the cursor at
   From + 50 -- walked from character 0 on the next call at From, and a loop of
   Copies cost the square of the text. UTF-8 steps backward as well as forward,
   since a continuation byte is 10xxxxxx and no other byte is. `prism`'s P-109,
   measured by `algol24-library`. */
static int32_t utf8_offset(const char *text, int32_t bytes, int32_t index) {
    TextInfo *entry = text_info(text, bytes);

    if (entry->ascii) return index;

    int32_t behind = entry->at_char - index;
    int32_t after  = entry->chars - index;

    if (behind < 0) behind = -behind;

    if (index < behind || after < behind) {
        if (index <= after) { entry->at_char = 0;            entry->at_byte = 0; }
        else                { entry->at_char = entry->chars; entry->at_byte = bytes; }
    }

    while (entry->at_char < index) {
        entry->at_byte += utf8_span((unsigned char)text[entry->at_byte]);
        entry->at_char++;
    }
    while (entry->at_char > index) {
        do entry->at_byte--; while (((unsigned char)text[entry->at_byte] & 0xC0) == 0x80);
        entry->at_char--;
    }
    return entry->at_byte;
}

/* How many characters a run of bytes holds: every byte but a continuation byte
   starts one.

   ⚠️ IT MUST NOT ASK THE CACHE, which it did and which made every Pos cost the
   whole text. The cache is keyed on an address and a byte length, so asking
   about the bytes BEFORE a match -- the same address, a shorter length -- put
   that prefix in the slot where the whole text's entry was, and the next call
   measured all of the text again. */
static int32_t utf8_chars_in(const char *text, int32_t bytes) {
    int32_t chars = 0;

    for (int32_t at = 0; at < bytes; at++)
        if (((unsigned char)text[at] & 0xC0) != 0x80) chars++;

    return chars;
}

static bool is_double_arithmetic(Value a, Value b) {
    return a.type == VAL_DOUBLE || b.type == VAL_DOUBLE;
}

static double as_double(Value v) {
    if (is_obj(v, OBJ_BIGINT)) return big_to_double((ObjBigInt *)v.obj);

    return v.type == VAL_DOUBLE ? v.number : (double)v.integer;
}

static const char *as_text(Value v);

static const char *as_text_len(Value v, int32_t *length) {
    if (is_text(v)) { *length = v.length; return v.string; }

    const char *text = as_text(v);
    *length = (int32_t)strlen(text);
    return text;
}

static Value concat(Value a, Value b) {
    int32_t left_len, right_len;

    const char *left  = as_text_len(a, &left_len);
    const char *right = as_text_len(b, &right_len);

    int32_t need = left_len + right_len;

    /* ⚠️ EXTENDED IN PLACE ONLY WHERE NOTHING ELSE HAS, which is what the
       tail pair records.  A block's own header says how much room it has, so
       capacity needs no tracking -- but room alone is not permission: two
       concatenations from one left operand would both write into the same
       slack and the first answer would silently change under the second.
       Being the last text written is what rules that out. */
    if (is_text(a) && left_len > 0
        && a.string == alg_stacks()->text_tail_text
        && a.length == alg_stacks()->text_tail_len
        && (uint32_t)(need + 1) <= text_size_of(a.string)) {

        char *end = (char *)a.string + left_len;

        memcpy(end, right, (size_t)right_len);
        end[right_len] = '\0';

        alg_stacks()->text_tail_len = need;
        return text_value(a.string, need, VAL_STRING);
    }

    /* Doubling is what keeps repeated `+` linear: the slack is what the
       in-place extension above writes into.  The heap bands a size anyway,
       so the floor is the smallest band rather than a number of its own. */
    char *result = text_take(need + 1 < 32 ? 32 : (need + 1) * 2, 0);

    memcpy(result, left, (size_t)left_len);
    memcpy(result + left_len, right, (size_t)right_len);
    result[need] = '\0';

    alg_stacks()->text_tail_text = result;
    alg_stacks()->text_tail_len  = need;

    return text_value(result, need, VAL_STRING);
}

static bool defines_operator(Value a, const char *op) {
    return has_method(a, op, 1);
}

static Value apply_operator(Value a, const char *op, Value b) {
    Value args[1];
    args[0] = b;

    return alg_invoke(a, op, args, 1);
}

Value alg_add(Value a, Value b) {
    if (defines_operator(a, "+")) return apply_operator(a, "+", b);

    if ((a.type == VAL_CHAR && is_number(b)) || (is_number(a) && b.type == VAL_CHAR))
        alg_error("A Char and a number cannot be added; use Succ or Str.");

    if (is_text(a) || is_text(b)) return concat(a, b);

    if (is_number(a) && is_number(b)) {
        if (is_double_arithmetic(a, b)) return alg_double(as_double(a) + as_double(b));

        if (is_bigint(a) || is_bigint(b))
            return big_value(big_add_signed(as_big(a), as_big(b)));

        int64_t result;
        if (__builtin_add_overflow(a.integer, b.integer, &result))
            return big_value(big_add_signed(as_big(a), as_big(b)));

        return alg_int(result);
    }
    alg_error("Operands must be two numbers, or two strings.");
    return alg_nil();
}

Value alg_subtract(Value a, Value b) {
    if (defines_operator(a, "-")) return apply_operator(a, "-", b);

    if (a.type == VAL_CHAR && b.type == VAL_CHAR)
        return alg_int(utf8_decode(a.string) - utf8_decode(b.string));

    if ((a.type == VAL_CHAR && is_number(b)) || (is_number(a) && b.type == VAL_CHAR))
        alg_error("A Char and a number cannot be subtracted; use Pred.");

    if (!is_number(a) || !is_number(b)) alg_error("Operands must be numbers.");
    if (is_double_arithmetic(a, b)) return alg_double(as_double(a) - as_double(b));

    if (is_bigint(a) || is_bigint(b))
        return big_value(big_sub_signed(as_big(a), as_big(b)));

    int64_t result;
    if (__builtin_sub_overflow(a.integer, b.integer, &result))
        return big_value(big_sub_signed(as_big(a), as_big(b)));

    return alg_int(result);
}

Value alg_multiply(Value a, Value b) {
    if (defines_operator(a, "*")) return apply_operator(a, "*", b);

    if (!is_number(a) || !is_number(b)) alg_error("Operands must be numbers.");
    if (is_double_arithmetic(a, b)) return alg_double(as_double(a) * as_double(b));

    if (is_bigint(a) || is_bigint(b))
        return big_value(big_mul(as_big(a), as_big(b)));

    int64_t result;
    if (__builtin_mul_overflow(a.integer, b.integer, &result))
        return big_value(big_mul(as_big(a), as_big(b)));

    return alg_int(result);
}

/* '/' is real division whatever it divides, so two Integers still answer a
   Double and a zero divisor answers Infinity rather than raising.  'div' and
   'mod' below are the Integer pair, and they are the ones that raise. */
Value alg_divide(Value a, Value b) {
    if (defines_operator(a, "/")) return apply_operator(a, "/", b);

    if (!is_number(a) || !is_number(b)) alg_error("Operands must be numbers.");

    return alg_double(as_double(a) / as_double(b));
}

Value alg_div_int(Value a, Value b) {
    if (defines_operator(a, "div")) return apply_operator(a, "div", b);

    if (!is_integer(a) || !is_integer(b)) alg_error("div expects Integers.");

    if (is_bigint(a) || is_bigint(b)) {
        ObjBigInt *x = as_big(a);
        ObjBigInt *y = as_big(b);

        if (y->count == 0) alg_error("Division by zero.");

        ObjBigInt *quotient;
        ObjBigInt *remainder;
        mag_divmod(x, y, &quotient, &remainder);

        quotient->negative = x->negative != y->negative;
        return big_value(quotient);
    }

    if (b.integer == 0) alg_error("Division by zero.");

    if (a.integer == INT64_MIN && b.integer == -1)
        return big_value(big_negate_of(as_big(a)));

    return alg_int(a.integer / b.integer);
}

/* The bitwise operators [EXP-023], [EXP-024].

   ⚠️ THE SAME ALGORITHM AS THE INTERPRETER'S, deliberately.  Interpreter.a24
   carries Combined, Complement, ShiftedLeft and ShiftedRight written in
   arithmetic, and these mirror them step for step so that the two can be read
   against each other.  They are two implementations of one rule, which the
   corpus running every case under both processors is what keeps honest.

   The fast path is where all the real work happens: two machine words combine
   with the hardware's own operation, because two's complement is what the
   hardware already does.  The slow path is what the unbounded model means --
   it walks the bits, and runs only when an operand has outgrown a word. */

static bool int_negative(Value v) {
    return is_bigint(v) ? ((ObjBigInt *)v.obj)->negative : v.integer < 0;
}

/* 0 or -1: a value whose every higher bit repeats forever. */
static bool bit_settled(Value v) {
    return v.type == VAL_INT && (v.integer == 0 || v.integer == -1);
}

/* The low bit, for a negative value as well.  'mod' follows the dividend's
   sign, so the second fold is what makes this the bit rather than the
   remainder. */
static int bit_low(Value v) {
    Value two = alg_int(2);

    return (int)alg_mod(alg_add(alg_mod(v, two), two), two).integer;
}

/* Halved and FLOORED, which is one step of an arithmetic shift: 'div'
   truncates toward zero, so the low bit comes off first. */
static Value bit_halved(Value v) {
    return alg_div_int(alg_subtract(v, alg_int(bit_low(v))), alg_int(2));
}

static int bit_of(char op, int a, int b) {
    if (op == '&') return a && b;
    if (op == '|') return a || b;

    return a != b;
}

static void both_integers(Value a, Value b, const char *spelling) {
    if (is_integer(a) && is_integer(b)) return;

    char message[48];
    snprintf(message, sizeof message, "%s expects Integers.", spelling);
    alg_error(message);
}

static Value bit_combine(char op, Value a, Value b, const char *spelling) {
    both_integers(a, b, spelling);

    if (a.type == VAL_INT && b.type == VAL_INT) {
        if (op == '&') return alg_int(a.integer & b.integer);
        if (op == '|') return alg_int(a.integer | b.integer);

        return alg_int(a.integer ^ b.integer);
    }

    Value result = alg_int(0);
    Value place  = alg_int(1);
    Value x      = a;
    Value y      = b;

    while (!(bit_settled(x) && bit_settled(y))) {
        if (bit_of(op, bit_low(x), bit_low(y)))
            result = alg_add(result, place);

        x     = bit_halved(x);
        y     = bit_halved(y);
        place = alg_multiply(place, alg_int(2));
    }

    /* Every remaining bit of each operand is now that operand's sign bit,
       forever -- and ones from this place up is exactly minus this place. */
    if (bit_of(op, x.integer == -1, y.integer == -1))
        result = alg_subtract(result, place);

    return result;
}

/* Two to a non-negative power, by doubling.  alg_multiply promotes on overflow,
   so this grows into a bignum of its own accord [EXP-007]. */
static Value power_of_two(int64_t count) {
    if (count < 63) return alg_int((int64_t)1 << count);

    Value result = alg_int(1);
    Value two    = alg_int(2);

    for (int64_t i = 0; i < count; i++) result = alg_multiply(result, two);

    return result;
}

/* A shift count has to fit a machine word, and that is not a width creeping
   back in: a count of 2^63 asks for an exabyte of bits and can never be
   satisfied, so refusing it is better than running out of memory slowly. */
static int64_t shift_count(Value b) {
    if (int_negative(b)) alg_error("A shift count cannot be negative.");
    if (is_bigint(b))    alg_error("A shift count must fit a machine word.");

    return b.integer;
}

Value alg_bit_and(Value a, Value b) {
    if (defines_operator(a, "&")) return apply_operator(a, "&", b);

    return bit_combine('&', a, b, "&");
}

Value alg_bit_or(Value a, Value b) {
    if (defines_operator(a, "|")) return apply_operator(a, "|", b);

    return bit_combine('|', a, b, "|");
}

Value alg_bit_xor(Value a, Value b) {
    if (defines_operator(a, "^")) return apply_operator(a, "^", b);

    return bit_combine('^', a, b, "^");
}

/* Inverting every bit of a two's complement value, and its infinite leading
   run with them, is the same as negating and stepping down once -- for a value
   of any size, which is why this needs no loop. */
Value alg_bit_not(Value a) {
    if (has_method(a, "~", 0)) return alg_invoke(a, "~", NULL, 0);

    if (!is_integer(a)) alg_error("~ expects an Integer.");

    return alg_subtract(alg_negate(a), alg_int(1));
}

/* A NATIVE SHIFT WHERE BOTH OPERANDS ARE MACHINE INTEGERS, which is what the
   arithmetic below the fast paths costs a generic multiplication a bit to do.
   An Integer is unbounded [LEX-018], so the general case has to be arithmetic
   -- but a value that fits a machine word and a count that keeps it there is
   the ordinary case, and a program packing fields into one Integer does
   nothing else: prism's octree reads a node with '(V >> 47) & 0xFF' and found
   alg_multiply the busiest function in the game.  P-15. */
_Static_assert ((-1 >> 1) == -1, ">> on a negative Integer must be arithmetic.");

Value alg_shift_left(Value a, Value b) {
    if (defines_operator(a, "<<")) return apply_operator(a, "<<", b);

    both_integers(a, b, "<<");

    int64_t count = shift_count(b);

    /* A left shift that would overflow still GROWS, so the native answer is
       taken only where the multiplication it stands in for does not carry. */
    if (a.type == VAL_INT && count < 63) {
        int64_t product;

        if (!__builtin_mul_overflow(a.integer, (int64_t)1 << count, &product))
            return alg_int(product);
    }

    return alg_multiply(a, power_of_two(count));
}

Value alg_shift_right(Value a, Value b) {
    if (defines_operator(a, ">>")) return apply_operator(a, ">>", b);

    both_integers(a, b, ">>");

    int64_t count = shift_count(b);

    /* Shifting a machine integer past its own width leaves the leading run a
       two's complement value repeats forever: 0, or -1 for a negative. */
    if (a.type == VAL_INT) {
        if (count >= 63) return alg_int(a.integer < 0 ? -1 : 0);

        return alg_int(a.integer >> count);
    }

    Value step = power_of_two(count);

    if (!int_negative(a)) return alg_div_int(a, step);

    /* Floored rather than truncated, which for a negative value means biasing
       before dividing -- so -7 >> 1 is -4 where -7 div 2 is -3 [EXP-024]. */
    return alg_div_int(alg_subtract(a, alg_subtract(step, alg_int(1))), step);
}

Value alg_negate(Value a) {

    if (has_method(a, "-", 0)) return alg_invoke(a, "-", NULL, 0);

    if (is_bigint(a)) return big_value(big_negate_of(as_big(a)));

    if (a.type == VAL_INT) {

        int64_t result;
        if (__builtin_sub_overflow(0, a.integer, &result))
            return big_value(big_negate_of(as_big(a)));

        return alg_int(result);
    }
    if (a.type == VAL_DOUBLE) return alg_double(-a.number);

    alg_error("Operand must be a number.");
    return alg_nil();
}

static bool compares_as_char(Value a) {
    return a.type == VAL_CHAR;
}

static int char_order(Value a, Value b) {
    if (b.type != VAL_CHAR) alg_error("Operands must be numbers.");

    int32_t left  = utf8_decode(a.string);
    int32_t right = utf8_decode(b.string);

    return left < right ? -1 : (left > right ? 1 : 0);
}

static bool compares_as_text(Value a, Value b) {
    return is_text(a) && is_text(b) && !(a.type == VAL_CHAR && b.type == VAL_CHAR);
}

static int method_order(Value a, Value b) {
    Value args[1];
    args[0] = b;

    Value answer = alg_invoke(a, "Compare", args, 1);

    if (!is_number(answer)) alg_error("Compare must answer an Integer.");

    if (alg_truthy(alg_less(answer, alg_int(0))))    return -1;
    if (alg_truthy(alg_greater(answer, alg_int(0)))) return  1;

    return 0;
}

static int text_order(Value a, Value b) {
    const char *left  = a.string;
    const char *right = b.string;

    int32_t la = utf8_count(a.string, a.length);
    int32_t lb = utf8_count(b.string, b.length);
    int32_t n  = la < lb ? la : lb;

    for (int32_t i = 0; i < n; i++) {
        int32_t x = utf8_decode(left);
        int32_t y = utf8_decode(right);

        if (x != y) return x < y ? -1 : 1;

        left  += utf8_span((unsigned char)*left);
        right += utf8_span((unsigned char)*right);
    }

    return la < lb ? -1 : (la > lb ? 1 : 0);
}

Value alg_greater(Value a, Value b) {
    if (compares_as_char(a) && b.type == VAL_CHAR)
        return alg_bool(char_order(a, b) > 0);

    if (compares_as_text(a, b)) return alg_bool(text_order(a, b) > 0);

    if (has_method(a, "Compare", 1)) return alg_bool(method_order(a, b) > 0);

    if (compares_as_char(a)) return alg_bool(char_order(a, b) > 0);

    if (!is_number(a) || !is_number(b)) alg_error("Operands must be numbers.");
    if (is_double_arithmetic(a, b)) return alg_bool(as_double(a) > as_double(b));
    if (is_bigint(a) || is_bigint(b)) return alg_bool(big_compare(a, b) > 0);
    return alg_bool(a.integer > b.integer);
}

Value alg_greater_equal(Value a, Value b) {
    if (compares_as_char(a) && b.type == VAL_CHAR)
        return alg_bool(char_order(a, b) >= 0);

    if (compares_as_text(a, b)) return alg_bool(text_order(a, b) >= 0);

    if (has_method(a, "Compare", 1)) return alg_bool(method_order(a, b) >= 0);

    if (compares_as_char(a)) return alg_bool(char_order(a, b) >= 0);

    if (!is_number(a) || !is_number(b)) alg_error("Operands must be numbers.");
    if (is_double_arithmetic(a, b)) return alg_bool(as_double(a) >= as_double(b));
    if (is_bigint(a) || is_bigint(b)) return alg_bool(big_compare(a, b) >= 0);
    return alg_bool(a.integer >= b.integer);
}

Value alg_less(Value a, Value b) {
    if (compares_as_char(a) && b.type == VAL_CHAR)
        return alg_bool(char_order(a, b) < 0);

    if (compares_as_text(a, b)) return alg_bool(text_order(a, b) < 0);

    if (has_method(a, "Compare", 1)) return alg_bool(method_order(a, b) < 0);

    if (compares_as_char(a)) return alg_bool(char_order(a, b) < 0);

    if (!is_number(a) || !is_number(b)) alg_error("Operands must be numbers.");
    if (is_double_arithmetic(a, b)) return alg_bool(as_double(a) < as_double(b));
    if (is_bigint(a) || is_bigint(b)) return alg_bool(big_compare(a, b) < 0);
    return alg_bool(a.integer < b.integer);
}

Value alg_less_equal(Value a, Value b) {
    if (compares_as_char(a) && b.type == VAL_CHAR)
        return alg_bool(char_order(a, b) <= 0);

    if (compares_as_text(a, b)) return alg_bool(text_order(a, b) <= 0);

    if (has_method(a, "Compare", 1)) return alg_bool(method_order(a, b) <= 0);

    if (compares_as_char(a)) return alg_bool(char_order(a, b) <= 0);

    if (!is_number(a) || !is_number(b)) alg_error("Operands must be numbers.");
    if (is_double_arithmetic(a, b)) return alg_bool(as_double(a) <= as_double(b));
    if (is_bigint(a) || is_bigint(b)) return alg_bool(big_compare(a, b) <= 0);
    return alg_bool(a.integer <= b.integer);
}

static bool equals(Value a, Value b) {
    if (is_number(a) && is_number(b)) {
        if (is_double_arithmetic(a, b)) return as_double(a) == as_double(b);
        if (is_bigint(a) || is_bigint(b)) return big_compare(a, b) == 0;
        return a.integer == b.integer;
    }

    /* TEXT COMPARES AS TEXT, which is the pair above for Char and String
       [VAL-010]. A Char and a one-character String are the same character
       written two ways: ordering already treats them as one [VAL-014], and a
       Char widens to a String at every assignment context [VAR-004], so the
       direction was never in doubt -- equality was the one place it was
       withheld. A multi-byte character is covered by comparing the bytes:
       '<emoji>' and Str ('<emoji>') hold the same ones. */
    if (is_text(a) && is_text(b))
        return a.length == b.length
            && memcmp(a.string, b.string, (size_t)a.length) == 0;

    if (a.type != b.type) return false;

    switch (a.type) {
        case VAL_NIL:    return true;
        case VAL_BOOL:   return a.boolean == b.boolean;
        case VAL_POINTER: return a.pointer == b.pointer;
        case VAL_STRING:
        case VAL_CHAR:   return a.length == b.length
                             && memcmp(a.string, b.string, (size_t)a.length) == 0;

        case VAL_OBJ:    return a.obj == b.obj;
        default:         return false;
    }
}

static bool strict_equals(Value a, Value b) {
    if (is_number(a) && is_number(b)) {
        if (a.type == VAL_DOUBLE && b.type == VAL_DOUBLE
            && isnan(a.number) && isnan(b.number)) return true;

        return equals(a, b);
    }

    /* The same text rule, because membership IS equality [VAL-013] -- a Map
       holding a key reached by `=` must be reachable by Contains, and
       hash_value folds the two tags together so they land in one bucket. */
    if (is_text(a) && is_text(b))
        return a.length == b.length
            && memcmp(a.string, b.string, (size_t)a.length) == 0;

    if (a.type != b.type) return false;

    switch (a.type) {
        case VAL_NIL:    return true;
        case VAL_BOOL:   return a.boolean == b.boolean;
        case VAL_POINTER: return a.pointer == b.pointer;
        case VAL_INT:
        case VAL_DOUBLE: return false;
        case VAL_STRING:
        case VAL_CHAR:   return a.length == b.length
                             && memcmp(a.string, b.string, (size_t)a.length) == 0;
        case VAL_OBJ:    return a.obj == b.obj;
    }
    return false;
}

Value alg_equal(Value a, Value b)     { return alg_bool(equals(a, b)); }
Value alg_not_equal(Value a, Value b) { return alg_bool(!equals(a, b)); }
Value alg_not(Value a)                { return alg_bool(!alg_truthy(a)); }

bool alg_truthy(Value v) {

    if (v.type == VAL_NIL)  return false;
    if (v.type == VAL_BOOL) return v.boolean;
    if (v.type == VAL_INT)  return v.integer != 0;

    if (is_obj(v, OBJ_ENUM)) return ((ObjEnum *)v.obj)->ordinal != 0;

    return true;
}

#define POSITIONAL_MIN (-3)
#define POSITIONAL_MAX 7

static const char *render_double(const char *scientific) {
    bool negative = (*scientific == '-');
    if (negative) scientific++;

    const char *marker = strchr(scientific, 'e');
    if (marker == NULL) alg_error("Malformed double.");

    char digits[24];
    size_t count = 0;
    for (const char *p = scientific; p < marker; p++) {
        if (*p != '.') digits[count++] = *p;
    }
    digits[count] = '\0';

    int exponent = atoi(marker + 1);

    char out[64];
    size_t i = 0;
    if (negative) out[i++] = '-';

    if (exponent >= POSITIONAL_MIN && exponent < POSITIONAL_MAX) {
        if (exponent < 0) {

            out[i++] = '0';
            out[i++] = '.';
            for (int zero = 0; zero < -exponent - 1; zero++) out[i++] = '0';

            memcpy(out + i, digits, count);
            i += count;
        }
        else {
            size_t whole = (size_t)exponent + 1;

            if (count <= whole) {

                memcpy(out + i, digits, count);
                i += count;

                for (size_t zero = count; zero < whole; zero++) out[i++] = '0';

                out[i++] = '.';
                out[i++] = '0';
            }
            else {
                memcpy(out + i, digits, whole);
                i += whole;

                out[i++] = '.';
                memcpy(out + i, digits + whole, count - whole);
                i += count - whole;
            }
        }
    }
    else {
        out[i++] = digits[0];
        out[i++] = '.';

        if (count > 1) {
            memcpy(out + i, digits + 1, count - 1);
            i += count - 1;
        }
        else {
            out[i++] = '0';
        }
        i += (size_t)snprintf(out + i, sizeof out - i, "E%d", exponent);
    }
    out[i] = '\0';

    char *result = render_alloc(i + 1);
    memcpy(result, out, i + 1);

    return result;
}

static const char *alg_double_text(double value) {
    if (isnan(value)) return "NaN";
    if (isinf(value)) return value < 0 ? "-Infinity" : "Infinity";

    char scientific[40];
    snprintf(scientific, sizeof scientific, "%.0e", value);

    for (int precision = 1; precision <= 17; precision++) {
        if (strtod(scientific, NULL) == value) break;
        snprintf(scientific, sizeof scientific, "%.*e", precision, value);
    }
    return render_double(scientific);
}

typedef struct {
    char   *text;
    size_t  length;
    size_t  capacity;
} Builder;

static void builder_append(Builder *b, const char *text) {
    size_t added = strlen(text);

    if (b->length + added + 1 > b->capacity) {
        size_t capacity = b->capacity < 32 ? 32 : b->capacity;
        while (b->length + added + 1 > capacity) capacity *= 2;

        char *grown = render_alloc(capacity);
        if (b->length > 0) memcpy(grown, b->text, b->length);

        b->text     = grown;
        b->capacity = capacity;
    }
    memcpy(b->text + b->length, text, added + 1);
    b->length += added;
}

static const char *collection_text(Value v) {
    Builder b = { NULL, 0, 0 };

    if (!is_sequence(v) && v.obj->type != OBJ_MAP) {
        char message[64];
        snprintf(message, sizeof message,
                 "A value of object kind %d has no text form.", (int)v.obj->type);

        alg_error(message);
    }

    builder_append(&b, "[");

    if (v.obj->type != OBJ_MAP) {
        ObjSeq *seq = (ObjSeq *)v.obj;

        for (int32_t i = 0; i < seq->count; i++) {
            if (i > 0) builder_append(&b, ", ");
            builder_append(&b, as_text(seq->items[i]));
        }
    }
    else {
        ObjMap *map = (ObjMap *)v.obj;

        for (int32_t i = 0; i < map->count; i++) {
            if (i > 0) builder_append(&b, ", ");

            builder_append(&b, as_text(map->entries[i].key));
            builder_append(&b, ":");
            builder_append(&b, as_text(map->entries[i].value));
        }
    }
    builder_append(&b, "]");

    return b.text;
}

/* ── Rendering a number costs nothing now ─────────────────────────────────
   `as_text` rendered an Integer into `arena_alloc(24)`, and the arena never
   frees -- so `Str (N)` in a loop leaked 23 bytes a call for the life of the
   process, which was the whole of `strint`'s growth.

   Its answer is always consumed at once: printed, memcpy'd by `concat`, or
   copied by `alg_str`.  So a rotating set of buffers serves it, and nothing
   is allocated at all.

   ⚠️ FOUR, AND TWO IS THE MOST ANY CALLER HOLDS -- `concat` keeps a left and
   a right, and `AssertEqual` a pair.  Both of those pairs come from text
   rather than numbers, and TEXT NEVER USES SCRATCH: it answers the value's
   own bytes, which are durable.  The FFI's marshalling holds up to eight at
   once and is guarded by `is_text` for the same reason.

   ⚠️ SO A CALLER MUST NOT KEEP ONE.  `alg_str` copies before answering a
   Value, because the Value outlives the next four renders. */

/* The four buffers a number renders into, held through a POINTER so that an
   execution can be given its own set by exchanging one word.

   Holding the array directly would make `alg_execution_swap` copy
   TEXT_SCRATCH * TEXT_SCRATCH_ROOM bytes each way -- 256 in, 256 out -- on a
   switch measured in tens of nanoseconds, which would roughly double it. The
   indirection is paid only where a number is rendered, which is not a path
   anything hot reads: `as_text` on an Integer, once per render.

   The main execution's set is a static of its own, so a program that never
   makes a coroutine allocates nothing extra and the pointer is settled before
   `main` runs.

   ⚠️ AND IT IS PER CARRIER, WHICH IT WAS NOT AND COST A WRONG ANSWER IN A PURE
   COMPUTATION.  Every carrier's main execution begins with a null pointer and
   took THIS set, so two carriers rendering a number at once wrote into the same
   four buffers: `Str (I)` came back holding digits another carrier had just
   put there, so `'pool ' + Str (I)` was a different LENGTH and a sum of lengths
   disagreed with itself -- in both directions, since the digits may be shorter
   or longer.  `algol24-library` measured it as L-13, 10 to 16 wrong in 320 jobs
   on 8 carriers, and it is independent of collection because it is a plain race
   on a static: ALG_COLLECT_EVERY=0 reproduces as readily as 1.

   A carrier owning its own set is the same answer as its own text heap and its
   own four caches, and costs TEXT_SCRATCH * TEXT_SCRATCH_ROOM -- 256 bytes --
   per carrier.  A coroutine still gets a set of its own on top, as before. */
static ALG_PER_CARRIER char text_scratch_main[TEXT_SCRATCH][TEXT_SCRATCH_ROOM];

static char *next_scratch(void) {
    if (alg_stacks()->text_scratch == NULL) alg_stacks()->text_scratch = text_scratch_main;

    char *buffer = alg_stacks()->text_scratch[alg_stacks()->text_scratch_at];

    alg_stacks()->text_scratch_at = (alg_stacks()->text_scratch_at + 1) % TEXT_SCRATCH;

    return buffer;
}

/* ---- Per-execution state ------------------------------------------------ */


/* Exchanges the running execution's state with the one held in `with`.
 *
 * One function for both directions, because a switch away and a switch back
 * are the same operation from opposite sides -- which is what makes it
 * impossible for the two halves to disagree about what is swapped.  A member
 * added to the struct and forgotten here is the failure this shape prevents.
 */
void alg_execution_swap(AlgExecution *with) {
    /* What becomes the running record is read by no slice from here on. */
    if (__atomic_load_n(&alg_marking, __ATOMIC_RELAXED)) remember_execution(with);

    AlgExecution held = *with;

    *with            = *alg_stacks();
    *alg_stacks()    = held;
}

/* ---- Coroutines -------------------------------------------------------- */


/* The coroutine on the stack now, or NULL for the main execution.
 *
 * ⚠️ A PLAIN GLOBAL IS RIGHT HERE for the reason the switched state is: one
 * execution runs at a time.  It becomes per-carrier when carriers do, which is
 * the same change and the same bill.
 *
 * ⚠️ AND IT IS THE ONE OF THESE THREE INSIDE THE PLATFORM GATE, because only
 * the switch reads it: `closing` and `close_answered` below are set or read
 * by code outside, so they stay out.  A build without a switch has nothing on
 * any stack but the main execution, and leaving this out there is the
 * difference between a clean build and `-Wunused-variable`. */
/* ⚠️ THE COROUTINE BOOKKEEPING IS PER CARRIER, AND WAS PROCESS-WIDE UNTIL THE
 * HANDOVER NEEDED IT NOT TO BE.  Each of the four below is a statement about
 * ONE execution -- which coroutine is running on it, which one it is closing,
 * whether that close was answered, which one it is about to start -- and
 * the comment on what was then `closing_co` already said "THIS execution's Yield" while the
 * storage said otherwise.  One carrier's `Yield` would have walked another's
 * resumer chain, which is a wrong answer rather than a crash.
 *
 * It was reachable the moment two carriers could each resume a coroutine, so it
 * is a prerequisite for the handover rather than a consequence of it.  The cost
 * is nothing by this subsystem's own measurement: a qualifier read once per
 * function is free where six separate lookups cost +16%. */
#ifdef ALG_COROUTINES
static ALG_PER_CARRIER ObjCoroutine *running = NULL;
#endif

/* Whether a close is ANSWERED by the yield it interrupts rather than raised
   at it.
 *
 * ⚠️ A RAISE IS A C UNWIND, which is the right unwind for two of the three
 * processors and the wrong one for the third.  The tree walker evaluates
 * recursively and compiled code IS C, so a guest's `finally` is a C frame
 * between the `Yield` and the body and a `longjmp` runs every one of them.
 * The bytecode machine's guest frames are its own arrays and its `finally`
 * blocks are bytecode, so the same `longjmp` leaves the dispatch loop
 * entirely and skips all of them -- `Close` reported success having run
 * nothing.  So the runtime says what happened and each back end unwinds the
 * stack it actually has.
 *
 * It is a property of the PROCESS and not of a raise, which is what makes a
 * plain flag right where a close needs to name an execution: either the
 * machine is the processor running guest code here or it is not, and
 * nothing else in its binary yields.  `alg_answer_close` is how it says so,
 * and it is the same shape `UseCDispatch` already has one layer up. */
/* ⚠️ AND SO IT IS NOT PER CARRIER, which it was on the line below that sentence.
 * The machine says it once, on whichever carrier makes the first coroutine, so
 * every other carrier's copy stayed false and a close there was raised rather
 * than answered: `Close` ran no `finally` and reported success.  Main was no
 * safer than the rest -- an offloaded body that made the first coroutine left
 * main's own closes broken. */
static bool close_answered = false;

ALG_EXPORTED void alg_answer_close(void) {
    __atomic_store_n(&close_answered, true, __ATOMIC_RELAXED);
}

/* The value a close's unwind carries.  Forward, because the yield path raises
   it and sits above the definition. */
static Value close_sentinel(void);

/* What a yield's switch came back to: nothing gave way because there was no
   resumer, an ordinary resume, or a close asking this execution to unwind.
   Three answers rather than a Boolean and a flag, so the one function that
   switches stacks says everything it knows and nothing reads `closing`
   afterwards. */
#define CO_GAVE_ALONE   0
#define CO_GAVE_RESUMED 1
#define CO_GAVE_CLOSING 2

static int32_t coroutine_gave(Value value);

/* ⚠️ ABOVE THE PLATFORM GATE, because the three members below it are NOT
   gated and a build without a switch has to compile.  It is a type check and
   a diagnostic -- nothing platform-specific -- and having it inside meant
   `alg_coroutine_close`, `_current` and `_done` called a function that did
   not exist there: four errors from MinGW, on the one platform this
   repository cannot build locally. */
/* The receiver of every coroutine member, checked.
 *
 * A program reaches these through `Resume`, `Current`, `Done` and `Close` on a
 * value it was handed, so a value of some other kind has to be named rather
 * than reinterpreted -- the same shape `as_buffer` uses, and for the same
 * reason: a cast here would read a coroutine's fields out of a List.
 */
static ObjCoroutine *as_coroutine(Value v, const char *what) {
    if (!is_obj(v, OBJ_COROUTINE)) {
        char message[96];
        snprintf(message, sizeof message, "Only a Coroutine has '%s'.", what);
        alg_error(message);
    }

    return (ObjCoroutine *)v.obj;
}

#ifdef ALG_COROUTINES

/* The coroutine a switch is about to enter for the first time.
 *
 * A fresh stack's frame carries a return address and nothing else -- there is
 * no register the trampoline could portably read an argument out of, the frame
 * being written by C and popped by assembly.  So the one being started is left
 * here and taken by the trampoline on its own stack.  Safe for the same reason
 * `running` is, and set immediately before the switch that consumes it. */
static ALG_PER_CARRIER ObjCoroutine *starting = NULL;

static void coroutine_trampoline(void);

/* ⚠️ WINDOWS KEEPS THE RUNNING STACK'S BOUNDS IN THE THREAD ENVIRONMENT BLOCK,
 * and that is the piece a register shuffle alone does not buy.
 *
 * x86-64 unwinding there is TABLE-DRIVEN: a `longjmp` out of msvcrt unwinds,
 * and the unwinder validates each frame it walks against the TEB's
 * `StackBase` and `StackLimit`.  This runtime raises with `setjmp`/`longjmp`
 * and the trampoline installs a floor frame on the coroutine's own stack, so
 * every raise inside a coroutine jumps between frames the TEB does not
 * describe unless it is told.  Telling it is what `CreateFiber` does for you,
 * and it is three stores.
 *
 * ⚠️ WRITTEN TO THE DOCUMENTED BEHAVIOUR AND NOT YET SEEN TO BE NECESSARY,
 * which is the honest state of it.  The Windows step resumes, closes and
 * raises out of a coroutine and passes WITH this; nobody has run the variant
 * without it to watch that fail, so whether MinGW's `setjmp` reaches the
 * validating path -- it has more than one implementation, and the builtin
 * form does not unwind at all -- is unmeasured.  Three stores on a switch is
 * not worth a round of CI to remove, but the claim above is the ABI's rather
 * than this repository's, and a reader should know which.
 *
 * ITS OWN INVERSE, as `alg_execution_swap` is: it reads what the TEB holds,
 * writes this execution's in, and leaves what it read behind -- so one call
 * serves a switch away and a switch back.
 *
 * `DeallocationStack` is deliberately left alone.  It is what the OS frees and
 * grows a real thread's stack from, and this mapping is ours to free; writing
 * it would invite the operating system to manage memory it did not reserve.
 */
static void coroutine_bounds_swap(ObjCoroutine *co) {
#if defined(_WIN32) && defined(ALG_COROUTINES)
    NT_TIB *tib = (NT_TIB *)NtCurrentTeb();

    void *held_high = tib->StackBase;
    void *held_low  = tib->StackLimit;

    tib->StackBase  = co->stack_high;
    tib->StackLimit = co->stack_low;

    co->stack_high  = held_high;
    co->stack_low   = held_low;
#else
    (void)co;
#endif
}

/* Reserving the region a coroutine's stack lives in, per operating system.
 *
 * Split from the frame the switch pops, which is the same arithmetic
 * everywhere: an architecture decides what a frame holds and an operating
 * system decides how memory with a guard page under it is asked for, and
 * those are different questions.
 */
#if defined(_WIN32)

static bool coroutine_region_make(ObjCoroutine *co) {
    SYSTEM_INFO about;

    GetSystemInfo(&about);

    size_t page  = (size_t)about.dwPageSize;
    size_t bytes = (size_t)ALG_STACK_ROOM + page;

    /* ⚠️ COMMITTED RATHER THAN MERELY RESERVED, and that is the one place this
       costs more than the POSIX path.  `mmap` commits a page when a page is
       touched, so a coroutine that nests shallowly costs the pages it uses --
       which is what makes ten thousand suspended ones hold 339 MB.  Windows
       faults on reserved-but-uncommitted memory instead and grows a real
       thread's stack with armed guard pages, so a stack of our own must either
       commit its whole reservation or carry that growth scheme itself.
       Committing is taken here: it is CHARGE rather than residency -- the
       pages stay untouched and out of the working set -- but the charge is
       against RAM plus pagefile, so ALG_STACK_ROOM per coroutine bounds how
       many a Windows program may have, where on POSIX nothing does. Carrying
       the guard-page scheme is the way to close that, and it is its own piece
       of work with its own measurement. */
    char *region = VirtualAlloc(NULL, bytes, MEM_RESERVE | MEM_COMMIT,
                                PAGE_READWRITE);

    if (region == NULL) return false;

    /* The lowest page, which a stack grows down into last.
       ⚠️ PAGE_NOACCESS RATHER THAN PAGE_GUARD, which is the trap here: a guard
       page is ARMED ONCE and then behaves as ordinary memory, so the second
       overflow would be silent corruption of whatever the mapping sits above
       -- the failure this page exists to prevent. */
    DWORD was = 0;

    if (!VirtualProtect(region, page, PAGE_NOACCESS, &was)) {
        VirtualFree(region, 0, MEM_RELEASE);
        return false;
    }

    co->region       = region;
    co->region_bytes = bytes;
    co->stack_high   = region + bytes;
    co->stack_low    = region + page;

    return true;
}

static void coroutine_region_free(ObjCoroutine *co) {
    /* Zero and MEM_RELEASE, which is what frees a whole reservation; a size
       there is what MEM_DECOMMIT takes and this is not that. */
    if (co->region != NULL) VirtualFree(co->region, 0, MEM_RELEASE);
}

#else

static bool coroutine_region_make(ObjCoroutine *co) {
    long   page  = sysconf(_SC_PAGESIZE);
    size_t bytes = (size_t)ALG_STACK_ROOM + (size_t)page;

    char *region = mmap(NULL, bytes, PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    if (region == MAP_FAILED) return false;

    /* The lowest page, which a stack grows down into last. */
    if (mprotect(region, (size_t)page, PROT_NONE) != 0) {
        munmap(region, bytes);
        return false;
    }

    co->region       = region;
    co->region_bytes = bytes;
    co->stack_high   = region + bytes;
    co->stack_low    = region + (size_t)page;

    return true;
}

static void coroutine_region_free(ObjCoroutine *co) {
    if (co->region != NULL) munmap(co->region, co->region_bytes);
}

#endif

/* Whether this is built with AddressSanitizer. */
#if defined(__SANITIZE_ADDRESS__)
#  define ALG_ADDRESS_CHECKED 1
#elif defined(__has_feature)
#  if __has_feature(address_sanitizer)
#    define ALG_ADDRESS_CHECKED 1
#  endif
#endif

#if defined(ALG_ADDRESS_CHECKED)
extern void __asan_unpoison_memory_region(void const volatile *, size_t);
#endif

static bool coroutine_stack_make(ObjCoroutine *co) {
    if (!coroutine_region_make(co)) return false;

    /* AddressSanitizer marks the edges of every frame's locals, and unmapping a
       stack does not take its marks away.  A frame nobody returned from leaves
       them, so the next stack at this address was reported as overrun. */
#if defined(ALG_ADDRESS_CHECKED)
    __asan_unpoison_memory_region(co->stack_low,
        (size_t)((char *)co->stack_high - (char *)co->stack_low));
#endif

    /* The frame a switch will pop: every callee-saved register zero, and the
       return slot holding the trampoline, so the switch's own `ret` enters it
       on this stack.  Aligned down to sixteen, which every architecture here
       requires of the stack pointer. */
    char *top = (char *)co->stack_high;

    top = (char *)((uintptr_t)top & ~(uintptr_t)15);

    void **frame = (void **)(top - ALG_SWITCH_FRAME);
    for (int i = 0; i < ALG_SWITCH_FRAME / (int)sizeof(void *); i++) frame[i] = NULL;
    frame[ALG_SWITCH_RETURN_SLOT] = (void *)coroutine_trampoline;

    co->sp = frame;
    return true;
}

static void coroutine_stack_free(ObjCoroutine *co) {
    coroutine_region_free(co);

    co->region     = NULL;
    co->sp         = NULL;
    co->stack_high = NULL;
    co->stack_low  = NULL;
}


/* Where a coroutine's body begins, on its own stack.
 *
 * It never returns: falling off the end of the body is a switch back that is
 * never switched to again, so the loop after it exists only to make a resume
 * of a finished coroutine impossible to get wrong -- the state says DONE and
 * `alg_coroutine_resume` declines before any switch, but a bug there lands
 * here rather than running off the end of a stack.
 */
static void coroutine_trampoline(void) {
    ObjCoroutine *co = starting;

    starting = NULL;

    /* ⚠️ A RAISE CROSSES THE SWITCH BY BEING CARRIED, NEVER JUMPED.  A
       `longjmp` from this stack into the resumer's is undefined -- the frame
       it would land in belongs to another stack -- so an uncaught raise is
       caught HERE, recorded on the object, and raised again by Resume on the
       resumer's own stack.  The frame this installs is the floor of this
       execution's chain, which is also what makes `frames` per-execution
       meaningful: a raise inside a coroutine cannot see its resumer's
       handlers, because they are not on this chain. */
    AlgFrame floor;

    alg_push_frame(&floor);

    if (ALG_SETJMP(floor.jump) == 0) {
        alg_call(co->body, NULL, 0);

        alg_pop_frame();
    }
    else if (!alg_closing(floor.raised)) {
        alg_losing(co->raised);
        co->raised = floor.raised;
        co->blew   = true;
    }
    /* A close's unwind is SWALLOWED here, which is what keeps `Close` from
       raising at whoever called it: the cleanups have run, the execution is
       over, and the sentinel has nowhere else to be. */

    co->state   = CO_DONE;
    alg_losing(co->current);
    co->current = alg_nil();

    for (;;) alg_stack_switch(&co->sp, co->resume_sp);
}

/* Runs a coroutine until its next `Yield` or its end.  Answers whether it
 * gave way rather than finished, which is `Resume`'s own Boolean [the
 * proposal's §1].
 */
bool alg_coroutine_resume(Value v) {
    ObjCoroutine *co = as_coroutine(v, "Resume");

    if (co->state == CO_DONE)    return false;
    if (co->state == CO_RUNNING) alg_error("A coroutine cannot resume itself.");

    if (co->state == CO_FRESH) starting = co;

    co->resumer = running;
    running     = co;
    co->state   = CO_RUNNING;

    /* The execution's own roots, holds and frames go into the globals BEFORE
       the stack switch, and come back after it, because generated code on
       either stack reads them as plain globals.  The exchange is its own
       inverse, which is why one call serves both directions.
       The stack bounds the operating system was told go the same way, for the
       reason `coroutine_bounds_swap` gives, and sit here so that the two
       exchanges cannot drift apart. */
    alg_execution_swap(&co->own);
    coroutine_bounds_swap(co);

    alg_stack_switch(&co->resume_sp, co->sp);

    coroutine_bounds_swap(co);
    alg_execution_swap(&co->own);

    running = co->resumer;

    /* Carried, not jumped: now that the machine is the resumer's again, the
       raise continues on this stack as though it had happened here. */
    if (co->blew) {
        co->blew = false;

        alg_raise(co->raised);
    }

    return co->state != CO_DONE;
}

/* Gives way to whoever resumed this execution, and answers whether there WAS
 * one.
 *
 * ⚠️ THE ANSWER IS WHAT MAKES A WAITING VERB POSSIBLE WITHOUT AN IMPORT.  The
 * question is not *is there a scheduler* but *am I, at this call site, on
 * something that can give way* -- and those differ in the case that matters:
 * a library's `Delay` is called from inside a thread AND from the main program
 * in one run, and must give way in the first and sleep in the second.  A
 * global predicate answers one thing for both.
 */
static int32_t coroutine_gave(Value value) {
    ObjCoroutine *co = running;

    if (co == NULL) return CO_GAVE_ALONE;

    /* ⚠️ A CLEANUP THE CLOSE IS RUNNING MAY NOT GIVE WAY, and answering left a
       half-closed execution.  There is nothing to give way TO: the close is
       already on its way out, so a `Yield` in a cleanup switched back to
       whoever called `Close`, which then reported success over a coroutine
       suspended part way through its own cleanups with `Done` false.  Both
       processors agreed about that, which is why no comparison caught it. */
    if (co->closing) alg_error("A coroutine cannot yield while closing.");

    alg_losing(co->current);
    co->current = value;
    co->state   = CO_SUSPENDED;

    alg_stack_switch(&co->sp, co->resume_sp);

    /* Resumed.  Whoever resumed us has already put the globals back to this
       execution's own, so there is nothing to restore here. */
    co->state = CO_RUNNING;

    /* ⚠️ A CLOSE ARRIVES HERE, AS THE ANSWER TO THE YIELD IT INTERRUPTED.
       Unwinding from the point the execution actually stopped is the whole
       reason `Close` resumes rather than discarding the stack: a cleanup can
       only run on the stack that opened it.

       Said and not done: how it unwinds is the back end's, which is what
       `close_answered` decides one level up. */
    return co->closing ? CO_GAVE_CLOSING : CO_GAVE_RESUMED;
}

#else  /* no stack switch for this platform */

bool alg_coroutine_resume(Value v) {
    (void)v;
    alg_error("Coroutines are not available in this build.");
}

static int32_t coroutine_gave(Value value) {
    (void)value;
    return CO_GAVE_ALONE;
}

#endif /* ALG_COROUTINES */

/* The two shapes a program writes, and the one place a close becomes either a
 * raise or an answer.
 *
 * Separate entry points per count rather than one variadic, because the
 * built-in tables are keyed on name AND count -- the same reason `Str` has
 * three.  A bare `Yield ()` hands over nil, which is what makes it an
 * iteration carrying nothing to a `for ... in` that is walking this
 * coroutine, and a scheduler turn to a scheduler.
 *
 * ⚠️ THE MARK IS WHAT A PROCESSOR THAT ANSWERS GETS BACK, and it is the same
 * value `alg_closing` recognises -- so the one that raises and the one that
 * answers are carrying the same thing and a handler asks one question either
 * way.  A program never sees it: a raise replaces the yield's answer where
 * the back end raises, and the machine turns it into a raise of its own
 * before the next instruction runs.
 */
static Value gave_way(Value value) {
    int32_t how = coroutine_gave(value);

    if (how == CO_GAVE_CLOSING) {
        if (!__atomic_load_n(&close_answered, __ATOMIC_RELAXED)) alg_raise(close_sentinel());

        return close_sentinel();
    }

    return alg_bool(how == CO_GAVE_RESUMED);
}

/* Makes a coroutine over a callable, without entering it.
 *
 * Nothing runs until the first `Resume`, which is what lets a program make one
 * and hand it somewhere else before anything happens.
 */
Value alg_coroutine(Value body) {
#ifndef ALG_COROUTINES
    (void)body;
    alg_error("Coroutines are not available in this build.");
#else
    ObjCoroutine *co = obj_alloc(sizeof(ObjCoroutine), OBJ_COROUTINE);

    co->body      = body;
    co->current   = alg_nil();
    co->raised    = alg_nil();
    co->blew      = false;
    co->state     = CO_FRESH;
    co->closing   = false;
    co->counted   = 0;
    co->resumer   = NULL;
    co->region     = NULL;
    co->sp         = NULL;
    co->resume_sp  = NULL;
    co->stack_high = NULL;
    co->stack_low  = NULL;

    /* A fresh execution owns nothing yet: its roots and holds grow on first
       use exactly as the main execution's did, and its scratch is the block
       inside this object -- which is why `text_scratch` is a pointer and why
       a switch costs a word rather than 256 bytes. */
    co->own.coroutine       = (Obj *)co;
    co->own.root_stack      = NULL;
    co->own.root_top        = 0;
    co->own.root_room       = 0;
    co->own.holds           = NULL;
    co->own.hold_top        = 0;
    co->own.hold_room       = 0;
    co->own.frames          = NULL;
    co->own.renders         = NULL;
    co->own.render_count    = 0;
    co->own.render_room     = 0;
    co->own.text_tail_text  = NULL;
    co->own.text_tail_len   = 0;
    co->own.text_scratch    = co->scratch;
    co->own.text_scratch_at = 0;
    co->own.tick            = 0;

    if (!coroutine_stack_make(co)) alg_error("A coroutine's stack could not be reserved.");

    co->counted = COROUTINE_BYTES;
    heap_grew(co->counted);

    Value v;
    v.type   = VAL_OBJ;
    v.length = 0;
    v.obj    = (Obj *)co;

    return v;
#endif
}

/* Whether the raise now travelling is a `Close`'s unwind rather than a value
 * the program raised.
 *
 * ⚠️ EVERY HANDLER MUST DECLINE ONE AND EVERY `finally` MUST RUN, which is a
 * new kind of control flow: [STM-020] makes a runtime error catchable and
 * [STM-017]/[STM-018] describe handler selection with no notion of something
 * unselectable.  Python had to stop `GeneratorExit` inheriting from
 * `Exception` for the same reason.
 *
 * ⚠️ AND THE RUNTIME CANNOT ENFORCE IT ALONE, which is why this is a question
 * rather than a mechanism.  `alg_handler` answers which arm matched, and a
 * CATCH-ALL is not one of its names -- [STM-019]'s arm is the `else` the
 * emitter writes, downstream of anything this could refuse.  So each back end
 * asks this at the head of its handler chain and re-raises; the cleanup then
 * runs on the path it already runs on.
 */
/* The value a close's unwind carries, which is how a handler knows to decline
 * one.
 *
 * ⚠️ IT IS THE VALUE AND NOT A MODE, and a mode was wrong in a way worth
 * recording.  `alg_closing()` first answered "is a close in progress", which
 * made EVERY handler decline for the duration -- including the ones the tree
 * walker uses as ordinary control flow.  `IsCallable` asks whether a value has
 * an arity by reading it and catching the failure; `NameOfClass` asks for a
 * class name the same way.  With a mode, those caught nothing and re-raised,
 * so a coroutine's own cleanup unwound part way through: the cleanup began,
 * its first call tried to ask whether the callee was callable, and that
 * question became the unwind continuing.  The output was a close that reported
 * success and ran nothing.
 *
 * Asking about the VALUE makes it per-raise: a question the cleanup asks
 * carries its own raise, which is not this one, so it is caught as it always
 * was.  A program cannot forge this -- a Pointer is only ever a value in a
 * build with foreign calls [TYP-017], and this one's address belongs to the
 * runtime -- and it never escapes, being swallowed at the floor frame the
 * trampoline installed. */
static int close_signal;

static Value close_sentinel(void) {
    Value v;

    v.type    = VAL_POINTER;
    v.length  = 0;
    v.pointer = &close_signal;

    return v;
}

bool alg_closing(Value raised) {
    return raised.type == VAL_POINTER && raised.pointer == &close_signal;
}

/* Ends a suspended coroutine, running its cleanups.
 *
 * Answers whether it was closed here -- false where it had already finished,
 * which makes `Close` safe to call twice and safe to call on a coroutine that
 * ran to its end.
 */
bool alg_coroutine_close(Value v) {
    ObjCoroutine *co = as_coroutine(v, "Close");

    if (co->state == CO_DONE)    return false;
    if (co->state == CO_RUNNING) alg_error("A coroutine cannot close itself.");

    /* Never entered, so there is nothing on its stack to unwind and no
       cleanup it could have opened.  Freeing the mapping is the whole of it. */
    if (co->state == CO_FRESH) {
        handoff_forget (v);

        co->state = CO_DONE;
#ifdef ALG_COROUTINES
        coroutine_stack_free(co);
#endif
        return true;
    }

    /* Suspended: resume it NAMED as the one closing, so its own `Yield`
       unwinds instead of answering while another execution's still answers.
       The mark travels its frame chain -- every handler declining, every
       cleanup running -- and is swallowed at the floor frame the trampoline
       installed, which is what keeps a close from surfacing to whoever called
       it.

       ⚠️ THE MARK IS ON THE COROUTINE AND NEVER COMES OFF.  It was a pointer to
       whichever was closing, saved and put back around the resume, and a
       cleanup that raised jumped past the putting back -- leaving an address
       that a later coroutine could be made at, whose first `Yield` was then
       refused [DEF-42].  Forgetting it as the body was released closed that for
       the carrier doing the releasing, the pointer being one per carrier.  A
       mark on the body goes when the body does.  And a cleanup that drives or
       closes a different coroutine has nothing to disturb. */
    /* Forgotten BEFORE the unwind, because a cleanup may raise and that raise
       replaces the close [STM-025] -- so anything after the resume below is on
       the happy path only.  `handoff_forget` is idempotent and a coroutine that
       was never parked is simply not found. */
    handoff_forget (v);

    co->closing = true;

    alg_coroutine_resume(v);

    return true;
}

/* Runs a parked callable ON THE CALLING CARRIER, and says what happened.
 *
 *   0  returned   it came back
 *   2  raised     a raise escaped it; reported, and the carrier is free again
 *
 * ⚠️ IT CALLS RATHER THAN RESUMING, AND THE FIRST DESIGN RESUMED A COROUTINE
 * FROM C.  That was measured wrong: `alg_coroutine_resume` exchanges the HOST's
 * execution record -- roots, holds, frames, renders -- but the machine keeps
 * TEN ARRAYS of its own per execution and exchanges them in `Vm.a24`'s own
 * `Resume`, and the tree walker keeps its environment and exchanges that in
 * `Switching`/`Switched`.  A C-side resume goes around both, so the work ran on
 * the carrier using the RESUMER's slots and overwrote them: a local of main's
 * came back holding another value's bytes, under the machine, silently.
 *
 * This runtime's own rule, one layer along -- three processors, three
 * currencies, one defect, so ask what each keeps outside the C stack before
 * trusting a switch.  A carrier therefore starts GUEST code, and whatever
 * resuming happens is the guest's own, in the processor's own terms.
 *
 * ⚠️ AND A RAISE MUST NOT CROSS BACK INTO C.  `alg_call` unwinds by longjmp, so
 * the frame below is what stops it at the shim rather than at a `setjmp` that
 * does not exist above a shim's thread.  A carrier's entry point should guard
 * itself; this reports what escaped rather than swallowing it. */
ALG_EXPORTED int32_t alg_carrier_call (int64_t handle) {
    int32_t slot = (int32_t)handle - 1;

    Value work;

    /* ⚠️ CLAIMED UNDER THE LOCK AND REPORTED OUTSIDE IT.  The slot stays LIVE
       across the run, which the machine's entry depends on -- see below -- so
       this copies the work out rather than taking the slot. */
    if (!handoff_claimed (slot, &work))
        alg_error ("That handle names no handed-off work.");

    /* ⚠️ ONLY COMPILED WORK CAN BE RUN FROM HERE, and the reason is narrower
     * than "per-carrier state".  `alg_call` runs what the HOST can call, which
     * is a compiled subprogram; the machine's callable is a `VmClosure` and the
     * tree walker's an `ObjFunction`, and both are guest INSTANCES of those
     * processors' own classes -- so each needs its own processor to run its own
     * work, not this runtime.
     *
     * A first version of this said "or run it on the machine", which was wrong:
     * the machine has per-carrier stacks now and still cannot be entered from
     * here.  It needs an entry point of its own, the shape `alg_answer_close`
     * and `INSTANCE_RENDERER` already use -- a hook the machine registers and
     * this calls.  Until that exists the honest answer names the one processor
     * that works.
     *
     * Recognised by the work being a guest instance, because `alg_call` would
     * otherwise answer `Can only call functions and classes.` and send a reader
     * looking for a bad callable rather than a processor that cannot oblige. */
    if (is_obj (work, OBJ_INSTANCE)) {
        /* ⚠️ OFFERED RATHER THAN LOOKED UP, because `dlfcn.h` is included under
         * ALG_FFI alone: this runtime cannot resolve a symbol by name in a
         * default build, and must not depend on the machine existing at all,
         * being what every compiled program links.  So the machine offers its
         * entry at start-up and this remembers it -- and a compiled program,
         * which offers none, falls through to the refusal below with the work
         * it cannot run. */
        if (vm_enters_handoff != NULL) {
            /* ⚠️ FREED AFTER THE ENTRY RETURNS, not before.  The entry asks
               `alg_handed` for the work by the same handle, so releasing the
               slot first answered `That handle names no handed-off work.` about
               work that was sitting right there. */
            int32_t how = vm_enters_handoff (handle);

            handoff_release (slot);

            return how;
        }

        /* ⚠️ ANSWERED RATHER THAN RAISED, and it was raised until a consumer
         * measured what that costs.  A raise here unwinds through the foreign
         * frame into whatever guest `try` surrounds the call, so the natural
         * carrier loop -- enter, call, leave -- LOSES ITS LEAVE and the carrier
         * stays on the roster for ever: `alg_carrier_enter` and
         * `alg_carrier_leave` are the only writers of it, so nothing else puts
         * it back.  That is the same shape as the raise out of the work this
         * release closed, one door along, and on the processor someone trying
         * carriers for the first time will naturally point a loop at.
         *
         * 3 rather than a negative or a reuse of 2: a caller testing the answer
         * for truth reads any non-zero as "raised", which is survivable, where
         * a negative would read as "runnable" to a caller testing `!= 0`.
         * algol24-library wrote exactly that test against `alg_carrier_runnable`
         * and showed what a third value does to callers already written. */
        return 3;
    }

    AlgFrame frame;

    alg_push_frame (&frame);

    if (ALG_SETJMP (frame.jump) == 0) {
        alg_call (work, NULL, 0);

        alg_pop_frame ();

        handoff_release (slot);

        return 0;
    }

    /* The raising arm does not pop: the raise did that on its way here, which
       is the shape every emitted `try` has. */
    handoff_release (slot);

    if (alg_closing (frame.raised)) alg_raise (frame.raised);

    alg_stderr_line (alg_add (alg_string ("Uncaught on a carrier: "),
                              alg_str (frame.raised)));

    return 2;
}

/* Which carrier the caller is, or -1 where it is not one.
 *
 * ⚠️ IT EXISTS SO THAT A PROCESSOR KEEPING STATE OF ITS OWN CAN REFUSE RATHER
 * THAN CORRUPT.  The machine's ten arrays are module-level variables, which are
 * one set for the process -- so guest bytecode running on a second carrier
 * would use the first's slots.  `Vm.a24` records the carrier that owns its
 * stacks and compares, which turns a silent wrong answer into a named refusal
 * until the machine owns a set per carrier. */
ALG_EXPORTED int32_t alg_carrier_slot (void) {
    return carrier_slot;
}

Value alg_yield(Value value) { return gave_way(value); }
Value alg_yielded(void)      { return gave_way(alg_nil()); }

/* The two a program reads off a coroutine [the proposal's §1]. */
Value alg_coroutine_current(Value v) { return as_coroutine(v, "Current")->current; }
bool  alg_coroutine_done(Value v)    { return as_coroutine(v, "Done")->state == CO_DONE; }

/* Saying that a stack overflowed, rather than dying on the guard page without
 * a word and taking the program's own output with it.
 *
 * ⚠️ THE OUTPUT IS THE POINT, and `report_uncaught` above already carries this
 * lesson for the other way out: stdout is fully buffered the moment it is
 * redirected, so a program that dies on a signal has never printed anything
 * that a pipe can see.  A four-hundred-frame recursion inside a coroutine
 * printed NOTHING -- not even a `WriteLn` that had completed before the
 * coroutine was made -- which is how `algol24-library` reported it, and it is
 * worse than a missing diagnostic: it makes every signal death look like a
 * program that never started.  At a terminal nothing looks wrong, stdout being
 * line-buffered there, so this hides from exactly the place a person watches
 * and shows itself in every harness.
 *
 * ⚠️ AND THE DIAGNOSTIC MAKES THE THREE PROCESSORS AGREE, which is the better
 * half.  The machine reports `The call stack overflowed.` at FRAME_ROOM and
 * exits 70; `FRAME_ROOM`'s own note says the other two SEGFAULT at their limit
 * with no diagnostic and calls the diagnostic the machine's advantage.  They
 * say the same sentence now and exit the same way, so a program that recurses
 * away fails identically whichever processor runs it.
 *
 * It is POSIX only.  Windows raises EXCEPTION_STACK_OVERFLOW as a structured
 * exception rather than delivering a signal, so a handler installed here would
 * never run; closing that wants a vectored exception handler and is its own
 * piece of work, the same answer `coroutine_region_make` gives there. */
/* Whether the runtime is inside its own stdio call right now.
 *
 * ⚠️ WITHOUT IT THE FLUSH COULD HANG, WHICH IS WORSE THAN THE SILENCE IT
 * FIXES.  `fflush` is not async-signal-safe: the deepest frame of a runaway
 * recursion is quite often the `WriteLn` that finally tips the stack over, and
 * flushing a stream whose lock the faulting code already holds deadlocks
 * inside the handler.  A hang reads as a harness that never finishes, which is
 * why `collector.sh` bounds every run.  So the flush is attempted only where
 * the fault cannot have come from inside stdio, and skipped otherwise -- the
 * diagnostic is still written, by `write` alone, which is safe. */
static volatile sig_atomic_t fault_in_stdio = 0;

#if !defined(_WIN32)

/* Roughly where this carrier's stack starts, and how far it may grow: for main
   the address of a local in `alg_set_arguments` and RLIMIT_STACK as it stood
   then, and for another carrier what its thread was made with. Approximate on
   purpose -- it is asked only whether a faulting address
   lies in that neighbourhood, never for an exact bound. */
static ALG_PER_CARRIER char  *fault_stack_base  = NULL;
static ALG_PER_CARRIER size_t fault_stack_bytes = 0;

/* The handler's own stack, because the overflowed one cannot carry it.  This
   is the whole reason for SA_ONSTACK: without an alternate stack a stack
   overflow re-faults the instant the handler is entered, and the process dies
   exactly as it did before. */
static char fault_stack[64 * 1024];

/* Writing without stdio, which is the only way to write from here. */
static void fault_say(const char *text) {
    size_t length = 0;

    while (text[length] != '\0') length++;

    /* Nothing useful to do if it fails: the process is already leaving. */
    ssize_t written = write(2, text, length);

    (void)written;
}

static bool fault_within(const void *addr, const char *low, size_t bytes) {
    const char *at = (const char *)addr;

    return at >= low && at < low + bytes;
}

static void fault_report(int sig, siginfo_t *info, void *context) {
    (void)sig;
    (void)context;

    const void *at         = (info == NULL) ? NULL : info->si_addr;
    bool        overflowed = false;

#ifdef ALG_COROUTINES
    /* A coroutine's guard page, which this file placed and therefore knows
       exactly: the page below `stack_low`. */
    if (running != NULL && running->region != NULL)
        overflowed = fault_within(at, (const char *)running->region,
                                  (size_t)((char *)running->stack_low
                                           - (char *)running->region));
#endif

    /* The carrier's own, where the bound is the thread's rather than a mapping
       of ours.  A megabyte of slack below it, since the limit is
       rounded to pages and a frame may stride past the first missing one. */
    if (!overflowed && fault_stack_base != NULL)
        overflowed = fault_within(at,
                                  fault_stack_base - fault_stack_bytes
                                      - (1024 * 1024),
                                  fault_stack_bytes + (1024 * 1024));

    if (!fault_in_stdio) fflush(stdout);

    if (overflowed) fault_say("Uncaught: The call stack overflowed.\n");
    else            fault_say("Uncaught: The program faulted.\n");

    /* `_exit` rather than `exit`: the handler may not run an atexit chain, and
       `alg_shutdown` closing files is the one thing on it. 70 is what an
       uncaught raise answers, and what the machine answers for this. */
    _exit(70);
}

/* Whether a sanitizer has handlers of its own, which are better than these and
   must not be replaced. */
#if defined(__SANITIZE_ADDRESS__) || defined(__SANITIZE_THREAD__)
#  define FAULTS_ARE_TAKEN 1
#elif defined(__has_feature)
#  if __has_feature(address_sanitizer) || __has_feature(thread_sanitizer)
#    define FAULTS_ARE_TAKEN 1
#  endif
#endif

#if defined(ALG_CARRIERS)
/* This carrier's alternate stack, which it allocates and gives back. */
static ALG_PER_CARRIER char *fault_stack_mine = NULL;

/* ⚠️ AN ALTERNATE STACK BELONGS TO ONE THREAD, and `fault_install` gave one to
 * main alone.  The handler is the whole process's, so a carrier that ran out of
 * stack was sent to it with nowhere to run it: the kernel ended the process by
 * signal, printing nothing and losing everything still buffered on stdout.
 * `algol24-library` met it as `Offload` exiting 132 with no output, where the
 * same recursion on main reported itself and exited 70. */
static void fault_carrier_enter(void) {
#ifndef FAULTS_ARE_TAKEN
    if (fault_stack_base != NULL) return;       /* main, or already here */

    stack_t alternate;

    alternate.ss_size  = sizeof fault_stack;
    alternate.ss_sp    = malloc(alternate.ss_size);
    alternate.ss_flags = 0;

    /* Without one the carrier still runs, and dies as it used to. */
    if (alternate.ss_sp == NULL) return;

    if (sigaltstack(&alternate, NULL) != 0) { free(alternate.ss_sp); return; }

    fault_stack_mine = alternate.ss_sp;

#if defined(__APPLE__)
    fault_stack_base  = pthread_get_stackaddr_np(pthread_self());
    fault_stack_bytes = pthread_get_stacksize_np(pthread_self());
#elif defined(__linux__)
    pthread_attr_t made;

    if (pthread_getattr_np(pthread_self(), &made) == 0) {
        void  *low  = NULL;
        size_t room = 0;

        if (pthread_attr_getstack(&made, &low, &room) == 0) {
            fault_stack_base  = (char *)low + room;
            fault_stack_bytes = room;
        }

        pthread_attr_destroy(&made);
    }
#endif
#endif
}

static void fault_carrier_leave(void) {
    if (fault_stack_mine == NULL) return;       /* main keeps its own */

    stack_t none;

    memset(&none, 0, sizeof none);
    none.ss_flags = SS_DISABLE;
    none.ss_size  = sizeof fault_stack;         /* macOS checks it regardless */

    if (sigaltstack(&none, NULL) != 0) return;  /* still in use: keep it */

    free(fault_stack_mine);

    fault_stack_mine  = NULL;
    fault_stack_base  = NULL;
    fault_stack_bytes = 0;
}
#endif

static void fault_install(void) {
    char here = 0;

    fault_stack_base = &here;

    struct rlimit room;

    if (getrlimit(RLIMIT_STACK, &room) == 0 && room.rlim_cur != RLIM_INFINITY)
        fault_stack_bytes = (size_t)room.rlim_cur;
    else
        fault_stack_bytes = 8 * 1024 * 1024;

    /* ⚠️ A SANITIZER'S HANDLER IS BETTER THAN THIS ONE AND MUST NOT BE
       REPLACED.  `prism` builds this runtime under UndefinedBehaviorSanitizer
       and AddressSanitizer, which install their own and report far more than a
       sentence; installing over them would turn a diagnosed fault into
       `The program faulted.` and hide the report that found [EXP-023]'s
       `memcpy(NULL, p, 0)`. */
#ifdef FAULTS_ARE_TAKEN
    return;
#endif

    stack_t alternate;

    alternate.ss_sp    = fault_stack;
    alternate.ss_size  = sizeof fault_stack;
    alternate.ss_flags = 0;

    if (sigaltstack(&alternate, NULL) != 0) return;

    struct sigaction action;

    memset(&action, 0, sizeof action);

    action.sa_sigaction = fault_report;
    action.sa_flags     = SA_ONSTACK | SA_SIGINFO;

    sigemptyset(&action.sa_mask);

    /* Both, because which one a guard page answers with is the platform's
       choice: arm64 reports SIGBUS where x86-64 reports SIGSEGV. */
    sigaction(SIGSEGV, &action, NULL);
    sigaction(SIGBUS,  &action, NULL);
}

#else

static void fault_install(void) { }

#if defined(ALG_CARRIERS)
static void fault_carrier_enter(void) { }
static void fault_carrier_leave(void) { }
#endif

#endif

/* A coroutine's members, reached the same way a Buffer's or a TextFile's are.
 *
 * ⚠️ ONE DISPATCH SERVES THE TREE WALKER AND COMPILED CODE BOTH, which is why
 * this lives here rather than in either.  The interpreter is itself a compiled
 * Algol-24 program, so a `C.Resume ()` it evaluates arrives as an ordinary
 * `alg_invoke` on a host object -- exactly as a compiled program's does.  A
 * member added here is a member both processors have, and neither can hold a
 * different opinion about it.  That is the guarantee [RT-001] already rests on
 * for the built-ins: interpreted `Length` IS host `Length`.
 */
static bool coroutine_method(Value receiver, const char *name, Value *args,
                             int32_t count, Value *result) {
    if (!is_obj(receiver, OBJ_COROUTINE)) return false;

    if (alg_stricmp(name, "Resume") == 0) {
        if (count != 0) alg_arity(count, 0);

        *result = alg_bool(alg_coroutine_resume(receiver));
        return true;
    }

    if (alg_stricmp(name, "Close") == 0) {
        if (count != 0) alg_arity(count, 0);

        *result = alg_bool(alg_coroutine_close(receiver));
        return true;
    }

    (void)args;
    return false;
}

static const char *as_text(Value v) {
    check_live(v, "a value being printed");

    switch (v.type) {
        case VAL_NIL:    return "nil";
        case VAL_BOOL:   return v.boolean ? "true" : "false";

        case VAL_POINTER: return v.pointer == NULL ? "<pointer nil>" : "<pointer>";

        case VAL_STRING:
        case VAL_CHAR: {
            if (v.string[v.length] == '\0') return v.string;

            char *terminated = render_alloc((size_t)v.length + 1);
            memcpy(terminated, v.string, (size_t)v.length);
            terminated[v.length] = '\0';

            return terminated;
        }
        case VAL_OBJ:
            if (v.obj->type == OBJ_CLOSURE) {
                Builder b = { NULL, 0, 0 };
                builder_append(&b, "<fn ");
                builder_append(&b, ((ObjClosure *)v.obj)->name);
                builder_append(&b, ">");
                return b.text;
            }

            if (v.obj->type == OBJ_BIGINT)    return big_to_text((ObjBigInt *)v.obj);

            if (v.obj->type == OBJ_ENUM)      return ((ObjEnum *)v.obj)->name;
            if (v.obj->type == OBJ_ENUM_TYPE) return ((ObjEnumType *)v.obj)->name;

            if (v.obj->type == OBJ_BOUND) {
                Builder b = { NULL, 0, 0 };
                builder_append(&b, "<fn ");
                builder_append(&b, ((ObjBound *)v.obj)->method->name);
                builder_append(&b, ">");
                return b.text;
            }

            if (v.obj->type == OBJ_BUILTIN_BOUND) {
                Builder b = { NULL, 0, 0 };
                builder_append(&b, "<fn ");
                builder_append(&b, ((ObjBuiltinBound *)v.obj)->name);
                builder_append(&b, ">");
                return b.text;
            }

            /* As the subprogram it is bound to, which is what the interpreter
               answers: the receiver is not part of how it prints. */
            if (v.obj->type == OBJ_EXTENSION)
                return as_text(((ObjExtension *)v.obj)->target);

            if (v.obj->type == OBJ_INSTANCE) {
                ObjClass *klass = ((ObjInstance *)v.obj)->klass;

                if (has_method(v, "ToString", 0)) {
                    return as_text(alg_invoke(v, "ToString", NULL, 0));
                }

                if (klass->is_object) return klass->name;

                Builder b = { NULL, 0, 0 };
                builder_append(&b, klass->name);
                builder_append(&b, " instance");
                return b.text;
            }
            if (v.obj->type == OBJ_CLASS) return ((ObjClass *)v.obj)->name;

            if (v.obj->type == OBJ_BUFFER) {
                ObjBuffer *buffer = (ObjBuffer *)v.obj;
                if (buffer->freed) return "Buffer(freed)";

                char *text = render_alloc(32);
                snprintf(text, 32, "Buffer(%d)", (int32_t)buffer->length);
                return text;
            }

            if (v.obj->type == OBJ_FILE) {
                ObjFile *file = (ObjFile *)v.obj;
                Builder  b    = { NULL, 0, 0 };

                builder_append(&b, "TextFile(");
                if (file->name[0] != '\0') {
                    builder_append(&b, "'");
                    builder_append(&b, file->name);
                    builder_append(&b, "'");
                }
                builder_append(&b, ")");
                return b.text;
            }
            return collection_text(v);

        case VAL_INT: {

            char *buffer = next_scratch();
            snprintf(buffer, TEXT_SCRATCH_ROOM, "%lld", (long long)v.integer);
            return buffer;
        }

        case VAL_DOUBLE:
            return alg_double_text(v.number);
    }
    return "";
}

static int32_t tests_passed = 0;
static int32_t tests_failed = 0;

static bool in_tests = false;

#define ANSI_RESET "\033[0m"
#define ANSI_RED   "\033[31m"
#define ANSI_GREEN "\033[32m"
#define ANSI_BLUE  "\033[34m"
#define ANSI_CYAN  "\033[36m"
#define ANSI_WHITE "\033[37m"

#define INFO_TAG ANSI_WHITE "[" ANSI_BLUE "INFO" ANSI_WHITE "] " ANSI_RESET

#define ERROR_TAG ANSI_WHITE "[" ANSI_RED "ERROR" ANSI_WHITE "] " ANSI_RESET

static const char *test_root = "";

void alg_test_begin(int32_t count, const char *file) {
    test_root = file;

    in_tests = true;

    printf(INFO_TAG "Running %d tests...\n", count);
}

void alg_test_file(const char *file) {
    printf(INFO_TAG "< " ANSI_CYAN "%s" ANSI_RESET " >\n", file);
}

void alg_test_end_file(void) {
    printf(INFO_TAG "\n");
}

void alg_test_run(const char *name, AlgFunction body) {
    AlgFrame frame;
    alg_push_frame(&frame);

    bool ok;
    if (ALG_SETJMP(frame.jump) == 0) {
        body(NULL, NULL, 0);
        alg_pop_frame();
        ok = true;

        /* ⚠️ A BODY THAT LEAVES ROOTS BEHIND IS NAMED HERE, and this does NOT
           put them back.  The emitted body restores its own depth, as every
           other body does -- a function, a method, a constructor -- and the
           raising path is `alg_raise`'s.  Restoring here instead would make a
           test body the one body the runtime cleans up after, and would hide
           an emitter that had stopped doing it.

           It exists because the failure is otherwise INVISIBLE: a root left
           pointing into a frame that has returned is marked at the next
           collection, and the collector follows whatever has since occupied
           those words -- a bus error inside `text_mark` for a value that was
           never text, arbitrarily later and only when the heap's timing lines
           up.  `ALG_POISON=1` cannot catch it either, which was measured:
           poisoning withholds released HEAP bodies, where this is a dangling
           pointer into the STACK.

           One integer compare per test, which is why it is unconditional
           rather than behind an environment variable.  prism's P-5. */
        if (alg_root_top != frame.roots) {
            char message[128];
            snprintf(message, sizeof message,
                     "The test '%s' left %d root(s) registered.",
                     name, alg_root_top - frame.roots);
            alg_error(message);
        }
    }
    else {
        ok = false;
    }

    if (ok) tests_passed++; else tests_failed++;

    int leader = 55 - (int)strlen(name);
    if (leader < 1) leader = 1;

    printf(INFO_TAG "Test: %s ", name);
    for (int i = 0; i < leader; i++) putchar('.');
    printf(" [ %s%s" ANSI_RESET " ]\n", ok ? ANSI_GREEN : ANSI_RED,
                                        ok ? "PASS" : "FAIL");

    if (!ok) printf(ERROR_TAG "%s: %s\n", test_root, as_text(frame.raised));
}

int alg_test_summary(void) {
    if (tests_failed == 0) {
        printf(INFO_TAG ANSI_GREEN "All %d tests passed." ANSI_RESET "\n", tests_passed);
        return 0;
    }
    printf(INFO_TAG ANSI_RED "%d of %d tests failed." ANSI_RESET "\n",
           tests_failed, tests_passed + tests_failed);

    return 70;
}

void alg_assert_true(Value value) {
    if (alg_truthy(value)) return;

    char message[512];
    snprintf(message, sizeof message,
             "Assertion failed.  Expected true but got '%s'.", as_text(alg_str(value)));

    alg_error(message);
}

void alg_assert_equal(Value expected, Value actual) {
    if (equals(expected, actual)) return;

    const char *left  = as_text(alg_str(expected));
    const char *right = as_text(alg_str(actual));

    char message[512];

    if (strcmp(left, right) == 0) {
        snprintf(message, sizeof message,
                 "Assertion failed.  Expected %s '%s' but got %s '%s'.",
                 type_name(expected), left, type_name(actual), right);
    }
    else {
        snprintf(message, sizeof message,
                 "Assertion failed.  Expected '%s' but got '%s'.", left, right);
    }
    alg_error(message);
}

void alg_assert_fail(Value message) {
    char text[512];
    snprintf(text, sizeof text, "Failed.  %s", as_text(alg_str(message)));
    alg_error(text);
}

static const char *as_string(Value v, const char *what) {
    if (!is_text(v)) alg_error(what);

    return as_text(v);
}

static int32_t as_integer(Value v, const char *what) {
    if (v.type != VAL_INT) alg_error(what);

    if (v.integer < INT32_MIN || v.integer > INT32_MAX) {
        char message[96];
        snprintf(message, sizeof message, "Integer %lld is too large to use here.",
                 (long long)v.integer);
        alg_error(message);
    }
    return (int32_t)v.integer;
}

Value alg_copy(Value text, Value begin, Value length) {
    /* Rendered first, as the interpreter's arm does with Str: Copy measures
       TEXT, and text is what any value has [RT-003]. Without this,
       'Copy (42, 0, 1)' answered 4 interpreted and refused compiled, and the
       byte length read here belonged to whatever the value really was. */
    text = alg_str(text);

    const char *from  = as_string(text, "Copy expects a String.");
    int32_t     start = as_integer(begin, "Copy expects an Integer start.");
    int32_t     count = as_integer(length, "Copy expects an Integer length.");

    int32_t size = utf8_count(from, text.length);

    if (start < 0 || start > size) {
        char message[80];
        snprintf(message, sizeof message, "Copy failed: Start %d out of range 0..%d.", start, size);
        alg_error(message);
    }
    if (count < 0) alg_error("Copy failed: Length cannot be negative.");

    int32_t end = start + count;
    if (end > size) end = size;

    int32_t from_byte = utf8_offset(from, text.length, start);
    int32_t to_byte   = utf8_offset(from, text.length, end);

    return alg_string_n(from + from_byte, to_byte - from_byte);
}

/* ToUpper and ToLower fold the ASCII letters and nothing else [RT-025]. That
   is not a shortcut taken here: every case comparison in the language stops at
   A-Z already -- alg_stricmp, hash_folded, and the Annex G.3 mangling that
   lowercases an identifier before escaping it.
   Folding byte by byte is safe for UTF-8 because every byte of a multi-byte
   sequence is >= 0x80 and no fold reaches that far, so a sequence is copied
   through untouched rather than corrupted a byte at a time. */
static bool folds(unsigned char c, bool upper) {
    return upper ? (c >= 'a' && c <= 'z') : (c >= 'A' && c <= 'Z');
}

/* ── Folded text is interned ───────────────────────────────────────────────
   `folded` answers a COPY, in an arena that never frees, so its cost is
   proportional to the number of CALLS rather than to the number of distinct
   strings.  That is R-18: the machine folds a name for every member read and
   every built-in call, so a loop containing one call to a built-in grows
   without bound -- it took a game to 10.1 GB on a 15.6 GB device, where the
   operating system killed it with no error and nothing in the crash buffer,
   because nothing had gone wrong in the program.

   Folding is deterministic, so one copy serves every call with the same input
   and the cost becomes O(distinct strings).

   ⚠️ BOUNDED, because the input may be program DATA rather than a name.  A
   program folding a million different lines must not fill this table with
   them, so a slot is OVERWRITTEN rather than chained: a hot name keeps its
   slot and cold text pays the copy it would have paid anyway.

   ⚠️ A SLOT IS A ROOT, not a permanent block, and permanent was a LEAK
   proportional to the distinct text a program folds.  Overwriting a slot
   forgot its blocks where nothing could ever free them, so two million
   different inputs left two million answers behind -- 61 MB of live text in
   a battery meant to prove there was none.  Marking the occupied slots
   instead means an EVICTED entry is simply no longer marked, and a Value
   still holding an answer keeps it alive through the ordinary root path.

   ⚠️ THE KEY IS A COPY OF THE INPUT, not the caller's pointer.  A Buffer's
   bytes move when it grows and `Free` releases them, so a stored pointer
   would be compared against memory that had since become something else. */
static Value folded(Value text, const char *what, bool upper) {
    const char *from = as_string(text, what);

    int32_t first = 0;
    while (first < text.length && !folds((unsigned char)from[first], upper)) first++;

    /* Text with nothing to fold is answered as ITSELF, not as a copy of
       itself. FoldCase in compiler/Token.a24 runs this on every identifier
       that becomes a key, and the arena never frees -- so a copy per lookup
       is a cost that accumulates for the whole run rather than one that is
       paid and reclaimed. */
    if (first == text.length) return text;

    uint32_t stamp = hash_bytes(2166136261u, from, (size_t)text.length);
    FoldSlot *slot = &fold_cache[(stamp ^ (upper ? 0x9e3779b9u : 0u))
                                 & (FOLD_CACHE - 1)];

    if (slot->answer != NULL
     && slot->length == text.length
     && slot->upper  == upper
     && memcmp(slot->key, from, (size_t)text.length) == 0) {

        /* ⚠️ A HIT ALLOCATES NOTHING, which is the whole point of the table
           and is what a copy here would throw away.  The answer is a
           permanent block, so a Value may name it directly. */
        return text_value(slot->answer, text.length, text.type);
    }

    char *result = text_take(text.length + 1, 0);

    memcpy(result, from, (size_t)first);

    for (int32_t i = first; i < text.length; i++) {
        unsigned char c = (unsigned char)from[i];

        if (folds(c, upper)) c = upper ? (unsigned char)(c - 32) : (unsigned char)(c + 32);

        result[i] = (char)c;
    }
    result[text.length] = '\0';

    /* Remembered for the next call with this input.  The key is copied
       because the caller's bytes may not outlive the table. */
    char *key = text_take(text.length + 1, 0);

    memcpy(key, from, (size_t)text.length);
    key[text.length] = '\0';

    /* What it held may be held by a Value the snapshot did not see: the
       deletion barrier, for a store the program cannot see either. */
    if (slot->answer != NULL && __atomic_load_n(&alg_marking, __ATOMIC_RELAXED)) {
        text_mark(slot->key);
        text_mark(slot->answer);
    }

    slot->key    = key;
    slot->answer = result;
    slot->length = text.length;
    slot->upper  = upper;

    /* A Char folds to a Char. Case is not a reason to widen, and Str is how
       widening is asked for [TYP-003]. */
    return text_value(result, text.length, text.type);
}

Value alg_to_upper(Value text) { return folded(text, "ToUpper expects text.", true); }
Value alg_to_lower(Value text) { return folded(text, "ToLower expects text.", false); }

/* Both spellings of Pos share this, so the two-argument form cannot drift from
   the three-argument one: searching from zero IS the ordinary search. */
static Value position_from(Value text, Value part, int32_t at) {
    text = alg_str(text);
    part = alg_str(part);

    const char *haystack = as_string(text, "Pos expects a String.");
    const char *needle   = as_string(part, "Pos expects a String.");

    int32_t size = utf8_count(haystack, text.length);

    /* Checked the way Copy checks its start, rather than clamped, because a
       start outside the text is a mistake in the caller's arithmetic and
       answering -1 would hide it among the ordinary not-found answers. */
    if (at < 0 || at > size) {
        char message[80];
        snprintf(message, sizeof message, "Pos failed: Start %d out of range 0..%d.", at, size);
        alg_error(message);
    }

    int32_t     from  = utf8_offset(haystack, text.length, at);
    const char *found = strstr(haystack + from, needle);

    if (found == NULL) return alg_int(-1);

    /* An index into the WHOLE text, so it can be handed straight back as the
       next search's start -- and counted as the start plus what was searched,
       so a search costs what it scans rather than the text before it. */
    int32_t found_byte = (int32_t)(found - haystack);
    int32_t index      = at + utf8_chars_in(haystack + from, found_byte - from);

    /* The cursor goes to the match, which is where a loop of searches and
       Copies asks next. */
    TextInfo *entry = text_info(haystack, text.length);

    if (!entry->ascii) { entry->at_char = index; entry->at_byte = found_byte; }

    return alg_int(index);
}

Value alg_pos(Value text, Value part) {
    return position_from(text, part, 0);
}

Value alg_pos_from(Value text, Value part, Value start) {
    return position_from(text, part, as_integer(start, "Pos expects an Integer start."));
}

Value alg_char(Value code) {
    int32_t point = as_integer(code, "Char expects an Integer.");

    if (point < 0 || point > 0x10FFFF || (point >= 0xD800 && point <= 0xDFFF)) {
        alg_error("Char is limited to 0..10FFFF, excluding D800..DFFF.");
    }

    return alg_char_value(point);
}

/* Val's own acceptance test, which is the language's and not `strtod`'s.
 *
 * ⚠️ `Val` IS THE SCANNER'S NUMBER PARSER, so whatever this accepts is part of
 * what a literal means -- but only for the forms the scanner actually sends
 * here, and that is narrower than it looks.  `Scanner.ScanNumber` reads a radix
 * literal with `ScanRadix`, reads a plain integer with `ToInteger`, and reaches
 * `Val` ONLY where a point or an exponent made the literal a Double.  Its
 * `ScanDigits` also drops `_` as it goes.  So the scanner sends well-formed
 * decimal text and nothing else, which is what makes tightening this safe.
 *
 * ⚠️ AND IT CANNOT BE CHECKED AGAINST A LITERAL, which is the trap [RT-009]
 * sets: comparing `Val ('0x1F')` with the literal `0x1F` is circular wherever
 * the two share a path.  The cases compare against written DECIMAL instead.
 *
 * ⚠️ A LEADING '-' IS STILL ACCEPTED AND '+' IS NOT, which is asymmetric on
 * purpose rather than by oversight.  No literal rule spells either sign -- a
 * negative number is unary minus over a literal -- but [RT-009]'s own table of
 * what to repair lists `'+7'` and leaves `'-7'` alone, and a program reading
 * `'-40'` out of a file is the ordinary use of this built-in.  Refusing the
 * minus would break working programs to buy nothing.
 *
 * Answers the cleaned text with `_` removed, or NULL where the text is not a
 * number.  `kind` comes back 'x', 'b', 'i' or 'd'. */
/* Its own, rather than <ctype.h>'s: this file includes no ctype.h, and a
   classifier that answers by locale has no business deciding what a literal
   is.  Case is ignored because [SRC-011] ignores it everywhere else, so '0xff'
   and '0xFF' are one number. */
static bool val_hex_digit(char c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

static char *val_accepted(const char *text, char *kind) {
    const char *at   = text;
    char       *out  = malloc(strlen(text) + 1);
    size_t      used = 0;

    if (out == NULL) return NULL;

    *kind = 'i';

    if (*at == '-') out[used++] = *at++;

    /* A radix literal [LEX-016]: at least one digit, separators between them. */
    if (at[0] == '0' && (at[1] == 'x' || at[1] == 'X' || at[1] == 'b' || at[1] == 'B')) {
        bool hex = (at[1] == 'x' || at[1] == 'X');

        *kind = hex ? 'x' : 'b';
        at += 2;

        size_t digits = 0;

        while (*at != '\0') {
            bool ok = hex ? val_hex_digit(*at)
                          : (*at == '0' || *at == '1');

            if (ok) { out[used++] = *at++; digits++; continue; }

            /* A separator is only ever BETWEEN digits [LEX-015]. */
            if (*at == '_' && digits > 0) {
                bool next = hex ? val_hex_digit(at[1])
                                : (at[1] == '0' || at[1] == '1');

                if (next) { at++; continue; }
            }

            free(out);
            return NULL;
        }

        if (digits == 0) { free(out); return NULL; }

        out[used] = '\0';
        return out;
    }

    /* A decimal run, which must begin with a digit: '.5' and '+7' are spelled
       by no rule [LEX-020], and neither is leading space. */
    size_t whole = 0;

    while (*at != '\0') {
        if (*at >= '0' && *at <= '9') { out[used++] = *at++; whole++; continue; }

        if (*at == '_' && whole > 0 && at[1] >= '0' && at[1] <= '9') { at++; continue; }

        break;
    }

    if (whole == 0) { free(out); return NULL; }

    /* A point must have a digit on BOTH sides [LEX-020], so '5.' is refused. */
    if (*at == '.') {
        if (!(at[1] >= '0' && at[1] <= '9')) { free(out); return NULL; }

        *kind = 'd';
        out[used++] = *at++;

        while (*at != '\0') {
            if (*at >= '0' && *at <= '9') { out[used++] = *at++; continue; }

            if (*at == '_' && at[1] >= '0' && at[1] <= '9') { at++; continue; }

            break;
        }
    }

    /* An exponent [LEX-022].  No literal spells one without a point either, and
       [RT-009] says so outright: '1e5' is a Double because only an integer
       literal yields an Integer. */
    if (*at == 'e' || *at == 'E') {
        size_t power = 0;

        *kind = 'd';
        out[used++] = *at++;

        if (*at == '+' || *at == '-') out[used++] = *at++;

        while (*at >= '0' && *at <= '9') { out[used++] = *at++; power++; }

        if (power == 0) { free(out); return NULL; }
    }

    if (*at != '\0') { free(out); return NULL; }

    out[used] = '\0';
    return out;
}

Value alg_val(Value v) {
    if (v.type == VAL_NIL) return alg_double(-1.0);

    const char *text = as_text(v);

    char  kind  = 'i';
    char *clean = val_accepted(text, &kind);

    if (clean == NULL) {
        Builder b = { NULL, 0, 0 };
        builder_append(&b, "Val failed: '");
        builder_append(&b, text);
        builder_append(&b, "' is not a number.");

        alg_error(b.text);
    }

    /* A Double goes to `strtod`, which is the whole reason this is not a
       rewrite: a correctly-rounded decimal-to-binary conversion is a hard
       numerical problem, and an Algol-24 version of it read 1.0E300 back as
       1.0000000000000002E300.  What changed is the ACCEPTANCE in front of it. */
    if (kind == 'd') {
        double parsed = strtod(clean, NULL);

        free(clean);
        return alg_double(parsed);
    }

    /* An Integer is UNBOUNDED [LEX-018], so it is built by the runtime's own
       arithmetic rather than by strtoll -- which is also what makes a hex
       literal past sixty-four bits answer the number rather than a saturation. */
    const char *digits = clean;
    int32_t     sign   = 1;
    int32_t     radix  = 10;

    if (*digits == '-') { sign = -1; digits++; }
    if (kind == 'x')    { radix = 16; }
    if (kind == 'b')    { radix = 2;  }

    Value result = alg_int(0);

    for (const char *each = digits; *each != '\0'; each++) {
        int32_t digit;

        if (*each >= '0' && *each <= '9')      digit = *each - '0';
        else if (*each >= 'a' && *each <= 'f') digit = *each - 'a' + 10;
        else                                   digit = *each - 'A' + 10;

        result = alg_add(alg_multiply(result, alg_int(radix)), alg_int(digit));
    }

    free(clean);

    if (sign < 0) return alg_multiply(alg_int(-1), result);

    return result;
}

Value alg_ord(Value v) {

    if (v.type == VAL_CHAR) return alg_int(utf8_decode(v.string));

    if (v.type == VAL_BOOL) return alg_int(v.boolean ? 1 : 0);
    if (v.type == VAL_INT)  return alg_int(v.integer);

    if (v.type == VAL_OBJ && v.obj->type == OBJ_ENUM) {
        return alg_int(((ObjEnum *)v.obj)->ordinal);
    }

    Builder b = { NULL, 0, 0 };
    builder_append(&b, "Ord failed: '");
    builder_append(&b, as_text(v));
    builder_append(&b, "' has no ordinal.");

    alg_error(b.text);
    return alg_nil();
}

static Value stepped(Value v, int32_t by, const char *name) {
    if (v.type == VAL_INT || is_bigint(v)) return alg_add(v, alg_int(by));

    if (v.type == VAL_CHAR) {
        int32_t code = utf8_decode(v.string) + by;

        if (code < 0 || code > 0x10FFFF) {
            Builder b = { NULL, 0, 0 };
            builder_append(&b, name);
            builder_append(&b, " failed: '");
            builder_append(&b, as_text(v));
            builder_append(&b, "' has no ordinal beyond it.");

            alg_error(b.text);
        }
        return alg_char_value(code);
    }

    Builder b = { NULL, 0, 0 };
    builder_append(&b, name);
    builder_append(&b, " failed: '");
    builder_append(&b, as_text(v));
    builder_append(&b, "' has no ordinal.");

    alg_error(b.text);
    return alg_nil();
}

Value alg_succ(Value v) { return stepped(v,  1, "Succ"); }
Value alg_pred(Value v) { return stepped(v, -1, "Pred"); }

#ifdef ALG_FFI

#ifdef __APPLE__
#include <ffi/ffi.h>
#else
#include <ffi.h>
#endif

#if defined(_WIN32)

/* Windows does the same three things under different names, so they are given
 * the POSIX ones and the rest of this file does not have to know. A handle is
 * never closed here, matching dlopen's use below: a library a program has
 * bound to stays bound for as long as it runs. */
#define RTLD_LAZY    0
#define RTLD_DEFAULT NULL

static void *dlopen(const char *library, int mode) {
    (void)mode;

    /* Wide for the same reason as every path here: a library in a folder
       named in UTF-8 is not where the A form would look. */
    wchar_t *wide = host_wide(library);
    if (wide == NULL) return NULL;

    HMODULE module = LoadLibraryW(wide);

    free(wide);
    return (void *)module;
}

static void *dlsym(void *handle, const char *symbol) {
    HMODULE module = (HMODULE)handle;

    /* A null handle means "whatever is already loaded". POSIX has one
     * namespace to search; Windows has a module list, and walking it needs
     * psapi. The program itself and the C runtime are where a symbol asked
     * for without a library will be, so those two are asked and no library
     * is added to the link for the sake of the rest. */
    if (module == NULL) {
        FARPROC found = GetProcAddress(GetModuleHandleA(NULL), symbol);

        if (found == NULL) {
            HMODULE crt = GetModuleHandleA("msvcrt.dll");
            if (crt != NULL) found = GetProcAddress(crt, symbol);
        }
        return (void *)found;
    }

    return (void *)GetProcAddress(module, symbol);
}

#else
#include <dlfcn.h>
#endif

/* ── Where a bare library name is looked for [FUN-017] ───────────────────
 *
 * The same places a module is looked for [MOD-002], asked a different
 * question: a library's units and the shared objects they call into are
 * installed together, so a search that found one and not the other would
 * leave the module path delivering nothing -- `uses graph;` would resolve and
 * the first foreign call would fail, which is exactly the half-measure this
 * replaces.  Until this existed, a bare name went straight to dlopen and the
 * packaging worked around it by wrapping the binary in a script that set
 * DYLD_LIBRARY_PATH.
 *
 * THE OPERATING SYSTEM IS ASKED LAST, and that is load-bearing in both
 * directions.  Our directories first means a copy shipped beside a program
 * wins over one installed system-wide; the system last means a program naming
 * a system library by its bare name -- `libSDL2.so` -- still reaches it.
 *
 * A NAME HOLDING A SEPARATOR IS NOT SEARCHED AT ALL.  That is how a program
 * says "this exact file", which is what `shroom-slots` writes as
 * '/opt/homebrew/lib/libSDL2.dylib' -- and it is why the failure for such a
 * name names no place: none was tried.
 *
 * NO ENVIRONMENT VARIABLE, which the proposal offered as ALGOL24_PATH and
 * this declines.  The language cannot read one -- there is no GetEnv built-in
 * -- so a variable the runtime honored here would be unreachable from the
 * module loader in compiler/Parser.a24, and one spelling meaning two
 * different things for the two kinds of file is the trap, not the
 * convenience.  Honoring it in both would mean a new always-available
 * built-in for a case `cd` already answers. */
#define FOREIGN_FOLDERS 4

static const char *library_folders[FOREIGN_FOLDERS];
static int32_t     library_folder_count = -1;

#ifdef ALG_CARRIERS
static pthread_mutex_t library_lock = PTHREAD_MUTEX_INITIALIZER;
#  define library_enter() pthread_mutex_lock (&library_lock)
#  define library_leave() pthread_mutex_unlock (&library_lock)
#else
#  define library_enter() ((void)0)
#  define library_leave() ((void)0)
#endif

/* The directory holding the running binary, or NULL when its path says
   nothing.  Cut at the last separator of EITHER kind, because the path came
   from the operating system and arrives with backslashes on Windows -- the
   same trade compiler/Parser.a24's FolderOf makes, and for the same reason: a
   Windows binary found no install prefix at all without it. */
static const char *program_folder(void) {
    if (program_path == NULL) return NULL;

    int cut = -1;
    for (int at = 0; program_path[at] != '\0'; at++)
        if (program_path[at] == '/' || program_path[at] == '\\') cut = at;

    if (cut <= 0) return NULL;

    char *folder = arena_alloc((size_t)cut + 1);

    memcpy(folder, program_path, (size_t)cut);
    folder[cut] = '\0';

    return folder;
}

/* Fills library_folders once, answering how many there are.  The arena rather
   than the text heap, because these live for the whole run and are not values
   any program can see. */
static int32_t library_search(void) {
    /* Counted locally and published last: a carrier that read the count part
       way through searched fewer folders than there are and answered that a
       library it had was missing. */
    int32_t known = __atomic_load_n(&library_folder_count, __ATOMIC_ACQUIRE);

    if (known >= 0) return known;

    library_enter();

    known = library_folder_count;

    if (known >= 0) { library_leave(); return known; }

    known = 0;

    const char *own = program_folder();

    /* Beside the binary, then the two layouts an install makes -- the same
       pair compiler/Parser.a24's LibraryFolders answers for a unit, so the
       shim is found wherever its unit was. */
    if (own != NULL) {
        static const char *const under[] = {
            "", "/lib", "/../share/algol24/lib"
        };

        for (size_t at = 0; at < sizeof under / sizeof *under; at++) {
            size_t room   = strlen(own) + strlen(under[at]) + 1;
            char  *folder = arena_alloc(room);

            snprintf(folder, room, "%s%s", own, under[at]);
            library_folders[known++] = folder;
        }
    }

    /* ⚠️ AND THE WORKING DIRECTORY, WHICH A UNIT IS FOUND IN [MOD-002] AND ITS
       SHIM WAS NOT.  A program run from the directory holding both resolved the
       `uses` and failed its first foreign call -- the exact half-measure
       [FUN-017] was written to end, one place short.  It survived because
       macOS and Windows hide it: their loaders search the current directory
       themselves, so the OS step below was already finding the file.  Linux's
       does not, which is where the library's whole suite failed at its first
       unit.

       LAST OF OUR PLACES AND NOT NEARER, deliberately.  Put ahead of the
       install layouts it would mirror MOD-002's own order, where the working
       directory beats an installed library -- but it would also change which
       file an existing program finds, and here it can only turn a failure into
       a success: the two platforms that already searched it find the same file
       one step earlier, and the one that did not now finds it at all.  So a
       unit taken from the working directory can still pair with a shim from an
       install, which is a mismatch [FUN-017] otherwise exists to prevent; it
       needs both names duplicated across both places to happen at all, and
       moving this entry is a decision for a release that may change what a
       program means. */
    library_folders[known++] = ".";

    __atomic_store_n(&library_folder_count, known, __ATOMIC_RELEASE);

    library_leave();

    return known;
}

static bool library_is_a_path(const char *library) {

    return strchr(library, '/') != NULL || strchr(library, '\\') != NULL;
}

static void *foreign_open(const char *library) {
    if (library_is_a_path(library)) return dlopen(library, RTLD_LAZY);

    int32_t count = library_search();

    for (int32_t at = 0; at < count; at++) {
        char tried[4096];

        snprintf(tried, sizeof tried, "%s/%s", library_folders[at], library);

        void *handle = dlopen(tried, RTLD_LAZY);
        if (handle != NULL) return handle;
    }

    return dlopen(library, RTLD_LAZY);
}

static ffi_type *foreign_type(const char *declared) {
    char base[64];

    split_type(declared, base, sizeof base);

    if (alg_stricmp(base, "Double") == 0)  return &ffi_type_double;
    /* ⚠️ THE ONE PLACE `Single` MEANS ANYTHING.  It is a C float and not a
       type of the language, so it is written in an `external` and refused
       everywhere else -- without this arm it fell through to the sint64
       default below and a float parameter was marshalled as a machine word,
       silently. */
    if (alg_stricmp(base, "Single") == 0)  return &ffi_type_float;

    /* ⚠️ C's `int`, AND A RETURN TYPE MUST BE ABLE TO SAY SO.  libffi is told
       the width, and a function returning a 32-bit integer leaves the upper half
       of the return register unset -- so declaring every integer as 64 bits read
       a negative answer as a huge positive: -2 came back as 4294967294, and
       every POSIX -1 and every negative `SDL_Init` with it, so `if X () < 0`
       could never fire.  Measured either way against libffi directly: declared
       sint64 it reads 4294967294 and declared sint32 it reads -2 [DEF-43].

       `Integer` stays 64-bit, which is right for a C `long` or `int64_t` and is
       what an unbounded Integer narrows to at the boundary. */
    if (alg_stricmp(base, "Int32") == 0)   return &ffi_type_sint32;
    if (alg_stricmp(base, "String") == 0)  return &ffi_type_pointer;
    if (alg_stricmp(base, "Pointer") == 0) return &ffi_type_pointer;
    if (alg_stricmp(base, "") == 0)        return &ffi_type_void;

    return &ffi_type_sint64;
}

#define FOREIGN_CACHE_SLOTS 256

typedef struct {
    const char *symbol;
    const char *library;
    void       *fn;
} ForeignEntry;

static ALG_PER_CARRIER ForeignEntry foreign_cache[FOREIGN_CACHE_SLOTS];
static ALG_PER_CARRIER int32_t      foreign_cached = 0;

static uint32_t foreign_hash(const char *symbol, const char *library) {

    uint32_t hash = hash_bytes(2166136261u, symbol, strlen(symbol));

    return hash_bytes(hash, library, strlen(library));
}

static const char *foreign_key(const char *text) {
    size_t size = strlen(text) + 1;
    char  *copy = arena_alloc(size);

    memcpy(copy, text, size);
    return copy;
}

static void *foreign_resolve(const char *symbol, const char *library) {
    if (library == NULL || library[0] == '\0') {
        void *found = dlsym(RTLD_DEFAULT, symbol);

        if (found == NULL) {
            Builder b = { NULL, 0, 0 };
            builder_append(&b, "No foreign symbol '");
            builder_append(&b, symbol);
            builder_append(&b, "'.");
            alg_error(b.text);
        }
        return found;
    }

    void *handle = foreign_open(library);

    if (handle == NULL) {
        Builder b = { NULL, 0, 0 };
        builder_append(&b, "Cannot open foreign library '");
        builder_append(&b, library);
        builder_append(&b, "'");

        /* Where it looked, but ONLY where it looked: a name holding a
           separator is one exact file, so naming places would be a lie.  The
           places are named at all because the commonest cause is a library
           installed somewhere the processor does not look, which a message
           naming only the library cannot tell from one never installed.

           Named as SHAPES and not as paths, because the paths come from the
           running binary's own location -- so vm/conform.sh, which compares
           this case between two builds in different directories, would see a
           divergence where the two agree. */
        if (!library_is_a_path(library))
            builder_append(&b, ": not beside the binary, in 'lib' or "
                               "'../share/algol24/lib' beside it, in the "
                               "working directory, nor anywhere the system "
                               "looks");

        builder_append(&b, ".");
        alg_error(b.text);
    }

    void *found = dlsym(handle, symbol);

    if (found == NULL) {
        Builder b = { NULL, 0, 0 };
        builder_append(&b, "No foreign symbol '");
        builder_append(&b, symbol);
        builder_append(&b, "' in '");
        builder_append(&b, library);
        builder_append(&b, "'.");
        alg_error(b.text);
    }
    return found;
}

static void *foreign_symbol(const char *symbol, const char *library) {
    if (library == NULL) library = "";

    uint32_t slot = foreign_hash(symbol, library) % FOREIGN_CACHE_SLOTS;

    for (int32_t probe = 0; probe < FOREIGN_CACHE_SLOTS; probe++) {
        ForeignEntry *entry = &foreign_cache[(slot + probe) % FOREIGN_CACHE_SLOTS];

        if (entry->fn == NULL) break;
        if (strcmp(entry->symbol, symbol) == 0 && strcmp(entry->library, library) == 0)
            return entry->fn;
    }

    void *found = foreign_resolve(symbol, library);

    if (foreign_cached < FOREIGN_CACHE_SLOTS) {
        for (int32_t probe = 0; probe < FOREIGN_CACHE_SLOTS; probe++) {
            ForeignEntry *entry = &foreign_cache[(slot + probe) % FOREIGN_CACHE_SLOTS];

            if (entry->fn == NULL) {
                entry->symbol  = foreign_key(symbol);
                entry->library = foreign_key(library);
                entry->fn      = found;
                foreign_cached++;
                break;
            }
        }
    }
    return found;
}

Value alg_foreign(const char *symbol, const char *library, const char **types,
                  int32_t count, const char *returns, Value *args) {
    if (count > 8) alg_error("A foreign call takes at most eight arguments.");

    void *fn = foreign_symbol(symbol, library);

    ffi_type *arg_types[8];
    ffi_type *ret_type = foreign_type(returns);

    int64_t words[8];
    double  reals[8];
    float   singles[8];
    const char *texts[8];
    void   *values[8];

    for (int32_t i = 0; i < count; i++) {
        const char *declared = (types != NULL) ? types[i] : "";

        arg_types[i] = foreign_type(declared);

        if (arg_types[i] == &ffi_type_double) {
            reals[i]  = as_double(args[i]);
            values[i] = &reals[i];
        }
        /* Rounded on the way out by the same rule a Buffer writes one with,
           because a parameter is an assignment context [VAR-017]. */
        else if (arg_types[i] == &ffi_type_float) {
            singles[i] = as_single(args[i], "A Single argument takes a Double.");
            values[i]  = &singles[i];
        }
        else if (is_text(args[i])) {
            texts[i]  = as_text(args[i]);
            values[i] = &texts[i];
        }
        else if (args[i].type == VAL_POINTER) {
            values[i] = &args[i].pointer;
        }
        else if (args[i].type == VAL_NIL) {
            words[i]  = 0;
            values[i] = &words[i];
        }
        else {

            if (args[i].type == VAL_INT)       words[i] = args[i].integer;
            else if (args[i].type == VAL_BOOL) words[i] = args[i].boolean ? 1 : 0;
            else if (is_number(args[i]))       words[i] = (int64_t)as_double(args[i]);
            else                               words[i] = 0;

            values[i] = &words[i];
        }
    }

    ffi_cif cif;
    if (ffi_prep_cif(&cif, FFI_DEFAULT_ABI, (unsigned)count, ret_type, arg_types) != FFI_OK)
        alg_error("A foreign call could not be prepared.");

    if (ret_type == &ffi_type_double) {
        double answer = 0;
        ffi_call(&cif, FFI_FN(fn), &answer, values);
        if (profiling()) profile_foreign(symbol);

        return alg_double(answer);
    }

    /* Widened on the way back exactly, every binary32 being a Double -- and it
       needs an arm of its own because libffi writes four bytes here, where the
       ffi_arg path below would read a word. */
    if (ret_type == &ffi_type_float) {
        float answer = 0;
        ffi_call(&cif, FFI_FN(fn), &answer, values);
        if (profiling()) profile_foreign(symbol);

        return alg_double((double)answer);
    }

    if (ret_type == &ffi_type_void) {
        ffi_arg ignored;
        ffi_call(&cif, FFI_FN(fn), &ignored, values);
        if (profiling()) profile_foreign(symbol);

        return alg_nil();
    }

    ffi_arg answer = 0;
    ffi_call(&cif, FFI_FN(fn), &answer, values);
    if (profiling()) profile_foreign(symbol);

    {
        char base[64];
        split_type(returns, base, sizeof base);

        if (alg_stricmp(base, "Pointer") == 0) return alg_pointer((void *)(intptr_t)answer);
        if (alg_stricmp(base, "Boolean") == 0) return alg_bool((int64_t)answer != 0);
        if (alg_stricmp(base, "String")  == 0) {
            const char *text = (const char *)(intptr_t)answer;

            return text == NULL ? alg_nil() : alg_string(text);
        }
    }

    return alg_int((int64_t)answer);
}

#else

Value alg_foreign(const char *symbol, const char *library, const char **types,
                  int32_t count, const char *returns, Value *args) {
    (void)library; (void)types; (void)count; (void)returns; (void)args;

    Builder b = { NULL, 0, 0 };
    builder_append(&b, "Foreign calls are not available in this build: '");
    builder_append(&b, symbol);
    builder_append(&b, "' cannot be reached.");

    alg_error(b.text);
    return alg_nil();
}

#endif

Value alg_foreign_call(Value symbol, Value library, Value types, Value returns, Value args) {
    const char *type_names[8];
    Value       values[8];

    ObjSeq *type_seq = (ObjSeq *)types.obj;
    ObjSeq *arg_seq  = (ObjSeq *)args.obj;

    int32_t count = arg_seq->count;
    if (count > 8) alg_error("A foreign call takes at most eight arguments.");

    for (int32_t i = 0; i < count; i++) {
        type_names[i] = i < type_seq->count ? as_text(type_seq->items[i]) : "";
        values[i]     = arg_seq->items[i];
    }

    return alg_foreign(as_text(symbol), as_text(library), type_names, count,
                       as_text(returns), values);
}

Value alg_clock(void) {
#if defined(_WIN32)
    /* A hundred-nanosecond count since 1601, which is the only clock Windows
     * offers without asking for a library. Shifted to the Unix epoch so that
     * the answer means the same thing on every platform. */
    FILETIME       stamp;
    ULARGE_INTEGER packed;

    GetSystemTimeAsFileTime(&stamp);
    packed.LowPart  = stamp.dwLowDateTime;
    packed.HighPart = stamp.dwHighDateTime;

    long long millis = (long long)(packed.QuadPart / 10000ULL)
                     - 11644473600000LL;
#else
    struct timeval now;
    gettimeofday(&now, NULL);

    long long millis = (long long)now.tv_sec * 1000 + now.tv_usec / 1000;
#endif

    return alg_double((double)millis / 1000.0);
}

Value alg_max(Value a, Value b) {
    bool numbers = (a.type == VAL_INT || a.type == VAL_DOUBLE)
                && (b.type == VAL_INT || b.type == VAL_DOUBLE);

    if (!numbers) alg_error("Max expects numbers.");

    return alg_truthy(alg_greater(a, b)) ? a : b;
}

Value alg_mod(Value a, Value b) {
    if (defines_operator(a, "mod")) return apply_operator(a, "mod", b);

    if (!is_integer(a) || !is_integer(b)) alg_error("mod expects Integers.");

    if (is_bigint(a) || is_bigint(b)) {
        ObjBigInt *x = as_big(a);
        ObjBigInt *y = as_big(b);

        if (y->count == 0) alg_error("Division by zero.");

        ObjBigInt *quotient;
        ObjBigInt *remainder;
        mag_divmod(x, y, &quotient, &remainder);

        remainder->negative = x->negative;
        return big_value(remainder);
    }

    int64_t left  = a.integer;
    int64_t right = b.integer;

    if (right == 0) alg_error("Division by zero.");

    if (left == INT64_MIN && right == -1) return alg_int(0);

    return alg_int(left % right);
}

void alg_write(Value v) {
    if (in_tests) return;

    int32_t     length;
    const char *text = as_text_len(v, &length);

    /* Rendered BEFORE the flag goes up: `as_text` may run a guest `ToString`
       [CLS-009], which can print and recurse, and that is ordinary output
       rather than time spent inside stdio. */
    fault_in_stdio = 1;
    blocking_enter();

    fwrite(text, 1, (size_t)length, stdout);

    blocking_leave();
    fault_in_stdio = 0;
}

void alg_writeln(Value v) {
    alg_write(v);
    if (in_tests) return;

    fault_in_stdio = 1;
    fputc('\n', stdout);
    fault_in_stdio = 0;
}

void alg_stderr_line(Value v) {
    if (in_tests) return;

    /* The program's own output first, or a diagnostic written after it would
       appear before it in any pipe. */
    blocking_enter();

    fflush(stdout);

    fprintf(stderr, "%s\n", as_text(v));

    blocking_leave();
}

void alg_writeln_blank(void) {
    alg_writeln(alg_string(""));
}

void alg_halt(Value status) {
    int32_t code = as_integer(status, "Halt expects an Integer.");

    fflush(stdout);
    fflush(stderr);

    exit(code);
}

/* Str with a precision [RT-028].

   ⚠️ ONE implementation, reached by both processors.  The interpreter's Str arm
   hands its two and three argument forms straight here, and the emitter maps
   'Str/2' and 'Str/3' to the two entry points below -- so the fixed-decimal
   rendering is decided once.  A second renderer written in Algol-24 would be
   the two-renderer problem the proposal that asked for this objects to, arrived
   at from the other direction.

   ⚠️ snprintf RATHER THAN ARITHMETIC, and that is the whole correctness
   argument.  '%.*f' converts from the binary value, so 2.675 -- which is held
   as 2.6749999999999998 -- renders as 2.67 because the midpoint is above it.
   Rounding the value first ('Round (X * 100) / 100') answers 2.68, because the
   product is 267.50000000000006; surgery on Str's own output cannot do it at
   all, because the digit that decides has already been discarded.

   Ties go to even, which is the default rounding mode and what IEEE 754 does
   for arithmetic.  Nothing here changes the mode. */
static Value str_fixed(Value v, Value width, Value decimals) {
    int32_t places = as_integer(decimals, "Decimals must be an Integer.");
    int32_t field  = as_integer(width, "A width must be an Integer.");

    /* An Integer is already exact and has no precision to ask for, and two
       arguments meaning a precision for one type and a width for another is
       the ambiguity [ERR-010] warns about. */
    if (v.type != VAL_DOUBLE) alg_error("Str with decimals takes a Double.");

    if (places < 0) alg_error("Decimals cannot be negative.");
    if (field  < 0) alg_error("A width cannot be negative.");

    /* ⚠️ NOTHING HERE MAY POINT AT THIS FRAME.  alg_string_n BORROWS the bytes
       -- it stores the pointer and does not copy -- so every branch below
       answers either a string literal, which has static storage, or arena
       memory, which outlives the call.  A stack buffer was the first thing
       written here and it survived the interpreted path by luck while the
       compiled one printed rubbish; the two-processor comparison is what caught
       it. */
    const char *source;
    int         length;

    const char *word = NULL;

    if (isnan(v.number))      word = "NaN";
    else if (isinf(v.number)) word = v.number < 0 ? "-Infinity" : "Infinity";

    if (word != NULL) {
        source = word;
        length = (int)strlen(word);
    }
    else {
        /* Asked for the length first, because a fixed rendering of 1.0E300 is
           three hundred digits and not truncating it is the point of the form. */
        length = snprintf(NULL, 0, "%.*f", (int)places, v.number);
        if (length < 0) alg_error("Str could not render that number.");

        char *rendered = render_alloc((size_t)length + 1);
        snprintf(rendered, (size_t)length + 1, "%.*f", (int)places, v.number);

        source = rendered;
    }

    if (length >= field) return alg_string_n(source, length);

    /* Right-aligned, and the field never wins: breaking a column is cosmetic
       where truncating a number is a lie. */
    char *padded = text_take(field + 1, 0);

    memset(padded, ' ', (size_t)field - (size_t)length);
    memcpy(padded + field - length, source, (size_t)length);
    padded[field] = '\0';

    return text_value(padded, field, VAL_STRING);
}

Value alg_str_fixed(Value v, Value decimals) {
    return str_fixed(v, alg_int(0), decimals);
}

Value alg_str_padded(Value v, Value width, Value decimals) {
    return str_fixed(v, width, decimals);
}

Value alg_str(Value v) {
    int32_t     length;
    const char *text = as_text_len(v, &length);

    /* ⚠️ TEXT IS HANDED STRAIGHT BACK, and copying it here cost EIGHT
       GIGABYTES.  `Str` on something already text only widens a Char to a
       String [TYP-003], which is a change of tag and not of bytes -- and the
       compiler calls it on nearly every name it handles, including whole
       emitted units.  Routing it through `alg_string_n`, which copies into
       the heap, took `algc --compile` of its own sources from 53 MB to 6.9
       GB: 471,174 copies averaging 18 KB. */
    if (is_text(v)) return text_value(text, length, VAL_STRING);

    /* Anything else was RENDERED, which is text no Value owns and the next
       safe point releases -- so the Value gets a copy of its own. */
    return alg_string_n(text, length);
}
