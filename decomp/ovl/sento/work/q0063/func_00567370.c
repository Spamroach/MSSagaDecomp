#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00567440(MsfMsgContext *ctx);
extern s32 func_005678A0(MsfMsgContext *ctx);
extern void func_00567980(MsfMsgContext *ctx);
extern void func_0056A5A0(MsfMsgContext *ctx);
extern void func_00569848(MsfMsgContext *ctx);
/* code */
/* Message system task: starts pending texts and runs the window animation and text output of each window. */
void func_00567370(Task *task)
{
    MsfMsgContext *ctx = D_0059E098.ctx;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (ctx->msg >= 0) {
            if (ctx->flags & 0x80000000) {
                ctx->flags &= 0x7FFFFFFF;
                func_00567440(ctx);
            }
            if ((ctx->flags & 0x40000000) && func_005678A0(ctx) == 1) {
                func_00567980(ctx);
                func_0056A5A0(ctx);
                func_00569848(ctx);
            }
            ctx->unk114 = 0;
        }
        ctx++;
    }
}
