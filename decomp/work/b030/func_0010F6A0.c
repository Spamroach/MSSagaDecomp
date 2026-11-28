#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysMemBlock { struct SysMemBlock *prev; struct SysMemBlock *next; void *owner; s32 size; } SysMemBlock;
extern SysMemBlock D_00438BE0;
extern SysMemBlock D_00438C00;
extern void *memmove(void *dst, const void *src, u32 size);
/* code */
/* Compacts the task heap: slides used blocks down over free ones and leaves one free block at the end. */
void func_0010F6A0(void)
{
    SysMemBlock *last = &D_00438BE0;
    SysMemBlock *blk;
    SysMemBlock *next;
    SysMemBlock *dst;
    s32 used = 0;
    s32 gap = 0;
    s32 size;
    s32 len;

    for (blk = D_00438BE0.next; blk != &D_00438BE0; ) {
        if (blk->owner != 0) {
            if (gap != 0) {
                dst = (SysMemBlock *)((u8 *)blk - gap);
                next = blk->next;
                memmove(dst, blk, blk->size);
                len = dst->size;
                dst->prev = last;
                dst->next = (SysMemBlock *)((u8 *)dst + len);
                last = dst;
                used += len;
                size = len;
                blk = next;
            } else {
                last = blk;
                used += blk->size;
                size = blk->size;
                blk = blk->next;
            }
        } else {
            gap += blk->size;
            blk = blk->next;
        }
    }
    if (used != 0 && used != 0x2000) {
        blk = (SysMemBlock *)((u8 *)&D_00438C00 + used);
        blk->next = &D_00438BE0;
        blk->prev = (SysMemBlock *)((u8 *)blk - size);
        blk->size = 0x2000 - used;
        blk->owner = 0;
        D_00438BE0.prev = blk;
    }
}
