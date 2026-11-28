#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapMemWork { u8 pad0[0x14]; u16 handleNum; } FmapMemWork;
typedef struct FmapMemBlock { s32 prev; s32 next; s32 handle; } FmapMemBlock;
extern s32 D_005A6BB0[];
/* code */
/* Returns the data address of field memory handle no (just after its block header), or -1 if unused. */
FmapMapData *FMAP_maddress(s16 no)
{
    s32 *table = D_005A6BB0;
    s32 offset = table[no];
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    u8 *heap;

    if (offset == -1) {
        return (FmapMapData *)offset;
    }
    heap = (u8 *)&table[work->handleNum];
    return (FmapMapData *)(heap + offset + sizeof(FmapMemBlock));
}
