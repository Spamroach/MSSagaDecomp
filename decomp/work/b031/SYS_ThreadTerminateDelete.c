#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysThreadSlot { s32 interval; s32 countdown; s32 runCnt; s32 semaId; s32 threadId; s32 signaled; } SysThreadSlot;
extern SysThreadSlot D_00442C00[8];
extern s32 DeleteSema(s32 sema_id);
extern s32 TerminateThread(s32 thread_id);
extern s32 DeleteThread(s32 thread_id);
/* code */
/* Frees the slot of the given thread and terminates/deletes it. */
void SYS_ThreadTerminateDelete(s32 threadId)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (threadId == D_00442C00[i].threadId) {
            D_00442C00[i].threadId = -1;
            DeleteSema(D_00442C00[i].semaId);
            TerminateThread(threadId);
            DeleteThread(threadId);
        }
    }
}
