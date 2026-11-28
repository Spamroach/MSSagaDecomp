#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns the melee attack power of a unit with weapon bukiNo, adjusted by the first attack up/down status found. */
s32 SentoNaibu_GetKakutoKogeki(u8 id, u16 bukiNo)
{
    s8 list[16];
    s32 kogeki;
    s32 count;
    s32 change;
    s32 minus;
    s32 i;

    kogeki = Naibu_GetMsKakuto(id);
    if (kogeki < 0) {
        kogeki = 0;
    }
    if (bukiNo != 0x7FFF) {
        if (bukiNo < 983) {
            kogeki += (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[bukiNo].unk20].unk2;
        } else {
            PS2_SysError2("S-Naibu:bukiNo Error %d (GetKakutoKogeki)\n", bukiNo);
        }
    }
    kogeki += Naibu_GetCharKakuto(id);
    count = Naibu_GetMsJyotaiIjyo(id, list);
    minus = 1;
    if (kogeki >= 0) {
        minus = 0;
    }
    for (i = 0; i < count; i++) {
        if (list[i] == 7) {
            change = kogeki / 4;
            if (minus) {
                kogeki -= change;
            } else {
                kogeki += change;
            }
            break;
        }
        if (list[i] == 8) {
            change = kogeki / 4;
            if (minus) {
                kogeki += change;
            } else {
                kogeki -= change;
            }
            break;
        }
        if (list[i] == 9) {
            change = kogeki * 15 / 100;
            if (minus) {
                kogeki -= change;
            } else {
                kogeki += change;
            }
            break;
        }
        if (list[i] == 10) {
            change = kogeki * 15 / 100;
            if (minus) {
                kogeki += change;
            } else {
                kogeki -= change;
            }
            break;
        }
    }
    return kogeki;
}
