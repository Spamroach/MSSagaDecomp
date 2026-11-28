#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesLink { u16 unk0; u16 unk2; } SesLink;
typedef struct SesEnshutsuData { u8 flags; u8 attacker; u8 target; u8 pad3; u16 kind; u16 tech; u16 unk8; u8 padA[0x1E]; } SesEnshutsuData;
typedef struct SesAnimSlot { u8 unk0; u8 pad1; u16 fileNo; } SesAnimSlot;
typedef struct SesFadeFlag { u8 unk0; u8 pad1; u16 unk2; } SesFadeFlag;
typedef struct GlbRec1BAE8 { u8 unk0; u8 pad1[0x11]; s8 unk12; u8 unk13; s32 unk14; u16 unk18[4]; u16 unk20; GlbPartEntry unk22[6]; u16 unk3A[10]; u8 unk4E[11]; u8 pad59[3]; s32 unk5C; s32 unk60; } GlbRec1BAE8;
typedef struct SesMsAnimData { SesLink links[34]; } SesMsAnimData;
typedef struct SentoActHit { u8 result; u8 pad1[0xB]; } SentoActHit;
typedef struct SesActTarget { u8 unit; } SesActTarget;
typedef struct SentoActResult { union { u8 chara[0xD]; struct { u8 unit; SesActTarget target[0xC]; }; }; u8 kind; u16 waza; u8 pad10[0x59]; SentoActHit hit[11]; u8 padED[0x73B]; s32 unk828[11][12]; u8 padA38[0x210]; } SentoActResult;
extern SentoActResult actionResult[];
extern SentoActResult counterResult[][8];
extern u16 D_005DEC90[200];
extern u8 D_005E0ED8;
extern SesAnimSlot D_005E1084[];
extern SesFadeFlag D_00595BB0[][3];
extern u8 D_005960F0[];
extern u16 D_0059B158[];
extern u16 D_00595CE0[];
extern u16 D_0059553E;
extern SesMsAnimData D_005962F8[];
/* code */
/* Enemy-MS version of func_0053BA10: adds the animation files one performance entry needs to the load list; returns the new count. */
s32 func_0053C2E8(SesEnshutsuData *data, s32 count, u8 no)
{
    u16 type;
    u16 fileNo;
    u16 tech;
    s32 animNo;
    s32 i;
    s32 j;
    s32 result;
    s32 noBase;
    GlbRec1BAE8 *ms;
    GlbRec144C8 *pilot;
    SesAnimSlot *slot;

    ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[data->attacker - 6].unk0].unk2];
    animNo = D_005960F0[ms->unk3A[0] - 0x10C];
    type = D_0059B158[data->kind];
    if (type == 7 && (ms->unk12 & 1) && data->kind != 0x2D && data->kind != 0x43 && data->kind != 0x44) {
        type = 0xFFF7;
    } else if (type == 7) {
        type = 0xFFFF;
    }
    if (type == 0xFFFC) {
        noBase = ms->unk22[0].type == 0;
        tech = data->tech & 0x7FFF;
        for (i = 0; i < 6 && ms->unk22[i].part != tech; i++) {
        }
        type = i + 0xE - noBase;
    } else if (type == 0xFFF7) {
        result = 0;
        for (i = 0; i < no; i++) {
            for (j = 0; j < 11 && actionResult[i].target[j].unit != 0xFF; j++) {
                if (actionResult[i].target[j].unit == data->attacker && (actionResult[i].unk828[data->attacker][0] & 0x800004)) {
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
            type = 3;
        } else {
            type = 5;
        }
    } else if (type == 0xFFFA) {
        if (D_00595CE0[data->tech] == 0xFFF8) {
            pilot = &GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[data->attacker - 6].unk0].unk4];
            for (i = 0; i < 4 && pilot->unk54[i] != data->tech; i++) {
            }
            type = i + 0x13;
        } else if (D_00595CE0[data->tech] == 0xFFFC) {
            noBase = ms->unk22[0].type == 0;
            tech = data->unk8 & 0x7FFF;
            for (i = 0; i < 6 && ms->unk22[i].part != tech; i++) {
            }
            type = i + 0xE - noBase;
        }
    }
    if (type == 0xFFFF) {
        return count;
    }

    for (i = 0; i < 3 && D_00595BB0[type][i].unk2 != 0xFFFF; i++) {
        fileNo = D_005962F8[animNo].links[D_00595BB0[type][i].unk2].unk2;
        if (fileNo == 0x80) {
            break;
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
            D_005DEC90[count] = fileNo;
            count++;
        }
    }

    if (data->kind == 0x2A) {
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
    return count;
}
