#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysThreadSlot { s32 interval; s32 countdown; s32 runCnt; s32 semaId; s32 threadId; s32 signaled; } SysThreadSlot;
extern SysThreadSlot D_00442C00[8];
extern s32 GetThreadId(void);
extern s32 DeleteSema(s32 sema_id);
extern void ExitDeleteThread(void);
/* code */
/* Frees the calling thread's slot and exits/deletes the thread. */
void SYS_ThreadExitDelete(void)
{
    s32 id;
    s32 i;

    id = GetThreadId();
    for (i = 0; i < 8; i++) {
        if (id == D_00442C00[i].threadId) {
            D_00442C00[i].threadId = -1;
            DeleteSema(D_00442C00[i].semaId);
        }
    }
    ExitDeleteThread();
}
