#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptPart { u8 unk0; u8 unk1; u8 unk2; u8 unk3; u8 unk4; u8 unk5; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; s16 unk14; s16 unk16; s16 unk18; } CptPart;
typedef struct CptLinePrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA colors[2]; u8 pad20[0x18]; f32 x[2]; f32 y[2]; f32 z[2]; } CptLinePrim;
/* code */
/* Draws a monitor frame part as up to four fading line segments that run clockwise around its rectangle. */
void func_00559C58(CptPart *part)
{
    CptLinePrim *line;
    s32 i;
    s32 prim;
    s32 corners;
    s32 len;
    s32 x;
    s32 y;
    s32 side;
    s32 alpha;
    s32 n;
    s32 fade;
    f32 fx;
    f32 fy;

    prim = (u16)part->unk12;
    corners = part->unk3;
    len = part->unk14;
    x = part->unk6;
    y = part->unk8;
    side = part->unk1;
    alpha = part->unk16;
    for (i = 0; i < 4; i++) {
        line = (CptLinePrim *)B3D_Get2DDrawPrim(prim++);
        if (len == 0) {
            line->unk8 &= ~1;
            continue;
        }
        fx = x;
        fy = y;
        line->unk8 |= 1;
        line->unkC = part->unk18;
        line->x[0] = fx;
        line->y[0] = fy;
        line->colors[0].a = alpha;
        if (side == 0) {
            /* down the right edge */
            line->x[1] = fx;
            if (corners == 0) {
                n = (s32)(part->unk10 - fy);
                if (n > 0 && n < len) {
                    s32 alpha1;
                    len -= n;
                    line->y[1] = fy + n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    y = part->unk10;
                    line = (CptLinePrim *)B3D_Get2DDrawPrim(prim++);
                    line->unkC = 3;
                    line->x[0] = fx;
                    line->x[1] = fx;
                    line->y[0] = y;
                    line->unk8 |= 1;
                    line->colors[0].a = alpha;
                }
                line->colors[1].a = 0;
                line->y[1] = line->y[0] + len;
                alpha = 0;
                len = 0;
            } else {
                n = (s32)(part->unk10 - fy);
                if (n < len) {
                    s32 alpha1;
                    len -= n;
                    line->y[1] = fy + n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    y = part->unk10;
                } else {
                    line->colors[1].a = 0;
                    line->y[1] = fy + len;
                    alpha = 0;
                    len = 0;
                }
                corners--;
            }
            side = 2;
        } else if (side == 1) {
            /* up the left edge */
            line->x[1] = fx;
            if (corners == 0) {
                n = (s32)(fy - part->unkC);
                if (n > 0 && n < len) {
                    s32 alpha1;
                    len -= n;
                    line->y[1] = fy - n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    y = part->unkC;
                    line = (CptLinePrim *)B3D_Get2DDrawPrim(prim++);
                    line->unkC = 3;
                    line->x[0] = fx;
                    line->x[1] = fx;
                    line->y[0] = y;
                    line->unk8 |= 1;
                    line->colors[0].a = alpha;
                }
                line->colors[1].a = 0;
                line->y[1] = line->y[0] - len;
                alpha = 0;
                len = 0;
            } else {
                n = (s32)(fy - part->unkC);
                if (n < len) {
                    s32 alpha1;
                    len -= n;
                    line->y[1] = fy - n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    y = part->unkC;
                } else {
                    line->colors[1].a = 0;
                    line->y[1] = fy - len;
                    alpha = 0;
                    len = 0;
                }
                corners--;
            }
            side = 3;
        } else if (side == 2) {
            /* along the bottom edge */
            line->y[1] = fy;
            if (corners == 0) {
                n = (s32)(part->unkE - fx);
                if (n > 0 && n < len) {
                    s32 alpha1;
                    len -= n;
                    line->x[1] = fx + n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    x = part->unkE;
                    line = (CptLinePrim *)B3D_Get2DDrawPrim(prim++);
                    line->unkC = 3;
                    line->y[0] = fy;
                    line->y[1] = fy;
                    line->x[0] = x;
                    line->unk8 |= 1;
                    line->colors[0].a = alpha;
                }
                line->colors[1].a = 0;
                line->x[1] = line->x[0] + len;
                alpha = 0;
                len = 0;
            } else {
                n = (s32)(part->unkE - fx);
                if (n < len) {
                    s32 alpha1;
                    len -= n;
                    line->x[1] = fx + n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    x = part->unkE;
                } else {
                    line->colors[1].a = 0;
                    line->x[1] = fx + len;
                    alpha = 0;
                    len = 0;
                }
                corners--;
            }
            side = 1;
        } else {
            /* along the top edge */
            line->y[1] = fy;
            if (corners == 0) {
                n = (s32)(fx - part->unkA);
                if (n > 0 && n < len) {
                    s32 alpha1;
                    len -= n;
                    line->x[1] = fx - n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    x = part->unkA;
                    line = (CptLinePrim *)B3D_Get2DDrawPrim(prim++);
                    line->unkC = 3;
                    line->y[0] = fy;
                    line->y[1] = fy;
                    line->x[0] = x;
                    line->unk8 |= 1;
                    line->colors[0].a = alpha;
                }
                line->colors[1].a = 0;
                line->x[1] = line->x[0] - len;
                len = 0;
                alpha = 0;
            } else {
                n = (s32)(fx - part->unkA);
                if (n < len) {
                    s32 alpha1;
                    len -= n;
                    line->x[1] = fx - n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    x = part->unkA;
                } else {
                    line->colors[1].a = 0;
                    line->x[1] = fx - len;
                    len = 0;
                    alpha = 0;
                }
                corners--;
            }
            side = 0;
        }
    }
}
