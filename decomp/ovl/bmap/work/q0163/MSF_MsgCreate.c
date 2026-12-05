#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsfMsgAnim { s8 state; s8 unk1; u8 pad2[2]; void *callback; MsfForm *form; MsfForm local; s16 unk1C; s16 unk1E; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurAnim { s32 unk0; s8 type; s8 unk5; s8 phase; u8 pad7; MsfColor color; s32 unkC; MsfPgcurObj *obj; MsfForm local; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgContext { s32 msg; s32 camera; void *list[4]; s32 listCount; void *insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 pad34[8]; s16 baseX; s16 baseY; s16 offsetX; s16 offsetY; u8 pad44[2]; s16 unk46; u8 pad48[4]; f32 speed; u8 pad50[0x1C]; f32 curSpeed; f32 fadeIn; f32 fadeOut; u8 pad78[4]; s16 autoTrigger[2][2]; u8 pad84[2]; s16 lineGap; s16 unk88; s16 unk8A; u8 pad8C[0xA]; u16 fontW; u16 lineHeight; u16 fontWAS; u8 pad9C[8]; u8 *unkA4; u8 padA8[4]; s16 unkAC; u8 padAE[0x6A]; union { char colorTag[0x10]; struct { char pad118[4]; char spkTag[8]; }; }; u8 pad128[0x3B]; char colorTag2[0x10]; char colorTag3[0x11]; u32 attr; s16 unk188; s16 unk18A; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u16 regionFlag; u8 pad196[2]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; u8 pad1AC[0x20]; s8 spaceX; s8 spaceY; u8 pad1CE[2]; union { u8 unk1D0; u16 priority; }; u8 pad1D2[2]; u16 unk1D4; u8 pad1D6[0xA]; MsfColor color; s32 trigger[9]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
extern MsfFormPart *D_0059AC48[2];
extern MsfFormElem D_00657D50[2];
extern MsfFormPart *D_0059ACC0[2];
extern MsfFormElem D_00657DB8[2];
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
    MsfFormPart *formDef;
    MsfFormElem *formWork;
    MsfFormPart *slFormDef;
    MsfFormElem *slFormWork;
    u16 sjW;
    u16 sjH;
    u16 asW;
    u16 fsfFlags;

    if ((u32)id >= 2) {
        return -1;
    }
    ctx = &((MsfSystem *)&D_0059ABC8)->ctx[id];
    if (ctx->msg >= 0) {
        return -1;
    }
    memset(ctx, 0, sizeof(MsfMsgContext));
    ctx->msg = id;
    ctx->camera = 3;
    ctx->text = -1;
    ctx->baseX = def->x;
    ctx->baseY = def->y;
    ctx->offsetX = def->w;
    ctx->offsetY = def->h;
    ctx->unkAC = def->columns * 2;
    ctx->unk46 = def->lines;
    ctx->lineGap = def->lineGap;
    ctx->curSpeed = 2.0f;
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
    ctx->lineHeight = sjH;
    ctx->fontWAS = asW;
    if (sjW == 0) {
        ctx->fontW = asW;
    }
    ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)((s16)(ctx->baseX + ctx->offsetX), (s16)(ctx->baseY + ctx->offsetY),
        (u16)(def->columns * sjW), (u16)(ctx->unk46 * sjH + (ctx->unk46 - 1) * ctx->lineGap), 0);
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
        anim->state = adef->type;
        anim->unk1 = adef->unk6;
        anim->callback = 0;
        formDef = D_0059AC48[id];
        formWork = &D_00657D50[id];
        if (adef->formDef != NULL) {
            formDef = adef->formDef;
            formWork = adef->formWork;
        } else {
            formDef->type = adef->unk0;
            formDef->color = adef->color;
        }
        MSF_SetupForm(anim->form, formDef, formWork, ctx->camera, ctx->baseX, ctx->baseY, 1, 1);
        anim->unk1C = ctx->offsetX * 2 + ctx->unk1A8;
        anim->unk1E = ctx->offsetY * 2 + ctx->unk1AA;
    } else {
        anim->state = -1;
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
            MSF_SetupForm((MsfForm *)pgcur->obj, pgDef->formDef, pgDef->formWork, ctx->camera, ctx->baseX, ctx->baseY, 2, 1);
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
            MSF_SetupForm((MsfForm *)edcur->obj, edDef->formDef, edDef->formWork, ctx->camera, ctx->baseX, ctx->baseY, 2, 1);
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
            slFormDef = D_0059ACC0[id];
            slFormWork = &D_00657DB8[id];
            if (slDef->formDef != NULL) {
                slFormDef = slDef->formDef;
                slFormWork = slDef->formWork;
            } else {
                slFormDef->type = slDef->unk0;
                slFormDef->color = slDef->color;
            }
            MSF_SetupForm((MsfForm *)slcur->obj, slFormDef, slFormWork, ctx->camera, ctx->baseX, ctx->baseY, 2, 1);
        }
    } else {
        slcur->type = -1;
    }
    return id;
}
