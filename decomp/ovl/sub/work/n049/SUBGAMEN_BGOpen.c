#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubBgWork { u8 state; u8 pad1[3]; s32 camera; } SubBgWork;
extern Task *D_006C53EC;
extern void func_0069DE88(Task *task);
/* code */
/* Starts the sub screen's background task. */
void SUBGAMEN_BGOpen(void)
{
    SubBgWork *work;

    D_006C53EC = SYS_RgstTask(func_0069DE88, 8, 0xFE);
    if (D_006C53EC == NULL) {
        PS2_SysError2("SUBGAMEN_BGOPEN::RGST TASK FAILED\n");
    }
    work = (SubBgWork *)D_006C53EC->state;
    work->camera = 3;
    work->state = 0;
}
