#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void FMAP_TaskStatusChk(void);
/* code */
/* Removes the fade task and its resources. */
void FMAP_TaskSleep(void)
{
    FMAP_TaskStatusChk();
}
