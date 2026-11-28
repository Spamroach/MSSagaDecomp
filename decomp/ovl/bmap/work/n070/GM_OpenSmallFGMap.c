#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BigFGMapWork { u8 state; s8 isOtherMap; s8 unk2; u8 unk3; s32 texture; s32 unk8; } BigFGMapWork;
extern void func_00542C58(Task *task);
extern Task *D_00630F54;
extern s8 D_00630F64;
/* code */
/* Starts the task that shows the small field map window. */
void GM_OpenSmallFGMap(void)
{
    BigFGMapWork *work;

    D_00630F54 = SYS_RgstTask(func_00542C58, 0xC, 0xFF);
    work = (BigFGMapWork *)D_00630F54->state;
    work->state = 0;
    work->isOtherMap = D_00630F64;
    work->unk2 = 0;
}
