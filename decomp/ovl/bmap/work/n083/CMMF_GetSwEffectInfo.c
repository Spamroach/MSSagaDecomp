#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u16 D_00595E60[][2];
/* code */
/* Picks the screen-wipe effect parameters from the kinds of the (up to five) units of the party. */
u16 *CMMF_GetSwEffectInfo(void)
{
    s32 kindMask;
    s32 special;
    s32 i;
    s32 index;
    s32 unitNo;

    kindMask = 0;
    special = -1;
    for (i = 0; i < 5; i++) {
        if (((u16 *)0x01FEFF54)[i] == 0xFFFF) {
            continue;
        }
        unitNo = ((u16 *)0x01FEFF54)[i];
        /* unit records of 0x14 bytes: +0 kind, +4 attribute */
        if (*(u16 *)(unitNo * 0x14 + 0x01FEFFB4) == 0xC0) {
            special = 8;
        }
        switch (*(u16 *)(unitNo * 0x14 + 0x01FEFFB0)) {
        case 0:
        case 8:
            break;
        case 1:
        case 9:
            kindMask |= 2;
            break;
        case 2:
        case 10:
            kindMask |= 4;
            break;
        case 3:
        case 11:
            kindMask |= 8;
            break;
        case 4:
        case 12:
            kindMask |= 0x10;
            break;
        case 5:
        case 13:
            kindMask |= 0x20;
            break;
        case 6:
        case 14:
            kindMask |= 0x40;
            break;
        case 7:
        case 15:
            kindMask |= 0x80;
            break;
        }
    }
    if (kindMask & 0x40) {
        index = 6;
    } else if (kindMask & 0x20) {
        index = 5;
    } else if (kindMask & 0x80) {
        index = 7;
    } else if (kindMask & 0x10) {
        index = 4;
    } else if (kindMask & 8) {
        index = 3;
    } else if (kindMask & 4) {
        index = 2;
    } else if (kindMask & 2) {
        index = 1;
    } else {
        index = 0;
    }
    if (special >= 0) {
        index = special;
    }
    return D_00595E60[index];
}
