#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_GetSobiBuki(u8 id, u16 *items, u16 *kinds);
/* code */
/* Sorts a unit's equipped weapons into the nine weapon-class slots used by the battle calculation
 * (slot 1 falls back to the unit's knuckle when no fist weapon is equipped). */
void SK_WeaponTypeSet(u8 unit, u16 *weapons)
{
    u16 items[8];
    u16 kinds[8];
    GlbRecBFA8 *part;
    GlbRec1DA8 *member;
    GlbRec1BAE8 *ms;
    s32 num;
    s32 i;
    s32 noNackle;
    u16 arm;
    u16 msArm;
    u8 type;

    noNackle = 0;
    for (i = 0; i < 9; i++) {
        weapons[i] = 0xFFFF;
    }
    num = SentoNaibu_GetSobiBuki(unit, items, kinds);
    for (i = 0; i < num && (s16)items[i] != -1; i++) {
        part = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[(s16)items[i]].unk20];
        switch ((s16)kinds[i]) {
        case 0:
            weapons[0] = items[i];
            break;
        case 1:
            if (weapons[2] == 0xFFFF) {
                weapons[2] = items[i];
            } else if ((s16)part->unk2 < (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[weapons[2]].unk20].unk2) {
                weapons[3] = weapons[2];
                weapons[2] = items[i];
            } else {
                weapons[3] = items[i];
            }
            break;
        case 2:
            weapons[6] = items[i];
            break;
        case 3:
            if (part->unk1A != 0 && part->unkF != 0x1E) {
                weapons[4] = items[i];
            }
            break;
        case 4:
            if (part->unk1A != 0) {
                type = part->unkF - 0x1B;
                if (type >= 4) {
                    weapons[5] = items[i];
                } else if (type < 2) {
                    if ((s16)items[i] == 0x1BD) {
                        weapons[1] = 0x26A;
                    } else {
                        weapons[1] = items[i];
                    }
                }
            }
            if (part->unk10 & 1) {
                noNackle = 1;
            }
            break;
        case 5:
            if (weapons[7] == 0xFFFF) {
                weapons[7] = items[i];
            } else if ((s16)part->unk2 < (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[weapons[7]].unk20].unk2) {
                weapons[8] = weapons[7];
                weapons[7] = items[i];
            } else {
                weapons[8] = items[i];
            }
            break;
        }
    }
    if (weapons[1] == 0xFFFF) {
        if (unit < 6) {
            member = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[unit]].unk0];
            if (member->unk52[4] != 0xFFFF) {
                arm = member->unk52[4];
                if (!(GLB_DATA->unkF6A8[arm].unk10 & 0x40000000) && noNackle == 0) {
                    weapons[1] = ComonNaibu_GetNackle(arm);
                }
            }
        } else {
            ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2];
            if (ms->unk3A[4] != 0xFFFF) {
                msArm = ms->unk3A[4];
                if (!(GLB_DATA->unkF6A8[msArm].unk10 & 0x40000000) && noNackle == 0) {
                    weapons[1] = ComonNaibu_GetNackle(msArm);
                }
            } else if (ms->unk3A[5] == 0xFFFF && ms->unk3A[3] == 0xFFFF && weapons[0] != 0xFFFF) {
                weapons[1] = weapons[0];
            }
        }
    }
}
