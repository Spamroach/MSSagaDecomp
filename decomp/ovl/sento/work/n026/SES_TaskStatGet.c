#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005950B4;
typedef struct SesMainWork { u8 unk0; u8 unk1; u8 step; u8 unk3; u8 unk4; } SesMainWork;
/* code */
/* Reports the state of the battle-scene main task: 0 idle, 1 running, 2 finishing, 3 done. */
s32 SES_TaskStatGet(void)
{
    SesMainWork *work = (SesMainWork *)D_005950B4->state;

    if (work->step == 0) {
        return 0;
    }
    if (work->step == 1) {
        return 1;
    }
    if (work->unk3 == 1) {
        return 3;
    }
    return 2;
}
