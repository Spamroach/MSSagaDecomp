#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfColor { u8 r; u8 g; u8 b; u8 a; } MsfColor;
typedef struct MsfFormPart { u8 pad0[0x15]; u8 alpha; u8 pad16[6]; } MsfFormPart;
typedef struct MsfSprite { u8 pad0[0xC]; u8 unkC; u8 padD; u8 unkE; } MsfSprite;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; u8 pad14[0x18]; MsfColor *colors; u8 pad30[4]; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 padA; s16 width; s16 height; } MsfForm;
typedef struct MsfMsgAnim { u8 pad0[8]; MsfForm *form; MsfForm local; u8 pad1C[4]; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurMesh { u8 pad0[0x60]; MsfColor *colors; } MsfPgcurMesh;
typedef struct MsfPgcurObj { u8 pad0[4]; MsfPgcurMesh *mesh; } MsfPgcurObj;
typedef struct MsfPgcurAnim { u8 pad0[0x10]; MsfPgcurObj *obj; u8 pad14[0x10]; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgContext { s32 msg; u8 pad4[0x28]; u32 flags; s32 text; u8 pad34[0x170]; s16 posX; s16 posY; u8 pad1A8[0x28]; u8 unk1D0; u8 pad1D1[0x37]; MsfMsgAnim anim; MsfPgcurAnim pgcur; u8 pad258[0x58]; } MsfMsgContext;
extern MsfMsgContext *MSF_MsgGetContext(s32 msg);
/* code */
/* Message animation callback of the page cursor: makes its four vertices pulse in alpha with a cosine. */
s32 EVMF_MsgAnimCallBack_Pgcur(s32 msg, s32 mode)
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
    pg = &ctx->pgcur;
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
