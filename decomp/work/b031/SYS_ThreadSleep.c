#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysThreadSlot { s32 interval; s32 countdown; s32 runCnt; s32 semaId; s32 threadId; s32 signaled; } SysThreadSlot;
extern SysThreadSlot D_00442C00[8];
extern s32 GetThreadId(void);
extern s32 WaitSema(s32 sema_id);
/* code */
/* Blocks the calling thread on its slot's semaphore. */
void SYS_ThreadSleep(void)
{
    s32 id;
    s32 i;

    id = GetThreadId();
    for (i = 0; i < 8; i++) {
        if (id == D_00442C00[i].threadId) {
            WaitSema(D_00442C00[i].semaId);
        }
    }
}
