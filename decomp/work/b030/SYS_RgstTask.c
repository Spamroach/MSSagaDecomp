#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysTask { struct SysTask *next; u8 *state; void (*func)(Task *task); u16 priority; u16 status; } SysTask;
extern SysTask *D_00438BF0;
extern SysTask *D_00438BF4;
extern s32 D_00438BF8;
extern void PS2_SysError2(const char *fmt, ...);
extern u8 *func_0010F580(SysTask *owner, s32 size);
/* code */
/* Takes a free task slot, gives it a work buffer of `size` bytes and links it into the run list
 * sorted by priority (higher first). */
Task *SYS_RgstTask(void (*func)(Task *task), s32 size, s32 priority)
{
    SysTask *task;
    SysTask *cur;
    SysTask *prev;
    s32 linked;
    u16 prio = priority;

    if (D_00438BF4 == 0) {
        PS2_SysError2("SYS_RGSTTASK::TASK RGST OVER");
    }
    task = D_00438BF4;
    D_00438BF4 = task->next;
    task->state = func_0010F580(task, size);
    if (task->state == 0) {
        ((void (*)(const char *, s32, s32, s32, s32))PS2_SysError3)("SYS_RGSTTASK::TASK BUFFER OVER", size, 0, 0, 0);
    }
    task->priority = prio;
    task->func = func;
    task->status = 2;
    if (D_00438BF0 == 0) {
        D_00438BF0 = task;
        task->next = 0;
    } else {
        linked = 0;
        prev = 0;
        for (cur = D_00438BF0; cur != 0; prev = cur, cur = cur->next) {
            if (task->priority >= cur->priority) {
                task->next = cur;
                if (prev == 0) {
                    D_00438BF0 = task;
                } else {
                    prev->next = task;
                }
                linked = 1;
                break;
            }
        }
        if (!linked) {
            task->next = prev->next;
            prev->next = task;
        }
    }
    D_00438BF8 = 1;
    return (Task *)task;
}
