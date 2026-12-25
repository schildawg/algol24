#!/bin/sh
#
# Builds algc, the Algol-24 compiler, from the C checked in beside this script.
#
#   ./build.sh                 # -> ./algc
#   ./build.sh --ffi           # -> ./algc, able to call C [FUN-014]
#   CC=clang CFLAGS=-O0 ./build.sh
#   LTO=0 ./build.sh           # ... without link-time optimization
#
# ⚠️ There is no switch to turn integer range checking off, and there used to
# be: -DALG_NO_OVERFLOW_CHECK skipped a check and left a defined wrap.  An
# Integer is unbounded now [LEX-018], so the same branch decides whether to
# promote -- skipping it would not be a faster conforming build, it would be
# wrong answers.
#
# Needs a C compiler and nothing else -- no JDK, no Maven, no make.  That is the
# point of this directory: the compiler is written in Algol-24 and compiles
# itself, so the only way in is a copy of its own output.
#
# This C is generated, apart from algol.c and algol.h, which are the
# hand-written runtime.  Do not edit the rest -- edit compiler/*.a24 and reseed:
#
#   ./bootstrap/build.sh
#   bootstrap/algc --compile --out=DIR compiler/Main.a24
#   cp DIR/*.c DIR/*.h bootstrap/     # algol.c/algol.h are copies of themselves
#   ./bootstrap/build.sh              # the new seed builds itself

set -eu

cd "$(dirname "$0")"

CC="${CC:-cc}"
CFLAGS="${CFLAGS:--std=c11 -O2}"

# ⚠️ CARRIERS ARE ON HERE TOO, and that is a different question from libffi.
# The compiler must build from a C compiler and nothing else, which is why
# `--ffi` is a switch: libffi is a dependency this cannot assume.  Pthreads are
# not -- they are POSIX, MinGW has them, and a platform without them gets
# ALG_CARRIERS undefined by its own hand rather than by ours.  So a carrier is
# a feature of the language here as much as on the machine, and a tree walker
# that could not run one would make `Carrier` mean two things.
#
# CARRIERS=0 opts out, for a platform where the link fails.
if [ "${CARRIERS:-1}" = 1 ]; then
    CARRIER_CFLAGS="-DALG_CARRIERS"
    CARRIER_LIBS="-lpthread"
else
    CARRIER_CFLAGS=""
    CARRIER_LIBS=""
fi

# Link-time optimization, which is not an optimization of the program at all:
# algol.c is a separate translation unit, so EVERY alg_* call in the emitted C
# crosses a translation-unit boundary and cannot be inlined without it.
#
# ⚠️ What it is worth depends entirely on the shape of the work, so a figure
# quoted without its workload is useless: 42% on a tight arithmetic loop, 24%
# on a VM dispatch loop, 3% on `algc --test` and 1% on `algc --compile`.  It
# removes call overhead, so it helps where the callee does least -- which is
# not this compiler.  vm/spike/measure.sh reproduces all four.
#
# ⚠️ It is probed rather than assumed, because this script must work with
# nothing but a C compiler and -flto needs a linker plugin that some toolchains
# do not have.  The probe LINKS as well as compiles, since that is where -flto
# actually fails.  LTO=0 turns it off -- useful with CFLAGS=-O0, where it only
# costs link time and makes a debugger less useful.
_want_lto="${LTO:-1}"
LTO=""
if [ "$_want_lto" != 0 ]; then
    _probe="$(mktemp -d)"
    printf 'int main(void){return 0;}\n' > "$_probe/probe.c"

    # shellcheck disable=SC2086
    if $CC $CFLAGS -flto -o "$_probe/probe" "$_probe/probe.c" 2>/dev/null; then
        LTO="-flto"
    fi

    rm -rf "$_probe"
fi

# ⚠️ --ffi is OFF by default, and that is the whole point of it being a switch.
# A foreign call needs libffi and dlopen [FUN-014]; without them algc still
# builds from a C compiler and nothing else, and an external call reports
# 'Foreign calls are not available in this build' rather than failing to link.
# The default build is the one the conformance corpus runs.
FFI=""
FFI_LIBS=""

case "${1:-}" in
    # -lm because a bare-named external resolves from the running program
    # [FUN-017], and on Linux the C library's math lives in a library of its
    # own; algol.c holds a reference to it so --as-needed keeps it.  A no-op
    # on macOS, where it is part of libSystem.
    --ffi) FFI="-DALG_FFI"; FFI_LIBS="-lffi -lm" ;;
    "")    ;;
    *)     echo "usage: build.sh [--ffi]" >&2; exit 2 ;;
esac

# shellcheck disable=SC2086
# ⚠️ ON LINUX A BUILD THAT CALLS C EXPORTS ITS OWN SYMBOLS.  A library's shim
# reaches the runtime by name -- the profiler's entry points, the carrier
# primitives -- and an ELF executable offers none unless linked to.  Measured
# with a shim asking for six of them: none found without the flag, all with.
# Mach-O needs nothing, and vm/build.sh probes for the machine's own.
EXPORTS=""
if [ -n "$FFI" ] && [ "$(uname -s)" = "Linux" ]; then EXPORTS="-rdynamic"; fi

$CC $CFLAGS $LTO $FFI $CARRIER_CFLAGS $EXPORTS -o algc *.c $FFI_LIBS $CARRIER_LIBS

echo "Built $(pwd)/algc${FFI:+  (with foreign calls)}${LTO:+  (link-time optimized)}"
echo "Try:  ./algc --help  or  ./algc <program.a24>"
