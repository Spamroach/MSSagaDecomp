#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvEffectReq { s16 unk0; s16 unk2; u32 unk4; s32 unk8; } CmmvEffectReq;
extern void func_00555790(Task *task);
/* code */
/* Starts the effect task for a request (if not already running) and hands it the request. */
void func_00555658(s16 *arg)
{
    CmmvEffectReq *req = (CmmvEffectReq *)arg;
    Task *task;

    req->unk8 = 0;
    if (D_00594DB4 == NULL) {
        task = SYS_RgstTask(func_00555790, 0x10, 0x64);
        memset(task->state, 0, 0x10);
        D_00594DB4 = task;
        *(CmmvEffectReq **)task->state = req;
    }
}
