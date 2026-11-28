#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Message animation callback of the edit cursor: pulses the alpha of its four vertex colours. */
s32 EVMF_MsgAnimCallBack_Edcur(s32 msg, s32 mode)
{
    MsfMsgContext *ctx;
    MsfPgcurAnim *pg;
    f32 amp;
    s32 alpha;
    s32 i;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    pg = &ctx->edcur;
    switch (mode) {
    case 0:
        pg->amp = 0x60;
        pg->speed = 0.13089967f;
        pg->frame = 0;
    case 1:
        amp = pg->amp;
        alpha = (s32)(amp - amp * cosf(pg->speed * pg->frame++)) + 0x3F;
        for (i = 0; i < 4; i++) {
            pg->obj->mesh->colors[i].a = alpha;
        }
        break;
    case 2:
        break;
    }
    return 1;
}
