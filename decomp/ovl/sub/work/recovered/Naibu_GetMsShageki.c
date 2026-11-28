#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
s32 Naibu_GetMsShageki(u8 id)
{
    s32 side = TekiMikataHantei(id);
    s32 value;

    if (side == 1) {
        value = (s16)GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk16[2];
    } else if (side == 2) {
        value = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2].unk18[1];
    } else {
        return -1;
    }
    return value;
}
