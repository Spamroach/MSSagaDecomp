#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 func_699198(s32 base, s32 level, s32 kind);
/* code */
/* Raises the mobility upgrade level of a unit's MS (stock == 0) or a stocked MS by one and returns the new mobility (max 999). */
s32 TownNaibu_UndoKaizo(s16 no, s8 stock)
{
    u16 partNo;

    if (stock == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[no];
        s16 speed;

        partNo = ms->unk52[0];
        ms->unk16[4] += func_699198((s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unkC, ms->unk14, 2);
        ms->unk14++;
        speed = ms->unk16[4];
        if (speed >= 1000) {
            speed = 999;
        }
        return speed;
    } else {
        GlbRecBD8 *ms = &GLB_DATA->unkBD8[no];
        s16 speed;

        partNo = ms->unk20[0];
        ms->unk16[4] += func_699198((s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unkC, ms->unk14, 2);
        ms->unk14++;
        speed = ms->unk16[4];
        return (speed > 999) ? 999 : speed;
    }
}
