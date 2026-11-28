#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct TmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; u8 pad20[2]; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } TmapWinWork;
typedef struct ColorWindowWork { s8 col[11]; u8 unkB; u8 unkC; u8 unkD; u8 padE[2]; s32 no; } ColorWindowWork;
extern Task *D_00591BC0;
extern Task *D_00591BC4;
extern s32 D_00591BC8;
extern s32 D_00591BCC;
extern s32 D_00591BD8;
extern s32 D_00591BDC;
extern s32 D_00591BE0;
extern s32 D_0064FAEC;
extern s32 D_0064FAF0;
extern s32 D_0064FAF4;
extern void func_0056C340(Task *task);
extern Task *func_6A0CA8(s32 priority);
extern s32 ColorWindow_Refresh(s32 no);
/* code */
/* Opens the colour window for unit no (or MS ~no) on the given camera: starts its task and its window frame. */
s32 ColorWindow_Open(s32 no, s32 camera)
{
    ColorWindowWork *work;
    TmapWinWork *win;

    D_00591BC0 = SYS_RgstTask(func_0056C340, sizeof(ColorWindowWork), (u16)D_00591BE0);
    work = (ColorWindowWork *)D_00591BC0->state;
    work->unkC = 0;
    ColorWindow_Refresh(no);
    D_0064FAF4 = 12;
    D_0064FAF0 = 12;
    D_00591BC4 = func_6A0CA8(D_00591BE0 - 1);
    win = (TmapWinWork *)D_00591BC4->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk4 = 8;
    win->unk6 = 0x4C;
    win->unk8 = 0xFF;
    win->unkA = 0x13B;
    win->unkE = 5;
    win->unk10 = 12;
    win->unk12 = 0xF2;
    win->unk14 = 0x14;
    win->unk16 = 100;
    win->unk32 = 0;
    win->unk17 = 0;
    win->unk33 = 1;
    win->unkC = 1;
    win->unk24 = D_00591BDC;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk30 = (u16)D_00591BD8;
    D_00591BCC = 1;
    D_00591BC8 = 3;
    D_0064FAEC = 0;
    return 1;
}
