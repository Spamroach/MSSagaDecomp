#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefRec5F01F0 { u8 unk0; u8 unk1; u8 unk2; u8 pad3; u16 unk4; u16 unk6; s32 unk8; s32 unkC; u8 unk10; u8 pad11[3]; } SefRec5F01F0;
/* code */
/* Detaches a unit's weapon model; type nonzero deletes it and its textures, zero only hides it. */
void SEF_WeaponEraseCustomMS(u8 unit, u8 type)
{
    SefRec5F01F0 *rec;
    B3dModel *model;

    rec = &D_005F01F0[unit];
    if (!(rec->unk0 & 1)) {
        return;
    }
    if (rec->unk8 != 0xFFFF) {
        B3D_RemoveChildModel(rec->unk8);
        if (type) {
            B3D_DelModel(rec->unk8);
            B3D_DelTextureDictionary(rec->unkC);
        } else if (rec->unk8 != 0xFFFF) {
            model = B3D_GetModel(rec->unk8);
            model->unkE &= 0xFFFE;
        }
    }
    rec->unk4 = 0xFFFF;
    rec->unk0 &= 0xE6;
}
