#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00657050;
/* code */
/* Shows or hides the member list window. */
s32 MemberList_Disp(u8 disp)
{
    D_00657050->state[3] = disp;
    return 0;
}
