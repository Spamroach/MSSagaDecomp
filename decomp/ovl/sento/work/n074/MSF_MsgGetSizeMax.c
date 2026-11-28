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
typedef struct MsfMsgContext { s32 msg; s32 camera; u8 pad8[0x24]; u32 flags; s32 text; u8 pad34[0x3C]; f32 fadeIn; f32 fadeOut; u8 pad78[4]; s16 autoTrigger[2][2]; u8 pad84[2]; s16 lineGap; u8 pad88[0x10]; u16 lineHeight; u8 pad9A[0xEA]; s32 unk184; s16 status; s16 busy; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u8 pad194[0x10]; s16 posX; s16 posY; u8 pad1A8[0x28]; u8 unk1D0; u8 pad1D1[3]; u16 unk1D4; u8 pad1D6[0xE]; s32 trigger[9]; MsfMsgAnim anim; MsfPgcurAnim pgcur; u8 pad258[0x10]; MsfForm *edcurForm; u8 pad26C[0x28]; MsfForm *unk294Form; u8 pad298[0x18]; } MsfMsgContext;
extern MsfMsgContext *MSF_MsgGetContext(s32 msg);
extern s32 D_005ECB30;
extern s32 func_005676A8(MsfMsgContext *ctx);
extern s32 func_00569090(MsfMsgContext *ctx, s32 text, s32 count, s32 *lines, s32 *font, s32 *width, s32 *end);
extern s32 MSF_MsgGetSizeMax(s32 msg, s32 unused, s16 *width, s16 *height);
/* code */
/* Measures the full text of message window `msg`: total width and height in pixels. */
s32 MSF_MsgGetSizeMax(s32 msg, s32 unused, s16 *width, s16 *height)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);
    s32 text;
    s32 lines;
    s32 lineWidth;
    s32 height0;

    if (ctx == 0) {
        return 0;
    }
    text = func_005676A8(ctx);
    if (text == 0) {
        return 0;
    }
    *width = lineWidth + func_00569090(ctx, text, 0xFF, &lines, &D_005ECB30, &lineWidth, 0);
    height0 = lines * ctx->lineHeight;
    *height = height0;
    *height = (lines - 1) * ctx->lineGap + height0;
    return 1;
}
