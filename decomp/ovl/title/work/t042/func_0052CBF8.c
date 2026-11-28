#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct TitleFadePrimWork { s32 state; s32 alpha; s32 done; } TitleFadePrimWork;
extern Task *D_00545EB4;
/* code */
/* Returns 1 and removes the fade prim and its task once the fade has finished. */
s32 func_0052CBF8(void)
{
    if (((TitleFadePrimWork *)D_00545EB4->state)->done == 1) {
        B3D_UnLink2DDrawPrim(0x5F3);
        SYS_DelTask(D_00545EB4);
        D_00545EB4 = NULL;
        return 1;
    }
    return 0;
}
