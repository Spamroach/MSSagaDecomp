#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct TmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; u8 pad20[2]; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } TmapWinWork;
extern Task *D_00591CC0;
extern Task *D_00591CC4;
extern s32 D_00591CC8;
extern s32 D_00591CCC;
extern s32 D_00591CD4;
extern s32 D_00591CD8;
extern s32 D_00591CDC;
extern s32 D_00591CE0;
extern const u16 D_0059E960[3];
extern s32 D_00651B98;
extern s32 D_00651B9C;
extern s32 D_00651BA0;
extern s32 D_00651BA8[3];
extern s32 D_00651BB4;
extern s32 D_00651BB8;
extern void func_0056FC60(Task *task);
extern s32 func_00570318(s32 no);
extern Task *func_6A0CA8(s32 priority);
extern s32 TownNaibu_MsKyokaCostLevel(s16 no, s8 kind, s32 *cost);
/* code */
/* Opens the upgrade (kyoka) menu of unit no on the given camera: starts its task, gets the costs and sets up the window frame. */
s32 KyokaMenu_Open(s32 no, s32 kind, s32 camera)
{
    TmapWinWork *win;
    s32 primNo;

    D_00651BB8 = kind;
    D_00591CC0 = SYS_RgstTask(func_0056FC60, 0, (u16)D_00591CE0);
    if (D_00591CC0 != NULL) {
        TownNaibu_MsKyokaCostLevel(no, D_00651BB8, D_00651BA8);
        D_00651BB4 = 24;
        if (func_00570318(no) >= D_00651BB4) {
            D_00651BB4 = -1;
        }
        D_00651BA0 = 3;
        D_00651B9C = 3;
        D_00591CC4 = func_6A0CA8(D_00591CE0 - 1);
        if (D_00591CC4 != NULL) {
            win = (TmapWinWork *)D_00591CC4->state;
            win->unk1 = 100;
            win->unk2 = 100;
            win->unk16 = 100;
            win->unk0 = 0;
            win->unk3 = 1;
            win->unkC = 1;
            win->unk33 = 1;
            win->unk32 = 0;
            win->unk17 = 0;
            primNo = D_00591CDC;
            win->unk28 = 1;
            win->unkE = 4;
            win->unk10 = D_0059E960[0];
            win->unk12 = 0xEF;
            win->unk14 = 0x1A;
            win->unk4 = 8;
            win->unk6 = 0x8C;
            win->unk8 = 0xF7;
            win->unkA = 0x74;
            win->unk24 = primNo;
            win->unk2C = camera;
            win->unk30 = (u16)D_00591CD8;
            D_00591CCC = 1;
            D_00591CC8 = 3;
            D_00651B98 = 0;
            D_00591CD4 = 0;
            return 0;
        }
        SYS_DelTask(D_00591CC0);
    }
    return -1;
}
