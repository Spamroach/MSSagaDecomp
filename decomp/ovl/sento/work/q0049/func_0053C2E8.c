#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* actionResult/counterResult are read here through a 4-aligned view (SentoActUnitView, with the s32 flag
   table at 0x828) wrapped in a table struct: the member array keeps the indexing an ARRAY_REF, so the
   accesses compile exactly like the original while the shared 2-aligned SentoActResult stays unchanged. */
/* decls */
typedef struct SentoActHit { u8 result; u8 pad1[0xB]; } SentoActHit;
typedef struct SesActTarget { u8 unit; } SesActTarget;
typedef struct SentoActResult { u8 chara[0xD]; u8 kind; u16 waza; u8 pad10[0x59]; SentoActHit hit[11]; u8 padED[0xB5B]; } SentoActResult;
typedef struct SentoActUnitView { union { u8 chara[0xD]; struct { u8 unit; SesActTarget target[0xC]; }; }; u8 kind; u16 waza; u8 pad10[0x59]; SentoActHit hit[11]; u8 padED[0x73B]; s32 unk828[11][12]; u8 padA38[0x210]; } SentoActUnitView;
typedef struct SentoActResultTable { SentoActUnitView act[8]; } SentoActResultTable;
typedef struct SentoCounterTable { SentoActUnitView act[8][8]; } SentoCounterTable;
extern SentoActResult actionResult[];
extern SentoActResult counterResult[][8];
extern u16 D_005DEC90[200];
extern SesAnimSlot D_005E1084[];
extern SesFadeFlag D_00595BB0[][3];
extern u8 D_005960F0[];
extern u16 D_0059B158[];
extern u16 D_00595CE0[];
extern u16 D_0059553E;
extern SesLink D_005962F8[][34];
/* code */
#define ACT_VIEW (((SentoActResultTable *)actionResult)->act)
#define COUNTER_VIEW (((SentoCounterTable *)counterResult)->act)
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
            for (j = 0; j < 11 && ACT_VIEW[i].target[j].unit != 0xFF; j++) {
                if (ACT_VIEW[i].target[j].unit == data->attacker && (ACT_VIEW[i].unk828[data->attacker][0] & 0x800004)) {
                    result = 1;
                } else if (COUNTER_VIEW[i][j].unit == data->attacker && (COUNTER_VIEW[i][j].unk828[data->attacker][0] & 0x800004)) {
                    result = 1;
                }
            }
            if (ACT_VIEW[i].unit == data->attacker) {
                if (ACT_VIEW[i].kind == 5
                    || (ACT_VIEW[i].kind == 3 && (ACT_VIEW[i].waza == 0xF || ACT_VIEW[i].waza == 0x5B)
                        && ACT_VIEW[i].hit[ACT_VIEW[i].unit].result != 0x1F)) {
                    result = 2;
                } else if (ACT_VIEW[i].kind == 3 && ACT_VIEW[i].waza == 0x2A
                           && ACT_VIEW[i].hit[ACT_VIEW[i].unit].result != 0x1F) {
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
        fileNo = D_005962F8[animNo][D_00595BB0[type][i].unk2].unk2;
        if (fileNo == 0x80) {
            break;
        }
        slot = D_005E1084;
        j = 0x21;
        while (j < (u8)D_005E0ED8 + 0x21 && fileNo != slot->fileNo) {
            j++;
            slot++;
        }
        if (j == (u8)D_005E0ED8 + 0x21) {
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
        while (j < (u8)D_005E0ED8 + 0x21 && fileNo != slot->fileNo) {
            j++;
            slot++;
        }
        if (j == (u8)D_005E0ED8 + 0x21) {
            slot->unk0 = data->attacker;
            slot->fileNo = fileNo;
            D_005E0ED8++;
            D_005DEC90[count++] = fileNo;
        }
    }
    return count;
}
