#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysThreadSlot { s32 interval; s32 countdown; s32 runCnt; s32 semaId; s32 threadId; s32 signaled; } SysThreadSlot;
extern SysThreadSlot D_00442C00[8];
typedef struct DiscSemaParam { s32 currentCount; s32 maxCount; s32 initCount; s32 numWaitThreads; u32 attr; u32 option; } DiscSemaParam;
extern s32 iReferSemaStatus(s32 sema_id, DiscSemaParam *status);
extern s32 iSignalSema(s32 sema_id);
/* code */
/* Interrupt handler: once every unthrottled (interval 0) thread is waiting, wakes them all. */
void func_0010FCC0(void)
{
    DiscSemaParam status;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_00442C00[i].threadId == -1 || D_00442C00[i].interval != 0) {
            continue;
        }
        iReferSemaStatus(D_00442C00[i].semaId, &status);
        if (status.numWaitThreads == 0) {
            break;
        }
    }
    if (i == 8) {
        for (i = 0; i < 8; i++) {
            if (D_00442C00[i].threadId != -1 && D_00442C00[i].interval == 0) {
                iSignalSema(D_00442C00[i].semaId);
            }
        }
    }
}
