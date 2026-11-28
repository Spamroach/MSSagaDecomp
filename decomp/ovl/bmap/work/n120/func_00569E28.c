#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[8]; s16 unk1C; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; s16 unk50; u8 pad52[4]; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
typedef struct BmapMsgParam { u16 no; u16 arg; } BmapMsgParam;
extern s32 func_0();
extern s32 func_0056CBE8(MnmfMapMenuWork *work);
extern void func_0056CE88(MnmfMapMenuWork *work);
extern void func_0056D478(MnmfMapMenuWork *work);
extern void func_0056D4A8(MnmfMapMenuWork *work);
extern void func_6BDB50(s32 msg, BmapMsgParam *param);
extern void func_6BDBD8(void);
extern void func_6BDBF8(s32 *result);
extern s32 MSList_Bright(s32 bright);
extern void MSList_Close(void);
extern s32 MSList_Refresh(void);
extern void MSList_Suspend(s32 suspend);
extern s32 ShopMenu_Disp(s32 disp);
extern s32 ShopMenu_Refresh(void);
extern void TMENU_StatusWinOpen(s32 chara);
extern void TMENU_StatusWinClose(void);
extern s32 MSF_MsgOn(s32 id, s32 msg);
extern s32 MSF_MsgOff(s32 id);
extern s32 SWEF_FadeIn(s16 speed, u16 frames, s32 color);
extern void FMAP_TaskDispOff(void);
extern void FMAP_TaskDispOn(void);
extern s32 ESEF_LFilterSetDispChunk(s32 chunk);
/* code */
/* Map menu MS list step: pick an MS, show its status window, confirm dialog or fade out to the MS viewer. */
s32 func_00569E28(MnmfMapMenuWork *work)
{
    BmapMsgParam param;
    s32 result;
    s32 msg;

    switch (work->step) {
    case 0:
        if (func_0056CBE8(work) == 0) {
            break;
        }
        result = work->unk20;
        if (result == 1) {
            work->unkE = work->unk24;
            if (work->unk28 < 0) {
                MSList_Bright(50);
                param.no = work->unkE;
                param.arg = 0xFFFF;
                func_6BDB50(0x27, &param);
                work->step = 4;
            } else {
                SWEF_FadeCancel();
                SWEF_FadeOut(0x30, 1, 0);
                work->step = 2;
            }
        } else if (result == 2) {
            MSList_Close();
            work->mode = result;
            work->step = 0;
            return 1;
        } else if (result == 3) {
            work->unkE = work->unk24;
            TMENU_StatusWinOpen(work->unkE);
            work->step = 1;
            func_0056D4A8(work);
        menu_hide:
            ShopMenu_Disp(0);
            MSF_MsgOff(work->unk44);
            return 1;
        } else {
            return 1;
        }
        break;
    case 4:
        func_6BDBF8(&work->unk20);
        if ((u32)(work->unk20 - 1) < 2) {
            func_6BDBD8();
            MSList_Bright(100);
            MSList_Suspend(0);
            work->step = 0;
            break;
        }
        return 1;
    case 1:
        func_0056CE88(work);
        if (work->unk20 != 2) {
            return 1;
        }
        TMENU_StatusWinClose();
    menu_resume:
        ShopMenu_Disp(1);
        ShopMenu_Refresh();
        func_0056D478(work);
        msg = (work->unk42 & 8) ? 9 : 8;
        MSF_MsgOn(work->unk44, work->unk48 + msg);
        work->step = 0;
        break;
    case 2:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        FMAP_TaskDispOff();
        SWEF_FadeCancel();
        func_0(work->unkE);
        func_0056D4A8(work);
        MSList_Suspend(1);
        ESEF_LFilterSetDispChunk(0);
        work->step = 3;
        goto menu_hide;
    case 3:
        if (func_0() == 0) {
            return 1;
        }
        MSList_Refresh();
        work->unk42 |= 8;
        FMAP_TaskDispOn();
        SWEF_FadeIn(0x30, 1, 0);
        ESEF_LFilterSetDispChunk(1);
        goto menu_resume;
    }
    return 1;
}
