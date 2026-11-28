#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysMemBlock { struct SysMemBlock *prev; struct SysMemBlock *next; void *owner; s32 size; } SysMemBlock;
/* code */
/* Frees a task work buffer, merging its block with free neighbours. */
void func_0010F620(u8 *buffer)
{
    SysMemBlock *blk = (SysMemBlock *)buffer - 1;
    SysMemBlock *next;

    if (blk->prev->owner == 0) {
        blk->prev->next = blk->next;
        blk->next->prev = blk->prev;
        blk->prev->size += blk->size;
        blk = blk->prev;
    }
    next = blk->next;
    if (next->owner == 0) {
        blk->size += next->size;
        next->next->prev = blk;
        blk->next = blk->next->next;
    }
    blk->owner = 0;
}
