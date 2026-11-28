#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct TmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; u8 pad20[2]; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } TmapWinWork;
typedef struct CreditWindowWork { s32 no; s32 credit; Task *win; } CreditWindowWork;
extern Task *D_0064FAF8[];
extern s32 D_00591C1C;
extern char *D_00591C28[];
/* code */
/* Task of a credit window: prints the label, the amount of money and the unit. */
void func_0056CC60(Task *task)
{
    CreditWindowWork *work = (CreditWindowWork *)task->state;
    TmapWinWork *win = (TmapWinWork *)work->win->state;

    if (win->unk3 != 0) {
        /* the original prototype takes the size as u16 (lhu, no sign extension) */
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(0);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetPriority((u16)D_00591C1C + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
        FSF_SetFont(1);
        FSF_MoveFocus(1, 5.0f, 11.0f);
        FSF_Print("<CL=$dcd685ff>%s</CL>", D_00591C28[work->no]);
        FSF_FlagOn(0x8000);
        FSF_SetFont(0);
        FSF_MoveFocus(1, 57.0f, 4.0f);
        FSF_Print("%6d", work->credit);
        FSF_SetFont(1);
        FSF_MoveFocus(1, 172.0f, 11.0f);
        FSF_FlagOff(0x8000);
        FSF_Print("<CL=$dcd685ff>Ct</CL>");
    }
}
