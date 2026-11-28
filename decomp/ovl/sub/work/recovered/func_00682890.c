#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Keep the comparison immediates in the PS2 compiler's scratch registers. */
#ifdef __mips__
#define SOBI_COMPARE(reg, value) ({ register s32 limit __asm__(reg) = (value); limit; })
#else
#define SOBI_COMPARE(reg, value) (value)
#endif
/* Automatic equip: takes every removable part off the member's MS, asks the set-up window for the best set and equips each part of it that is not equipped yet. */
void func_00682890(s32 charaNo, s32 kind)
{
    SobiSetUpCell autoSet[8];
    GlbRec1DA8 *ms;
    GlbRecBFA8 *info;
    SobiSetUpCell *entry;
    s32 i;
    s32 hand;
    s32 argPart;
    s32 partSub;
    u16 part;
    u16 oldType;
    u16 oldPart;

    entry = autoSet;
    ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[charaNo]].unk0];
    for (i = 5; i >= 0; i--) {
        part = ms->unk22[i].part;
        if (part == 0xFFFF) {
            continue;
        }
        info = &GLB_PART_INFO[GLB_DATA->unk22FC[part].unk20];
        partSub = info->unkF;
        if (info->unkE != 5 && partSub != 0 && part != 0x264) {
            SUBGAMEN_SobiSetUpWinDelSobiPiece(i);
            func_00681160(charaNo, -1, -1, -1, i);
        }
    }
    SUBGAMEN_SobiSetUpWinAutoSetSobi(kind, charaNo, autoSet);
    for (i = 0; i < 8; i++) {
        part = entry[i].item;
        if (part == SOBI_COMPARE("v0", 0xFFFF)) {
            continue;
        }
        oldType = entry[i].x;
        oldPart = entry[i].y;
        if (SBMF_GlbQueryEquipment(charaNo, part, 0, 0) != SOBI_COMPARE("v1", -1)) {
            continue;
        }
        argPart = part;
        if (func_00682858(part) == SOBI_COMPARE("v1", 1)) {
            if (i == SOBI_COMPARE("v0", 2)) {
                goto leftHand;
            }
            hand = 0;
#ifdef __mips__
            __asm__("" : "+r"(hand));
#endif
            if (i == SOBI_COMPARE("v0", 4)) {
                goto equip;
            }
            hand = 0;
            if (i != SOBI_COMPARE("v0", 5)) {
                goto equip;
            }
leftHand:
            hand = 1;
            argPart = part;
equip:
            SBMF_GlbAddEquipment(charaNo, argPart, oldType, oldPart, hand, 0, 0, 0, 0);
        } else {
            SBMF_GlbAddEquipment(charaNo, part, oldType, oldPart, -1, 0, 0, 0, 0);
        }
    }
}

#undef SOBI_COMPARE
