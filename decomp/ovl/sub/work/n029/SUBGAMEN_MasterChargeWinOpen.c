#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct MasterChargeWinWork { u8 state; u8 chara; s8 fade; u8 pad3; s32 closing; s32 camera; } MasterChargeWinWork;
extern Task *D_006C41D8;
extern void func_006900C0(Task *task);
/* code */
/* Starts the mastered charge attack list window task for a party slot (or reopens the existing one). */
void SUBGAMEN_MasterChargeWinOpen(u8 chara)
{
    MasterChargeWinWork *work;

    if (D_006C41D8 != NULL) {
        work = (MasterChargeWinWork *)D_006C41D8->state;
        work->state = 2;
    } else {
        D_006C41D8 = SYS_RgstTask(func_006900C0, sizeof(MasterChargeWinWork), 0xFD);
        if (D_006C41D8 == NULL) {
            PS2_SysError2("SUBGAMEN_MASTERCHARGEWIN_OPEN::RGST TASK FAILED\n");
        }
        work = (MasterChargeWinWork *)D_006C41D8->state;
        work->chara = chara;
        work->fade = 4;
        work->state = 0;
        work->closing = 0;
        work->camera = 3;
    }
}
