#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct MSInfoWinWork { u8 state; u8 fade; u8 unk2; u8 mode; s16 val[7]; u8 pad12[2]; s32 chara; s32 x; s32 y; s32 prim; s32 camera; s32 unk28; } MSInfoWinWork;
extern Task *D_006C43E8;
extern void func_00690D40(Task *task);
/* code */
/* Starts the mobile suit info window task for a character at a screen position (or reopens the existing one). */
void SUBGAMEN_MSInfoWinOpen(s32 chara, s32 x, s32 y, u8 mode)
{
    MSInfoWinWork *work;

    if (D_006C43E8 != NULL) {
        work = (MSInfoWinWork *)D_006C43E8->state;
        work->state = 2;
    } else {
        D_006C43E8 = SYS_RgstTask(func_00690D40, sizeof(MSInfoWinWork), 0xFE);
        if (D_006C43E8 == NULL) {
            PS2_SysError2("SUBGAMEN_MSINFOWIN_OPEN::RGST TASK FAILED\n");
        }
        work = (MSInfoWinWork *)D_006C43E8->state;
        work->fade = 4;
        work->x = x;
        work->y = y;
        work->chara = chara;
        work->mode = mode;
        work->prim = 0x2A3;
        work->camera = 3;
        work->state = 0;
        work->unk2 = 0;
        work->unk28 = 0x94;
    }
}
