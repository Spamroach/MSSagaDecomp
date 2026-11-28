#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 func_699198(s32 base, s32 level, s32 kind);
/* code */
/* Raises the attack upgrade level of a unit's MS (stock == 0) or a stocked MS and returns its two new attack values in out[2]. */
void TownNaibu_KogekiKaizo(s16 no, s8 stock, s32 *out)
{
    u8 level;
    s16 base1;
    s16 base2;
    u16 partNo;

    if (stock == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[no];

        level = ms->unk13;
        partNo = ms->unk52[0];
        base1 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk6;
        base2 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk8;
        ms->unk16[1] += func_699198(base1, level, 1);
        ms->unk16[2] += func_699198(base2, level, 1);
        ms->unk13++;
        out[0] = (s16)ms->unk16[1];
        out[1] = (s16)ms->unk16[2];
    } else {
        GlbRecBD8 *ms = &GLB_DATA->unkBD8[no];

        level = ms->unk13;
        partNo = ms->unk20[0];
        base1 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk6;
        base2 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk8;
        ms->unk16[1] += func_699198(base1, level, 1);
        ms->unk16[2] += func_699198(base2, level, 1);
        ms->unk13++;
        out[0] = (s16)ms->unk16[1];
        out[1] = (s16)ms->unk16[2];
    }
}
