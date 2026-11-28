#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct ConfigWindowWork { s8 unk0; s8 cursor; u8 pad2[0x12]; u8 unk14; u8 pad15[4]; u8 unk19; u8 unk1A; u8 unk1B; s32 mode; s32 unk20; s32 unk24; } ConfigWindowWork;
extern s32 D_006A6C84;
extern Task *D_006C3A04;
extern void func_00688568(Task *task);
/* code */
/* Starts the config window task in the given mode; returns 0 when one is already open. */
s32 ConfigWindowOpen(s32 mode)
{
    Task *task;
    ConfigWindowWork *work;

    if (D_006A6C84 == 0) {
        task = SYS_RgstTask(func_00688568, sizeof(ConfigWindowWork), 0x6E);
        work = (ConfigWindowWork *)task->state;
        D_006C3A04 = task;
        work->unk19 = 1;
        work->unk1B = 1;
        work->unk20 = 0x94;
        work->unk1A = 0;
        work->unk14 = 0;
        work->mode = mode;
        D_006A6C84 = 1;
        return 1;
    }
    return 0;
}
