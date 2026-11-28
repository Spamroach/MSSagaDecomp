#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
#define GLB_PARTS_TBL ((GlbRecF6A8 *)0x01FEC6A8)
/* code */
/* Checks whether part `itemNo` still fits in the 4 slots of `parts` when slot `skip` is replaced (sizes in unk1). */
s32 func_0056DAF0(s32 *parts, s32 skip, s32 itemNo)
{
    s32 i;
    s32 room;

    room = 4;
    for (i = 0; i < 4; i++) {
        if (parts[i] != 0xFFFF && i != skip) {
            room -= GLB_PARTS_TBL[GLB_DATA->unk22FC[parts[i]].unk20].unk1;
        }
    }
    return GLB_PARTS_TBL[GLB_DATA->unk22FC[itemNo].unk20].unk1 <= room;
}
