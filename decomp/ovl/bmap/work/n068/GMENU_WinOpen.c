#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct GmenuWinWork { u8 state; u8 ecapMode; u8 fade; u8 suspend; u8 unk4; s8 kind; u8 updated; u8 unk7; s16 dispLines; s16 itemCount; s16 unkC; s16 top; s16 unk10; s16 cursor; s32 result; s32 camera; } GmenuWinWork;
extern Task *D_00630EA8;
typedef struct GmenuListParam { s32 camera; s32 prio; s32 title; s32 y; s32 x; u8 *unk14; u8 *unk18; s32 unk1C; u8 *unk20; u8 *unk24; s32 unk28; } GmenuListParam;
extern void func_6A22F8(GmenuListParam *param);
extern void func_0053E998(void);
extern void func_0053DED0(Task *task);
extern void GMENU_WinUpdate(void);
extern void func_0053E8B8(void);
extern s16 D_0058EEC0[];
extern u8 D_0058EEB0[];
extern u8 D_0058EDE0[];
extern u8 D_0058EDF0[][0x1E];
extern u8 D_0058EE30[];
/* code */
/* Opens the E-CAP exchange list window for menu kind 'kind' (kind < 0: the player's own item list). */
void GMENU_WinOpen(s32 kind)
{
    GmenuWinWork *work;
    GmenuListParam param;

    if (D_00630EA8 != NULL) {
        func_0053E998();
    }
    D_00630EA8 = SYS_RgstTask(func_0053DED0, sizeof(GmenuWinWork), 0xFE);
    work = (GmenuWinWork *)D_00630EA8->state;
    work->kind = kind;
    work->state = 0;
    work->updated = 0;
    work->unk4 = 0;
    work->top = 0;
    work->unkC = 0;
    work->cursor = 0;
    work->unk10 = 0;
    work->suspend = 0;
    work->unk7 = 1;
    work->ecapMode = kind >= 0;
    work->fade = 4;
    work->result = -1;
    work->camera = 3;
    GMENU_WinUpdate();
    func_0053E8B8();
    param.camera = work->camera;
    param.prio = 0x2F2;
    param.title = D_0058EEC0[work->ecapMode];
    param.y = 0xF6 - (8 - work->dispLines) * 0x18;
    param.x = 9;
    param.unk14 = D_0058EEB0;
    param.unk18 = D_0058EDE0;
    param.unk1C = 0;
    param.unk20 = D_0058EDF0[work->ecapMode];
    param.unk24 = D_0058EE30;
    param.unk28 = 0;
    func_6A22F8(&param);
}
