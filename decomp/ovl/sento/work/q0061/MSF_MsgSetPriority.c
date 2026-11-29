#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 alpha; s16 width; s16 height; } MsfForm;
typedef struct MsfMsgContext { s32 msg; s32 unk4; void *list[4]; s32 listCount; void *insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 pad34[8]; s16 x; s16 y; s16 w; s16 h; u8 pad44[2]; s16 lines; f32 unk48; u8 pad4C[0x20]; f32 unk6C; u8 pad70[0x16]; s16 lineGap; s16 unk88; s16 unk8A; u8 pad8C[0xA]; u16 fontW; u16 fontH; u16 fontWAS; u8 pad9C[8]; u8 *unkA4; u8 padA8[4]; s16 unkAC; u8 padAE[0x5A]; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; u8 pad114[4]; char colorTag[0x13]; u8 pad12B[0x38]; char colorTag2[0x10]; char colorTag3[0x11]; u32 attr; s16 unk188; s16 unk18A; u8 pad18C[0xC]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; u8 pad1AC[0x1C]; u8 font; u8 pad1C9[3]; u8 spaceX; u8 spaceY; u8 tabSize; u8 pad1CF; u16 unk1D0; u8 pad1D2[0xE]; MsfColor color; u8 pad1E4[0x24]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
/* code */
/* Sets the draw priority of a message window, puts its cursor forms just above the frame, and returns the previous priority. */
u16 MSF_MsgSetPriority(s32 msg, u16 priority)
{
    MsfMsgContext *ctx;
    u16 old;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    old = ctx->unk1D0;
    ctx->unk1D0 = priority;
    if (ctx->anim.type != -1) {
        ctx->anim.form->alpha = priority - 1;
        MSF_UpdateForm(ctx->anim.form, 0x08000000);
    }
    if (ctx->pgcur.obj->parts != 0) {
        ((MsfForm *)ctx->pgcur.obj)->alpha = ctx->anim.form->alpha + 1;
        MSF_UpdateForm((MsfForm *)ctx->pgcur.obj, 0x08000000);
    }
    if (ctx->edcur.obj->parts != 0) {
        ((MsfForm *)ctx->edcur.obj)->alpha = ctx->anim.form->alpha + 1;
        MSF_UpdateForm((MsfForm *)ctx->edcur.obj, 0x08000000);
    }
    if (ctx->slcur.obj->parts != 0) {
        ((MsfForm *)ctx->slcur.obj)->alpha = ctx->anim.form->alpha + 1;
        MSF_UpdateForm((MsfForm *)ctx->slcur.obj, 0x08000000);
    }
    return old;
}
