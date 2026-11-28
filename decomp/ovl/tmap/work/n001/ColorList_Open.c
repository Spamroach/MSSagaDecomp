#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct ColorListSave { u8 pad0[0x2D10]; s16 cursor; s16 top; } ColorListSave;
#define COLOR_LIST_SAVE ((ColorListSave *)0x01FFD000)
typedef struct TmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } TmapWinWork;
extern Task *func_6A0CA8(s32 priority);
extern void func_0056B458(Task *task);
extern Task *D_00591B10;
extern Task *D_00591B14;
extern s32 D_00591B18;
extern s32 D_00591B1C;
extern s32 D_00591B20;
extern s32 D_00591B24;
extern const u16 D_0059E638[];
extern f32 D_0064FAC4;
extern s32 D_0064FAC8;
extern s32 D_0064FAD0;
extern s32 D_0064FAD4;
extern s32 D_0064FAD8;
extern s32 D_0064FADC;
extern s32 D_0064FAE0;
/* code */
/* Opens the colour list: starts its task, opens the scroll window and links one colour chip prim per row. */
s32 ColorList_Open(s32 camera)
{
    TmapWinWork *win;
    B3d2DDrawPrim *prim;
    s32 i;
    s32 rowY;
    f32 barLen;
    f32 barScale;

    D_00591B10 = SYS_RgstTask(func_0056B458, 4, (u16)D_00591B24);
    D_0064FAE0 = 38;
    D_0064FADC = 12;
    D_0064FAC8 = 1;
    D_00591B18 = 3;
    D_0064FAD0 = COLOR_LIST_SAVE->cursor;
    D_0064FAD8 = COLOR_LIST_SAVE->top;
    D_0064FAD4 = 0;
    D_00591B14 = func_6A0CA8(D_00591B24 - 1);
    win = (TmapWinWork *)D_00591B14->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk16 = 100;
    win->unk3 = 1;
    win->unk33 = 1;
    win->unk32 = 1;
    win->unkC = 1;
    win->unk17 = 1;
    win->unk4 = 63;
    win->unk6 = 86;
    win->unk8 = 245;
    win->unkA = 298;
    win->unkE = 5;
    win->unk12 = 179;
    win->unk22 = (D_0064FADC - 1) * 24 + 20;
    win->unk14 = 20;
    win->unk10 = D_0059E638[0];
    win->unk20 = D_0059E638[0];
    win->unk1C = 0.0f;
    barScale = (f32)win->unk22 / (f32)D_0064FAE0;
    barLen = barScale * (f32)D_0064FADC;
    D_0064FAC4 = barScale;
    win->unk24 = D_00591B20;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk18 = barLen - 8.0f;
    win->unk30 = D_00591B1C + D_0064FAE0;
    for (i = 0; i < D_0064FADC; i++) {
        prim = B3D_Get2DDrawPrim(D_00591B1C + i);
        prim->unk8 = 0x100;
        prim->unkC = camera;
        prim->unkF = 3;
        prim->unkD = 1;
        prim->unkE = D_00591B20 + 4;
        prim->color.r = 255;
        prim->color.g = 255;
        prim->color.b = 255;
        prim->color.a = 255;
        prim->unk2E = 32;
        prim->unk30 = 16;
        prim->unk28 = -1;
        prim->unk2A = 0;
        prim->unk2C = 0;
        prim->unk32 = 0;
        prim->unk34 = 0;
        prim->unk38 = 1.0f;
        prim->unk3C = 0;
        prim->x = win->unk4 + 191;
        rowY = i * 24 + 8;
        prim->y = win->unk6 + rowY;
        prim->unk48 = ourGlobals.zBufferNear;
        B3D_Link2DDrawPrim(D_00591B1C + i);
    }
    return 1;
}
