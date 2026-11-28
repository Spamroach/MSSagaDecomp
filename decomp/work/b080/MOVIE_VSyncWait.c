#include "common.h"
#include "game_decls.h"
/* decls */
extern void mwPlySwitchToIdle(void);
/* code */
/* Lets the Sofdec player run its idle processing for this vsync. */
void MOVIE_VSyncWait(void)
{
    mwPlySwitchToIdle();
}
