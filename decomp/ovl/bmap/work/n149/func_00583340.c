#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
extern Task *D_0059B694;
extern s32 D_0059B69C;
extern char D_005A6188[];
extern char D_005A61A8[];
/* code */
/* Task of the controls guide: once its window is open, prints the two guide lines inside it. */
void func_00583340(Task *task)
{
    BmapWinWork *win = (BmapWinWork *)D_0059B694->state;

    if (win->unk3 != 0) {
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetPriority(D_0059B69C + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
        FSF_SetFont(1);
        FSF_MoveFocus(1, 6.0f, 4.0f);
        FSF_Print(D_005A6188);
        FSF_MoveFocus(1, 6.0f, 23.0f);
        FSF_Print(D_005A61A8);
    }
}
