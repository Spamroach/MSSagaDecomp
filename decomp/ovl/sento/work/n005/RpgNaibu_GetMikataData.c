#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Gets pointers to a party member's character record and its MS records (out[0..2]); returns 0, or -1 if the unit is not a party member. */
s32 RpgNaibu_GetMikataData(u8 id, void **out)
{
    u8 chara;

    if (TekiMikataHantei(id) == 1) {
        chara = GLB_DATA->unkB89[id];
        out[0] = &GLB_DATA->unkB90[chara];
        out[1] = &GLB_DATA->unk1880[GLB_DATA->unkB90[chara].unk0];
        out[2] = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[chara].unk0];
        return 0;
    }
    return -1;
}
