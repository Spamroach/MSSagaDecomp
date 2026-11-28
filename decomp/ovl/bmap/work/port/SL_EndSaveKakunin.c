#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00632444;
/* code */
/* Unlinks the save confirmation's 2D primitives, deletes its task and restarts the play-time counter. */
void SL_EndSaveKakunin(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6BF);
        B3D_UnLink2DDrawPrim(i + 0x6C1);
        B3D_UnLink2DDrawPrim(i + 0x6C3);
    }
    B3D_UnLink2DDrawPrim(0x6C5);
    SYS_DelTask(D_00632444);
    D_00632444 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}
