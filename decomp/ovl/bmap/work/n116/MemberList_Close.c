#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00657050;
extern Task *D_00598900;
/* code */
/* Closes the member list: marks its window for closing and deletes the list task; -1 when it is not open. */
s32 MemberList_Close(void)
{
    if (D_00657050 != NULL && D_00598900 != NULL) {
        D_00657050->state[0] = 1;
        D_00657050 = NULL;
        SYS_DelTask(D_00598900);
        D_00598900 = NULL;
        return 0;
    }
    return -1;
}
