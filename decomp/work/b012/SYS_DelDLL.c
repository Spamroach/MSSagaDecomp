#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Marks registered DLLs for release; SYS_DLLMain unloads them later. */
void SYS_DelDLL(s32 *ids, s32 count)
{
    SysDllNode *node;
    s32 i;

    for (i = 0; i < count; i++) {
        for (node = D_003CAB60; node != NULL; node = node->next) {
            if (node->id == ids[i]) {
                if (node->release == 0) {
                    node->release = 1;
                } else {
                    ((void (*)(const char *, s32, s32, s32, s32))PS2_SysError3)("SYS_DELDLL::DLL NIJU TOROKU ERROR", node->id, 0, 0, 0);
                }
                break;
            }
        }
        if (node == NULL) {
            ((void (*)(const char *, s32, s32, s32, s32))PS2_SysError3)("SYS_DELDLL::DLL MITOROKU ERROR", ids[i], 0, 0, 0);
        }
    }
}
