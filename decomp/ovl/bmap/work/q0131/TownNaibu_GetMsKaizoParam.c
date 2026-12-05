#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Works out the status values a unit's MS (stock == 0) or a stocked MS would have after one more upgrade of the given kind (0 HP, 2 mobility, 3 attack). */
void TownNaibu_GetMsKaizoParam(TownKaizoParam *param, s32 *out)
{
    s8 kind = param->kind;
    s32 no = param->msNo;
    u8 level;
    s16 base;
    s16 atk1;
    s16 atk2;
    s16 add1;
    s16 add2;

    if (kind == 0) {
        if (param->stock == 0) {
            level = GLB_DATA->unk1DA8[no].unk12;
            base = GLB_DATA->unk1DA8[no].unk16[0];
            add1 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[0]].unk20].unk2;
        } else {
            level = GLB_DATA->unkBD8[no].unk12;
            base = GLB_DATA->unkBD8[no].unk16[0];
            add1 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[0]].unk20].unk2;
        }
        out[0] = base + func_699198(add1, level, 0);
        out[0] = func_698D80(out[0], 1);
        out[1] = -1;
    } else if (kind == 1) {
    } else if (kind == 2) {
        if (param->stock == 0) {
            level = GLB_DATA->unk1DA8[no].unk14;
            base = GLB_DATA->unk1DA8[no].unk16[4];
            add1 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[0]].unk20].unkC;
        } else {
            level = GLB_DATA->unkBD8[no].unk14;
            base = GLB_DATA->unkBD8[no].unk16[4];
            add1 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[0]].unk20].unkC;
        }
        out[0] = base + func_699198(add1, level, 2);
        out[0] = func_698D80(out[0], 0);
        out[1] = -1;
    } else if (kind == 3) {
        if (param->stock == 0) {
            level = GLB_DATA->unk1DA8[no].unk13;
            atk1 = GLB_DATA->unk1DA8[no].unk16[1];
            atk2 = GLB_DATA->unk1DA8[no].unk16[2];
            add1 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[0]].unk20].unk6;
            add2 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[0]].unk20].unk8;
        } else {
            level = GLB_DATA->unkBD8[no].unk13;
            atk1 = GLB_DATA->unkBD8[no].unk16[1];
            atk2 = GLB_DATA->unkBD8[no].unk16[2];
            add1 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[0]].unk20].unk6;
            add2 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[0]].unk20].unk8;
        }
        out[0] = atk1 + func_699198(add1, level, 1);
        out[0] = func_698D80(out[0], 0);
        out[1] = atk2 + func_699198(add2, level, 1);
        out[1] = func_698D80(out[1], 0);
    }
}
