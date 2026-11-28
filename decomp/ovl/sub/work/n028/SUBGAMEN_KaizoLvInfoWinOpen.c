#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct KaizoLvInfoWinWork { u8 state; u8 unk1; u8 unk2; u8 pad3; s32 unk4; s32 x; s32 y; s32 camera; s32 priority; } KaizoLvInfoWinWork;
extern Task *D_006C4028;
extern void func_0068F040(Task *task);
/* code */
/* Starts the upgrade level info window task for a unit at the given position (or reopens the existing one). */
void SUBGAMEN_KaizoLvInfoWinOpen(s32 unit, s32 x, s32 y)
{
    KaizoLvInfoWinWork *work;

    if (D_006C4028 != NULL) {
        work = (KaizoLvInfoWinWork *)D_006C4028->state;
        work->state = 2;
        return;
    }
    D_006C4028 = SYS_RgstTask(func_0068F040, sizeof(KaizoLvInfoWinWork), 0xFE);
    if (D_006C4028 == NULL) {
        PS2_SysError2("SUBGAMEN_KAIZOLVINFOWIN_OPEN::RGST TASK FAILED\n");
    }
    work = (KaizoLvInfoWinWork *)D_006C4028->state;
    work->unk4 = unit;
    work->unk1 = 4;
    work->x = x;
    work->y = y;
    work->camera = 3;
    work->state = 0;
    work->unk2 = 0;
    work->priority = 0x94;
}
