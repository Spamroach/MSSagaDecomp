#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MemberListWork { u8 pad0[4]; u8 chara[11]; u8 noSelect[11]; u8 selFlag[11]; } MemberListWork;
extern Task *D_00598900;
extern s32 D_0065705C;
extern s32 D_00657060;
/* code */
/* Returns the character number under the member list's cursor. */
s32 MemberList_GetCharaNo(void)
{
    return ((MemberListWork *)D_00598900->state)->chara[D_00657060 + D_0065705C];
}
