#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00632454;
typedef struct SlFadeWork { s32 mode; s32 alpha; s32 done; } SlFadeWork;
/* code */
/* If the fade has finished, removes the fade panel and its task and returns 1; otherwise returns 0. */
s32 func_00548D18(void)
{
    if (((SlFadeWork *)D_00632454->state)->done != 1) {
        return 0;
    }
    B3D_UnLink2DDrawPrim(0x71C);
    SYS_DelTask(D_00632454);
    D_00632454 = NULL;
    return 1;
}
