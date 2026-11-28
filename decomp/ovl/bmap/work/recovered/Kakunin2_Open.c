#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct Kakunin2Work { Task *win; s32 type; s32 cursor; s32 stat; s32 button; s32 unk14; } Kakunin2Work;
typedef struct Kakunin2WinParam { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 x; s16 y; u16 unk8; u16 unkA; u8 unkC; u8 padD; u16 unkE; u16 unk10; u16 unk12; u16 unk14; u8 unk16; u8 unk17; u8 pad18[0xC]; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; u16 unk30; u8 unk32; u8 unk33; } Kakunin2WinParam;
typedef struct Kakunin2Pair { u16 unk0; u16 unk2; } Kakunin2Pair;
typedef struct Kakunin2Triple { u16 unk0; u16 unk2; u16 unk4; } Kakunin2Triple;
extern Task *D_005984B0;
extern s32 D_005984B4;
extern s32 D_005984B8;
extern s32 D_005984BC;
extern Kakunin2Pair D_005984D0[];
extern Kakunin2Pair D_005984D8[];
extern Kakunin2Triple D_005984F0[];
extern void func_00562E68(Task *task);
extern Task *func_6A3E28(s32 priority);
/* code */
/* Opens the two-choice confirmation window of the given type at (x, y). */
s32 Kakunin2_Open(s32 type, s16 x, s16 y, s32 msg)
{
    Kakunin2Work *work;
    Kakunin2WinParam *param;

    D_005984B0 = SYS_RgstTask(func_00562E68, sizeof(Kakunin2Work), (u16)D_005984BC);
    work = (Kakunin2Work *)D_005984B0->state;
    work->type = type;
    work->cursor = 0;
    work->stat = 3;
    work->win = func_6A3E28(D_005984BC - 1);
    param = (Kakunin2WinParam *)work->win->state;
    param->unk0 = 0;
    param->unk1 = 100;
    param->unk2 = 100;
    param->unk3 = 1;
    param->x = x;
    param->y = y;
    param->unk8 = D_005984D0[type].unk0;
    param->unkA = D_005984D0[type].unk2;
    param->unk32 = 0;
    param->unk33 = 1;
    param->unk17 = 0;
    param->unkC = 1;
    param->unkE = D_005984F0[type].unk0;
    param->unk10 = D_005984F0[work->type].unk2;
    param->unk12 = D_005984D8[type].unk0;
    param->unk14 = D_005984D8[type].unk2;
    param->unk16 = 100;
    param->unk24 = D_005984B8;
    param->unk28 = 1;
    param->unk2C = msg;
    param->unk30 = D_005984B4;
    return 0;
}
