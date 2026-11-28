#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
typedef struct SlPortSelWork { s32 state; s32 result; s32 cursor; s32 slot; s32 done; u8 pad14[0x14C]; } SlPortSelWork;
extern s32 D_006202D8;
extern s32 D_006202DC;
extern void func_005446F0(Task *task);
extern Task *D_006202CC;
/* code */
/* Registers the memory card slot selection task and sets up its work. */
void func_00544640(void)
{
    SlPortSelWork *work;

    D_006202CC = SYS_RgstTask(func_005446F0, sizeof(SlPortSelWork), 0xFF);
    work = (SlPortSelWork *)D_006202CC->state;
    work->cursor = D_006202D8;
    work->state = 0;
    work->result = 0;
    work->done = 0;
    work->slot = D_006202DC;
}
