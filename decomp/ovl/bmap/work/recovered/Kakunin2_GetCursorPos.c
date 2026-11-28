#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_005984B0;
/* code */
s32 Kakunin2_GetCursorPos(void)
{
    if (D_005984B0 != NULL) {
        return ((s32 *)D_005984B0->state)[2];
    }
    return -1;
}
