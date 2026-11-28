#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005950B8;
typedef struct SesLoadWork { u8 unk0; u8 unk1; u8 fileNo; u8 unk3; u8 unk4; u8 done; u8 unk6; } SesLoadWork;
extern void func_005392D8(Task *task);
/* code */
/* Starts the unit (kotai) data load task for the given file. */
void SES_KotaiDataLoadTaskStart(u8 fileNo)
{
    Task *task;
    SesLoadWork *work;

    task = SYS_RgstTask(func_005392D8, 0x20, 0xFF);
    work = (SesLoadWork *)task->state;
    D_005950B8 = task;
    work->fileNo = fileNo;
    work->unk0 = 0;
    work->unk1 = 0;
    work->unk3 = 0;
    work->unk4 = 0;
    work->done = 0;
}
