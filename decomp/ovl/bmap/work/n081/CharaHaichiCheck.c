#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns 1 if the character should be placed on the map: story-scripted cases first, else when it is in the party. */
s32 CharaHaichiCheck(s32 chara, s32 map)
{
    s32 progress;
    s32 member;
    s32 baseMap;
    u32 i;

    progress = EvtGetHensu(6);
    if (map == 0xC7 && progress == 0x12D) {
        return 0;
    }
    switch (chara) {
    case 9:
        if (map == 0x3F) {
            if (progress >= 0x23 && progress < 0x4B) {
                return 1;
            }
            return progress >= 0x5C && progress < 0x8E;
        }
        break;
    case 8:
        if (map == 0x59 && (progress >= 0x55 && progress < 0x8E)) {
            return 1;
        }
        break;
    case 11:
        if (map == 0x9C) {
            if (progress >= 0x88 && progress < 0xC3) {
                return 1;
            }
            if (progress >= 0x68 && progress < 0x6A) {
                return 1;
            }
        }
        break;
    case 24:
        if (map == 0x56 && progress < 0x114) {
            return 1;
        }
        break;
    case 25:
        if (map == 0x56 && progress < 0x8E) {
            return 1;
        }
        break;
    case 26:
        if (map == 0x5A && progress < 0x113) {
            return 1;
        }
        break;
    case 49:
        if (map == 0x8F && progress < 0x87) {
            return 1;
        }
        break;
    case 19:
        if (map == 0xC8) {
            if (progress < 0x129) {
                return 1;
            }
            if (progress >= 0x12E) {
                return 1;
            }
        } else if (map == 0xC5 && (progress >= 0x12A && progress < 0x12E)) {
            return 1;
        }
        break;
    case 50:
        baseMap = 0xD4;
        goto lastBattle;
    case 12:
        baseMap = 0xE4;
    lastBattle:
        if (map == baseMap) {
            if (progress < 0x12B) {
                return 1;
            }
            if (progress >= 0x12E) {
                return 1;
            }
        } else if (map == 0xC5 && (progress >= 0x12B && progress < 0x12E)) {
            return 1;
        }
        break;
    }
    member = chara - 1;
    if (member < 11) {
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB90[i].unk0 == member) {
                return 1;
            }
        }
    }
    return 0;
}
