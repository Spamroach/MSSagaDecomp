#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern Task *D_006210B0;
typedef struct SubBgWork { u8 state; u8 pad1[3]; s32 camera; } SubBgWork;
extern void func_0054A9C8(Task *task);
/* code */
/* Starts the sub screen's background task. */
void SUBGAMEN_LoadStart(void)
{
    SubBgWork *work;

    D_006210B0 = SYS_RgstTask(func_0054A9C8, 8, 0xFE);
    if (D_006210B0 == NULL) {
        PS2_SysError2("SUBGAMEN_BGOPEN::RGST TASK FAILED\n");
    }
    work = (SubBgWork *)D_006210B0->state;
    work->camera = 3;
    work->state = 0;
}
