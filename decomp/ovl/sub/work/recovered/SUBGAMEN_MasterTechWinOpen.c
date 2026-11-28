#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
void SUBGAMEN_MasterTechWinOpen(u8 chara)
{
    MasterTechWinWork *work;

    if (D_006C42E0 != NULL) {
        work = (MasterTechWinWork *)D_006C42E0->state;
        work->state = 2;
    } else {
        D_006C42E0 = SYS_RgstTask(func_006906C0, sizeof(MasterTechWinWork), 0xFD);
        if (D_006C42E0 == NULL) {
            PS2_SysError2("SUBGAMEN_MASTERTECHNICWIN_OPEN::RGST TASK FAILED\n");
        }
        work = (MasterTechWinWork *)D_006C42E0->state;
        work->chara = chara;
        work->fade = 4;
        work->state = 0;
        work->closing = 0;
        work->camera = 3;
    }
}
