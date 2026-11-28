#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapMemWork { u8 pad0[0x14]; u16 handleNum; } FmapMemWork;
typedef struct FmapMemBlock { s32 prev; s32 next; s32 handle; } FmapMemBlock;
extern s32 D_005A6BB0[];
extern FmapMapData *FMAP_maddress(s16 no);
/* code */
/* Frees a field memory block given by handle or by data address, merging it with free neighbours; returns 0 if unused. */
s32 func_00533CF0(s32 handle)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    u8 *heap;
    FmapMemBlock *block;
    FmapMemBlock *next;
    FmapMemBlock *prev;
    s32 offset;
    s32 i;

    if (handle > 0x100000) {
        for (i = 0; i < work->handleNum; i++) {
            if ((s32)FMAP_maddress(i) == handle) {
                handle = i;
                break;
            }
        }
    }
    work = (FmapMemWork *)FMAP_glb_task_info->state;
    heap = (u8 *)D_005A6BB0;
    offset = ((s32 *)heap)[handle];
    if (offset == -1) {
        return 0;
    }
    ((s32 *)heap)[handle] = -1;
    heap += work->handleNum * 4; /* the pool starts after the handle table */
    block = (FmapMemBlock *)(heap + offset);
    block->handle = -1;
    next = (FmapMemBlock *)(heap + block->next);
    if (next->handle == -1) {
        block->next = next->next;
        next = (FmapMemBlock *)(heap + next->next);
        next->prev = offset;
    }
    if (block->prev != -1) {
        prev = (FmapMemBlock *)(heap + block->prev);
        if (prev->handle == -1) {
            prev->next = block->next;
            next->prev = block->prev;
        }
    }
    return 1;
}
