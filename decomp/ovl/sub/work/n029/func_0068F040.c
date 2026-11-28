#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct GlbKaizoLvStockRec { u8 pad0[0x12]; u8 kaizoLv[3]; u8 pad15[0x2B]; s32 unk40; s32 unk44; } GlbKaizoLvStockRec;
typedef struct GlbKaizoLvUnitRec { u8 pad0[0x12]; u8 kaizoLv[3]; u8 pad15[0x5F]; s32 unk74; s32 unk78; } GlbKaizoLvUnitRec;
typedef struct GlbKaizoLvData { s32 unk0; u8 pad4[0xBD4]; GlbKaizoLvStockRec stock[45]; u8 pad1880[0x528]; GlbKaizoLvUnitRec unit[11]; } GlbKaizoLvData;
#define GLB_KAIZO_LV ((GlbKaizoLvData *)0x01FDD000)
typedef struct KaizoLvInfoWinWork { u8 state; u8 unk1; u8 unk2; u8 pad3; s32 unk4; s32 x; s32 y; s32 camera; s32 priority; } KaizoLvInfoWinWork;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
extern void WIN_Draw(WinDrawParam *param);
extern void WIN_NormalDraw(WinNormalParam *param);
extern void SUBGAMEN_KaizoLvInfoWinReset(void);
extern void func_0068EF28(void);
extern WinNormalParam D_006C3FE8;
extern u8 D_006A7B38[];
extern u8 D_006A7B50[];
extern u8 D_006A7E50[];
extern u8 D_006A7E68[];
/* code */
/* Upgrade level info window task: fades the frame in/out, shows the DUR/ATK/MOB upgrade pips of a unit (or of a stock unit when the index is complemented) and prints its total mod level. */
void func_0068F040(Task *task)
{
    WinDrawParam param;
    KaizoLvInfoWinWork *work;
    s32 index;
    s32 alpha;
    s32 i;
    s32 j;
    s32 primId;
    s32 level;
    s32 oldCamera;
    B3d2DDrawPrim *prim;

    work = (KaizoLvInfoWinWork *)task->state;
    if (work->unk4 >= 0) {
        index = work->unk4;
    } else {
        index = -work->unk4 - 1;
    }
    switch (work->state) {
    case 0:
        func_0068EF28();
        work->state = 2;
        break;
    case 2:
    case 4:
        break;
    }
    if ((s8)work->unk2 == 1) {
        if ((s8)work->unk1 > 0) {
            work->unk1--;
        }
    } else if ((s8)work->unk1 < 4) {
        work->unk1++;
    }
    alpha = (s8)work->unk1 * 0x7F / 4 + 0x80;
    D_006C3FE8.unk18 = alpha;
    WIN_NormalDraw(&D_006C3FE8);
    param.unk0 = 0x272;
    param.unk4 = 0x31;
    param.unk8 = work->x;
    param.unkC = work->y;
    param.unk10 = 0xF7;
    param.unk14 = 0x4A;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = work->priority;
    param.unk24 = D_006A7E50;
    param.unk28 = 0;
    param.unk2C = (s32)D_006A7B50;
    param.unk30 = 0;
    param.unk34 = (s32)D_006A7B38;
    param.unk38 = D_006A7E68;
    WIN_Draw(&param);

    for (i = 0; i < 3; i++) {
        for (j = 1; j < 9; j++) {
            level = work->unk4 >= 0 ? GLB_KAIZO_LV->unit[index].kaizoLv[i] : GLB_KAIZO_LV->stock[index].kaizoLv[i];
            if (level < j) {
                primId = i * 8 + 0x28A;
                prim = B3D_Get2DDrawPrim(j + primId);
                prim->unk8 &= 0xFFFE;
            }
        }
    }
    if (work->state == 4) {
        SUBGAMEN_KaizoLvInfoWinReset();
        return;
    }

    FSF_SetDispArea(work->x, work->y, 0xF7, 0x4A, 0);
    FSF_SetFont(1);
    FSF_SetPriority(work->priority + 1);
    FSF_SetCanning(-1);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    oldCamera = FSF_ChangeCamera(work->camera);

    FSF_MoveFocus(1, 8.0f, 12.0f);
    FSF_SetFontColor(alpha, alpha * 0x60 / 255, alpha * 8 / 255, 0xFF);
    FSF_Print("Mod Lvl");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_SetFontColor(alpha, alpha * 0xFA / 255, alpha * 0x80 / 255, 0xFF);
    FSF_MoveFocus(1, 74.0f, 5.0f);
    FSF_Print("DUR+");
    FSF_MoveFocus(1, 74.0f, 29.0f);
    FSF_Print("ATK+");
    FSF_MoveFocus(1, 74.0f, 53.0f);
    FSF_Print("MOB+");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_SetFont(0);
    FSF_FlagOn(0x8000);
    FSF_MoveFocus(1, 16.0f, 42.0f);
    FSF_SetRegion(0x10, 0x22, 2);
    if (work->unk4 >= 0) {
        FSF_PrintNum(GLB_KAIZO_LV->unit[index].kaizoLv[0] + GLB_KAIZO_LV->unit[index].kaizoLv[1] + GLB_KAIZO_LV->unit[index].kaizoLv[2], 0x4000);
    } else {
        FSF_PrintNum(GLB_KAIZO_LV->stock[index].kaizoLv[0] + GLB_KAIZO_LV->stock[index].kaizoLv[1] + GLB_KAIZO_LV->stock[index].kaizoLv[2], 0x4000);
    }
    FSF_SetRegion(0, 0, 0);
    FSF_FlagOff(0x8000);
    FSF_ChangeCamera(oldCamera);
}
