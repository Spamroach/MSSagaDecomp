#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_0064FAD0;
extern s32 D_0064FAD8;
/* code */
/* Returns the index of the selected colour (cursor row + scroll position). */
s32 ColorList_GetCursorPos(void)
{
    return D_0064FAD0 + D_0064FAD8;
}
