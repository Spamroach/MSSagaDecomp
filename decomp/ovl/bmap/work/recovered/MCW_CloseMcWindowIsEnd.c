#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct McCheckWork { s32 state; s32 nextState; s32 isEnd; s32 unkC; s32 message; } McCheckWork;
extern Task *D_00633180;
/* code */
s32 MCW_CloseMcWindowIsEnd(void)
{
    McCheckWork *work = (McCheckWork *)D_00633180->state;

    if ((*(s32 *)work) == 3) {
        SYS_DelTask(D_00633180);
        D_00633180 = NULL;
        return 1;
    }
    return 0;
}
