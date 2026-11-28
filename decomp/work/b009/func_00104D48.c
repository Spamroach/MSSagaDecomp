#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct EdefEndWork { s16 step; s16 timer; } EdefEndWork;
/* code */
/* End effect step 2: waits for the fade-out to finish, then moves to step 1. */
s32 func_00104D48(EdefEndWork *work)
{
    if (work->timer == 0) {
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        work->timer = 0;
        work->step = 1;
        return 0;
    }
    return 1;
}
