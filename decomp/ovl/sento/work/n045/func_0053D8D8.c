#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005949A0[];
/* code */
/* Classifies an enemy unit's MS: 0 when its slots 3-5 are all filled, else 1, or 2 when its MS kind has no entry (0xFF) in D_005949A0. */
s32 func_0053D8D8(u8 id)
{
    GlbRec1BAE8 *ms;

    ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2];
    if (ms->unk3A[4] != 0xFFFF && ms->unk3A[3] != 0xFFFF && ms->unk3A[5] != 0xFFFF) {
        return 0;
    }
    if (D_005949A0[(u16)(ms->unk3A[0] - 0x10C)] != 0xFF) {
        return 1;
    }
    return 2;
}
