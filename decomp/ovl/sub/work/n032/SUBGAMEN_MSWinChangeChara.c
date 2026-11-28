#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct MSWinWork { u8 state; s8 fade; u8 pad2[2]; s32 closing; s32 scene; s32 texture; s32 model; s32 chara; u8 pad18[8]; f32 pos[3]; f32 rot[3]; } MSWinWork;
extern Task *D_006C43F0;
extern void func_517EF8(s16 model);
/* code */
/* Switches the mobile suit window to another character and frees the current model. */
void SUBGAMEN_MSWinChangeChara(s32 chara)
{
    MSWinWork *work;

    work = (MSWinWork *)D_006C43F0->state;
    work->chara = chara;
    if (work->state != 0) {
        work->state = 1;
    }
    if (work->model != -1) {
        func_517EF8(work->model);
        work->model = -1;
    }
}
