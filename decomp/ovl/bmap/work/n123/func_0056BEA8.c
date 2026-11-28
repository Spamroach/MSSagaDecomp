#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[8]; s16 unk1C; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; s16 unk50; s16 unk52; s16 unk54; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern s32 func_0056CA78(MnmfMapMenuWork *work);
extern s32 func_0056C9F0(MnmfMapMenuWork *work);
extern void func_0056D838(MnmfMapMenuWork *work);
extern void func_0056C150(MnmfMapMenuWork *work, s32 menu);
extern s32 func_694780(u8 pad);
extern s32 func_694880(u8 pad);
extern s32 func_6947F8(u8 pad);
extern void func_694950(u8 pad, s32 value);
extern s32 ShopMenu_Open(s32 arg0, s32 arg1, s32 arg2);
extern s32 ShopMenu_Suspend(s32 suspend);
extern s32 ShopMenu_Bright(s32 bright);
extern s32 MSF_MsgOn(s32 id, s32 msg);
extern s32 MSF_MsgOff(s32 id);
extern s32 MSF_MsgSetFlag(s32 id, u32 flag, s32 arg2);
extern s32 MSF_MsgGetStatus(s32 id);
/* code */
/* Map menu shop-counter mode: blur-in effect, opens the shop menu, waits for a choice and opens the chosen sub menu or leaves. */
s32 func_0056BEA8(MnmfMapMenuWork *work)
{
    s32 i;

    switch (work->step) {
    case -1:
        func_0056CA78(work);
        if (--work->unk1E == 0) {
            work->step = 3;
        }
        break;
    case 0:
        if (work->unkA == 0) {
            for (i = 0; i < 6; i++) {
                if (func_694780(i) == 1) {
                    func_694950(i, func_694880(i) - func_6947F8(i));
                } else {
                    break;
                }
            }
            SWEF_BlurStart(0x10);
            SNDDRV_StartSound(0x129);
            work->unk52 = 0x28;
            work->step++;
        } else {
            work->step = 2;
        }
        break;
    case 1:
        if (work->unk52 != 0) {
            work->unk52--;
        } else {
            work->step++;
        }
        break;
    case 2:
        if (work->unkA == 0) {
            ShopMenu_Open(5, work->unk8, 3);
            if (work->unk1E != 0) {
                ShopMenu_Suspend(1);
                func_6A97A0(-1, NULL);
                SNDDRV_StartSound(0x132);
                work->step = -2;
            }
        } else {
            ShopMenu_Suspend(0);
            ShopMenu_Bright(100);
        }
        work->unkA = 1;
        MSF_MsgOn(work->unk44, work->unk48);
        work->step++;
        break;
    case 3:
        ShopMenu_Suspend(0);
        work->step++;
    case 4:
        if (func_0056C9F0(work)) {
            if (work->unk20 == 1 && work->unk24 != 5) {
                func_0056C150(work, work->unk24);
                ShopMenu_Bright(50);
            } else if (work->unk20 == 2 || work->unk24 == 5) {
                func_0056D838(work);
                if (work->unk42 == 0) {
                    MSF_MsgOff(work->unk44);
                    goto leave;
                } else {
                    MSF_MsgOn(work->unk44, work->unk48 + 9);
                    MSF_MsgSetFlag(work->unk44, 0x20000000, 1);
                    work->step++;
                }
            }
        }
        break;
    case 5:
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
