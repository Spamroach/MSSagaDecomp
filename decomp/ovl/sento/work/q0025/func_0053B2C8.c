#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s8 D_00594980[31];
extern u8 D_005949A0[];
extern u8 D_005949F8[][31];
/* code */
/* Adds the body geometry of enemy model slot `slot` (6..10) from its base model and frees that model. */
void func_0053B2C8(u8 slot)
{
    SesModelEntry *entry;
    u8 *bodyType;
    u8 i;

    entry = &D_005DF058[slot];
    bodyType = &D_005949A0[(u16)(GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[0] - 0x10C)];
    for (i = 0; i < 31; i++) {
        if (D_005949F8[*bodyType][i] == 1) {
            B3D_AddGeometry(entry->modelID, D_00594980[i], entry->modelHandle[0], D_00594980[i]);
        }
    }
    B3D_DelModel(entry->modelHandle[0]);
}
