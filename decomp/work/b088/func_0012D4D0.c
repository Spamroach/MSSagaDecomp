#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct { u16 type; u16 part; } MsPartEntry;
/* Data block at 0x01FDD000. The records must be 4-byte aligned (u32 members): gcc then keeps the field offset in the load instead of folding it into the base constant. */
typedef struct { u8 unk0; u8 pad1[3]; u32 unk4[2]; } MsWorkRecB90;
typedef struct { u16 unk0; u8 pad2[2]; u32 unk4[2]; u16 unkC[4]; u8 pad14[0x34]; } MsWorkRecBF8;
typedef struct { u16 unk0; MsPartEntry parts[6]; u16 unk1A; u32 unk1C[5]; u16 unk30; u16 unk32; u8 pad34[0xA]; u16 unk3E[4]; u8 pad46[0x36]; } MsWorkRec1DC8;
typedef struct { u16 unk0; u8 pad2[2]; u32 unk4[9]; } MsWorkRec231C;
typedef struct { u8 unk0; u8 pad1[3]; u32 unk4[7]; } MsWorkRecBFBC;
typedef struct { u16 unk0; MsPartEntry parts[6]; u16 unk1A; u32 unk1C[2]; u16 unk24; u16 unk26[4]; u8 pad2E[0x36]; } MsWorkRec1BB08;
typedef struct {
    u32 pad0[0xB88 / 4];
    u8 unkB88;
    u8 unkB89[7];
    MsWorkRecB90 unkB90[8];
    u8 padBF0[8];
    MsWorkRecBF8 unkBF8[45];
    u8 pad18A0[0x528];
    MsWorkRec1DC8 unk1DC8[11];
    MsWorkRec231C unk231C[1002];
    u8 padBFAC[0x10];
    MsWorkRecBFBC unkBFBC[2010];
    u8 pad1BAFC[0xC];
    MsWorkRec1BB08 unk1BB08[16];
} MsWork;
#define MS_WORK ((MsWork *)0x01FDD000)
extern void B3D_ModelSetNodeAlpha(s32 model, s32 node, s32 alpha);
extern s16 D_00287B40[];
extern u32 D_00287BB0[];
/* code */
/* Builds the geometry of one equipment slot of a unit's model (model unit+1) from the parts loaded in temp model 25. */
void func_0012D4D0(UnitEquipInfo *info, u8 unit, u8 slot)
{
    u16 part;
    u16 word;
    u16 kind;
    u16 type;
    u16 key;
    u8 variant;
    u8 color;
    u8 i;

    part = D_004EF790[unit].unk2[1][slot];
    switch (slot) {
    case 0:
        for (i = 0; i < 9; i++) {
            if (D_00286FD8[part][i] == 1) {
                B3D_AddGeometry(unit + 1, D_00286FB0[i], 25, D_00286FB0[i]);
            }
        }
        if (D_004EFB08[unit] == 0 && D_00286FD8[part][2] == 1) {
            B3D_ModelSetNodeDisp(unit + 1, 4, 1);
        }
        break;
    case 1:
        for (i = 0; i < 8; i++) {
            if (D_00287138[part - 0x27][i] == 1) {
                B3D_AddGeometry(unit + 1, D_00286FC0[i], 25, D_00286FC0[i]);
            }
        }
        break;
    case 2:
        for (i = 0; i < 5; i++) {
            if (D_002873C8[part - 0x7F][i] == 1) {
                B3D_AddGeometry(unit + 1, D_00286FD0[i], 25, D_00286FD0[i]);
            }
        }
        break;
    case 3:
        for (i = 0; i < 5; i++) {
            if (D_002872D0[part - 0x4E][i] == 1) {
                B3D_AddGeometry(unit + 1, D_00286FC8[i], 25, D_00286FC8[i]);
            }
        }
        break;
    case 4:
        if (D_002872A0[part - 0xDD] == 1) {
            B3D_AddGeometry(unit + 1, 0x14, 25, 0x14);
        }
        break;
    case 5:
        if (D_00287270[part - 0xAE] == 1) {
            B3D_AddGeometry(unit + 1, 0x13, 25, 0x13);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        word = info->unk6[unit];
        kind = word & 0x3FFF;
        if (kind < 0x1A) {
            if (kind < 6) {
                variant = MS_WORK->unkB90[MS_WORK->unkB89[kind]].unk0;
            } else {
                variant = kind - 6;
            }
            part = MS_WORK->unk1DC8[variant].parts[slot - 6].part - 0x19C;
            type = MS_WORK->unk1DC8[variant].parts[slot - 6].type;
        } else if (kind < 0x47) {
            return;
        } else if ((word >> 14) == 0) {
            part = MS_WORK->unk1BB08[kind - 0x47].parts[slot - 6].part - 0x19C;
            type = MS_WORK->unk1BB08[kind - 0x47].parts[slot - 6].type;
        } else if ((word >> 14) == 1) {
            type = MS_WORK->unk1BB08[kind - 0x47].parts[slot - 6].type;
            part = MS_WORK->unk1BB08[kind - 0x47].parts[slot - 6].part - 0x19C;
            if (type >= 2) {
                return;
            }
        } else {
            return;
        }
        switch (type) {
        case 0:
            color = MS_WORK->unkBFBC[MS_WORK->unk231C[part + 0x19C].unk0].unk0 >> 5;
            if (color != 7) {
                B3D_ModelSetMaterialColorInFrame((s32)&D_00287BB0[color], 7, unit + 0x16, 0x98);
                B3D_ModelSetNodeAlpha(unit + 0x16, 0x98, 1);
                B3D_ModelSetMaterialAlpha(0xFF, unit + 0x16, 0x98);
            }
            B3D_JointModel(unit + 1, unit + 0x16, D_00287970[part], D_00287970[part]);
            return;
        case 1:
            B3D_JointModel(unit + 1, unit + 0x16, D_00287970[part], D_00287970[part]);
            return;
        case 4:
            if (part >= 0x17) {
                part += 0x1A1;
            }
        case 2:
        case 3:
            B3D_AddGeometry(unit + 1, D_00287970[part], 25, D_00287970[part]);
            break;
        case 5:
            break;
        }
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        word = info->unk6[unit];
        kind = word & 0x3FFF;
        if (kind < 0x1A) {
            if (kind < 6) {
                variant = MS_WORK->unkB90[MS_WORK->unkB89[kind]].unk0;
            } else {
                variant = kind - 6;
            }
            part = MS_WORK->unk1DC8[variant].unk3E[slot - 12] - 0x15F;
            key = MS_WORK->unk1DC8[variant].unk32;
        } else if (kind < 0x47) {
            part = MS_WORK->unkBF8[kind - 0x1A].unkC[slot - 12] - 0x15F;
            key = MS_WORK->unkBF8[kind - 0x1A].unk0;
        } else if ((word >> 14) == 0) {
            part = MS_WORK->unk1BB08[kind - 0x47].unk26[slot - 12] - 0x15F;
            key = MS_WORK->unk1BB08[kind - 0x47].unk1A;
        } else {
            return;
        }
        B3D_AddGeometry(unit + 1, D_00287B40[part], 25, D_00287B40[part]);
        part += 0x15F;
        if (part >= 0x16B && part <= 0x173) {
            if (D_004EF790[unit].unk2[0][0] == key && D_00286FD8[key][2] == 1) {
                B3D_ModelSetNodeDisp(unit + 1, 4, 1);
            }
            D_004EFB08[unit] = 0;
            if (part == 0x16E) {
                B3D_AddGeometry(unit + 1, 0x28, 25, 0x28);
                B3D_AddGeometry(unit + 1, 0x29, 25, 0x29);
                B3D_AddGeometry(unit + 1, 0x2A, 25, 0x2A);
                B3D_AddGeometry(unit + 1, 0x2B, 25, 0x2B);
            }
        }
        break;
    }
    B3D_DelModel(25);
}
