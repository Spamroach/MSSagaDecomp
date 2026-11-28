#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct McCheckWork { s32 state; s32 nextState; s32 isEnd; s32 unkC; s32 message; } McCheckWork;
extern Task *D_00632450;
/* code */
s32 func_0054A2C0(void)
{
    McCheckWork *work = (McCheckWork *)D_00632450->state;

    if ((*(s32 *)work) == 4) {
        SYS_DelTask(D_00632450);
        D_00632450 = NULL;
        return 1;
    }
    return 0;
}
