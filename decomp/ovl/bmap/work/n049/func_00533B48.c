#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapMemWork { u8 pad0[0x14]; u16 handleNum; } FmapMemWork;
typedef struct FmapMemBlock { s32 prev; s32 next; s32 handle; } FmapMemBlock;
extern s32 D_005A6BB0[];
/* code */
/* Initialises the field memory pool: handle table of handleNum entries, then one free block and an end marker. */
void func_00533B48(s32 size, s16 handleNum)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    s32 *table = D_005A6BB0;
    FmapMemBlock *block;
    FmapMemBlock *last;
    s16 i;

    work->handleNum = handleNum;
    for (i = 0; i < work->handleNum; i++) {
        table[i] = -1;
    }
    table += work->handleNum;
    block = (FmapMemBlock *)table;
    block->prev = -1;
    block->next = size - work->handleNum * 4 - 12;
    block->handle = -1;
    last = (FmapMemBlock *)((u8 *)block + block->next);
    last->handle = handleNum;
    last->next = -1;
    last->prev = 0;
}
