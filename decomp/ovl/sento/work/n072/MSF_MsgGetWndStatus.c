#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfColor { u8 r; u8 g; u8 b; u8 a; } MsfColor;
typedef struct MsfFormPart { u8 pad0[0x15]; u8 alpha; u8 pad16[6]; } MsfFormPart;
typedef struct MsfSprite { u8 pad0[0xC]; u8 unkC; u8 padD; u8 unkE; } MsfSprite;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; u8 pad14[0x18]; MsfColor *colors; u8 pad30[4]; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 padA; s16 width; s16 height; } MsfForm;
typedef struct MsfMsgAnim { s8 state; s8 unk1; u8 pad2[2]; void *callback; MsfForm *form; MsfForm local; u8 pad1C[4]; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurMesh { u8 pad0[0x60]; MsfColor *colors; } MsfPgcurMesh;
typedef struct MsfPgcurObj { u8 pad0[4]; MsfPgcurMesh *mesh; } MsfPgcurObj;
typedef struct MsfPgcurAnim { u8 pad0[0x10]; MsfPgcurObj *obj; u8 pad14[0x10]; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgContext { s32 msg; u8 pad4[0x28]; u32 flags; s32 text; u8 pad34[0x150]; s32 unk184; s16 status; s16 busy; u8 pad18C[0x18]; s16 posX; s16 posY; u8 pad1A8[0x28]; u8 unk1D0; u8 pad1D1[0x37]; MsfMsgAnim anim; MsfPgcurAnim pgcur; u8 pad258[0x10]; MsfForm *edcurForm; u8 pad26C[0x28]; MsfForm *unk294Form; u8 pad298[0x18]; } MsfMsgContext;
extern MsfMsgContext *D_0059E098;
extern s32 MSM_AttrForm(MsfForm *form, s32 attr);
extern void MSF_UpdateForm(MsfForm *form, u32 flags);
extern MsfMsgContext *MSF_MsgGetContext(s32 msg);
extern s32 MSF_MsgOff(s32 msg);
/* code */
/* Returns 1 when the message window is idle (its animation finished or not running). */
s32 MSF_MsgGetWndStatus(s32 msg)
{
    MsfMsgContext *ctx;
    MsfMsgAnim *wnd;

    /* the original reads the window before the context is fetched (uses a stale register) */
    wnd = &ctx->anim;
    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    if (wnd->state != -1 && ctx->unk184 >= 0 && wnd->unk1 == 0 && (ctx->flags & 0x2000000)) {
        return 0;
    }
    if (wnd->callback != 0 && (ctx->flags & 0x2000000)) {
        return 0;
    }
    return 1;
}
