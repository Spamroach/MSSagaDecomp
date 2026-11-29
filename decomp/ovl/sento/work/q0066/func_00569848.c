#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfPgcurAnim { s32 unk0; s8 type; s8 unk5; s8 phase; u8 pad7; MsfColor color; s32 unkC; MsfPgcurObj *obj; MsfForm local; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfFadeMark { s16 pos; s16 delay; } MsfFadeMark;
typedef struct MsfMsgContext { s32 msg; s32 unk4; void *list[4]; s32 listCount; void *insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 pad34[4]; u8 *unk38; s16 x; s16 y; s16 w; s16 h; u8 pad44[2]; s16 lines; f32 unk48; f32 speed; u16 unk50; s8 unk52; u8 pad53; f32 unk54; u8 pad58[0x14]; f32 unk6C; u8 pad70[0x14]; s16 unk84; s16 lineGap; s16 unk88; s16 unk8A; s8 unk8C; s8 unk8D[9]; u16 fontW; u16 fontH; u16 fontWAS; s16 unk9C; u8 pad9E[2]; s16 unkA0; s16 unkA2; u8 *unkA4; u8 *unkA8; s16 unkAC; MsfFadeMark fadeMark[20]; s16 fadeMarkNum; s16 unk100; u8 pad102[6]; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; u8 pad114[4]; char colorTag[0x13]; u8 pad12B[0x38]; char colorTag2[0x10]; char colorTag3[0x11]; u32 attr; s16 unk188; s16 unk18A; u8 pad18C[0xC]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; u8 pad1AC[0x1C]; u8 font; u8 pad1C9[3]; u8 spaceX; u8 spaceY; u8 tabSize; u8 pad1CF; u8 unk1D0; u8 pad1D1[0x37]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
typedef s32 (*MsfCurCallBack)(s32 msg, s32 phase, s32 result);
extern void func_0056AFF8(MsfMsgContext *ctx, B3d2DDrawPrim *prim);
extern void func_0056B0A8(MsfMsgContext *ctx, B3d2DDrawPrim *prim);
extern void func_0056B160(MsfMsgContext *ctx, B3d2DDrawPrim *prim);
/* code */
/* Draws a message window's text for this frame: prints it, fades the characters in, and places the page/end/select cursors. */
void func_00569848(MsfMsgContext *ctx)
{
    s32 base;
    s32 lines;
    s32 startNum;
    s32 primCount;
    s32 oldCamera;
    s32 primNo;
    s32 type;
    u32 flags;
    u32 attr;
    u16 mask;
    s16 w;
    s16 h;
    B3d2DDrawPrim *prim;
    char *buf = (char *)&D_005ECB30;

    flags = ctx->flags;
    if (flags == 0) {
        return;
    }
    if (flags & 0x1000) {
        ctx->flags = flags & ~0x1000;
        return;
    }
    if (ctx->attr & 0x10000) {
        return;
    }
    startNum = FSF_Get2DPrimNum(&base, NULL);
    FSF_LoadCurrent((FsfDrawState *)ctx->drawState);
    oldCamera = FSF_ChangeCamera(ctx->unk4);
    if (ctx->attr & 0x2000) {
        FSF_FlagOn(0x400);
    }
    if (ctx->attr & 0x80000) {
        ((u8 (*)(s16, u16, u8))FSF_SetRegion)(0, ctx->unk1A8, 2);
        FSF_PrintRegion(buf);
    } else {
        FSF_PrintPos(0, 0, buf);
    }
    primCount = FSF_Get2DPrimNum(&base, NULL) - startNum;
    if (primCount != 0) {
        /* fade the printed characters in (or out) one step */
        if (ctx->unk54 != 0.0f) {
            s32 textPos;
            u8 *text;
            s32 shown;
            s32 spaces;
            s32 alphaFrom;
            s32 alphaTo;
            s32 lastSpace;
            s32 count;
            s32 prevCount;
            s32 i;
            s32 j;
            s32 code;
            s32 delay;
            u32 fadeFlags;
            u32 endFlags;
            f32 speed;
            f32 acc;
            f32 rate;
            s32 line;

            fadeFlags = ctx->flags;
            text = ctx->unk38;
            shown = 0;
            prevCount = 0;
            speed = ctx->speed;
            spaces = 0;
            alphaFrom = 0;
            alphaTo = 0xFF;
            lastSpace = 0;
            if (fadeFlags & 0x4000000) {
                text = ctx->unkA8;
            }
            if (fadeFlags & 0x400000) {
                speed *= 8.0f;
            }
            if (fadeFlags & 0x2000) {
                alphaTo = 0;
                alphaFrom = 0xFF;
            } else {
                ctx->flags = fadeFlags | 0x4000;
            }
            acc = 0.0f;
            if (speed < 1.0f) {
                acc = 1.0f;
            }
            line = 0;
            textPos = 0;
            while (textPos < ctx->unk88) {
                acc += speed;
                count = (s32)acc - shown;
                if (line == 0) {
                    count += ctx->unk8A;
                }
                if (speed == 0.0f) {
                    count = ctx->unk88;
                }
                if (ctx->flags & 0x2000) {
                    count = ctx->unk88;
                }
                if (prevCount != 0 && (ctx->flags & 0x800000)) {
                    if (shown >= ctx->unk100 - ctx->unk8A) {
                        line = ctx->unkA0;
                        if (line == 0) {
                            line = 1;
                        }
                        count = ctx->unk88 - shown - ctx->unk8A;
                    }
                }
                for (i = 0; i < count; i++) {
                    if (line == 0 && i < ctx->unk8A) {
                        continue;
                    }
                    code = func_00569090(ctx, text, (textPos + i) | 0x80000000, &lines, buf, NULL, NULL);
                    if (code == 0x20 || code == 0x8140) {
                        spaces++;
                        lastSpace = 1;
                        continue;
                    }
                    primNo = base + startNum + textPos + i - spaces;
                    lastSpace = 0;
                    if (ctx->unk84 < primNo) {
                        prim = B3D_Get2DDrawPrim(primNo);
                        delay = ctx->unk9C + ctx->unkA2;
                        for (j = 0; j < ctx->fadeMarkNum; j++) {
                            if (textPos + i < ctx->fadeMark[j].pos) {
                                delay += ctx->fadeMark[j].delay;
                            }
                        }
                        rate = 1.0 - (delay - line) / (1.0 / ctx->unk54);
                        if (rate < 0.0f) {
                            rate = 0.0f;
                        }
                        if (rate > 1.0f) {
                            rate = 1.0f;
                        }
                        prim->color.a = alphaFrom * rate + alphaTo * (1.0f - rate);
                        if (prim->color.a == alphaTo) {
                            ctx->unk84 = primNo;
                        }
                    }
                }
                textPos += count;
                if (line == 0) {
                    count -= ctx->unk8A;
                }
                shown += count;
                prevCount = count;
                line++;
            }
            if (B3D_Get2DDrawPrim(base + startNum + primCount - 1)->color.a != alphaTo ||
                (lastSpace = ((endFlags = ctx->flags) & 0x10000000) ? 0 : lastSpace) != 0) {
                if (ctx->unk50 == 0) {
                    ctx->unk9C++;
                } else {
                    ctx->unkA2++;
                }
            } else {
                ctx->flags = endFlags & ~0xC000;
                if (endFlags & 0x2000) {
                    ctx->flags = (ctx->flags & ~0x2000) | 0x1000;
                }
            }
        }
        FSF_SetColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_FlagOff(0x9400);

        /* page cursor */
        if (ctx->pgcur.type == 1 && MSM_AttrForm((MsfForm *)ctx->pgcur.obj, 1) == 0) {
            MSF_UpdateForm((MsfForm *)ctx->pgcur.obj, 0x10000000);
        }
        if (!(ctx->attr & 0x40000000) && ctx->pgcur.type != -1 && (ctx->unkA4 != 0 || (ctx->flags & 0x200000))) {
            MsfPgcurAnim *cur; s16 x; s16 y;
            cur = &ctx->pgcur;
            primNo = base + startNum + primCount - 1;
            prim = B3D_Get2DDrawPrim(primNo);
            if (cur->type == 0) {
                if (ctx->anim.type != -1) {
                    h = ctx->fontH;
                    if (((s8 *)&cur->unk0)[1] == 0) {
                        w = ctx->fontWAS;
                    } else {
                        w = ctx->fontW;
                    }
                    x = ctx->anim.form->width + (ctx->anim.unk1C - w - ctx->w) - ctx->posX;
                    y = ctx->anim.form->height + (ctx->anim.unk1E - h - ctx->h) - ctx->posY;
                } else {
                    x = prim->x - ctx->posX + ctx->fontW;
                    y = prim->y - ctx->posY;
                }
                if (!(ctx->flags & 0x3000)) {
                    FSF_SetFontColor(cur->color.r, cur->color.g, cur->color.b, cur->color.a);
                    FSF_SetPriority(((FsfDrawState *)ctx->drawState)->priority);
                    FSF_PrintPos(x, y, (const char *)cur);
                    prim = B3D_Get2DDrawPrim(primNo + 1);
                    if (cur->unk5 == 0) {
                        func_0056AFF8(ctx, prim);
                    }
                    if (cur->phase == 0) {
                        cur->phase = 1;
                    }
                }
            } else if (cur->type == 1) {
                MSF_UpdateForm((MsfForm *)cur->obj, 0x10000000);
                if (ctx->anim.type != -1) {
                    s16 fontW;
                    s16 fontH;
                    fontW = ctx->fontW;
                    fontH = ctx->fontH;
                    x = ctx->anim.form->width + (ctx->anim.unk1C - fontW - ctx->w);
                    y = ctx->anim.form->height + (ctx->anim.unk1E - fontH - ctx->h);
                } else {
                    x = prim->x + ctx->fontW;
                    y = prim->y;
                }
                ((MsfForm *)cur->obj)->width = x;
                ((MsfForm *)cur->obj)->height = y;
                MSF_UpdateForm((MsfForm *)cur->obj, 0x80000000);
                if (cur->unkC != 0) {
                    ((MsfCurCallBack)cur->unkC)(ctx->msg, cur->phase, 1);
                    if (cur->phase == 0) {
                        cur->phase = 1;
                    }
                }
            }
        }

        /* end cursor */
        if (ctx->edcur.type == 1 && MSM_AttrForm((MsfForm *)ctx->edcur.obj, 1) == 0) {
            MSF_UpdateForm((MsfForm *)ctx->edcur.obj, 0x10000000);
        }
        if (!(ctx->attr & 0x200800) && !(ctx->flags & 0x200) && ctx->edcur.type != -1 && ctx->unk188 == 2 &&
            !(ctx->flags & 0x40)) {
            MsfPgcurAnim *cur; s16 x; s16 y;
            cur = &ctx->edcur;
            primNo = base + startNum + primCount - 1;
            prim = B3D_Get2DDrawPrim(primNo);
            if (cur->type == 0) {
                if (ctx->anim.type != -1) {
                    h = ctx->fontH;
                    if (((s8 *)&cur->unk0)[1] == 0) {
                        w = ctx->fontWAS;
                    } else {
                        w = ctx->fontW;
                    }
                    x = ctx->anim.form->width + ((s16)(ctx->anim.unk1C - w + 4) - ctx->w) - ctx->posX;
                    y = ctx->anim.form->height + ((s16)(ctx->anim.unk1E - h + 4) - ctx->h) - ctx->posY;
                } else {
                    x = prim->x - ctx->posX + ctx->fontW;
                    y = prim->y - ctx->posY;
                }
                if (!(ctx->flags & 0x3000)) {
                    FSF_SetFontColor(cur->color.r, cur->color.g, cur->color.b, cur->color.a);
                    FSF_SetPriority(((FsfDrawState *)ctx->drawState)->priority);
                    FSF_PrintPos(x, y, (const char *)cur);
                    prim = B3D_Get2DDrawPrim(primNo + 1);
                    if (cur->unk5 == 0) {
                        func_0056B0A8(ctx, prim);
                    }
                    if (cur->phase == 0) {
                        cur->phase = 1;
                    }
                }
            } else if (cur->type == 1) {
                MSF_UpdateForm((MsfForm *)cur->obj, 0x10000000);
                if (ctx->anim.type != -1) {
                    s16 fontW;
                    s16 fontH;
                    fontW = ctx->fontW;
                    fontH = ctx->fontH;
                    x = ctx->anim.form->width + (ctx->anim.unk1C - fontW - ctx->w);
                    y = ctx->anim.form->height + (ctx->anim.unk1E - fontH - ctx->h);
                } else {
                    x = prim->x + ctx->fontW;
                    y = prim->y;
                }
                ((MsfForm *)cur->obj)->width = x;
                ((MsfForm *)cur->obj)->height = y;
                MSF_UpdateForm((MsfForm *)cur->obj, 0x80000000);
                if (cur->unkC != 0) {
                    ((MsfCurCallBack)cur->unkC)(ctx->msg, cur->phase, 1);
                    if (cur->phase == 0) {
                        cur->phase = 1;
                    }
                }
            }
        }

        /* select cursor */
        if (ctx->unk52 != 0 && ctx->slcur.type != -1 && !(ctx->flags & 0x3000)) {
            MsfPgcurAnim *cur; s16 x; s16 y;
            cur = &ctx->slcur;
            prim = B3D_Get2DDrawPrim(base + startNum + ctx->unk8D[ctx->unk8C]);
            type = cur->type;
            x = prim->x - ctx->posX;
            y = prim->y - ctx->posY;
            if (type == 0) {
                FSF_SetFontColor(cur->color.r, cur->color.g, cur->color.b, cur->color.a);
                FSF_PrintPos(x - ctx->fontW, y, (const char *)cur);
            } else if (type == 1) {
                if (MSM_AttrForm((MsfForm *)cur->obj, 1) != 0) {
                    MSF_UpdateForm((MsfForm *)cur->obj, 0x10000000);
                }
                ((MsfForm *)cur->obj)->width = prim->x;
                ((MsfForm *)cur->obj)->height = prim->y;
                MSF_UpdateForm((MsfForm *)cur->obj, 0x80000000);
                ((MsfForm *)cur->obj)->elems->unkC = ctx->anim.form->elems->unkC - (f32)(ctx->w * 2) - x + 2.0f;
                ((MsfForm *)cur->obj)->elems->unk10 = ctx->fontH;
                MSF_Update2D(((MsfForm *)cur->obj)->elems, 0x80000000);
                if (cur->unk5 == 0) {
                    func_0056B160(ctx, prim);
                }
                if (cur->phase == 0) {
                    cur->phase = type;
                }
            }
        }

        attr = ctx->attr;
        mask = (attr & 0x10000000) ? 0x1000 : 0;
        if (attr & 0x40000) {
            mask |= 0x6000;
        }
        if (attr & 0x2000) {
            mask |= 0x400;
        }
        FSF_FlagOn(mask);
    }
    FSF_ChangeCamera(oldCamera);
}
