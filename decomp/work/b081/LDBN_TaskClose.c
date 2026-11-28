#include "common.h"
#include "game_decls.h"
/* decls */
extern Task *D_00286068;
/* code */
/* Deletes the bone model loader task. */
s32 LDBN_TaskClose(void)
{
    SYS_DelTask(D_00286068);
    return 1;
}
