#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BigDGMapWork { u8 state; s8 jotai; u8 pad2[2]; s32 unk4; s32 unk8; s32 texture; u8 pad10[0x14]; s16 mapNo; s16 floor; s16 unk28; u8 pad2A; u8 unk2B; } BigDGMapWork;
extern s8 D_0058EEF8;
extern Task *D_00630F50;
/* code */
/* Returns the big dungeon map's state, or 4 when no dungeon map is loaded. */
s32 GM_GetJotaiBigDGMap(void)
{
    if (D_0058EEF8 == 0) {
        return 4;
    }
    return ((BigDGMapWork *)D_00630F50->state)->jotai;
}
