#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 unit; u8 active; u8 pad3; s16 fade; u8 pad6[2]; s32 padData; s32 camera; s32 padMask; u32 lastVsync; } Sub6A2358Work;
extern u8 D_005C7010[];
extern u8 D_005C6E00[];
extern u8 D_005C6E18[];
extern u8 D_005C6FF0[];
extern u8 D_005C6ECC[];
extern u8 D_005C701C[];
extern void func_0057A780(u8 unit, f32 x, f32 y);
extern void func_00579D08(Sub6A2358Work *work);
/* code */
/* Draws the analyse window: frame, unit header and the enemy's melee/ranged weapons, beast and technique lists. */
void func_00579D08(Sub6A2358Work *work)
{
    WinDrawParam param;
    TekiData data;
    u16 items[8];
    u16 kinds[8];
    s16 slideX[8] = { 0x0, 0x41, 0x79, 0xA7, 0xCA, 0xE3, 0xF2, 0xF8 };
    s32 ids[32];
    s32 keys[32];
    s32 sorted[32];
    s32 bright;
    s32 alpha;
    s32 oldCamera;
    s32 count;
    s32 n;
    s32 i;
    s32 y;
    s32 flag;
    u16 id;
    u8 kind;
    f32 fy;

    bright = 0xFF;
    alpha = work->fade * 255 / 8;
    param.unk0 = 0x297;
    param.unk4 = 0xC;
    param.unk8 = 8;
    param.unkC = 0x33;
    param.unk10 = 0x1F0;
    param.unk14 = 0x3C;
    param.unk18 = bright;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_005C6E18;
    param.unk28 = 0;
    param.unk2C = (s32)D_005C6FF0;
    param.unk30 = 0;
    param.unk34 = (s32)D_005C6E00;
    param.unk38 = D_005C7010;
    WIN_Draw(&param);

    param.unk0 = 0x2A3;
    param.unk4 = 0x10;
    param.unk8 = work->active ? slideX[work->fade - 1] - 0xF0 : 8;
    param.unkC = 0x72;
    param.unk10 = 0xF6;
    param.unk14 = 0xD3;
    param.unk18 = bright;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_005C6ECC;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = (s32)D_005C6E00;
    param.unk38 = D_005C701C;
    WIN_Draw(&param);

    FSF_SetDispArea(8, 0x33, 0x1F0, 0x3C, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x96);
    FSF_SetFontColor(bright, bright, bright, alpha);
    oldCamera = FSF_ChangeCamera(work->camera);
    func_0057A780(work->unit, 2.0f, 16.0f);
    FSF_ChangeCamera(oldCamera);

    FSF_SetDispArea(work->active ? slideX[work->fade - 1] - 0xF0 : 8, 0x72, 0xF6, 0xD3, 0);
    y = 8;
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x96);
    FSF_SetFontColor(bright, bright, bright, alpha);
    oldCamera = FSF_ChangeCamera(work->camera);
    RpgNaibu_GetTekiData(work->unit, (void **)&data);
    count = SentoNaibu_GetSobiBuki(work->unit, items, kinds);
    for (i = 0; i < 3; i++) {
        flag = Naibu_GetMsTokushu(i, 0x1B);
        if (flag == 1) {
            break;
        }
    }

    if (GLB_DATA->unk22463[GLB_DATA->unk12FB0[data.teki->unk0].unk2] == 1 || flag == 1) {
        if (GLB_DATA->unk12FB0[data.teki->unk0].unk0 >= 8) {
            FSF_MoveFocus(1, 6.0f, y);
            FSF_Print("Combat Abilities: \201H\201H\201H\201H"); /* "Combat Abilities: ？？？？" */
        } else {
            /* melee weapons */
            for (i = 0; i < count; i++) {
                u8 type = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20].unkF;
                if (type < 5 || type == 0x23) {
                    fy = y;
                    y += 20;
                    FSF_MoveFocus(1, 6.0f, fy);
                    FSF_Print("MEL");
                    FSF_MoveFocus(1, 38.0f, fy);
                    FSF_Print("%s", (char *)&GLB_DATA->unk22FC[items[i]]);
                    FSF_SetRegion(0xD6, 0x15, 1);
                    FSF_MoveFocus(1, 214.0f, fy);
                    FSF_PrintNum(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20].unk0, 0x4000);
                    FSF_SetRegion(0, 0, 0);
                }
            }

            /* ranged weapons, sorted */
            n = 0;
            for (i = 0; i < count; i++) {
                kind = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[data.ms->unk22[i].part].unk20].unkF;
                if ((kind >= 5 && kind <= 0x1A) || (kind >= 0x1F && kind <= 0x22) || kind == 0x24) {
                    ids[n] = data.ms->unk22[i].part;
                    keys[n] = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[data.ms->unk22[i].part].unk20].unk0;
                    n++;
                }
            }
            func_0057AD90(ids, keys, sorted, n);
            for (i = 0; i < n; i++) {
                fy = y;
                y += 20;
                FSF_MoveFocus(1, 6.0f, fy);
                FSF_Print("RNG");
                FSF_MoveFocus(1, 38.0f, fy);
                FSF_Print("%s", (char *)&GLB_DATA->unk22FC[sorted[i]]);
                FSF_SetRegion(0xD6, 0x15, 1);
                FSF_MoveFocus(1, 214.0f, fy);
                FSF_PrintNum(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[sorted[i]].unk20].unk0, 0x4000);
                FSF_SetRegion(0, 0, 0);
            }

            /* beast skills, sorted */
            n = 0;
            for (i = 0; i < 14 && (id = data.kind->unk54[i]) != 0xFFFF; i++) {
                ids[n] = id;
                keys[n] = GLB_DATA->unk12024[id].unk18;
                n++;
            }
            func_0057AD90(ids, keys, sorted, n);
            for (i = 0; i < n; i++) {
                fy = y;
                y += 20;
                FSF_MoveFocus(1, 6.0f, fy);
                FSF_Print("BST");
                FSF_MoveFocus(1, 38.0f, fy);
                FSF_Print("%s", (char *)&GLB_DATA->unk12024[sorted[i]]);
                FSF_SetRegion(0xD6, 0x15, 1);
                FSF_MoveFocus(1, 214.0f, fy);
                FSF_PrintNum(GLB_DATA->unk12024[sorted[i]].unk18, 0x4000);
                FSF_SetRegion(0, 0, 0);
            }

            /* techniques, sorted */
            n = 0;
            for (i = 0; i < 28 && (id = data.kind->unk1C[i]) != 0xFFFF; i++) {
                ids[n] = id;
                keys[n] = GLB_DATA->unk116D8[id].unk18;
                n++;
            }
            func_0057AD90(ids, keys, sorted, n);
            for (i = 0; i < n; i++) {
                fy = y;
                y += 20;
                FSF_MoveFocus(1, 6.0f, fy);
                FSF_Print("TEC");
                FSF_MoveFocus(1, 38.0f, fy);
                FSF_Print("%s", (char *)&GLB_DATA->unk116D8[sorted[i]]);
                FSF_SetRegion(0xD6, 0x15, 1);
                FSF_MoveFocus(1, 214.0f, fy);
                FSF_PrintNum(GLB_DATA->unk116D8[sorted[i]].unk18, 0x4000);
                FSF_SetRegion(0, 0, 0);
            }
        }
    } else {
        FSF_MoveFocus(1, 6.0f, y);
        FSF_Print("Combat Abilities");
    }
    FSF_ChangeCamera(oldCamera);
}
