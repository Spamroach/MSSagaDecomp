#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern MsfMsgContext D_006573F0[2];
extern void func_00575980(Task *task);
/* code */
/* Starts the message system: registers its task and marks both message contexts free. */
void MSF_Init(void)
{
    MsfSystem *sys = (MsfSystem *)&D_0059ABC8;
    MsfMsgContext *ctx;
    s32 i;

    if (sys->task == NULL) {
        sys->task = SYS_RgstTask(func_00575980, 0, 1);
        ctx = sys->ctx = D_006573F0;
        sys->unk4 = 0;
        for (i = 0; i < 2; i++) {
            ctx->msg = -1;
            ctx++;
        }
    }
}
