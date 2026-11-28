#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfColor { u8 r; u8 g; u8 b; u8 a; } MsfColor;
typedef struct MsfFormPart { u8 pad0[0x15]; u8 alpha; u8 pad16[6]; } MsfFormPart;
typedef struct MsfSprite { u8 pad0[0xC]; u8 unkC; u8 padD; u8 unkE; } MsfSprite;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; u8 pad14[0x18]; MsfColor *colors; u8 pad30[4]; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 padA; s16 width; s16 height; } MsfForm;
typedef struct MsfMsgAnim { s8 state; s8 unk1; s8 phase; u8 pad3; s32 (*callback)(s32 msg, s32 phase, s32 result); MsfForm *form; MsfForm local; u8 pad1C[4]; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurMesh { u8 pad0[0x60]; MsfColor *colors; } MsfPgcurMesh;
typedef struct MsfPgcurObj { u8 pad0[4]; MsfPgcurMesh *mesh; } MsfPgcurObj;
typedef struct MsfPgcurAnim { u8 pad0[6]; s8 phase; u8 pad7[9]; MsfPgcurObj *obj; u8 pad14[0x10]; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgTable { u32 magic; u16 count; u16 width; u8 data[4]; } MsfMsgTable;
typedef s32 (*MsfInsertCallBack)(s32 msg, s32 text, u16 code, s32 index, char **str);
typedef struct MsfMsgContext { s32 msg; s32 camera; MsfMsgTable *tables[4]; s32 tableCount; MsfInsertCallBack insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 *textTop; u8 *textPtr; s16 baseX; s16 baseY; s16 offsetX; s16 offsetY; u8 pad44[4]; f32 unk48; f32 speed; s16 unk50; u8 unk52; u8 unk53; f32 fade; s32 unk58[4]; s16 unk68; u8 pad6A[2]; f32 curSpeed; f32 fadeIn; f32 fadeOut; s32 unk78; s16 autoTrigger[2][2]; s16 unk84; s16 lineGap; s16 unk88; u8 pad8A[2]; u8 unk8C; u8 pad8D[0xB]; u16 lineHeight; u8 pad9A[2]; s16 unk9C; s16 unk9E; s16 unkA0; s16 unkA2; s32 unkA4; s32 unkA8; s16 unkAC; u8 padAE[0x50]; s16 unkFE; s16 unk100; u8 pad102[6]; s32 unk108; s32 unk10C; s16 unk110; s16 unk112; s32 unk114; u8 pad118[0x6C]; s32 unk184; s16 status; s16 busy; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u16 regionFlag; u8 pad196[0xE]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; s16 unk1AC; u8 pad1AE[0x22]; u8 unk1D0; u8 pad1D1[3]; u16 unk1D4; u8 pad1D6[0xE]; s32 trigger[9]; MsfMsgAnim anim; MsfPgcurAnim pgcur; u8 pad258[6]; s8 edcurPhase; u8 pad25F[9]; MsfForm *edcurForm; u8 pad26C[0x1E]; s8 slcurPhase; u8 pad28B[9]; MsfForm *unk294Form; u8 pad298[0x18]; } MsfMsgContext;
typedef struct MsfSystem { MsfMsgContext *ctx; s32 unk4; Task *task; } MsfSystem;
extern MsfSystem D_0059E098;
extern s32 D_005ECB30;
extern s32 MSM_AttrForm(MsfForm *form, s32 attr);
extern void MSF_UpdateForm(MsfForm *form, u32 flags);
extern MsfMsgContext *MSF_MsgGetContext(s32 msg);
extern s32 MSF_MsgOff(s32 msg);
extern s32 MSF_MsgSetPosition(s32 msg, s16 x, s16 y);
extern s32 MSF_MsgGetSizeMax(s32 msg, s32 unused, s16 *width, s16 *height);
extern s32 MSF_MsgSetRegionFlag(s32 msg, u16 flag);
extern s32 MSF_MsgGetLetterNum(s32 msg);
extern s32 func_00568F80(MsfMsgContext *ctx, u8 *text, u8 *work, s32 count, s32 *len, s32 flag);
extern void func_00567370(Task *task);
extern void func_00567440(MsfMsgContext *ctx);
extern s32 func_005676A8(MsfMsgContext *ctx);
extern void func_005677D8(MsfMsgContext *ctx, s32 reset);
extern s32 func_005678A0(MsfMsgContext *ctx);
extern void func_00567980(MsfMsgContext *ctx);
extern void func_0056A5A0(MsfMsgContext *ctx);
extern void func_00569848(MsfMsgContext *ctx);
extern s32 func_0056AC28(MsfMsgContext *ctx);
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
        ctx->busy = 3;
        ctx->status = 0;
        return;
    }
    ctx->unkA4 = 0;
    ctx->unk108 = 0;
    ctx->unk110 = 0;
    ctx->unk10C = 0;
    ctx->unk112 = 0;
    func_005677D8(ctx, 1);
    ctx->flags |= 0x40000000;
    if (ctx->anim.state != -1 && ctx->unk184 >= 0 && MSM_AttrForm(ctx->anim.form, 1) != 0) {
        MSF_UpdateForm(ctx->anim.form, 0x10000000);
    }
    ctx->anim.phase = 0;
    ctx->pgcur.phase = 0;
    ctx->edcurPhase = 0;
    ctx->slcurPhase = 0;
    if (!(ctx->flags & 0x02000000) && ctx->regionFlag != 0) {
        size[0] = ctx->unk1A8 + ctx->offsetX * 2;
        height = ctx->unk1AA + ctx->offsetY * 2;
        size[1] = height;
        x = ctx->regionX;
        y = ctx->regionY;
        if (ctx->anim.state == -1 || ctx->unk184 < 0) {
            MSF_MsgGetSizeMax(ctx->msg, ctx->text, &size[0], &size[1]);
            size[0] += ctx->offsetX * 2;
            size[1] += ctx->offsetY * 2;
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
        ctx->posX = x + ctx->offsetX;
        ctx->posY = y + ctx->offsetY;
        if (ctx->anim.state != -1) {
            ctx->anim.form->width = x;
            ctx->anim.form->height = y;
            MSF_UpdateForm(ctx->anim.form, 0x80000000);
        }
    }
}
