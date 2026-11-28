#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SobiInfoWinWork { u8 state; u8 unk1; s8 fade; s8 closing; s32 charaNo; s32 camera; } SobiInfoWinWork;
extern Task *D_006C5330;
extern void func_00696BD0(Task *task);
/* code */
/* Opens the equipment info window for a character (or resumes it when it is already open). */
void SUBGAMEN_SobiInfoWinOpen(s32 charaNo)
{
    SobiInfoWinWork *work;

    if (D_006C5330 != NULL) {
        work = (SobiInfoWinWork *)D_006C5330->state;
        work->state = 2;
        return;
    }
    D_006C5330 = SYS_RgstTask(func_00696BD0, sizeof(SobiInfoWinWork), 0xFE);
    if (D_006C5330 == NULL) {
        PS2_SysError2("SUBGAMEN_SOBIINFOWIN_OPEN::RGST TASK FAILED\n");
    }
    work = (SobiInfoWinWork *)D_006C5330->state;
    work->charaNo = charaNo;
    work->fade = 4;
    work->unk1 = 0xFF;
    work->state = 0;
    work->closing = 0;
    work->camera = 3;
}
