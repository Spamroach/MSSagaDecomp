#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[8]; s16 unk1C; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; s16 unk50; s16 unk52; s16 unk54; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern s32 func_0056CAF8(MnmfMapMenuWork *work);
extern s32 func_0056CDB8(MnmfMapMenuWork *work);
extern void func_0056CE88(MnmfMapMenuWork *work);
extern void func_0056D538(MnmfMapMenuWork *work);
extern void func_0056D568(MnmfMapMenuWork *work, s32 arg1);
extern s32 func_0056D8A8(s16 chara);
extern s32 func_0056F3C0(s16 chara);
extern s32 D_00598920[];
extern s32 Kakunin2_Open(s32 type, s16 x, s16 y, s32 msg);
extern s32 Kakunin2_Close(void);
extern s32 MemberList_Close(void);
extern s32 MemberList_Refresh(void);
extern s32 ShopMenu_Disp(s32 disp);
extern s32 ShopMenu_Refresh(void);
extern void TMENU_StatusWinOpen(s32 chara);
extern void TMENU_StatusWinClose(void);
extern s32 MSF_MsgOn(s32 id, s32 msg);
extern s32 MSF_MsgOff(s32 id);
extern s32 MSF_MsgSetFlag(s32 id, u32 flag, s32 arg2);
extern s32 MSF_MsgGetStatus(s32 id);
/* code */
/* Map menu "remove member" mode (shop variant): picks a party member, confirms and removes it, or shows its status. */
s32 func_0056C420(MnmfMapMenuWork *work)
{
    s32 i;
    s32 msg;

    switch (work->step) {
    case 0:
        if (func_0056CDB8(work)) {
            if (work->unk20 == 1) {
                work->unk10 = work->unk24;
                for (i = 0; i < 6 && GLB_DATA->unkB89[i] != 0xFF; i++) {
                }
                if (i == 6) {
                    work->unk28 = -1;
                }
                if (work->unk28 < 0) {
                    msg = 5;
                    MSF_MsgSetFlag(work->unk44, 0x20600000, 1);
                    work->step = 4;
                } else {
                    Kakunin2_Open(0, 0x186, 0x110, 3);
                    msg = 4;
                    D_00598920[0] = work->unk10;
                    work->step = 2;
                }
                MSF_MsgOn(work->unk44, work->unk48 + msg);
            } else if (work->unk20 == 2) {
            leave:
                MemberList_Close();
                ShopMenu_Disp(1);
                ShopMenu_Refresh();
                work->step = 0;
                work->mode = 0x11;
                return 0;
            } else if (work->unk20 == 3) {
                work->unk10 = work->unk24;
                TMENU_StatusWinOpen(func_0056D8A8(work->unk10));
                func_0056D568(work, 1);
                work->unk40 |= 0x100;
                MSF_MsgOff(work->unk44);
                work->step = 1;
            }
        }
        break;
    case 1:
        func_0056CE88(work);
        if (work->unk20 == 2) {
            TMENU_StatusWinClose();
            work->unk40 &= ~0x100;
        back:
            func_0056D538(work);
            MSF_MsgOn(work->unk44, work->unk48 + 3);
            work->step = 0;
        }
        break;
    case 2:
        if (func_0056CAF8(work)) {
            Kakunin2_Close();
            if (work->unk20 == 1) {
                if (func_0056F3C0(work->unk10) == 0) {
                    work->unk40 |= 0x200;
                    MemberList_Close();
                } else {
                    MemberList_Refresh();
                }
                CHARFACE_LoadStart();
                work->step = 3;
            } else if (work->unk20 == 2) {
                goto back;
            }
        }
        break;
    case 3:
        if (CHARFACE_IsEndLoad()) {
            if (work->unk40 & 0x200) {
                work->unk40 &= ~0x200;
                goto leave;
            }
            goto back;
        }
        break;
    case 4:
        if (MSF_MsgGetStatus(work->unk44) == 0) {
            MSF_MsgSetFlag(work->unk44, 0x20600000, 0);
            goto back;
        }
        break;
    }
    return 1;
}
