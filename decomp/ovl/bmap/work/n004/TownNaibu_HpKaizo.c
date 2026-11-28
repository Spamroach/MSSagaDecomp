#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 func_699198(s32 base, s32 level, s32 kind);
extern s32 func_6992A0(s16 hp, s16 maxHp, s16 add);
/* code */
/* Raises the HP upgrade level of a unit's MS (stock == 0, also adjusting the party slot's current HP) or a stocked MS; returns the new max HP (max 9999) or -1. */
s32 TownNaibu_HpKaizo(s16 no, s8 stock)
{
    GlbRecB90 *slot = NULL;
    u16 partNo;
    s32 i;

    if (stock == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[no];
        s16 add;
        s16 hp;

        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB90[i].unk0 != 0xFF && GLB_DATA->unkB90[i].unk0 == no) {
                slot = &GLB_DATA->unkB90[i];
                break;
            }
        }
        if (slot == NULL) {
            return -1;
        }
        partNo = ms->unk52[0];
        add = func_699198((s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk2, ms->unk12, 0);
        slot->unk4 = func_6992A0(slot->unk4, ms->unk16[0], add);
        ms->unk16[0] = add + (s16)ms->unk16[0];
        ms->unk12++;
        hp = ms->unk16[0];
        if (hp >= 10000) {
            hp = 9999;
        }
        return hp;
    } else {
        GlbRecBD8 *ms = &GLB_DATA->unkBD8[no];
        s16 hp;

        partNo = ms->unk20[0];
        ms->unk16[0] += func_699198((s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk2, ms->unk12, 0);
        ms->unk12++;
        hp = ms->unk16[0];
        return (hp > 9999) ? 9999 : hp;
    }
}
