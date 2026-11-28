#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptPart { u8 unk0; u8 unk1; u8 unk2; u8 unk3; u8 unk4; u8 unk5; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; s16 unk14; s16 unk16; s16 unk18; } CptPart;
/* code */
/* Moves a monitor frame part along its rectangle (x unkA..unkE, y unkC..unk10) by unk2 per frame, turning the corner when it overshoots; counts up to two turns in unk3. */
void func_00559B08(CptPart *part)
{
    u8 dir;
    u16 limit;

    dir = part->unk1;
    if (part->unk1 == 0) {
        part->unk8 -= part->unk2;
        limit = part->unkC;
        if (part->unk8 < part->unkC) {
            part->unk6 += limit - part->unk8;
            part->unk8 = limit;
            part->unk1 = 3;
        }
    } else if (part->unk1 == 1) {
        part->unk8 += part->unk2;
        limit = part->unk10;
        if (part->unk8 > part->unk10) {
            part->unk6 -= part->unk8 - limit;
            part->unk8 = limit;
            part->unk1 = 2;
        }
    } else if (part->unk1 == 2) {
        part->unk6 -= part->unk2;
        limit = part->unkA;
        if (part->unk6 < part->unkA) {
            part->unk8 -= limit - part->unk6;
            part->unk6 = limit;
            part->unk1 = 0;
        }
    } else {
        part->unk6 += part->unk2;
        limit = part->unkE;
        if (part->unk6 > part->unkE) {
            part->unk8 += part->unk6 - limit;
            part->unk6 = limit;
            part->unk1 = 1;
        }
    }
    if (part->unk3 < 2 && dir != part->unk1) {
        part->unk3++;
    }
}
