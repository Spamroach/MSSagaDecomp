#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntAllwCtrlWork { u8 state; s8 select; u8 tekiNum; } SntAllwCtrlWork;
extern Task *D_00601704;
extern void func_00578168(Task *task);
/* code */
/* Opens the all-enemy analysis controller (or restarts it if it already runs). */
void SNTALLW_Open(void)
{
    SntAllwCtrlWork *work;

    if (D_00601704 != NULL) {
        work = (SntAllwCtrlWork *)D_00601704->state;
        work->state = 1;
    } else {
        D_00601704 = SYS_RgstTask(func_00578168, sizeof(SntAllwCtrlWork), 0xFE);
        work = (SntAllwCtrlWork *)D_00601704->state;
        work->state = 0;
        work->tekiNum = WINCMN_GetTekiNum();
    }
    work->select = 0;
}
