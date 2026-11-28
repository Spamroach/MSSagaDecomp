#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapMemWork { u8 pad0[0x14]; u16 handleNum; } FmapMemWork;
typedef struct FmapMemBlock { s32 prev; s32 next; s32 handle; } FmapMemBlock;
extern s32 D_005A6BB0[];
extern u16 func_00533F18(s32 offset, s16 handle);
/* code */
/* Allocates size bytes from the field memory pool (first fit, splitting the free block) and returns its handle; hangs when full. */
u16 func_00533BF0(u32 size, s16 handle)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    u8 *heap = (u8 *)&D_005A6BB0[work->handleNum];
    FmapMemBlock *block;
    FmapMemBlock *newBlock;
    s32 offset = 0;
    s32 splitOffset;
    u32 freeSize;
    s32 owner;

    size = (size + 15) & 0xFFFFFFFC;
    block = (FmapMemBlock *)heap;
    while (block->next != -1) {
        owner = block->handle;
        if (owner == -1) {
            freeSize = block->next - offset;
            if (size + sizeof(FmapMemBlock) < freeSize) {
                splitOffset = offset + size;
                newBlock = (FmapMemBlock *)(heap + splitOffset);
                newBlock->prev = offset;
                newBlock->next = block->next;
                newBlock->handle = owner;
                ((FmapMemBlock *)(heap + newBlock->next))->prev = splitOffset;
                block->next = splitOffset;
                block->handle = func_00533F18(offset, handle);
                return block->handle;
            }
            if (freeSize == size) {
                block->handle = func_00533F18(offset, handle);
                return block->handle;
            }
        }
        offset = block->next;
        block = (FmapMemBlock *)(heap + offset);
    }
    while (1) {
    }
}
