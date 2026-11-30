#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefRec5F01F0 { u8 unk0; u8 unk1; u8 unk2; u8 pad3; u16 unk4; u16 unk6; s32 unk8; u8 padC[4]; u8 unk10; u8 pad11[3]; } SefRec5F01F0;
/* code */
/* Steps the fade-in / fade-out of the 11 custom weapon models and finishes each fade when its counter runs out. */
void func_005739C0(void)
{
    SefRec5F01F0 *rec = D_005F01F0;
    s32 i;
    u8 alpha;

    for (i = 0; i < 11; i++, rec++) {
        if (rec->unk0 & 2) {
            u8 count = --rec->unk10;
            if (count != 0) {
                alpha = (4 - count) << 6;
            } else {
                alpha = 0xFF;
            }
            B3D_ModelSetMaterialAlpha(alpha, rec->unk8, -1);
            if (rec->unk10 == 0) {
                if (rec->unk0 & 1) {
                    if (rec->unk0 & 8) {
                        B3D_ModelSetNodeAlpha(rec->unk8, 0x65, 0);
                    } else {
                        B3D_ModelSetNodeAlpha(rec->unk8, 0x64, 0);
                    }
                }
                rec->unk0 &= ~2;
            }
        } else if (rec->unk0 & 4) {
            s32 handle = rec->unk8;
            u8 count;
            rec->unk10--;
            count = rec->unk10;
            alpha = count << 6;
            if (handle != 0xFFFF) {
                B3D_ModelSetMaterialAlpha(alpha, handle, -1);
            }
            if (rec->unk10 == 0) {
                if (rec->unk0 & 1) {
                    if (rec->unk0 & 8) {
                        SEF_WeaponEraseCustomMS(i, 0);
                    } else {
                        SEF_WeaponEraseCustomMS(i, 1);
                    }
                }
                rec->unk0 &= ~4;
                SEF_WeaponDispCustomMS(i, rec->unk6, 1, rec->unk2, 0);
            }
        }
    }
}
