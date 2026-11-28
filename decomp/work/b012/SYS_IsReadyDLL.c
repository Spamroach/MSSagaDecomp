#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Returns 1 when every listed DLL is loaded and linked, 0 while one is still loading. */
s32 SYS_IsReadyDLL(s32 *ids, s32 count)
{
    SysDllNode *node;
    s32 i;

    for (i = 0; i < count; i++) {
        for (node = D_003CAB60; node != NULL; node = node->next) {
            if (node->id == ids[i]) {
                if (node->state != 2) {
                    return 0;
                }
                break;
            }
        }
        if (node == NULL) {
            ((void (*)(const char *, s32, s32, s32, s32))PS2_SysError3)("SYS_ISREADYDLL::DLL MITOROKU ERROR", ids[i], 0, 0, 0);
        }
    }
    return 1;
}
