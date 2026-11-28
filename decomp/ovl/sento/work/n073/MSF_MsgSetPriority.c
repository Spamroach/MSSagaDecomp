#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfColor { u8 r; u8 g; u8 b; u8 a; } MsfColor;
typedef struct MsfUV { s32 u; s32 v; s32 w; s32 h; } MsfUV;
typedef struct MsfPartTex { s32 texture; void *image; MsfUV uv; } MsfPartTex;
typedef struct MsfFormPart { s32 type; MsfPartTex *tex; s16 x; s16 y; u8 alphaAdd; u8 padD; s16 w; s16 h; MsfColor color; u8 pad16[2]; u32 attr; } MsfFormPart;
typedef struct MsfSprite { u8 pad0[8]; u16 unk8; s16 id; u8 unkC; u8 padD; u8 unkE; u8 padF[0x49]; u16 u[4]; u16 v[4]; f32 x[4]; f32 y[4]; u8 pad88[0x10]; s16 texture; } MsfSprite;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; f32 originX; f32 originY; MsfUV uv; MsfColor *colors; u32 attr; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 alpha; s16 width; s16 height; } MsfForm;
typedef struct MsfMsgAnim { s8 state; s8 unk1; u8 pad2[2]; void *callback; MsfForm *form; MsfForm local; u8 pad1C[4]; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurMesh { u8 pad0[0x60]; MsfColor *colors; } MsfPgcurMesh;
typedef struct MsfPgcurObj { u8 pad0[4]; MsfPgcurMesh *mesh; } MsfPgcurObj;
typedef struct MsfPgcurAnim { u8 pad0[0x10]; MsfPgcurObj *obj; u8 pad14[0x10]; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgContext { s32 msg; s32 camera; u8 pad8[0x24]; u32 flags; s32 text; u8 pad34[8]; s16 baseX; s16 baseY; s16 offsetX; s16 offsetY; u8 pad44[2]; s16 unk46; u8 pad48[4]; f32 speed; u8 pad50[0x1C]; f32 curSpeed; u8 pad70[0x3C]; s16 unkAC; u8 padAE[0x6E]; char spkTag[8]; u8 pad124[0x60]; s32 unk184; s16 status; s16 busy; u8 pad18C[0x18]; s16 posX; s16 posY; u8 pad1A8[0x24]; s8 spaceX; s8 spaceY; u8 pad1CE[2]; u16 unk1D0; u8 pad1D2[0xE]; MsfColor color; u8 pad1E4[0x24]; MsfMsgAnim anim; MsfPgcurAnim pgcur; u8 pad258[0x10]; MsfForm *edcurForm; u8 pad26C[0x28]; MsfForm *unk294Form; u8 pad298[0x18]; } MsfMsgContext;
extern s32 MSF_UpdateForm(MsfForm *form, u32 flags);
extern MsfMsgContext *MSF_MsgGetContext(s32 msg);
/* code */
/* Sets the draw priority of a message window, puts its other forms just above the frame, and returns the previous priority. */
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
    if (ctx->anim.state != -1) {
        ctx->anim.form->alpha = priority - 1;
        MSF_UpdateForm(ctx->anim.form, 0x08000000);
    }
    if (((MsfForm *)ctx->pgcur.obj)->parts != 0) {
        ((MsfForm *)ctx->pgcur.obj)->alpha = ctx->anim.form->alpha + 1;
        MSF_UpdateForm((MsfForm *)ctx->pgcur.obj, 0x08000000);
    }
    if (ctx->edcurForm->parts != 0) {
        ctx->edcurForm->alpha = ctx->anim.form->alpha + 1;
        MSF_UpdateForm(ctx->edcurForm, 0x08000000);
    }
    if (ctx->unk294Form->parts != 0) {
        ctx->unk294Form->alpha = ctx->anim.form->alpha + 1;
        MSF_UpdateForm(ctx->unk294Form, 0x08000000);
    }
    return old;
}
