#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 MSF_MsgDestroy(s32 id);
/* code */
/* Shuts the message system down: destroys both messages and removes its task. */
void MSF_Exit(void)
{
    s32 i;

    if (((MsfSystem *)&D_0059ABC8)->task != NULL) {
        for (i = 0; i < 2; i++) {
            MSF_MsgDestroy(i);
        }
        SYS_DelTask(((MsfSystem *)&D_0059ABC8)->task);
        ((MsfSystem *)&D_0059ABC8)->task = NULL;
    }
}
