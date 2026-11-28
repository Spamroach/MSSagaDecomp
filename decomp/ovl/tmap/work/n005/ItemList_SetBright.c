#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_00591C34;
extern Task *D_00591C38;
extern Task *D_00591C3C;
extern Task *D_00591C40;
/* code */
/* Sets the brightness of the item list's four window tasks. */
s32 ItemList_SetBright(s32 bright)
{
    u32 i;
    Task *windows[4] = { D_00591C34, D_00591C38, D_00591C3C, D_00591C40 };

    for (i = 0; i < 4; i++) {
        if (windows[i] != NULL) {
            windows[i]->state[1] = bright;
        }
    }
    return 0;
}
