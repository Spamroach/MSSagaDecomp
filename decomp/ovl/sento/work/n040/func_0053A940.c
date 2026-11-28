#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesModelEntry { s32 modelID; s32 unk4; s32 texID[16]; s32 unk48; s32 unk4C; s32 unk50; s32 unk54; u8 pad58[0x30]; s32 texDict[16]; s32 model[16]; u8 unk108; u8 pad109[0x1F]; } SesModelEntry;
extern SesModelEntry D_005DF058[11];
extern s8 D_00594478[9];
extern s8 D_00594488[8];
extern s8 D_00594490[5];
extern s8 D_00594498[5];
extern u8 D_005944A0[][9];
extern u8 D_00594600[][8];
extern u8 D_00594738[];
extern u8 D_00594768[];
extern u8 D_00594798[][5];
extern u8 D_00594890[][5];
extern u8 D_00594E38[];
extern s16 D_00595008[];
/* GlbRec1DA8.unk52 and GlbRec1BAE8.unk3A are really 6 part numbers followed by a separate array of
 * 4 weapon numbers (offsets 0x5E / 0x46); this view gives the weapon arrays their own fields. */
typedef struct SesMsWeaponRec { u8 pad0[0x5E]; u16 weapon[4]; u8 pad66[0x16]; } SesMsWeaponRec;
typedef struct SesTekiWeaponRec { u8 pad0[0x46]; u16 weapon[4]; u8 pad4E[0x16]; } SesTekiWeaponRec;
typedef struct SesGlbWeaponView { u8 pad0[0x1DA8]; SesMsWeaponRec ms[11]; u8 pad22FC[0x197EC]; SesTekiWeaponRec teki[270]; } SesGlbWeaponView;
#define SES_GLB_WEAPON ((SesGlbWeaponView *)0x01FDD000)
/* code */
/* Merges the geometry of part model `part` into battle model slot `slot` (party 0..5, enemy 6..10) and frees the part model. */
void func_0053A940(u8 slot, u8 part)
{
    SesModelEntry *entry;
    GlbRec1DA8 *ms;
    GlbRec1BAE8 *teki;
    u16 type;
    u16 kind;
    u16 body;
    u8 i;

    entry = &D_005DF058[slot];
    switch (part) {
    case 0:
        if (slot < 6) {
            kind = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[0];
        } else {
            kind = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[0];
        }
        for (i = 0; i < 9; i++) {
            if (D_005944A0[kind][i] == 1) {
                B3D_AddGeometry(entry->modelID, D_00594478[i], entry->model[part], D_00594478[i]);
            }
        }
        if (entry->unk4 == 0 && D_005944A0[kind][2] == 1) {
            B3D_ModelSetNodeDisp(entry->modelID, 4, 1);
        }
        B3D_DelModel(entry->model[part]);
        break;
    case 1:
        if (slot < 6) {
            kind = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[5];
        } else {
            kind = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[5];
        }
        for (i = 0; i < 8; i++) {
            if (D_00594600[kind - 0x27][i] == 1) {
                B3D_AddGeometry(entry->modelID, D_00594488[i], entry->model[part], D_00594488[i]);
            }
        }
        B3D_DelModel(entry->model[part]);
        break;
    case 2:
        if (slot < 6) {
            kind = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[4];
        } else {
            kind = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[4];
        }
        for (i = 0; i < 5; i++) {
            if (D_00594890[kind - 0x7F][i] == 1) {
                B3D_AddGeometry(entry->modelID, D_00594498[i], entry->model[part], D_00594498[i]);
            }
        }
        B3D_DelModel(entry->model[part]);
        break;
    case 3:
        if (slot < 6) {
            kind = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[3];
        } else {
            kind = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[3];
        }
        for (i = 0; i < 5; i++) {
            if (D_00594798[kind - 0x4E][i] == 1) {
                B3D_AddGeometry(entry->modelID, D_00594490[i], entry->model[part], D_00594490[i]);
            }
        }
        B3D_DelModel(entry->model[part]);
        break;
    case 4:
        if (slot < 6) {
            kind = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[2];
        } else {
            kind = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[2];
        }
        if (D_00594768[kind - 0xDD] == 1) {
            B3D_AddGeometry(entry->modelID, 0x14, entry->model[part], 0x14);
            B3D_DelModel(entry->model[part]);
        }
        break;
    case 5:
        if (slot < 6) {
            kind = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[1];
        } else {
            kind = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[1];
        }
        if (D_00594738[kind - 0xAE] == 1) {
            B3D_AddGeometry(entry->modelID, 0x13, entry->model[part], 0x13);
            B3D_DelModel(entry->model[part]);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        if (slot < 6) {
            ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0];
            kind = ms->unk22[part - 6].part - 0x19C;
            type = ms->unk22[part - 6].type;
        } else {
            teki = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2];
            kind = teki->unk22[part - 6].part - 0x19C;
            type = teki->unk22[part - 6].type;
        }
        switch (type) {
        case 0:
        case 1:
        case 5:
            break;
        case 4:
            if (kind >= 0x17) {
                kind += 0x1A1;
            }
        case 2:
        case 3:
            B3D_AddGeometry(entry->modelID, D_00594E38[kind], entry->model[part], D_00594E38[kind]);
            B3D_DelModel(entry->model[part]);
            break;
        }
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        if (slot < 6) {
            kind = SES_GLB_WEAPON->ms[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].weapon[part - 12] - 0x15F;
            body = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[0];
        } else {
            kind = SES_GLB_WEAPON->teki[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].weapon[part - 12] - 0x15F;
            body = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[0];
        }
        B3D_AddGeometry(entry->modelID, D_00595008[kind], entry->model[part], D_00595008[kind]);
        kind += 0x15F;
        if (kind >= 0x16B && kind < 0x174) {
            if (D_005944A0[body][2] == 1) {
                B3D_ModelSetNodeDisp(entry->modelID, 4, 1);
                entry->unk4 = 0;
            }
            if (kind == 0x16E) {
                B3D_AddGeometry(entry->modelID, 0x28, entry->model[part], 0x28);
                B3D_AddGeometry(entry->modelID, 0x29, entry->model[part], 0x29);
                B3D_AddGeometry(entry->modelID, 0x2A, entry->model[part], 0x2A);
                B3D_AddGeometry(entry->modelID, 0x2B, entry->model[part], 0x2B);
            }
        }
        B3D_DelModel(entry->model[part]);
        break;
    }
}
