#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct EdefEndWork { s16 step; s16 timer; } EdefEndWork;
/* code */
/* End effect step 1: ends the effect. */
s32 func_00104CC0(EdefEndWork *work)
{
    if (work->timer == 0) {
        func_00104CF0(0);
    }
    return 1;
}
