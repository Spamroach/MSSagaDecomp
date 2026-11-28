#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysTask { struct SysTask *next; u8 *state; void (*func)(Task *task); u16 priority; u16 status; } SysTask;
typedef struct SysMemBlock { struct SysMemBlock *prev; struct SysMemBlock *next; void *owner; s32 size; } SysMemBlock;
extern SysMemBlock D_00438BE0;
/* code */
/* After compaction, points each owning task's state at its (possibly moved) work buffer. */
void func_0010F7B8(void)
{
    SysMemBlock *blk;

    for (blk = D_00438BE0.next; blk != &D_00438BE0 && blk->owner != 0; blk = blk->next) {
        ((SysTask *)blk->owner)->state = (u8 *)(blk + 1);
    }
}
