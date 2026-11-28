#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern void func_0056ACE0(Task *task);
typedef struct SubBgWork { u8 state; u8 pad1[3]; s32 camera; } SubBgWork;
extern Task *D_0064FAC0;
/* code */
/* Starts the sub screen's background task. */
void SUBGAMEN_LoadStart(void)
{
    SubBgWork *work;

    D_0064FAC0 = SYS_RgstTask(func_0056ACE0, 8, 0xFE);
    if (D_0064FAC0 == NULL) {
        PS2_SysError2("SUBGAMEN_BGOPEN::RGST TASK FAILED\n");
    }
    work = (SubBgWork *)D_0064FAC0->state;
    work->camera = 3;
    work->state = 0;
}
