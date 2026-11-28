#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[8]; s16 unk1C; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; s16 unk50; u8 pad52[2]; s16 unk54; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern s32 func_0056CA78(MnmfMapMenuWork *work);
extern void func_0056D5A8(MnmfMapMenuWork *work, s32 arg1);
extern s32 func_0056C9F0(MnmfMapMenuWork *work);
extern void func_0056D838(MnmfMapMenuWork *work);
extern void func_0056B120(MnmfMapMenuWork *work, s32 menu);
extern s32 ShopMenu_Open(s32 arg0, s32 arg1, s32 arg2);
extern s32 ShopMenu_Close(void);
extern s32 ShopMenu_Suspend(s32 suspend);
extern s32 ShopMenu_Bright(s32 bright);
extern s32 TownNaibu_GetYadoyaCredit(u8 no, s32 *credit);
extern s32 MSF_MsgOn(s32 id, s32 msg);
extern s32 MSF_MsgOff(s32 id);
extern s32 MSF_MsgSetFlag(s32 id, u32 flag, s32 arg2);
extern s32 MSF_MsgGetStatus(s32 id);
/* code */
/* Inn (yadoya) mode: opens the inn menu, waits for a choice and runs it or leaves. */
s32 func_0056AEE0(MnmfMapMenuWork *work)
{
    s32 credit[2];

    switch (work->step) {
    case -1:
        func_0056CA78(work);
        if (--work->unk1E == 0) {
            work->step = 1;
        }
        break;
    case 0:
        if (work->unk40 & 8) {
            ShopMenu_Close();
            work->step = 2;
            goto quit_msg;
        }
        if (work->unkA == 0) {
            ShopMenu_Open(0, work->unk8, 3);
            TownNaibu_GetYadoyaCredit(work->unk8, credit);
            work->unk40 &= ~0x10;
            if (credit[0] <= 0 && credit[1] <= 0) {
                work->unk40 |= 0x10;
            }
            if (work->unk1E != 0) {
                ShopMenu_Suspend(1);
                work->step = -2;
            }
        } else {
            ShopMenu_Suspend(0);
            ShopMenu_Bright(100);
        }
        if (!(work->unk40 & 0x4000)) {
            func_0056D5A8(work, 1);
        }
        work->unkA = 1;
        MSF_MsgOn(work->unk44, work->unk48);
        work->step++;
        break;
    case 1:
        ShopMenu_Suspend(0);
        work->step++;
    case 2:
        if (func_0056C9F0(work)) {
            if (work->unk20 == 1 && work->unk24 != 5) {
                func_0056B120(work, work->unk24);
                ShopMenu_Bright(50);
            } else if (work->unk20 == 2 || work->unk24 == 5) {
                func_0056D838(work);
                if (work->unk42 == 0) {
                    MSF_MsgOff(work->unk44);
                    goto leave;
                } else {
                quit_msg:
                    MSF_MsgOn(work->unk44, work->unk48 + 9);
                    MSF_MsgSetFlag(work->unk44, 0x20000000, 1);
                    work->step++;
                }
            }
        }
        break;
    case 3:
        if (MSF_MsgGetStatus(work->unk44) == 0) {
            MSF_MsgSetFlag(work->unk44, 0x20000000, 0);
        leave:
            work->step = 0;
            work->mode = 1;
        }
        break;
    }
    return 1;
}
