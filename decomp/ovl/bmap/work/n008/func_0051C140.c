#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EcapwWork { u8 step; s8 fade; u8 closing; u8 pad3; u16 itemNo; u16 count; s32 camera; } EcapwWork;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern WinNormalParam D_005A6278;
extern void func_0051C310(void);
extern void func_6A1AB0(WinNormalParam *param);
extern char D_0059B918[];
extern char D_0059B928[];
/* code */
/* Task of the item-count window: fades it in or out, draws the frame, the label and the count. */
void func_0051C140(Task *task)
{
    EcapwWork *work = (EcapwWork *)task->state;
    s32 alpha;
    s32 oldCamera;

    switch (work->step) {
    case 0:
        work->step = 2;
    case 2:
        break;
    case 4:
        func_0051C310();
        return;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
    } else if (work->fade < 4) {
        work->fade++;
    }
    alpha = work->fade * 0x7F / 4 + 0x80;
    D_005A6278.unk18 = alpha;
    func_6A1AB0(&D_005A6278);
    FSF_SetDispArea(0x153, 0x38, 0xA5, 0x1E, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x81);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    oldCamera = FSF_ChangeCamera(work->camera);
    FSF_MoveFocus(1, 4.0f, 7.0f);
    if (work->itemNo == 0x37B) {
        FSF_Print(D_0059B918);
    } else {
        FSF_Print(D_0059B928);
    }
    FSF_FlagOn(0x8000);
    FSF_SetRegion(0x83, 0x1E, 1);
    FSF_MoveFocus(1, 131.0f, 7.0f);
    FSF_PrintNum(work->count, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_FlagOff(0x8000);
    FSF_ChangeCamera(oldCamera);
}
