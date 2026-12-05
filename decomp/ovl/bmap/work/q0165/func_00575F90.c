#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* Shared message context with the script-parser fields (callbacks, reveal counters, speed stack, marks, colour tags) named. */
typedef struct MsfMsgContext { s32 msg; s32 camera; void *list[4]; s32 listCount; void *insertCallBack; void (*selectCallBack)(s32 msg, s32 text, s32 index); void (*soundCallBack)(s32 msg, s32 text, u16 code, s32 on); void (*pakCallBack)(s32 msg, s32 text, u8 code); u32 flags; s32 text; u8 *textTop; u8 *textPtr; s16 baseX; s16 baseY; s16 offsetX; s16 offsetY; u8 pad44[2]; s16 unk46; f32 unk48; f32 speed; u16 unk50; s8 unk52; s8 unk53; f32 fade; f32 speedStack[4]; s16 unk68; u8 pad6A[2]; f32 curSpeed; f32 fadeIn; f32 fadeOut; f32 unk78; s16 autoTrigger[2][2]; u8 pad84[2]; s16 lineGap; s16 unk88; s16 unk8A; s8 unk8C; s8 unk8D[9]; u8 pad96[2]; u16 lineHeight; u8 pad9A[2]; s16 unk9C; s16 unk9E; s16 unkA0; s16 unkA2; u8 *unkA4; u8 padA8[4]; s16 unkAC; MsfMsgMark marks[20]; s16 markCount; u8 pad100[4]; u8 *unk104; u8 pad108[0x10]; union { char colorTag[0x10]; struct { char pad118[4]; char spkTag[8]; }; }; char savedText[0x3B]; char colorTag2[0x10]; u8 pad173[0x11]; u32 attr; s16 unk188; s16 unk18A; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u16 regionFlag; u8 pad196[0xE]; s16 posX; s16 posY; u16 unk1A8; u8 pad1AA[2]; s16 unk1AC; u8 pad1AE[0x1E]; s8 spaceX; s8 spaceY; u8 pad1CE[2]; union { u8 unk1D0; u16 priority; }; u8 pad1D2[2]; u16 unk1D4; u8 pad1D6[0xA]; MsfColor color; s32 trigger[9]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
extern void func_00575DE8(MsfMsgContext *ctx, s32 reset);
/* code */
/* Parses the message script from ctx->textPtr up to the current reveal position and builds the display string. */
void func_00575F90(MsfMsgContext *ctx)
{
    char *out = (char *)&D_00657950;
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
        func_00575DE8(ctx, 0);
    }
    if (ctx->attr & 0x02000000) {
        u16 pad = sys_pad[0];

        ctx->flags &= ~0x400000;
        if (pad & ctx->trigger[3]) {
            ctx->flags |= 0x400000;
        }
    }
    if (ctx->flags & 0x400000) {
        speed = ctx->speed * 8.0f;
    }
    if (!(ctx->flags & 0x10000000) && ctx->unk50 == 0) {
        ctx->unk48 += speed;
    }
    limit = ctx->unk48;
    if (speed == 0.0f) {
        limit = 0xFFFF;
    }
    if (ctx->flags & 0x800000) {
        limit = 0xFFFF;
    }
    cur = ctx->textPtr;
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
                if (func_00576D50(ctx, cur, &newline) == 1) {
                    break;
                }
            case 0xFD:
                if (shown >= ctx->unk88) {
                    ctx->flags |= 0x10000000;
                    if (func_005776A0(ctx, (s32)cur, 0xFF, NULL, NULL, NULL, NULL) == 0) {
                        break;
                    }
                    if (func_005776A0(ctx, (s32)cur, 0xFD, NULL, NULL, NULL, (s32 *)&found) == 0) {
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
                if (shown >= ctx->unk88) {
                    if (ctx->unk50 == 0) {
                        ctx->unk50 = cur[0] | (cur[1] << 8);
                    }
                    if (ctx->speed == 0.0f && (ctx->flags & 0xC000)) {
                        stop = 1;
                    } else if (--ctx->unk50 != 0) {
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
                out = (char *)func_00577310(ctx, cur, (u8 *)out, limit, ruby++, &pos, &base, &x, &width, &newline, &stop);
                cur += 2;
                shown = pos;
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
                            out = (char *)func_00577310(ctx, cur, (u8 *)out, limit, ruby++, &pos2, &base, &x, &width, &newline, &stop);
                            cur += 2;
                            shown = pos2;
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
                        count = func_00577590(ctx, cur, (u8 *)out, x, &len, &base);
                        shown += count;
                        prevW = func_00576DE0(ctx, cur, count, len, &x, &width);
                        cur += len;
                        out += len;
                        if ((ctx->attr & 0x10020000) == 0x10020000 && func_00576F90(ctx, cur - len, (u8 *)out, x, width) != 0) {
                            goto put_newline;
                        }
                        if (ctx->attr & 0x10000000) {
                            s32 maxW = width;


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
                if (shown >= ctx->unk88) {
                    if (ctx->flags & 0x20000000) {
                        ctx->flags &= ~0x20000000;
                        if (ctx->fade != 0.0f) {
                            ctx->unk9C = ctx->unk9E;
                        }
                        ctx->flags &= ~0x11000000;
                    } else if (ctx->unk52 == 0) {
                        s32 wait = *cur;

                        ctx->unk104 = cur + 1;
                        ctx->unk52 = wait;
                        if ((wait & 0x7F) >= 9) {
                            ctx->unk52 = (wait & 0x80) | 8;
                        }
                    }
                    if (ctx->unk52 != 0) {
                        ctx->unk18A = 2;
                        if (ctx->fade != 0.0f && ctx->unk9E == 0) {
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
                        out = (char *)func_00577310(ctx, cur, (u8 *)out, limit, ruby++, &total, &base, &x, &width, &newline, NULL);
                        cur += 2;
                        if (*cur == 0xF1) {
                            break;
                        }
                    }
                    total += func_00577590(ctx, cur, (u8 *)out, x, &len, &base);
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
                if (shown >= ctx->unk88) {
                    *(u32 *)&ctx->fade = (cur[3] << 24) | (cur[2] << 16) | (cur[1] << 8) | cur[0];
                    ctx->flags |= 0x8000;
                }
                cur += 4;
                break;
            case 0xEF:
                if (shown >= ctx->unk88 && !(ctx->flags & 0xA000)) {
                    ctx->fade = ctx->fadeIn;
                }
                break;
            case 0xEE:
                if (shown >= ctx->unk88 && ctx->unk78 == 0.0f) {
                    *(u32 *)&ctx->unk78 = (cur[3] << 24) | (cur[2] << 16) | (cur[1] << 8) | cur[0];
                }
                cur += 4;
                break;
            case 0xED:
                if (shown >= ctx->unk88 && (ctx->flags & 0x1000)) {
                    ctx->unk78 = 0.0f;
                }
                break;
            case 0xEC:
                if (shown >= ctx->unk88) {
                    u16 code = cur[0] | (cur[1] << 8);

                    if (ctx->soundCallBack != NULL) {
                        f32 oldSpeed = ctx->speed;

                        if (!(ctx->flags & 0x100)) {
                            ctx->soundCallBack(ctx->msg, ctx->text, code, 1);
                            ctx->flags |= 0x100;
                        }
                        if (oldSpeed != ctx->speed) {
                            ctx->unk48 -= oldSpeed;
                            if (ctx->unk48 == 0.0f && ctx->speed < 1.0f) {
                                ctx->unk48 = 1.0f;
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
                if (shown >= ctx->unk88 && ctx->soundCallBack != NULL) {
                    f32 oldSpeed = ctx->speed;

                    ctx->soundCallBack(ctx->msg, ctx->text, ctx->unk68, 0);
                    if (oldSpeed != ctx->speed) {
                        stop = 1;
                    }
                }
                break;
            case 0xEA:
                if (shown >= ctx->unk88) {
                    u8 arg = *cur;

                    if (ctx->pakCallBack != NULL) {
                        ctx->pakCallBack(ctx->msg, ctx->text, arg);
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
            count = func_00577590(ctx, cur, (u8 *)out, x, &len, &base);
            shown += count;
            prevW = func_00576DE0(ctx, cur, count, len, &x, &width);
            cur += len;
            out += len;
            if ((ctx->attr & 0x10020000) == 0x10020000 && func_00576F90(ctx, cur - len, (u8 *)out, x, width) != 0) {
                goto put_newline;
            }
            if (ctx->attr & 0x10000000) {
                s32 maxW = width;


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
    ctx->unk88 = shown;
    *out = 0;
    while (depth > 0) {
        depth--;
        strcat(out, "</CL>");
    }
    return;
    /* Unreachable empty block after the return (e.g. a disabled debug macro in the original); its loop
       notes make the compiler fill the close-tag loop's skip branch from the epilogue, as the original does. */
    do {
    } while (0);
}
