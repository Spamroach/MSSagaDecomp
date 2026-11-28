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
/* Moves the contents of FIFO block `src` into the equally sized block `dst`, then frees `src`. */
void func_001272A8(FifoBlock *dst, FifoBlock *src)
{
    if (dst == src) {
        PS2_SysError2("%s %d\n", "d:/projects/GRPG/SYS/FIFO/lib_FIFO.c", 0x573);
    }
    if (dst->size != src->size) {
        PS2_SysError2("%s %d\n", "d:/projects/GRPG/SYS/FIFO/lib_FIFO.c", 0x576);
    }
    memmove(D_00457224 + (dst->block << 9), D_00457224 + (src->block << 9), src->size << 9);
    dst->id = src->id;
    dst->closeCount = src->closeCount;
    dst->lockCount = src->lockCount;
    func_00126C60(dst);
    func_00126BD0(dst, 2);
    func_00126C60(src);
    func_00126BD0(src, 1);
    src->closeCount = 0;
    src->id = 0xFFFF;
    src->lockCount = 0;
}
