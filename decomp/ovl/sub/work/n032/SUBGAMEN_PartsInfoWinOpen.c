#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct PartsInfoWinWork { u8 state; u8 unk1; u8 unk2; u8 unk3; s8 cursor; s8 suspend; u8 unk6; u8 redraw; s32 chara; s32 x; s32 y; s32 camera; s32 unk18; u16 item[10]; s32 result; u8 unk34; u8 pad35[3]; } PartsInfoWinWork;
extern Task *D_006C44A0;
extern void SUBGAMEN_PartsInfoWinReset(void);
extern void func_00692700(void);
extern void func_00692810(Task *task);
/* code */
/* Opens the parts info window task for the given part at the given position. */
void SUBGAMEN_PartsInfoWinOpen(s32 chara, s32 x, s32 y, s32 suspend)
{
    PartsInfoWinWork *work;
    Task *task;

    if (D_006C44A0 != NULL) {
        SUBGAMEN_PartsInfoWinReset();
    }
    task = SYS_RgstTask(func_00692810, 0x38, 0x94);
    D_006C44A0 = task;
    work = (PartsInfoWinWork *)task->state;
    work->unk1 = 4;
    work->x = x;
    work->y = y;
    work->camera = 3;
    work->suspend = suspend;
    work->unk18 = 0x94;
    work->result = -1;
    work->redraw = 1;
    work->unk34 = 0;
    work->state = 0;
    work->unk2 = 0;
    work->cursor = 0;
    work->unk6 = 0;
    work->chara = chara;
    func_00692700();
}
