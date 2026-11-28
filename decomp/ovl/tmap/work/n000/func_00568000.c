#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct KaiLvWinWork { u8 state; u8 garageNo; s8 fade; u8 pad3; s32 closing; s32 camera; } KaiLvWinWork;
typedef struct GlbGarageRec { s16 kaiLv; u8 pad2[0xC]; } GlbGarageRec;
extern GlbGarageRec glb_garage[];
extern WinNormalParam D_0064FA70;
extern u8 D_0064FA08[];
extern u8 D_0064FA50[];
extern void TMENU_KaiLvWinReset(void);
extern void func_69E290(WinNormalParam *param);
extern void func_69E930(WinNormalParam *param);
/* code */
/* Task of the "Mod Lvl Max" window: creates the frame, fades it in/out and prints the garage slot's level. */
void func_00568000(Task *task)
{
    KaiLvWinWork *work = (KaiLvWinWork *)task->state;
    s32 alpha;
    s32 prevCamera;

    switch (work->state) {
    case 0:
        D_0064FA70.unk0 = work->camera;
        D_0064FA70.unk4 = 0x305;
        D_0064FA70.unk8 = 0x138;
        D_0064FA70.unkC = 0x59;
        D_0064FA70.unk10 = 0xC0;
        D_0064FA70.unk14 = 0x1E;
        D_0064FA70.unk1C = 0xFF;
        D_0064FA70.unk18 = 0xFF;
        D_0064FA70.unk20 = 0x8A;
        D_0064FA70.unk38 = D_0064FA08;
        D_0064FA70.unk3C = D_0064FA50;
        D_0064FA70.unk24 = 0;
        D_0064FA70.unk28 = 0;
        D_0064FA70.unk2C = 0;
        D_0064FA70.unk30 = 0;
        D_0064FA70.unk34 = 0;
        func_69E290(&D_0064FA70);
        work->state = 2;
        break;
    case 2:
        break;
    case 4:
        break;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
    }
    alpha = work->fade * 127 / 4 + 0x80;
    D_0064FA70.unk18 = alpha;
    func_69E930(&D_0064FA70);
    if (work->state == 4) {
        TMENU_KaiLvWinReset();
        return;
    }
    FSF_SetDispArea(0x138, 0x59, 0xC0, 0x1E, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x8B);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    prevCamera = FSF_ChangeCamera(work->camera);
    FSF_MoveFocus(1, 6.0f, 10.0f);
    FSF_Print("Mod Lvl Max");
    FSF_SetFont(0);
    FSF_SetCanning(-1);
    FSF_FlagOn(0x8000);
    FSF_SetRegion(0x81, 0x2C, 1);
    FSF_MoveFocus(1, 129.0f, 4.0f);
    FSF_PrintNum(glb_garage[work->garageNo].kaiLv, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_ChangeCamera(prevCamera);
}
