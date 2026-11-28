#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MemberListWork { u8 pad0[4]; u8 chara[11]; u8 noSelect[11]; u8 selFlag[11]; } MemberListWork;
extern Task *D_00598900;
extern s32 D_0065705C;
extern s32 D_00657060;
/* code */
/* Returns whether the member under the member list's cursor may be selected. */
s32 MemberList_IsSelect(void)
{
    return ((MemberListWork *)D_00598900->state)->noSelect[D_00657060 + D_0065705C] == 0;
}
