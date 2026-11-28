#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfColor { u8 r; u8 g; u8 b; u8 a; } MsfColor;
typedef struct MsfFormPart { u8 pad0[0x15]; u8 alpha; u8 pad16[6]; } MsfFormPart;
typedef struct MsfSprite { u8 pad0[8]; u16 unk8; s16 unkA; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; MsfColor colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 texture; u8 pad9A[2]; } MsfSprite;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; u8 pad14[8]; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; MsfColor *colors; u32 flags; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 padA; s16 width; s16 height; } MsfForm;
typedef struct MsfMsgAnim { s8 type; u8 unk1; u8 pad2[2]; s32 unk4; MsfForm *form; MsfForm local; s16 unk1C; s16 unk1E; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurMesh { u8 pad0[0x60]; MsfColor *colors; } MsfPgcurMesh;
typedef struct MsfPgcurObj { MsfFormPart *parts; MsfPgcurMesh *mesh; } MsfPgcurObj;
typedef struct MsfPgcurAnim { s32 unk0; s8 type; u8 unk5; u8 pad6[2]; MsfColor color; s32 unkC; MsfPgcurObj *obj; MsfForm local; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgMark { s16 pos; s16 wait; } MsfMsgMark;
typedef struct MsfMsgContext { s32 msg; s32 unk4; void *list[4]; s32 listCount; void *insertCallBack; u8 pad20[4]; void (*codeCallBack)(s32 msg, s32 text, u16 code, s32 on); void (*byteCallBack)(s32 msg, s32 text, u8 code); u32 flags; s32 text; u8 pad34[4]; u8 *cursor; s16 x; s16 y; s16 w; s16 h; u8 pad44[2]; s16 lines; f32 progress; f32 speed; u16 wait; s8 pause; s8 unk53; f32 unk54; f32 speedStack[4]; u16 unk68; u8 pad6A[2]; f32 unk6C; f32 unk70; u8 pad74[4]; f32 unk78; u8 pad7C[0xA]; s16 lineGap; s16 shown; s16 unk8A; u8 pad8C; u8 unk8D[9]; u16 fontW; u16 fontH; u16 fontWAS; u16 unk9C; s16 unk9E; u8 padA0[2]; u16 unkA2; u8 *unkA4; u8 padA8[4]; s16 unkAC; MsfMsgMark marks[20]; s16 markCount; u8 pad100[4]; u8 *unk104; u8 pad108[0x10]; char colorTag[0x10]; char savedText[0x3B]; char colorTag2[0x10]; char colorTag3[0x11]; u32 attr; s16 unk188; s16 unk18A; u8 pad18C[0xC]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; s16 unk1AC; u8 pad1AE[0x22]; u8 unk1D0; u8 pad1D1[0x1F]; s32 unk1F0; u8 pad1F4[0x14]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
extern char D_005ECB30[];
extern void func_005677D8(MsfMsgContext *ctx, s32 arg1);
extern s32 func_00568740(MsfMsgContext *ctx, u8 *cur, s32 *newline);
extern s32 func_005687D0(MsfMsgContext *ctx, u8 *cur, s32 count, s32 len, s32 *x, s32 *width);
extern s32 func_00568980(MsfMsgContext *ctx, u8 *cur, char *out, s32 x, s32 width);
extern char *func_00568D00(MsfMsgContext *ctx, u8 *cur, char *out, s32 limit, s32 ruby, s32 *pos, s32 *base, s32 *x, s32 *width, s32 *newline, s32 *stop);
extern s32 func_00568F80(MsfMsgContext *ctx, u8 *cur, char *out, s32 x, s32 *len, s32 *base);
extern s32 func_00569090(MsfMsgContext *ctx, u8 *cur, s32 code, s32 arg3, s32 arg4, s32 arg5, u8 **found);
/* code */
/* Parses the message script from ctx->cursor up to the current reveal position and builds the display string. */
void func_00567980(MsfMsgContext *ctx)
{
    char *out = D_005ECB30;
    s32 shown = 0;
    s32 newline;
    s32 stop;
    s32 depth;
    s32 speedSp;
    f32 speed;
    s32 x;
    s32 ruby;
    s32 base;
    s32 width;
    s32 len;
    s32 limit;
    u8 *cur;
    u8 c;
    s32 count;
    s32 prevW;
    s32 pos;
    s32 total;
    char *start;
    u8 *found;
    s32 maxW;

    newline = 0;
    stop = 0;
    depth = 0;
    speedSp = 0;
    speed = ctx->speed;
    x = 0;
    ruby = 0;
    base = 0;
    width = 0;
    if (ctx->flags & 0x04000000) {
        ctx->flags &= ~0x04000000;
        func_005677D8(ctx, 0);
    }
    if (ctx->attr & 0x02000000) {
        u16 pad = sys_pad[0];

        ctx->flags &= ~0x400000;
        if (pad & ctx->unk1F0) {
            ctx->flags |= 0x400000;
        }
    }
    if (ctx->flags & 0x400000) {
        speed = ctx->speed * 8.0f;
    }
    if (!(ctx->flags & 0x10000000) && ctx->wait == 0) {
        ctx->progress += speed;
    }
    limit = ctx->progress;
    if (speed == 0.0f) {
        limit = 0xFFFF;
    }
    if (ctx->flags & 0x800000) {
        limit = 0xFFFF;
    }
    cur = ctx->cursor;
    if (ctx->unk53 != 0 && (ctx->flags & 0x80)) {
        strcpy(out, ctx->savedText);
        out += strlen(ctx->savedText);
        *out = '\n';
        ctx->unk1AC = 10;
        shown = ctx->unk8A;
        out++;
        newline = 1;
        limit += shown;
    } else {
        ctx->unk8A = 0;
    }

    while (shown < limit) {
        c = *cur;
        if (c >= 0xE9) {
            cur++;
            switch (c) {
            case 0xFF:
                ctx->flags |= 0x10000000;
                ctx->unk188 = 2;
                ctx->unk18A = 3;
                if (ctx->attr & 0x200000) {
                    ctx->flags |= 0x200000;
                }
                stop = 1;
                break;
            case 0xFE:
            put_newline:
                *out++ = '\n';
            next_line:
                x = 0;
                width = 0;
                if (func_00568740(ctx, cur, &newline) == 1) {
                    break;
                }
            case 0xFD:
                if (shown >= ctx->shown) {
                    ctx->flags |= 0x10000000;
                    if (func_00569090(ctx, cur, 0xFF, 0, 0, 0, NULL) == 0) {
                        break;
                    }
                    if (func_00569090(ctx, cur, 0xFD, 0, 0, 0, &found) == 0) {
                        cur = found + 1;
                    }
                    ctx->unkA4 = cur;
                    ctx->unk18A = 1;
                }
                stop = 1;
                break;
            case 0xFC:
                {
                    s32 i;
                    len = 12;
                    for (i = 0; i < len; i++) {
                        out[i] = cur[i];
                    }
                    depth++;
                }
                cur += len;
                out += len;
                break;
            case 0xFB:
                {
                    s32 i;
                    len = 5;
                    depth--;
                    for (i = 0; i < len; i++) {
                        out[i] = cur[i];
                    }
                }
                cur += len;
                out += len;
                break;
            case 0xFA:
                if (speedSp < 4) {
                    if (ctx->speedStack[speedSp] == 0.0f) {
                        ctx->speedStack[speedSp] = ctx->speed;
                    }
                    speedSp++;
                    *(u32 *)&ctx->speed = (cur[3] << 24) | (cur[2] << 16) | (cur[1] << 8) | cur[0];
                }
                cur += 4;
                break;
            case 0xF9:
                if (speedSp > 0) {
                    speedSp--;
                    if (ctx->speedStack[speedSp] != 0.0f) {
                        ctx->speed = ctx->speedStack[speedSp];
                    }
                }
                break;
            case 0xF8:
                if (shown >= ctx->shown) {
                    if (ctx->wait == 0) {
                        ctx->wait = cur[0] | (cur[1] << 8);
                    }
                    if (ctx->speed == 0.0f && (ctx->flags & 0xC000)) {
                        stop = 1;
                    } else if (--ctx->wait != 0) {
                        stop = 1;
                    } else if (ctx->markCount < 20) {
                        ctx->marks[ctx->markCount].pos = shown;
                        ctx->marks[ctx->markCount].wait = ctx->unkA2;
                        ctx->unkA2 = 0;
                        ctx->markCount++;
                    }
                }
                cur += 2;
                break;
            case 0xF6:
                pos = shown;
                out = func_00568D00(ctx, cur, out, limit, ruby, &pos, &base, &x, &width, &newline, &stop);
                cur += 2;
                shown = pos;
                ruby++;
                break;
            case 0xF4:
                len = 12;
                strcpy(out, ctx->colorTag2);
                depth++;
                ctx->unk8D[*cur++] = shown - base;
                out += len;
                while (*cur != 0xF3) {
                    c = *cur;
                    if (c >= 0xE9) {
                        cur++;
                        if (c == 0xF6) {
                            s32 pos2 = shown;
                            out = func_00568D00(ctx, cur, out, limit, ruby, &pos2, &base, &x, &width, &newline, &stop);
                            cur += 2;
                            shown = pos2;
                            ruby++;
                        } else if (c == 0xF5) {
                        } else if (c == 0xFC) {
                            s32 i;
                            len = 12;
                            for (i = 0; i < len; i++) {
                                out[i] = cur[i];
                            }
                            depth++;
                            cur += len;
                            out += len;
                        } else if (c == 0xFB) {
                            s32 i;
                            len = 5;
                            depth--;
                            for (i = 0; i < len; i++) {
                                out[i] = cur[i];
                            }
                            cur += len;
                            out += len;
                        }
                    } else {
                        if (stop) {
                            break;
                        }
                        count = func_00568F80(ctx, cur, out, x, &len, &base);
                        shown += count;
                        prevW = func_005687D0(ctx, cur, count, len, &x, &width);
                        cur += len;
                        out += len;
                        if ((ctx->attr & 0x10020000) == 0x10020000 && func_00568980(ctx, cur - len, out, x, width) != 0) {
                            goto put_newline;
                        }
                        if (ctx->attr & 0x10000000) {
                            maxW = width;
                            if (ctx->unk8A != 0) {
                                maxW = width + 10;
                            }
                            if (ctx->unk1A8 < maxW) {
                                width = prevW;
                                cur -= len;
                                out -= len;
                                goto next_line;
                            }
                        }
                        if (shown >= limit) {
                            stop = 1;
                            break;
                        }
                    }
                }
                break;
            case 0xF3:
                len = 5;
                depth--;
                strcpy(out, "</CL>");
                out += len;
                if (shown >= ctx->shown) {
                    if (ctx->flags & 0x20000000) {
                        ctx->flags &= ~0x20000000;
                        if (ctx->unk54 != 0.0f) {
                            ctx->unk9C = ctx->unk9E;
                        }
                        ctx->flags &= ~0x11000000;
                    } else if (ctx->pause == 0) {
                        s32 wait = *cur;

                        ctx->unk104 = cur + 1;
                        ctx->pause = wait;
                        if ((wait & 0x7F) >= 9) {
                            ctx->pause = (wait & 0x80) | 8;
                        }
                    }
                    if (ctx->pause != 0) {
                        ctx->unk18A = 2;
                        if (ctx->unk54 != 0.0f && ctx->unk9E == 0) {
                            ctx->unk9E = ctx->unk9C;
                        }
                        ctx->flags |= 0x10000000;
                        stop = 1;
                    }
                }
                cur++;
                break;
            case 0xF2:
                start = out;
                if (depth == 0) {
                    len = 12;
                    strcpy(out, ctx->colorTag);
                    out += len;
                }
                total = 0;
                while (*cur != 0xF1) {
                    if (*cur == 0xF6) {
                        cur++;
                        out = func_00568D00(ctx, cur, out, limit, ruby, &total, &base, &x, &width, &newline, NULL);
                        cur += 2;
                        ruby++;
                        if (*cur == 0xF1) {
                            break;
                        }
                    }
                    total += func_00568F80(ctx, cur, out, x, &len, &base);
                    cur += len;
                    out += len;
                }
                if (depth == 0) {
                    len = 5;
                    strcpy(out, "</CL>");
                    out += len;
                }
                if (ctx->attr & 0x1000) {
                    *out = 0;
                    strcpy(ctx->savedText, start);
                    ctx->flags |= 0x80;
                }
                shown += total;
                limit += total;
                ctx->unk1AC = 10;
                ctx->unk8A = total;
                break;
            case 0xF0:
                if (shown >= ctx->shown) {
                    *(u32 *)&ctx->unk54 = (cur[3] << 24) | (cur[2] << 16) | (cur[1] << 8) | cur[0];
                    ctx->flags |= 0x8000;
                }
                cur += 4;
                break;
            case 0xEF:
                if (shown >= ctx->shown && !(ctx->flags & 0xA000)) {
                    ctx->unk54 = ctx->unk70;
                }
                break;
            case 0xEE:
                if (shown >= ctx->shown && ctx->unk78 == 0.0f) {
                    *(u32 *)&ctx->unk78 = (cur[3] << 24) | (cur[2] << 16) | (cur[1] << 8) | cur[0];
                }
                cur += 4;
                break;
            case 0xED:
                if (shown >= ctx->shown && (ctx->flags & 0x1000)) {
                    ctx->unk78 = 0.0f;
                }
                break;
            case 0xEC:
                if (shown >= ctx->shown) {
                    u16 code = cur[0] | (cur[1] << 8);

                    if (ctx->codeCallBack != NULL) {
                        f32 oldSpeed = ctx->speed;

                        if (!(ctx->flags & 0x100)) {
                            ctx->codeCallBack(ctx->msg, ctx->text, code, 1);
                            ctx->flags |= 0x100;
                        }
                        if (oldSpeed != ctx->speed) {
                            ctx->progress -= oldSpeed;
                            if (ctx->progress == 0.0f && ctx->speed < 1.0f) {
                                ctx->progress = 1.0f;
                            }
                            stop = 1;
                        }
                        ctx->unk68 = code;
                    }
                } else {
                    ctx->flags &= ~0x100;
                }
                cur += 2;
                break;
            case 0xEB:
                if (shown >= ctx->shown && ctx->codeCallBack != NULL) {
                    f32 oldSpeed = ctx->speed;

                    ctx->codeCallBack(ctx->msg, ctx->text, ctx->unk68, 0);
                    if (oldSpeed != ctx->speed) {
                        stop = 1;
                    }
                }
                break;
            case 0xEA:
                if (shown >= ctx->shown) {
                    u8 arg = *cur;

                    if (ctx->byteCallBack != NULL) {
                        ctx->byteCallBack(ctx->msg, ctx->text, arg);
                    }
                }
                cur++;
                break;
            case 0xE9:
                break;
            }
            if (shown >= limit) {
                stop = 1;
            }
        } else {
            count = func_00568F80(ctx, cur, out, x, &len, &base);
            shown += count;
            prevW = func_005687D0(ctx, cur, count, len, &x, &width);
            cur += len;
            out += len;
            if ((ctx->attr & 0x10020000) == 0x10020000 && func_00568980(ctx, cur - len, out, x, width) != 0) {
                goto put_newline;
            }
            if (ctx->attr & 0x10000000) {
                maxW = width;
                if (ctx->unk8A != 0) {
                    maxW = width + 10;
                }
                if (ctx->unk1A8 < maxW) {
                    width = prevW;
                    cur -= len;
                    out -= len;
                    goto next_line;
                }
            }
        }
        if (stop == 1) {
            break;
        }
    }
    ctx->shown = shown;
    *out = 0;
    while (depth > 0) {
        strcat(out, "</CL>");
        depth--;
    }
}
