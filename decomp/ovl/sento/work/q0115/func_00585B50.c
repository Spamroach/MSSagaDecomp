#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Unlinks all status window primitives and forgets the window task. */
void func_00585B50(void)
{
    s32 primId;

    for (primId = 0x3FB; primId < 0x40D; primId++) {
        B3D_UnLink2DDrawPrim(primId);
    }
    sntstw_pTask = NULL;
}
