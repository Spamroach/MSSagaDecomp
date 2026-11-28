#include "common.h"
#include "game_decls.h"
/* decls */
extern volatile s32 D_00442CC8;
extern volatile s32 D_00442CD0;
extern void MOVIE_VSyncWait(void);
/* code */
/* Waits one vsync, then enough more vsyncs to reach the requested frame count. */
void func_0010FE60(void)
{
    s32 i;

    MOVIE_VSyncWait();
    for (i = 0; i < D_00442CC8 - D_00442CD0; i++) {
        MOVIE_VSyncWait();
    }
    D_00442CD0 = 0;
}
