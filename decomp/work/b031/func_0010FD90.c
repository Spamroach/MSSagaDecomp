#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysThreadSlot { s32 interval; s32 countdown; s32 runCnt; s32 semaId; s32 threadId; s32 signaled; } SysThreadSlot;
extern SysThreadSlot D_00442C00[8];
typedef struct DiscSemaParam { s32 currentCount; s32 maxCount; s32 initCount; s32 numWaitThreads; u32 attr; u32 option; } DiscSemaParam;
extern s32 iReferSemaStatus(s32 sema_id, DiscSemaParam *status);
extern s32 iSignalSema(s32 sema_id);
/* code */
/* Interrupt handler: counts down each interval thread and wakes it when its interval elapses. */
void func_0010FD90(void)
{
    DiscSemaParam status;
    SysThreadSlot *slot;
    s32 i;

    for (i = 0; i < 8; i++) {
        slot = &D_00442C00[i];
        if (slot->threadId != -1 && slot->interval != 0) {
            if (slot->countdown > 0) {
                slot->countdown--;
            }
            if (slot->countdown == 0) {
                slot->countdown = slot->interval;
                slot->runCnt++;
                iReferSemaStatus(slot->semaId, &status);
                if (slot->signaled == 0 || status.numWaitThreads != 0) {
                    slot->signaled = 1;
                    iSignalSema(slot->semaId);
                }
            }
        }
    }
}
