#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Registers DLLs for loading; one already marked for release is kept and moved to the end of the list. */
void SYS_RgstDLL(s32 *ids, s32 count, u8 resident)
{
    SysDllNode *node;
    SysDllNode *found;
    SysDllNode *foundPrev;
    SysDllNode *last;
    s32 i;

    for (i = 0; i < count; i++) {
        found = NULL;
        last = NULL;
        for (node = D_003CAB60; node != NULL; node = last->next) {
            if (node->id == ids[i]) {
                if (node->release == 1) {
                    foundPrev = last;
                    node->release = 0;
                    found = node;
                } else {
                    ((void (*)(const char *, s32, s32, s32, s32))PS2_SysError3)("SYS_RGSTDLL::DLL NIJU TOROKU ERROR", node->id, 0, 0, 0);
                }
            }
            last = node;
        }
        if (found == NULL) {
            if (D_003CAB64 == NULL) {
                ((void (*)(const char *, s32, s32, s32, s32))PS2_SysError3)("SYS_RGSTDLL::DLL TOROKU OVER ERROR", ids[i], 0, 0, 0);
            }
            node = D_003CAB64;
            D_003CAB64 = node->next;
            node->state = 0;
            node->release = 0;
            node->id = ids[i];
            node->resident = resident;
            node->buf = NULL;
            if (D_003CAB60 != NULL) {
                last->next = node;
            } else {
                D_003CAB60 = node;
            }
            node->next = NULL;
        } else {
            if (found->next != NULL) {
                if (found == D_003CAB60) {
                    D_003CAB60 = found->next;
                } else {
                    foundPrev->next = found->next;
                }
                last->next = found;
                found->next = NULL;
            }
        }
    }
}
