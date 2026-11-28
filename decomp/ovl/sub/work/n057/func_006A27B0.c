#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern u8 D_006AD62A[];
extern u8 D_006AD872[];
/* code */
/* Draws the enemy data window: frame and panels, the enemy's summary line, its weapons (melee, ranged), boost and technique lists with their values, and the experience, credit and salvage rewards. */
void func_006A27B0(Sub6A2358Work *work)
{
    WinDrawParam param;
    s16 slideX[8] = { 0, 65, 121, 167, 202, 227, 242, 248 };
    s32 ids[32];
    s32 values[32];
    s32 sorted[32];
    u16 items[8];
    u16 counts[8];
    s32 i;
    s32 id;
    GlbRec144C8 *pilot;
    s32 oldCamera;
    s32 color = 0xFF;
    GlbRec1BAE8 *ms;
    s32 weaponNum;
    u8 kind;
    f32 lineY;
    s32 num;
    s32 alpha;
    s32 y;

    alpha = work->fade * 0xFF / 8;
    param.unk0 = 0x297;
    param.unk4 = 9;
    param.unk8 = 8;
    param.unkC = 0;
    param.unk10 = 0x1F0;
    param.unk14 = 0x3C;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_006AD588;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = (s32)D_006AD570;
    param.unk38 = D_006AD868;
    WIN_Draw(&param);

    param.unk0 = 0x2A0;
    param.unk4 = 1;
    param.unk8 = work->unk1 ? slideX[work->fade - 1] - 0xF0 : 8;
    param.unkC = 0x42;
    param.unk10 = 0xF6;
    param.unk14 = 0xD3;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_006AD62A;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = (s32)D_006AD570;
    param.unk38 = D_006AD872;
    WIN_Draw(&param);

    param.unk0 = 0x2A1;
    param.unk4 = 1;
    param.unk8 = 8;
    param.unkC = 0x18A;
    param.unk10 = 0xB6;
    param.unk14 = 0x14;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_006AD62A + 0x12;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = (s32)D_006AD570;
    param.unk38 = D_006AD872 + 1;
    WIN_Draw(&param);

    param.unk0 = 0x2A2;
    param.unk4 = 1;
    param.unk8 = 8;
    param.unkC = 0x18A;
    param.unk10 = 0xB6;
    param.unk14 = 0x14;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_006AD62A + 0x24;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = (s32)D_006AD570;
    param.unk38 = D_006AD872 + 2;
    WIN_Draw(&param);

    param.unk0 = 0x2A3;
    param.unk4 = 1;
    param.unk8 = 0xC2;
    param.unkC = 0x18A;
    param.unk10 = 0x136;
    param.unk14 = 0x28;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_006AD62A + 0x36;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = (s32)D_006AD570;
    param.unk38 = D_006AD872 + 3;
    WIN_Draw(&param);

    param.unk0 = 0x2A4;
    param.unk4 = 1;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_006AD62A + 0x48;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = (s32)D_006AD570;
    param.unk38 = D_006AD872 + 4;
    WIN_Draw(&param);

    FSF_SetDispArea(8, 0, 0x1F0, 0x3C, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x96);
    FSF_SetFontColor(color, color, color, alpha);
    oldCamera = FSF_ChangeCamera(0x12);
    func_006A3668(work->unk2, 2.0f, 16.0f);
    FSF_ChangeCamera(oldCamera);

    FSF_SetDispArea(work->unk1 ? slideX[work->fade - 1] - 0xF0 : 8, 0x42, 0xF6, 0xD3, 0);
    y = 8;
    weaponNum = 0;
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x96);
    FSF_SetFontColor(color, color, color, alpha);
    oldCamera = FSF_ChangeCamera(0x12);

    ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[D_006ACD00[work->unk2].id].unk2];
    for (; weaponNum < 6 && ms->unk22[weaponNum].type != 0xFFFF; weaponNum++) {
    }
    for (i = 0; i < weaponNum; i++) {
        kind = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkF;
        if (kind < 5 || kind == 0x23) {
            lineY = y;
            y += 0x14;
            FSF_MoveFocus(1, 6.0f, lineY);
            FSF_Print("MEL");
            FSF_MoveFocus(1, 38.0f, lineY);
            FSF_Print("%s", &GLB_DATA->unk22FC[ms->unk22[i].part]);
            FSF_SetRegion(0xD6, 0x15, 1);
            FSF_MoveFocus(1, 214.0f, lineY);
            FSF_PrintNum(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unk0, 0x4000);
            FSF_SetRegion(0, 0, 0);
        }
    }

    num = 0;
    for (i = 0; i < weaponNum; i++) {
        kind = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkF;
        if ((kind >= 5 && kind < 0x1B) || (kind >= 0x1F && kind < 0x23) || kind == 0x24) {
            ids[num] = ms->unk22[i].part;
            values[num] = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unk0;
            num++;
        }
    }
    func_006A4950(ids, values, sorted, num);
    for (i = 0; i < num; i++) {
        lineY = y;
        y += 0x14;
        FSF_MoveFocus(1, 6.0f, lineY);
        FSF_Print("RNG");
        FSF_MoveFocus(1, 38.0f, lineY);
        FSF_Print("%s", &GLB_DATA->unk22FC[sorted[i]]);
        FSF_SetRegion(0xD6, 0x15, 1);
        FSF_MoveFocus(1, 214.0f, lineY);
        FSF_PrintNum(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[sorted[i]].unk20].unk0, 0x4000);
        FSF_SetRegion(0, 0, 0);
    }

    pilot = &GLB_DATA->unk144C8[GLB_DATA->unk12FB0[D_006ACD00[work->unk2].id].unk4];
    num = 0;
    for (i = 0; i < 14 && (id = pilot->unk54[i]) != 0xFFFF; i++) {
        ids[num] = id;
        values[num] = GLB_DATA->unk12024[id].unk18;
        num++;
    }
    func_006A4950(ids, values, sorted, num);
    for (i = 0; i < num; i++) {
        lineY = y;
        y += 0x14;
        FSF_MoveFocus(1, 6.0f, lineY);
        FSF_Print("BST");
        FSF_MoveFocus(1, 38.0f, lineY);
        FSF_Print("%s", &GLB_DATA->unk12024[sorted[i]]);
        FSF_SetRegion(0xD6, 0x15, 1);
        FSF_MoveFocus(1, 214.0f, lineY);
        FSF_PrintNum(GLB_DATA->unk12024[sorted[i]].unk18, 0x4000);
        FSF_SetRegion(0, 0, 0);
    }

    num = 0;
    for (i = 0; i < 28 && (id = pilot->unk1C[i]) != 0xFFFF; i++) {
        ids[num] = id;
        values[num] = GLB_DATA->unk116D8[id].unk18;
        num++;
    }
    func_006A4950(ids, values, sorted, num);
    for (i = 0; i < num; i++) {
        lineY = y;
        y += 0x14;
        FSF_MoveFocus(1, 6.0f, lineY);
        FSF_Print("TEC");
        FSF_MoveFocus(1, 38.0f, lineY);
        FSF_Print("%s", &GLB_DATA->unk116D8[sorted[i]]);
        FSF_SetRegion(0xD6, 0x15, 1);
        FSF_MoveFocus(1, 214.0f, lineY);
        FSF_PrintNum(GLB_DATA->unk116D8[sorted[i]].unk18, 0x4000);
        FSF_SetRegion(0, 0, 0);
    }

    FSF_SetDispArea(0xE, 0x18C, 0xC8, 0x20, 0);
    FSF_SetFont(1);
    FSF_SetPriority(0xFE);
    FSF_ChangeCamera(0x12);
    FSF_Print("Experience");
    FSF_SetRegion(0x5C, 0x30, 1);
    FSF_PrintRegion("%d", GLB_DATA->unk12FB0[D_006ACD00[work->unk2].id].unkC);
    FSF_SetDispArea(0xA0, 0x18C, 0xC8, 0x20, 0);
    FSF_SetFont(1);
    FSF_SetPriority(0xFE);
    FSF_ChangeCamera(0x12);
    FSF_Print("EXP");

    FSF_SetDispArea(0xE, 0x1A0, 0xC8, 0x20, 0);
    FSF_SetFont(1);
    FSF_SetPriority(0xFE);
    FSF_ChangeCamera(0x12);
    FSF_Print("CREDIT");
    FSF_SetRegion(0x5C, 0x30, 1);
    FSF_PrintRegion("%d", GLB_DATA->unk12FB0[D_006ACD00[work->unk2].id].unkE);
    FSF_SetDispArea(0xA0, 0x1A0, 0xC8, 0x20, 0);
    FSF_SetFont(1);
    FSF_SetPriority(0xFE);
    FSF_ChangeCamera(0x12);
    FSF_Print("Ct");

    FSF_SetDispArea(0xC8, 0x18C, 0xC8, 0x10, 0);
    FSF_SetFont(1);
    FSF_SetPriority(0xFE);
    FSF_ChangeCamera(0x12);
    FSF_Print("Salvage");
    if (GLB_DATA->unk12FB0[D_006ACD00[work->unk2].id].unk6 != 0xFFFF) {
        items[0] = GLB_DATA->unk12FB0[D_006ACD00[work->unk2].id].unk6;
        items[1] = GLB_DATA->unk12FB0[D_006ACD00[work->unk2].id].unk8;
        items[2] = 0xFFFF;
        counts[0] = 1;
        counts[1] = 1;
        counts[2] = 0;
        func_006A4A28(items, counts);
        if (items[0] != 0xFFFF && counts[0] != 0) {
            FSF_SetDispArea(0x10A, 0x18C, 0xC8, 0x10, 0);
            FSF_SetFont(1);
            FSF_SetPriority(0xFE);
            FSF_ChangeCamera(0x12);
            FSF_Print("%s", &GLB_DATA->unk22FC[items[0]]);
        }
        if (items[1] != 0xFFFF && counts[1] != 0) {
            FSF_SetDispArea(0x10A, 0x1A0, 0xC8, 0x10, 0);
            FSF_SetFont(1);
            FSF_SetPriority(0xFE);
            FSF_ChangeCamera(0x12);
            FSF_Print("%s", &GLB_DATA->unk22FC[items[1]]);
        }
    }
    FSF_ChangeCamera(oldCamera);
}
