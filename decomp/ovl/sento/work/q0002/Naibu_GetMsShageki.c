#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 TekiMikataHantei(u8 id);
/* code */
/* Returns the shooting attack value of the MS of a party member or of an enemy MS (-1 for an invalid unit). */
s32 Naibu_GetMsShageki(u8 id)
{
    s32 side = TekiMikataHantei(id);
    s32 shageki;

    if (side == 1) {
        shageki = (s16)GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk16[2];
    } else if (side == 2) {
        shageki = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2].unk18[1];
    } else {
        return -1;
    }
    return shageki;
}
