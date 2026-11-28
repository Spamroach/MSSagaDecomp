#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
/* Registers the sub screen loading task and clears its pending read. */
void SUBGAMEN_LoadStart(void)
{
    SubBgWork *work;

    D_00633234 = SYS_RgstTask(func_00550540, 12, 0xFF);
    if (D_00633234 == NULL) {
        PS2_SysError2("SUBGAMEN_LOADSTART::RGST TASK FAILED\n");
    }
    work = (SubBgWork *)D_00633234->state;
    work->readId = -1;
    work->state = 0;
}
