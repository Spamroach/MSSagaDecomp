#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapMemWork { u8 pad0[0x14]; u16 handleNum; } FmapMemWork;
typedef struct FmapMemBlock { s32 prev; s32 next; s32 handle; } FmapMemBlock;
extern s32 D_005A6BB0[];
/* code */
/* Compacts the field memory pool by one step: moves the first used block that follows a free block down into it. */
void func_00533E18(void)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    u8 *heap;
    FmapMemBlock *block;
    FmapMemBlock *used;
    u8 *src;
    u8 *dst;
    s32 offset;
    s32 usedOffset;
    s32 afterOffset;
    s32 prevOffset;
    FmapMemBlock *after;
    s32 len;
    s32 n;

    heap = (u8 *)&D_005A6BB0[work->handleNum];
    offset = 0;
    block = (FmapMemBlock *)heap;
    while (block->next != -1) {
        usedOffset = block->next;
        if (block->handle == -1) {
            used = (FmapMemBlock *)(heap + usedOffset);
            afterOffset = used->next;
            if (afterOffset != -1) {
                len = afterOffset - usedOffset;
                src = (u8 *)used;
                prevOffset = block->prev;
                dst = (u8 *)block;
                after = (FmapMemBlock *)(heap + afterOffset);
                for (n = 0; n < len; n++) {
                    *dst++ = *src++;
                }
                block->next = offset + len;
                block->prev = prevOffset;
                D_005A6BB0[block->handle] = offset;
                /* the space left behind becomes a free block (merged with a following free one) */
                used = (FmapMemBlock *)(heap + block->next);
                used->prev = offset;
                used->next = afterOffset;
                used->handle = -1;
                if (after->handle == -1) {
                    used->next = after->next;
                }
                used = (FmapMemBlock *)(heap + used->next);
                used->prev = block->next;
                return;
            }
        }
        offset = usedOffset;
        block = (FmapMemBlock *)(heap + offset);
    }
}
