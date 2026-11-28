#ifndef COMMON_H
#define COMMON_H

/* MS Saga: A New Dawn decompilation - shared types.
 * Compiler: ee-gcc 2.95.3 SN BUILD 1.36 (SN Systems ProDG), -O2 -G0.
 * With this compiler and flags int and pointers are 32 bits, long is 64 bits and long long is 128 bits
 * (sizeof(long) == 8, sizeof(long long) == 16); u128 is the TImode register type. */

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
#ifdef M2CTX   /* context for m2c, which assumes a 32-bit long */
typedef signed long long s64;
typedef unsigned long long u64;
#else
typedef signed long s64;
typedef unsigned long u64;
#endif
typedef float f32;
typedef double f64;
typedef int u128 __attribute__((mode(TI)));

#ifndef NULL
#define NULL ((void *)0)
#endif

/* Not-yet-decompiled functions are assembled from build/sn/<folder>/<name>.s: splat's asm with branches
 * turned into .word (see tools/postsplit.py), so the SN assembler cannot re-apply its short-loop padding. */
#define INCLUDE_ASM(FOLDER, NAME)     __asm__(         ".section .text
"         "    .set noat
"         "    .set noreorder
"         "    .include \"build/sn/" FOLDER "/" #NAME ".s\"
"         "    .set reorder
"         "    .set at
"     )
#include "include_asm.h"

#endif
