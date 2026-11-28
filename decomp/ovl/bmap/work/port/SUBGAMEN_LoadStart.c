#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct SubBgWork { u8 state; u8 pad1[3]; s32 camera; } SubBgWork;
extern Task *D_00633234;
extern void func_00550540(Task *task);
/* code */
/* Starts the sub screen's background task. */
void SUBGAMEN_LoadStart(void)
{
    SubBgWork *work;

    D_00633234 = SYS_RgstTask(func_00550540, 8, 0xFE);
    if (D_00633234 == NULL) {
        PS2_SysError2("SUBGAMEN_BGOPEN::RGST TASK FAILED\n");
    }
    work = (SubBgWork *)D_00633234->state;
    work->camera = 3;
    work->state = 0;
}
