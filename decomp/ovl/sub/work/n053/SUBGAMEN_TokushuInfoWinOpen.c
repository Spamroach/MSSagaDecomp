#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct TokushuInfoWinWork { u8 state; u8 unk1; u8 slot; u8 item; u16 part; u8 pad6[2]; s32 unk8; s32 unkC; } TokushuInfoWinWork;
extern Task *D_006C66D8;
extern void func_006A0B98(Task *task);
/* code */
/* Opens the special-ability info window for a party slot (or re-shows it if its task already exists). */
void SUBGAMEN_TokushuInfoWinOpen(u8 slot)
{
    TokushuInfoWinWork *work;

    if (D_006C66D8 != NULL) {
        work = (TokushuInfoWinWork *)D_006C66D8->state;
        work->state = 2;
        return;
    }
    D_006C66D8 = SYS_RgstTask(func_006A0B98, 0x10, 0xFE);
    if (D_006C66D8 == NULL) {
        PS2_SysError2("SUBGAMEN_TOKUSHUINFOWIN_OPEN::RGST TASK FAILED\n");
    }
    work = (TokushuInfoWinWork *)D_006C66D8->state;
    work->unk1 = 4;
    work->item = 0xFF;
    work->part = 0xFFFF;
    work->slot = slot;
    work->state = 0;
    work->unk8 = 0;
    work->unkC = 3;
}
