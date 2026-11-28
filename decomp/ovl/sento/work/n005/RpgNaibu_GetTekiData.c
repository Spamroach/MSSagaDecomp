#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Gets pointers to an enemy's battle record and its type records (out[0..2]); returns 0, or -1 if the unit is not an enemy. */
s32 RpgNaibu_GetTekiData(u8 id, void **out)
{
    u16 kind;

    if (TekiMikataHantei(id) == 2) {
        id -= 6;
        kind = GLB_DATA->unk12F60[id].unk0;
        out[0] = &GLB_DATA->unk12F60[id];
        out[1] = &GLB_DATA->unk144C8[GLB_DATA->unk12FB0[kind].unk4];
        out[2] = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[kind].unk2];
        return 0;
    }
    return -1;
}
