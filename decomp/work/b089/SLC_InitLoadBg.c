#include "common.h"
#include "game_decls.h"
/* decls */
extern Task *D_004EFB10;
extern s32 D_004EFB14;
extern s16 D_004EFB18;
extern s16 D_004EFB1A;
extern s8 D_004EFB1C;
/* code */
/* Resets the background loader state (no task, nothing loaded, no background selected). */
void SLC_InitLoadBg(void)
{
    D_004EFB10 = 0;
    D_004EFB14 = 0;
    D_004EFB18 = -1;
    D_004EFB1A = -1;
    D_004EFB1C = 0;
}
