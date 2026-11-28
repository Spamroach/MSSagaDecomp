#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 B3D_UnLink2DDrawPrim(s32 id);
/* code */
/* Unlinks a colored window primitive; returns true when it was removed. */
s32 SWEF_RemoveColWnd(s32 id)
{
    return B3D_UnLink2DDrawPrim(id) == 1;
}
