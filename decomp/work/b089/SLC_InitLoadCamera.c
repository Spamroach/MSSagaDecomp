#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 D_004EFB20;
extern s32 D_004EFB24;
extern s32 D_004EFB28;
extern s32 D_004EFB2C;
extern s32 D_004EFB30;
/* code */
/* Resets the camera data loader state. */
void SLC_InitLoadCamera(void)
{
    D_004EFB20 = 0;
    D_004EFB24 = -1;
    D_004EFB2C = -1;
    D_004EFB30 = 0;
    D_004EFB28 = 0;
}
