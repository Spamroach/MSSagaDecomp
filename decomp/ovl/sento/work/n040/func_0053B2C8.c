#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesModelEntry { s32 modelID; s32 unk4; s32 texID[16]; s32 unk48; s32 unk4C; s32 unk50; s32 unk54; u8 pad58[0x30]; s32 texDict[16]; s32 model[16]; u8 unk108; u8 pad109[0x1F]; } SesModelEntry;
extern SesModelEntry D_005DF058[11];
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
            B3D_AddGeometry(entry->modelID, D_00594980[i], entry->model[0], D_00594980[i]);
        }
    }
    B3D_DelModel(entry->model[0]);
}
