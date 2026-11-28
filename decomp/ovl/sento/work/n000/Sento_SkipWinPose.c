#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s8 winPoseFlag;
/* code */
/* Requests that the victory pose be skipped. */
void Sento_SkipWinPose(void)
{
    winPoseFlag |= 2;
}
