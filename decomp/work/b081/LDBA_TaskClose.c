#include "common.h"
#include "game_decls.h"
/* decls */
extern Task *D_0028606C;
/* code */
/* Deletes the battle animation loader task. */
s32 LDBA_TaskClose(void)
{
    SYS_DelTask(D_0028606C);
    D_0028606C = 0;
    return 1;
}
