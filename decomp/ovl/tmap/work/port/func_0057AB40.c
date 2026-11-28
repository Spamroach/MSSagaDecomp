#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_006539D8;
extern Task *D_006539CC;
extern void func_0057ABF0(Task *task);
extern s32 D_006539DC;
typedef struct SlPortSelWork { s32 state; s32 result; s32 cursor; s32 slot; s32 done; u8 pad14[0x14C]; } SlPortSelWork;
/* code */
/* Registers the memory card slot selection task and sets up its work. */
void func_0057AB40(void)
{
    SlPortSelWork *work;

    D_006539CC = SYS_RgstTask(func_0057ABF0, sizeof(SlPortSelWork), 0xFF);
    work = (SlPortSelWork *)D_006539CC->state;
    work->cursor = D_006539D8;
    work->state = 0;
    work->result = 0;
    work->done = 0;
    work->slot = D_006539DC;
}
