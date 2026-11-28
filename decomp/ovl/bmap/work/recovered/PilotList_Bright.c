#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0059AD98;
/* code */
s32 PilotList_Bright(s32 brightness)
{
    if (D_0059AD98 != NULL) {
        ((u8 *)D_0059AD98->state)[1] = brightness;
        return 0;
    }
    return -1;
}
