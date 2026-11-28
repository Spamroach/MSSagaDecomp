#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_0053A468(Task *task);
/* code */
/* Starts the winning (battle result) data load task for the given mode. */
void SES_WinningDataLoadTaskStart(u8 fileNo)
{
    Task *task;
    SesLoadWork *work;

    task = SYS_RgstTask(func_0053A468, 0x20, 0xFF);
    work = (SesLoadWork *)task->state;
    D_005950B8 = task;
    work->fileNo = fileNo;
    work->unk0 = 0;
    work->unk1 = 0;
    work->unk3 = 0;
    work->unk4 = 0;
    work->done = 0;
}
