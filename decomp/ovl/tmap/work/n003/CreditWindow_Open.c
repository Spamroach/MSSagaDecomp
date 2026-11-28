#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct TmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; u8 pad20[2]; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } TmapWinWork;
typedef struct CreditWindowWork { s32 no; s32 credit; Task *win; } CreditWindowWork;
extern Task *D_0064FAF8[];
typedef struct CreditWindowPos { u16 x; u16 y; } CreditWindowPos;
extern void func_0056CC60(Task *task);
extern Task *func_6A0CA8(s32 priority);
extern s32 D_00591C18;
extern s32 D_00591C1C;
extern s32 D_00591C20;
extern const CreditWindowPos D_0059E740[];
/* code */
/* Opens credit window no (a small window that shows an amount of money) on the given camera. */
s32 CreditWindow_Open(s32 no, s32 camera)
{
    CreditWindowWork *work;
    TmapWinWork *win;

    D_0064FAF8[no] = SYS_RgstTask(func_0056CC60, sizeof(CreditWindowWork), (u16)D_00591C20);
    work = (CreditWindowWork *)D_0064FAF8[no]->state;
    work->no = no;
    work->credit = 0;
    work->win = func_6A0CA8(D_00591C20 - 1);
    win = (TmapWinWork *)work->win->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk17 = 0;
    win->unk32 = 0;
    win->unkC = 0;
    win->unk33 = 0;
    win->unk4 = D_0059E740[no].x;
    win->unk6 = D_0059E740[no].y;
    win->unk8 = 0xC0;
    win->unkA = 0x1E;
    win->unk24 = D_00591C1C;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk30 = (u16)D_00591C18 + no * 5;
    return 0;
}
