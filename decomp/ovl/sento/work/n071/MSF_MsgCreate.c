#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfColor { u8 r; u8 g; u8 b; u8 a; } MsfColor;
typedef struct MsfFormPart { u8 pad0[0x15]; u8 alpha; u8 pad16[6]; } MsfFormPart;
typedef struct MsfSprite { u8 pad0[8]; u16 unk8; s16 unkA; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; MsfColor colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 texture; u8 pad9A[2]; } MsfSprite;
typedef struct MsfRect { s32 x; s32 y; s32 w; s32 h; } MsfRect;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; u8 pad14[8]; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; MsfColor *colors; u32 flags; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 padA; s16 width; s16 height; } MsfForm;
typedef struct MsfMsgAnim { s8 type; u8 unk1; u8 pad2[2]; s32 unk4; MsfForm *form; MsfForm local; s16 unk1C; s16 unk1E; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurMesh { u8 pad0[0x60]; MsfColor *colors; } MsfPgcurMesh;
typedef struct MsfPgcurObj { MsfFormPart *parts; MsfPgcurMesh *mesh; } MsfPgcurObj;
typedef struct MsfPgcurAnim { s32 unk0; s8 type; u8 unk5; u8 pad6[2]; MsfColor color; s32 unkC; MsfPgcurObj *obj; MsfForm local; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgContext { s32 msg; s32 unk4; void *list[4]; s32 listCount; void *insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 pad34[8]; s16 x; s16 y; s16 w; s16 h; u8 pad44[2]; s16 lines; u8 pad48[0x24]; f32 unk6C; u8 pad70[0x16]; s16 lineGap; u8 pad88[0xE]; u16 fontW; u16 fontH; u16 fontWAS; u8 pad9C[0x10]; s16 unkAC; u8 padAE[0x6A]; char colorTag[0x13]; u8 pad12B[0x38]; char colorTag2[0x10]; char colorTag3[0x11]; u32 attr; s16 unk188; s16 unk18A; u8 pad18C[0xC]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; u8 pad1AC[0x24]; u8 unk1D0; u8 pad1D1[0x37]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
typedef struct MsfAnimDef { s32 unk0; s16 type; s16 unk6; MsfColor color; void *formDef; void *formWork; } MsfAnimDef;
typedef struct MsfMsgDef { u16 x; u16 y; u16 w; u16 h; s16 columns; s8 lines; s8 lineGap; u32 attr; MsfAnimDef *anim; MsfAnimDef *pgcur; MsfAnimDef *edcur; MsfAnimDef *slcur; } MsfMsgDef;
typedef struct MsfSystem { MsfMsgContext *ctx; s32 unk4; Task *task; } MsfSystem;
extern MsfSystem D_0059E098;
extern MsfMsgContext D_005EC5D0[2];
typedef struct MsfFormDef { s32 unk0; u8 pad4[0xE]; MsfColor color; } MsfFormDef;
extern MsfFormDef *D_0059E118[2];
extern MsfFormDef *D_0059E190[2];
extern MsfFormElem D_005ECF30[2];
extern MsfFormElem D_005ECF98[2];
extern s32 MSF_MsgTriggerAssign(s32 msg, u32 *triggers);
extern s32 MSF_SetupForm(void *form, void *def, void *work, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
extern char *strcpy(char *dst, const char *src);
/* code */
/* Creates message window id (0 or 1) from a window definition: sets up its text area and font, its frame and its three cursor animations; returns id or -1. */
s32 MSF_MsgCreate(s32 id, u8 font, MsfMsgDef *def, void *msgData)
{
    MsfMsgContext *ctx;
    MsfMsgAnim *anim;
    MsfPgcurAnim *pgcur;
    MsfPgcurAnim *edcur;
    MsfPgcurAnim *slcur;
    MsfAnimDef *adef;
    MsfAnimDef *pgDef;
    MsfAnimDef *edDef;
    MsfAnimDef *slDef;
    MsfFormDef *formDef;
    void *formWork;
    MsfFormDef *slFormDef;
    void *slFormWork;
    u16 sjW;
    u16 sjH;
    u16 asW;
    u16 fsfFlags;

    if ((u32)id >= 2) {
        return -1;
    }
    ctx = &D_0059E098.ctx[id];
    if (ctx->msg >= 0) {
        return -1;
    }
    memset(ctx, 0, sizeof(MsfMsgContext));
    ctx->msg = id;
    ctx->unk4 = 3;
    ctx->text = -1;
    ctx->x = def->x;
    ctx->y = def->y;
    ctx->w = def->w;
    ctx->h = def->h;
    ctx->unkAC = def->columns * 2;
    ctx->lines = def->lines;
    ctx->lineGap = def->lineGap;
    ctx->unk6C = 2.0f;
    ctx->attr = def->attr | 0x20800000;
    ctx->unk18A = 3;
    ctx->unk188 = 0;
    ctx->list[0] = msgData;
    if (msgData != NULL) {
        ctx->listCount++;
    }
    strcpy(ctx->colorTag, "<CL=$FFFFFF>");
    strcpy(ctx->colorTag2, "<CL=$FFFF20>");
    strcpy(ctx->colorTag3, "<CL=$808010>");
    MSF_MsgTriggerAssign(ctx->msg, NULL);

    FSF_GetImageFontSizeSJ(font, &sjW, &sjH);
    FSF_GetImageFontSizeAS(font, &asW, NULL);
    ctx->fontW = sjW;
    ctx->fontH = sjH;
    ctx->fontWAS = asW;
    if (sjW == 0) {
        ctx->fontW = asW;
    }
    ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)((s16)(ctx->x + ctx->w), (s16)(ctx->y + ctx->h),
        (u16)(def->columns * sjW), (u16)(ctx->lines * sjH + (ctx->lines - 1) * ctx->lineGap), 0);
    FSF_SetFont(font);
    FSF_SetPriority(2);
    FSF_SetLineSpace(sjH + ctx->lineGap);
    fsfFlags = (ctx->attr & 0x10000000) ? 0x1000 : 0;
    if (ctx->attr & 0x40000) {
        fsfFlags |= 0x6000;
    }
    if (ctx->attr & 0x2000) {
        fsfFlags |= 0x400;
    }
    FSF_FlagOn(fsfFlags);
    FSF_SetColor(0xFF, 0xFF, 0xFF, 0xFF);
    FSF_SaveCurrent((FsfDrawState *)ctx->drawState);

    /* window frame */
    anim = &ctx->anim;
    anim->form = &anim->local;
    adef = def->anim;
    if (adef != NULL) {
        anim->type = adef->type;
        anim->unk1 = adef->unk6;
        anim->unk4 = 0;
        formDef = D_0059E118[id];
        formWork = &D_005ECF30[id];
        if (adef->formDef != NULL) {
            formDef = adef->formDef;
            formWork = adef->formWork;
        } else {
            formDef->unk0 = adef->unk0;
            formDef->color = adef->color;
        }
        MSF_SetupForm(anim->form, formDef, formWork, ctx->unk4, ctx->x, ctx->y, 1, 1);
        anim->unk1C = ctx->w * 2 + ctx->unk1A8;
        anim->unk1E = ctx->h * 2 + ctx->unk1AA;
    } else {
        anim->type = -1;
    }

    /* page cursor */
    pgcur = &ctx->pgcur;
    pgcur->obj = (MsfPgcurObj *)&pgcur->local;
    pgDef = def->pgcur;
    if (pgDef != NULL) {
        pgcur->type = pgDef->type;
        pgcur->unk5 = pgDef->unk6;
        pgcur->unkC = 0;
        if (pgDef->type == 0) {
            pgcur->unk0 = pgDef->unk0;
            pgcur->color = pgDef->color;
        } else if (pgDef->formDef != NULL) {
            MSF_SetupForm(pgcur->obj, pgDef->formDef, pgDef->formWork, ctx->unk4, ctx->x, ctx->y, 2, 1);
        }
    } else {
        pgcur->type = -1;
    }

    /* end cursor */
    edcur = &ctx->edcur;
    edcur->obj = (MsfPgcurObj *)&edcur->local;
    edDef = def->edcur;
    if (edDef != NULL) {
        edcur->type = edDef->type;
        edcur->unk5 = edDef->unk6;
        edcur->unkC = 0;
        if (edDef->type == 0) {
            edcur->unk0 = edDef->unk0;
            edcur->color = edDef->color;
        } else if (edDef->formDef != NULL) {
            MSF_SetupForm(edcur->obj, edDef->formDef, edDef->formWork, ctx->unk4, ctx->x, ctx->y, 2, 1);
        }
    } else {
        edcur->type = -1;
    }

    /* select cursor */
    slcur = &ctx->slcur;
    slcur->obj = (MsfPgcurObj *)&slcur->local;
    slDef = def->slcur;
    if (slDef != NULL) {
        slcur->type = slDef->type;
        slcur->unk5 = slDef->unk6;
        slcur->unkC = 0;
        slcur->color = slDef->color;
        if (slDef->type == 0) {
            slcur->unk0 = slDef->unk0;
        } else {
            slFormDef = D_0059E190[id];
            slFormWork = &D_005ECF98[id];
            if (slDef->formDef != NULL) {
                slFormDef = slDef->formDef;
                slFormWork = slDef->formWork;
            } else {
                slFormDef->unk0 = slDef->unk0;
                slFormDef->color = slDef->color;
            }
            MSF_SetupForm(slcur->obj, slFormDef, slFormWork, ctx->unk4, ctx->x, ctx->y, 2, 1);
        }
    } else {
        slcur->type = -1;
    }
    return id;
}
