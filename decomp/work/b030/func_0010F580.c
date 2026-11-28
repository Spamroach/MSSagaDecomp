#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysTask { struct SysTask *next; u8 *state; void (*func)(Task *task); u16 priority; u16 status; } SysTask;
typedef struct SysMemBlock { struct SysMemBlock *prev; struct SysMemBlock *next; void *owner; s32 size; } SysMemBlock;
extern SysMemBlock D_00438BE0;
/* code */
/* Allocates a task work buffer from the task heap (first fit, split when the rest is big enough). */
u8 *func_0010F580(SysTask *owner, s32 size)
{
    SysMemBlock *blk;
    SysMemBlock *rest;

    size = ((size + 3) & ~3) + sizeof(SysMemBlock);
    for (blk = D_00438BE0.next; blk != &D_00438BE0; blk = blk->next) {
        if (blk->owner == 0 && blk->size >= size) {
            if ((u32)(blk->size - size) >= 0x14) {
                rest = (SysMemBlock *)((u8 *)blk + size);
                rest->owner = 0;
                rest->size = blk->size - size;
                blk->size = size;
                blk->owner = owner;
                blk->next->prev = rest;
                rest->next = blk->next;
                rest->prev = blk;
                blk->next = rest;
            } else {
                blk->owner = owner;
            }
            return (u8 *)(blk + 1);
        }
    }
    return 0;
}
