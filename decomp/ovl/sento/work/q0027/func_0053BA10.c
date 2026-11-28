#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesLink { u16 unk0; u16 unk2; } SesLink;
typedef struct SesEnshutsuData { u8 flags; u8 attacker; u8 target; u8 pad3; u16 kind; u16 tech; u16 unk8; u8 padA[0x1E]; } SesEnshutsuData;
typedef struct SesAnimSlot { u8 unk0; u8 pad1; u16 fileNo; } SesAnimSlot;
typedef struct SesFadeFlag { u8 unk0; u8 pad1; u16 unk2; } SesFadeFlag;
typedef struct GlbRec1BAE8 { u8 unk0; u8 pad1[0x11]; s8 unk12; u8 unk13; s32 unk14; u16 unk18[4]; u16 unk20; GlbPartEntry unk22[6]; u16 unk3A[10]; u8 unk4E[11]; u8 pad59[3]; s32 unk5C; s32 unk60; } GlbRec1BAE8;
typedef struct SentoActHit { u8 result; u8 pad1[0xB]; } SentoActHit;
typedef struct SentoActResult { union { u8 chara[0xD]; struct { u8 unit; u8 target[0xC]; }; }; u8 kind; u16 waza; u8 pad10[2]; u8 unk12; u8 pad13[0x15]; u8 unk28; u8 pad29[9]; u8 unk32; u8 pad33[0x35]; u8 unk68; SentoActHit hit[11]; u8 unkED[11][12]; u8 pad171[3]; s32 unk174[11][12]; s16 unk384[11][12]; u8 unk48C[11][12]; s32 hp[11][12]; s16 tp[11][12]; s32 unk828[11][12]; u8 padA38[0x210]; } SentoActResult;
typedef struct SesMsAnimData { u8 pad0[0x1A]; u16 unk1A; u8 pad1C[0x6C]; } SesMsAnimData;
extern SentoActResult actionResult[];
extern SesLink D_005E0FF8;
extern u16 D_005DEC90[200];
extern u8 D_005E0ED8;
extern SesAnimSlot D_005E1084[];
extern SesFadeFlag D_00595750[][3];
extern u8 D_005960F0[];
extern u16 D_0059B058[];
extern u16 D_00595CE0[];
extern SesLink D_005954F2[];
extern u8 D_00595338[];
extern u16 D_0059553E;
extern SesMsAnimData D_005962F8[];
extern u16 func_0053D9F8(u8 unit, u16 tech, u16 sub);
/* code */
/* Adds the animation files needed by one performance entry (looked up by its kind) to the load list; returns the new count. */
s32 func_0053BA10(SesEnshutsuData *data, s32 count, u8 no)
{
    u16 type;
    u16 fileNo;
    s32 i;
    s32 j;
    s32 result;
    u8 mask;
    u8 ofs;
    s16 signedNo;
    GlbRec1BAE8 *ms;
    SesAnimSlot *slot;
    s32 limit;

    type = D_0059B058[data->kind];
    if (type == 0xFFF9) {
        type = 0xFFFF;
        if (data->attacker >= 6
            && (GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[data->attacker - 6].unk0].unk2].unk12 & 1)) {
            if (data->kind != 0x2D && data->kind != 0x43 && data->kind != 0x44) {
                type = 0xFFFB;
            }
        }
    }
    if (type == 0xFFFF) {
        return count;
    }
    if (type == 0xFFFC) {
        type = func_0053D9F8(data->attacker, data->tech, data->unk8);
    } else if (type == 0xFFFB) {
        result = 0;
        for (i = 0; i < no; i++) {
            for (j = 0; j < 11 && actionResult[i].target[j] != 0xFF; j++) {
                if (actionResult[i].target[j] == data->attacker && (actionResult[i].unk828[data->attacker][0] & 0x800004)) {
                    result = 1;
                } else if (counterResult[i][j].unit == data->attacker && (counterResult[i][j].unk828[data->attacker][0] & 0x800004)) {
                    result = 1;
                }
            }
            if (actionResult[i].unit == data->attacker) {
                if (actionResult[i].kind == 5
                    || (actionResult[i].kind == 3 && (actionResult[i].waza == 0xF || actionResult[i].waza == 0x5B)
                        && actionResult[i].hit[actionResult[i].unit].result != 0x1F)) {
                    result = 2;
                } else if (actionResult[i].kind == 3 && actionResult[i].waza == 0x2A
                           && actionResult[i].hit[actionResult[i].unit].result != 0x1F) {
                    result = 3;
                }
            }
        }
        if (result == 2) {
            type = 0xA;
        } else if (result == 3) {
            type = 0xD;
        } else {
            type = 0x12;
        }
    } else if (type == 0xFFFA) {
        type = D_00595CE0[data->tech];
        if (type == 0xFFFC) {
            type = func_0053D9F8(data->attacker, data->unk8, 0);
        }
    }

    for (i = 0; i < 3 && D_00595750[type][i].unk2 != 0xFFFF; i++) {
        fileNo = D_005954F2[D_00595750[type][i].unk2].unk0;
        if (type == 0x1A) {
            if (data->kind != 0x4C) {
                if (data->attacker < 6) {
                    ofs = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[data->attacker]].unk0].unkF;
                } else {
                    ofs = GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[data->attacker - 6].unk0].unk4].unkE;
                }
                fileNo += ofs;
            } else {
                fileNo += 5;
            }
        } else if (type == 0x23 || type == 0x1E) {
            if (data->tech & 0x8000) {
                fileNo += 10;
            } else {
                signedNo = fileNo;
                fileNo = signedNo + ((s8)D_00595338[GLB_DATA->unk22FC[data->tech & 0x7FFF].unk20] - 1);
            }
        }
        slot = D_005E1084;
        j = 0x21;
        while (j < D_005E0ED8 + 0x21 && fileNo != slot->fileNo) {
            j++;
            slot++;
        }
        if (j == D_005E0ED8 + 0x21) {
            slot->unk0 = data->attacker;
            slot->fileNo = fileNo;
            D_005E0ED8++;
            D_005DEC90[count++] = fileNo;
        }
    }

    if (data->kind == 0x2A) {
        mask = 0;
        if (data->attacker < 6) {
            for (i = 0; i < 2; i++) {
                if (((u16 *)&D_005E0FF8)[i] != 0xFFFF) {
                    ms = &GLB_DATA->unk1BAE8[((u16 *)&D_005E0FF8)[i]];
                    if ((ms->unk3A[4] == 0xFFFF || ms->unk3A[3] == 0xFFFF || ms->unk3A[5] == 0xFFFF)
                        && D_005960F0[ms->unk3A[0] - 0x10C] != 0xFF) {
                        mask |= 1 << (i + 1);
                    } else {
                        mask |= 1;
                    }
                } else {
                    mask |= 1;
                }
            }
        } else {
            mask = 1;
        }
        if (mask & 1) {
            fileNo = D_0059553E;
            slot = D_005E1084;
            j = 0x21;
            while (j < D_005E0ED8 + 0x21 && fileNo != slot->fileNo) {
                j++;
                slot++;
            }
            if (j == D_005E0ED8 + 0x21) {
                slot->unk0 = data->attacker;
                slot->fileNo = fileNo;
                D_005E0ED8++;
                D_005DEC90[count++] = fileNo;
            }
        }
        if (mask & 2) {
            ms = &GLB_DATA->unk1BAE8[D_005E0FF8.unk0];
            fileNo = D_005962F8[D_005960F0[ms->unk3A[0] - 0x10C]].unk1A;
            slot = D_005E1084;
            limit = D_005E0ED8 + 0x21;
            for (j = 0x21; j < limit; j++, slot++) {
                if (fileNo == slot->fileNo) {
                    break;
                }
            }
            if (j == D_005E0ED8 + 0x21) {
                slot->unk0 = data->attacker;
                slot->fileNo = fileNo;
                D_005E0ED8++;
                D_005DEC90[count++] = fileNo;
            }
        }
        if (mask & 4) {
            ms = &GLB_DATA->unk1BAE8[D_005E0FF8.unk2];
            fileNo = D_005962F8[D_005960F0[ms->unk3A[0] - 0x10C]].unk1A;
            slot = D_005E1084;
            limit = D_005E0ED8 + 0x21;
            for (j = 0x21; j < limit; j++, slot++) {
                if (fileNo == slot->fileNo) {
                    break;
                }
            }
            if (j == D_005E0ED8 + 0x21) {
                slot->unk0 = data->attacker;
                slot->fileNo = fileNo;
                D_005E0ED8++;
                D_005DEC90[count++] = fileNo;
            }
        }
    }
    return count;
}
