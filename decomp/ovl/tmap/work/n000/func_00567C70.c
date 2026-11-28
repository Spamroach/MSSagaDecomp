#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct ItemNumWinWork { u8 state; s8 fade; u8 closing; u8 pad3; u16 num; u8 pad6[2]; s32 camera; } ItemNumWinWork;
extern Task *D_0064FA00;
extern WinNormalParam D_0064F9C0;
extern void func_00567E68(void);
extern void func_69E930(WinNormalParam *param);
/* code */
/* Task of the "Owned" window: fades it in/out and prints the caption and the owned count. */
void func_00567C70(Task *task)
{
    ItemNumWinWork *work = (ItemNumWinWork *)task->state;
    s32 alpha;
    s32 prevCamera;

    switch (work->state) {
    case 0:
        work->state = 2;
        break;
    case 2:
        break;
    case 4:
        func_00567E68();
        return;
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
    D_0064F9C0.unk18 = alpha;
    func_69E930(&D_0064F9C0);
    FSF_SetDispArea(0x153, 0x54, 0xA5, 0x1E, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x81);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    prevCamera = FSF_ChangeCamera(work->camera);
    FSF_MoveFocus(1, 4.0f, 9.0f);
    FSF_Print("Owned");
    FSF_MoveFocus(1, 146.0f, 9.0f);
    if (work->num != 0xFFFF) {
        FSF_SetFont(0);
        FSF_SetCanning(-1);
        FSF_FlagOn(0x8000);
        FSF_SetRegion(0x66, 0x22, 1);
        FSF_MoveFocus(1, 102.0f, 4.0f);
        FSF_PrintNum(work->num, 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_FlagOff(0x8000);
    }
    FSF_ChangeCamera(prevCamera);
}
