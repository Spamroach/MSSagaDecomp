#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* DLL manager tick: unloads DLLs marked for release, then starts reads and links finished loads. */
void SYS_DLLMain(void)
{
    SysDllNode *node;
    SysDllNode *prev;
    SysDllNode *next;
    s32 handle;
    s32 err;
    u8 state;

    prev = NULL;
    node = D_003CAB60;
    while (node != NULL) {
        if (node->release == 1) {
            if (node->state == 1) {
                if (DISC_ReadEndChk(node->readId) == 1) {
                    handle = FIFO_GetHandle(DISC_GetFifoId(node->id));
                    FIFO_OpenMemory(handle);
                    FIFO_FreeMemory(handle);
                } else {
                    DISC_ReadCancel(node->readId);
                }
                if (node->resident == 0) {
                    func_00106860(node->buf);
                }
            } else if (node->state == 2) {
                snDllUnload(node->buf);
                if (node->resident == 0) {
                    func_00106860(node->buf);
                } else if (node->resident == 1) {
                    handle = FIFO_GetHandle(DISC_GetFifoId(node->id));
                    FIFO_UnLockMemory(handle);
                    FIFO_OpenMemory(handle);
                    FIFO_FreeMemory(handle);
                }
            }
            if (prev == NULL) {
                D_003CAB60 = node->next;
            } else {
                prev->next = node->next;
            }
            next = node->next;
            node->next = D_003CAB64;
            D_003CAB64 = node;
            node = next;
        } else {
            prev = node;
            node = node->next;
        }
    }

    for (node = D_003CAB60; node != NULL; node = node->next) {
        switch (node->state) {
        case 0:
            if (node->resident == 0) {
                if (node->buf == NULL) {
                    node->buf = func_001067C0(SYS_GetDLLFileSize(node->id));
                    if (node->buf == NULL) {
                        ((void (*)(const char *, s32, s32, s32, s32))PS2_SysError3)("SYS_DLLMAIN::DLL BUFFER MALLOC FAILED", node->id, 0, 0, 0);
                    }
                }
                node->readId = _DISC_RegistReadFile(node->id, 4, (u32)node->buf);
            } else if (node->resident == 1) {
                node->readId = _DISC_RegistReadFile(node->id, 4, 0xFFFFFFFF);
            }
            if (node->readId != -1) {
                state = 1;
                goto set_state;
            }
            break;
        case 1:
            if (DISC_ReadEndChk(node->readId) == 1) {
                if (node->resident == 1) {
                    FIFO_LockMemory(FIFO_GetHandle(DISC_GetFifoId(node->id)));
                }
                err = snDllLoaded(node->buf, 0);
                if (err != 0) {
                    ((void (*)(const char *, s32, s32, s32, s32))PS2_SysError3)("SNDLLLOADED ERROR", err, 0, 0, 0);
                }
                state = 2;
            set_state:
                node->state = state;
            }
            break;
        case 2:
            break;
        }
    }
}
