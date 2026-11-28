#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00594CFC;
/* code */
void SMENU_LoadReset(void)
{
    if (D_00594CFC != NULL) {
        s32 *state = (s32 *)D_00594CFC->state;
        if (state[2] != -1) {
            DISC_ReadCancel(state[2]);
            state[2] = -1;
        }
        SYS_DelTask(D_00594CFC);
        D_00594CFC = NULL;
    }
}
