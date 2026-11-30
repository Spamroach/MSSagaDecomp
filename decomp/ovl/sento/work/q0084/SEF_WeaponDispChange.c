#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefRec5F01F0 { u8 unk0; u8 unk1; u8 unk2; u8 pad3; u16 unk4; u16 unk6; s32 unk8; s32 unkC; u8 unk10; u8 pad11[3]; } SefRec5F01F0;
extern void SEF_WeaponDispChange(u8 unit, u16 weapon, u8 disp, u8 type, u8 mode);
/* code */
/* Switches a unit's displayed weapon: queues a fade change if one is shown, else erases and redisplays it. */
void SEF_WeaponDispChange(u8 unit, u16 weapon, u8 disp, u8 type, u8 mode)
{
    SefRec5F01F0 *rec;
    u8 flags;
    u8 erase;

    rec = &D_005F01F0[unit];
    if ((rec->unk0 & 0x18) && !mode) {
        flags = rec->unk0 | 4;
        rec->unk6 = weapon;
        rec->unk2 = type;
        rec->unk10 = 4;
        rec->unk0 = flags;
        if (flags & 8) {
            if (rec->unk4 != 0xFFFF) {
                B3D_ModelSetNodeAlpha(rec->unk8, 0x65, 1);
            }
        } else if (flags & 0x10) {
            if (rec->unk4 != 0xFFFF) {
                B3D_ModelSetNodeAlpha(rec->unk8, 0x64, 1);
            }
        }
        return;
    }
    erase = 0xFF;
    if (!type) {
        if (rec->unk0 & 0x10) {
            erase = 1;
        }
    } else if (rec->unk0 & 8) {
        erase = 0;
    } else if (rec->unk0 & 0x10) {
        if (rec->unk4 != weapon) {
            erase = 1;
        }
    }
    if (erase != 0xFF) {
        SEF_WeaponEraseCustomMS(unit, erase);
    }
    SEF_WeaponDispCustomMS(unit, weapon, disp, type, mode);
}
