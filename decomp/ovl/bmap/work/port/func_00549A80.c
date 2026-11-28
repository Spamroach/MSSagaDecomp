#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0063244C;
extern s32 D_0063245C;
extern void func_00549B30(Task *task);
typedef struct SlPortSelWork { s32 state; s32 result; s32 cursor; s32 slot; s32 done; u8 pad14[0x14C]; } SlPortSelWork;
extern s32 D_00632458;
/* code */
/* Registers the memory card slot selection task and sets up its work. */
void func_00549A80(void)
{
    SlPortSelWork *work;

    D_0063244C = SYS_RgstTask(func_00549B30, sizeof(SlPortSelWork), 0xFF);
    work = (SlPortSelWork *)D_0063244C->state;
    work->cursor = D_00632458;
    work->state = 0;
    work->result = 0;
    work->done = 0;
    work->slot = D_0063245C;
}
