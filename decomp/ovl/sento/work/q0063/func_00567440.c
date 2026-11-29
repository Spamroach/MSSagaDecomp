#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfMsgAnim { s8 type; u8 unk1; s8 phase; u8 pad3; s32 unk4; MsfForm *form; MsfForm local; s16 unk1C; s16 unk1E; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurAnim { s32 unk0; s8 type; u8 unk5; s8 phase; u8 pad7; MsfColor color; s32 unkC; MsfPgcurObj *obj; MsfForm local; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgContext { s32 msg; s32 unk4; void *list[4]; s32 listCount; void *insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 *textTop; u8 *textPtr; s16 x; s16 y; s16 w; s16 h; u8 pad44[2]; s16 lines; f32 unk48; u8 pad4C[0x20]; f32 unk6C; f32 fadeIn; f32 fadeOut; u8 pad78[0xE]; s16 lineGap; s16 unk88; s16 unk8A; u8 pad8C[0xA]; u16 fontW; u16 fontH; u16 fontWAS; u8 pad9C[8]; u8 *unkA4; u8 padA8[4]; s16 unkAC; u8 padAE[0x5A]; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; s32 unk114; char colorTag[0x13]; u8 pad12B[0x38]; char colorTag2[0x10]; char colorTag3[0x11]; u32 attr; s16 unk188; s16 unk18A; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u16 regionFlag; u8 pad196[2]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; u8 pad1AC[0x1C]; u8 font; u8 pad1C9[3]; u8 spaceX; u8 spaceY; u8 tabSize; u8 pad1CF; u8 unk1D0; u8 pad1D1[0x37]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
extern void func_00567440(MsfMsgContext *ctx);
extern s32 func_005676A8(MsfMsgContext *ctx);
extern void func_005677D8(MsfMsgContext *ctx, s32 reset);
/* code */
/* Starts the text of a message window: finds it, resets the output state and aligns the window in its region. */
void func_00567440(MsfMsgContext *ctx)
{
    s16 size[2];
    s16 height;
    s16 x;
    s16 y;

    ctx->textTop = ctx->textPtr = (u8 *)func_005676A8(ctx);
    if (ctx->textTop == NULL) {
        ctx->flags &= 0x7FFFFFFF;
        ctx->unk18A = 3;
        ctx->unk188 = 0;
        return;
    }
    ctx->unkA4 = 0;
    ctx->unk108 = 0;
    ctx->unk110 = 0;
    ctx->unk10C = 0;
    ctx->unk112 = 0;
    func_005677D8(ctx, 1);
    ctx->flags |= 0x40000000;
    if (ctx->anim.type != -1 && (s32)ctx->attr >= 0 && MSM_AttrForm(ctx->anim.form, 1) != 0) {
        MSF_UpdateForm(ctx->anim.form, 0x10000000);
    }
    ctx->anim.phase = 0;
    ctx->pgcur.phase = 0;
    ctx->edcur.phase = 0;
    ctx->slcur.phase = 0;
    if (!(ctx->flags & 0x02000000) && ctx->regionFlag != 0) {
        size[0] = ctx->unk1A8 + ctx->w * 2;
        height = ctx->unk1AA + ctx->h * 2;
        size[1] = height;
        x = ctx->regionX;
        y = ctx->regionY;
        if (ctx->anim.type == -1 || (s32)ctx->attr < 0) {
            MSF_MsgGetSizeMax(ctx->msg, ctx->text, &size[0], &size[1]);
            size[0] += ctx->w * 2;
            size[1] += ctx->h * 2;
        }
        if (ctx->regionFlag & 0x4000) {
            x = x + ctx->regionW - size[0];
        } else if (ctx->regionFlag & 0x2000) {
            x += (ctx->regionW - size[0]) / 2;
        }
        if (ctx->regionFlag & 0x400) {
            y = y + ctx->regionH - size[1];
        } else if (ctx->regionFlag & 0x200) {
            y += (ctx->regionH - size[1]) / 2;
        }
        ctx->posX = x + ctx->w;
        ctx->posY = y + ctx->h;
        if (ctx->anim.type != -1) {
            ctx->anim.form->width = x;
            ctx->anim.form->height = y;
            MSF_UpdateForm(ctx->anim.form, 0x80000000);
        }
    }
}
