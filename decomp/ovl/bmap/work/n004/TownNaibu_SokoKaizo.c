#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Raises the armour upgrade level of a unit's MS (stock == 0) or a stocked MS by one and returns the new armour (max 999). */
s32 TownNaibu_SokoKaizo(s16 no, s8 stock)
{
    u16 partNo;

    if (stock == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[no];
        s16 armor;

        partNo = ms->unk52[0];
        ms->unk16[3] += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unkA / 10;
        ms->unk13++;
        armor = ms->unk16[3];
        if (armor >= 1000) {
            armor = 999;
        }
        return armor;
    } else {
        GlbRecBD8 *ms = &GLB_DATA->unkBD8[no];
        s16 armor;

        partNo = ms->unk20[0];
        ms->unk16[3] += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unkA / 10;
        ms->unk13++;
        armor = ms->unk16[3];
        return (armor > 999) ? 999 : armor;
    }
}
