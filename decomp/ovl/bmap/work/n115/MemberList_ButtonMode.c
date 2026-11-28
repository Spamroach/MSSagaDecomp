#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00657070;
/* code */
/* Sets the member list's button mode. */
s32 MemberList_ButtonMode(s32 mode)
{
    D_00657070 = mode;
    return 0;
}
