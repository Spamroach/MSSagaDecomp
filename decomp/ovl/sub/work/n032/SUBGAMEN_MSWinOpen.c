#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct MSWinWork { u8 state; s8 fade; u8 pad2[2]; s32 closing; s32 scene; s32 texture; s32 model; s32 chara; u8 pad18[8]; f32 pos[3]; f32 rot[3]; } MSWinWork;
extern Task *D_006C43F0;
extern void func_00691FC0(Task *task);
extern s32 func_517748(s32 arg0, s16 texture, f32 arg2);
extern s32 win_texHTop;
/* code */
/* Opens the mobile suit model window for a character (or re-shows the one that is closing). */
void SUBGAMEN_MSWinOpen(s32 chara)
{
    MSWinWork *work;

    if (D_006C43F0 != NULL) {
        work = (MSWinWork *)D_006C43F0->state;
        work->state = 4;
        return;
    }
    D_006C43F0 = SYS_RgstTask(func_00691FC0, 0x38, 0xFE);
    if (D_006C43F0 == NULL) {
        PS2_SysError2("SUBGAMEN_MSWIN_OPEN::RGST TASK FAILED\n");
    }
    work = (MSWinWork *)D_006C43F0->state;
    work->fade = 4;
    work->state = 0;
    work->chara = chara;
    work->closing = 0;
    work->model = -1;
    work->texture = -1;
    work->scene = func_517748(1, win_texHTop + 0x52, 0.75f);
}
