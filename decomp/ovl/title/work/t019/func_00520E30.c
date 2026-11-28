#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlPortSelWork { s32 state; s32 result; s32 cursor; s32 slot; s32 done; u8 pad14[0x14C]; } SlPortSelWork;
extern Task *D_005450CC;
extern s32 D_005450D8;
extern s32 D_005450DC;
extern void func_00520EE0(Task *task);
/* code */
/* Registers the memory card slot selection task and sets up its work. */
void func_00520E30(void)
{
    SlPortSelWork *work;

    D_005450CC = SYS_RgstTask(func_00520EE0, sizeof(SlPortSelWork), 0xFF);
    work = (SlPortSelWork *)D_005450CC->state;
    work->cursor = D_005450D8;
    work->state = 0;
    work->result = 0;
    work->done = 0;
    work->slot = D_005450DC;
}
