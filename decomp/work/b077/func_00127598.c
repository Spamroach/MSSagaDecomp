#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *memNext; struct FifoBlock *memPrev; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
typedef struct FifoList { FifoBlock *head; FifoBlock *tail; } FifoList;
extern FifoList D_00457208[3];
extern FifoBlock *D_00457220;
extern u8 *D_00457224;
extern u16 D_00457228;
extern void PS2_SysError2(const char *fmt, ...);
extern void *memmove(void *dst, const void *src, u32 size);
extern void func_00126BD0(FifoBlock *block, s32 list);
extern void func_00126C60(FifoBlock *block);
extern FifoBlock *func_00126D18(s32 index);
extern void func_00126DA0(void);
extern void func_00126F18(FifoBlock *dst, FifoBlock *src);
extern s32 func_00126FF8(FifoBlock *block, s32 lo, s32 hi);
extern void func_00127050(void);
typedef struct FifoRange { s32 lo; s32 hi; } FifoRange;
extern FifoBlock *func_001276D8(s32 size, s32 lo, s32 hi);
extern FifoBlock *func_00127788(s32 size, s32 lo, s32 hi);
extern FifoBlock *func_00127800(s32 size, s32 lo, s32 hi);
extern FifoBlock *func_001279A0(s32 size, s32 lo, s32 hi);
extern FifoBlock *func_00127A50(s32 size, s32 lo, s32 hi);
extern FifoBlock *func_00127C00(s32 size, s32 lo, s32 hi);
extern FifoBlock *func_00127DD8(s32 size, s32 lo, s32 hi);
/* code */
/* Tries every allocation strategy for `size` units in the ranges [0, hi] and [lo, 0]; returns the block found or NULL. */
FifoBlock *func_00127598(s32 size, s32 hi, s32 lo)
{
    FifoRange range[2];
    FifoBlock *(*strategy[8])(s32 size, s32 lo, s32 hi) = {
        func_001276D8, func_00127788, func_00127800, func_001279A0,
        func_00127A50, func_00127C00, func_00127DD8, NULL,
    };
    FifoBlock *block;
    s32 i;
    s32 j;

    range[0].lo = 0;
    range[0].hi = hi;
    range[1].lo = lo;
    range[1].hi = 0;
    for (i = 0; i < 2; i++) {
        if (range[i].lo != range[i].hi) {
            for (j = 0; strategy[j] != NULL; j++) {
                block = strategy[j](size, range[i].lo, range[i].hi);
                if (block != NULL) {
                    return block;
                }
            }
        }
    }
    return NULL;
}
