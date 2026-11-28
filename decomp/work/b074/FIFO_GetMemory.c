#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; s32 unk10; s32 unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
extern FifoBlock *D_00457208[3][2]; /* per state: list head, list tail */
extern s32 D_00457230[8];
extern s32 D_00457250;
extern void PS2_SysError2(const char *fmt, ...);
extern void func_00126C60(FifoBlock *block);
extern void func_00126BD0(FifoBlock *block, u8 list);
extern void func_00126BC8(void);
extern void func_00126DA0(void);
extern s32 func_00126E98(u8 list);
extern FifoBlock *func_00126ED8(void);
extern void func_001271E0(FifoBlock *block, s32 blocks);
extern FifoBlock *func_001276D8(s32 blocks, s32 arg1, s32 arg2);
extern FifoBlock *func_00127788(s32 blocks, s32 arg1, s32 arg2);
extern FifoBlock *func_00127800(s32 blocks, s32 arg1, s32 arg2);
extern FifoBlock *func_001279A0(s32 blocks, s32 arg1, s32 arg2);
extern FifoBlock *func_00127A50(s32 blocks, s32 arg1, s32 arg2);
extern FifoBlock *func_00127C00(s32 blocks, s32 arg1, s32 arg2);
extern FifoBlock *func_00127DD8(s32 blocks, s32 arg1, s32 arg2);
extern FifoBlock *func_00127F60(s32 blocks, s32 arg1, s32 arg2);
/* code */
/* Allocates `size` bytes (in 512-byte blocks) of FIFO memory for `fifoId`, trying each allocation
 * strategy in turn; returns the block handle (the existing one if `fifoId` already has memory) or -1. */
s32 FIFO_GetMemory(s32 fifoId, s32 size)
{
    FifoBlock *(*allocators[])(s32 blocks, s32 arg1, s32 arg2) = {
        func_001276D8, func_00127788, func_00127800, func_001279A0,
        func_00127A50, func_00127C00, func_00127DD8, func_00127F60, 0,
    };
    FifoBlock *block;
    s32 blocks;
    s32 i;

    if (fifoId < 0) {
        PS2_SysError2("FIFO_GetMemory:id[%d] error\n", fifoId);
        return -1;
    }
    if (size == 0) {
        PS2_SysError2("FIFO_GetMemory:size error ID[%d] size[%d]\n", fifoId, 0);
        return -1;
    }
    blocks = (size + 511) / 512;
    for (block = D_00457208[2][0]; block != 0; block = block->next) {
        if (block->id == fifoId) {
            if (*(u32 *)&block->unk1C & 0xFFFF0000) {
                PS2_SysError2("FIFO_GetMemory:id[%d] is lock or close\n", fifoId);
                return -1;
            }
            return block->handle;
        }
    }
    func_00126DA0();
    while (func_00126E98(0) < 3) {
        block = func_00126ED8();
        if (block == 0) {
            PS2_SysError2("FIFO_GetMemory : work not enough");
        }
        func_00126C60(block);
        func_00126BD0(block, 1);
        func_00126DA0();
    }
    for (i = 0; allocators[i] != 0; i++) {
        block = allocators[i](blocks, 0, 0);
        func_00126BC8();
        if (block != 0) {
            D_00457250 = i;
            D_00457230[i]++;
            func_001271E0(block, blocks);
            func_00126C60(block);
            func_00126BD0(block, 2);
            block->id = fifoId;
            return block->handle;
        }
    }
    return -1;
}
