#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0059AD74;
/* code */
s32 PartsList_SetBright(s32 brightness)
{
    if (D_0059AD74 != NULL) {
        ((u8 *)D_0059AD74->state)[1] = brightness;
        return 0;
    }
    return -1;
}
