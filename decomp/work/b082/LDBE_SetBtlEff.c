#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdbLoadWork { u8 step; u8 request; s8 readId; } LdbLoadWork;
extern Task *D_00286074;
/* code */
/* Requests a battle-effect load (mode) if idle, else updates the pending mode. */
s32 LDBE_SetBtlEff(u8 mode)
{
    LdbLoadWork *work = (LdbLoadWork *)D_00286074->state;

    if (work->step == 0) {
        work->request = mode;
        work->step = 1;
    } else if (work->request != mode) {
        work->request = mode;
    }
    return 1;
}
