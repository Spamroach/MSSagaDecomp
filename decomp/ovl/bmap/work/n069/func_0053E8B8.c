#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct GmenuWinWork { u8 state; u8 ecapMode; s8 fade; s8 suspend; s8 unk4; s8 kind; u8 updated; u8 unk7; s16 dispLines; s16 itemCount; s16 unkC; s16 top; s16 unk10; s16 cursor; s32 result; s32 camera; } GmenuWinWork;
extern Task *D_00630EA8;
extern s16 D_0058EEC0[];
extern WinNormalParam D_00630E68;
extern u8 D_00630D70[];
extern u8 D_00630DF0[];
extern void func_6A1200(WinNormalParam *param);
/* code */
/* Sets up the scrolling list frame of the E-CAP exchange window from its line count. */
void func_0053E8B8(void)
{
    GmenuWinWork *work = (GmenuWinWork *)D_00630EA8->state;

    D_00630E68.unk0 = work->camera;
    D_00630E68.unk4 = 0x2E7;
    D_00630E68.unk8 = 8;
    D_00630E68.unkC = 0x38;
    D_00630E68.unk10 = D_0058EEC0[work->ecapMode];
    D_00630E68.unk14 = 0xF6 - (8 - work->dispLines) * 0x18;
    D_00630E68.unk1C = 0xFF;
    D_00630E68.unk18 = 0xFF;
    D_00630E68.unk20 = 0x80;
    D_00630E68.unk24 = 0x27;
    D_00630E68.unk28 = 0xB6;
    D_00630E68.unk2C = work->dispLines;
    D_00630E68.unk30 = work->itemCount;
    D_00630E68.unk34 = 0;
    D_00630E68.unk38 = D_00630D70;
    D_00630E68.unk3C = D_00630DF0;
    func_6A1200(&D_00630E68);
}
