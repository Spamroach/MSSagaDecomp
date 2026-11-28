#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct EdefEndWork { s16 step; s16 timer; } EdefEndWork;
extern s32 D_002858A0;
extern void func_00104B90(void);
extern s32 SWEF_FadeOut(s16 speed, u16 frames, s32 color);
/* code */
/* End effect step 0: creates the fade camera, starts a fade-out and moves to step 2. */
s32 func_00104C60(EdefEndWork *work)
{
    if (work->timer == 0) {
        D_002858A0 = 0x17;
        func_00104B90();
        SWEF_FadeOut(6, 1, 0);
        work->timer = 0;
        work->step = 2;
    }
    return 1;
}
