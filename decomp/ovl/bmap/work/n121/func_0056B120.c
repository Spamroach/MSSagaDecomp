#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[8]; s16 unk1C; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; s16 unk50; u8 pad52[2]; s16 unk54; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern void func_0056D5A8(MnmfMapMenuWork *work, s32 arg1);
extern s32 func_0056F280(s16 shopNo);
extern s32 func_0056F2C8(s16 shopNo);
extern s32 Kakunin2_Open(s32 type, s16 x, s16 y, s32 msg);
extern s32 MemberList_Open(s32 mode, s32 camera);
extern s32 ShopMenu_Disp(s32 disp);
extern s32 MSF_MsgOn(s32 id, s32 msg);
/* code */
/* Starts the inn menu entry chosen (stay, rest, leave, add/remove guests), shows its message and switches mode. */
void func_0056B120(MnmfMapMenuWork *work, s32 menu)
{
    s32 msg;
    s32 mode;

    switch (menu) {
    case 0:
        msg = 0;
        if (func_0056F280(work->unk8)) {
            msg = 1;
            mode = 12;
            goto confirm;
        }
        break;
    case 1:
        msg = 1;
        if (func_0056F2C8(work->unk8)) {
            msg = 2;
            mode = 13;
        confirm:
            Kakunin2_Open(0, 0x186, 0x110, 3);
        }
        break;
    case 2:
        msg = -1;
        mode = 14;
        SWEF_FadeOut(0x30, 1, 0);
        break;
    case 3:
        msg = 3;
        mode = 15;
        goto open_list;
    case 4:
        msg = 6;
        mode = 16;
    open_list:
        MemberList_Open(mode != 15, 3);
        ShopMenu_Disp(0);
        func_0056D5A8(work, 0);
        break;
    }
    work->unkC = menu;
    if (msg >= 0) {
        MSF_MsgOn(work->unk44, work->unk48 + msg);
    }
    work->mode = mode;
    work->step = 0;
}
