#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BigFGMapWork { u8 state; s8 isOtherMap; s8 unk2; u8 unk3; s32 texture; s32 unk8; } BigFGMapWork;
extern void func_00542330(Task *task);
extern Task *D_00630F50;
extern s8 D_00630F64;
/* code */
/* Starts the task that shows the big field map window. */
void GM_OpenBigFGMap(void)
{
    BigFGMapWork *work;

    D_00630F50 = SYS_RgstTask(func_00542330, 0xC, 0xFF);
    work = (BigFGMapWork *)D_00630F50->state;
    work->isOtherMap = D_00630F64;
    work->state = 0;
    work->unk2 = 0;
    work->unk3 = 0;
}
