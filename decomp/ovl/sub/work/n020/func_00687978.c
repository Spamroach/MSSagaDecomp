#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubBaseWindowWork { s8 kill; u8 bright; u8 alpha; u8 visible; s16 x; s16 y; s16 w; s16 h; u8 cursorOn; u8 padD; s16 cursorX; s16 cursorY; s16 cursorW; s16 cursorH; u8 cursorBright; u8 scrollOn; f32 scrollBarLen; f32 scrollBarPos; s16 scrollY; s16 scrollH; s32 layer; u8 noTitle; u8 pad29[3]; s32 camera; u16 primBase; s8 hasScroll; s8 hasCursor; s8 init; u8 pad35; s16 prims[12]; } SubBaseWindowWork;
extern const B3dRGBA D_006ADEE0[][4];
extern const s8 D_006ADF50[];
extern const u16 D_006ADF60[];
extern const s8 D_006ADF68[];
extern const u8 D_006ADF78[];
/* code */
/* Task of a base window: sets up its 12 frame/title/scroll bar/cursor quads, then places and colours them every frame. */
void func_00687978(Task *task)
{
    SubBaseWindowWork *work = (SubBaseWindowWork *)task->state;
    B3d2DQuadPrim *prim;
    s32 i;
    s32 j;
    const B3dRGBA (*table)[4];
    s32 alpha;
    s32 bright;
    const B3dRGBA *color;
    u8 r, g, b, a;

    if (work->kill != 0) {
        for (i = 0; i < 12; i++) {
            if (work->prims[i] != -1) {
                B3D_UnLink2DDrawPrim(work->prims[i]);
            }
        }
        SYS_DelTask(task);
        return;
    }

    if (work->init != 0) {
        for (i = 0; i < 5; i++) {
            work->prims[i] = work->primBase + i;
        }
        if (work->noTitle == 0) {
            work->prims[5] = work->primBase + i++;
            work->prims[6] = work->primBase + i++;
            work->prims[7] = work->primBase + i++;
        } else {
            work->prims[5] = -1;
            work->prims[6] = -1;
            work->prims[7] = -1;
        }
        if (work->hasScroll == 1) {
            work->prims[8] = work->primBase + i++;
            work->prims[9] = work->primBase + i++;
            work->prims[10] = work->primBase + i++;
        } else {
            work->prims[8] = -1;
            work->prims[9] = -1;
            work->prims[10] = -1;
        }
        if (work->hasCursor == 1) {
            work->prims[11] = work->primBase + i;
        } else {
            work->prims[11] = -1;
        }

        for (i = 0; i < 12; i++) {
            if (work->prims[i] != -1) {
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[i]);
                prim->unk8 |= D_006ADF60[D_006ADF68[i]];
                prim->unkC = work->camera;
                prim->unk98 = -1;
                prim->unkF = 3;
                if (i != 11) {
                    prim->unkD = 1;
                } else {
                    prim->unkD = 3;
                }
                prim->unkE = work->layer + D_006ADF78[i];
                for (j = 0; j < 4; j++) {
                    prim->q[j] = ourGlobals.zBufferNear;
                }
                B3D_Link2DDrawPrim(work->prims[i]);
            }
        }
        work->init = 0;
    }

    if (work->visible != 0) {
        alpha = (work->alpha << 7) / 100;
        bright = (work->bright << 7) / 100;
        for (i = 0; i < 11; i++) {
            if (work->prims[i] != -1) {
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[i]);
                table = D_006ADEE0;
                color = table[D_006ADF50[i]];
                for (j = 0; j < 4; j++) {
                    r = (color[j].r * bright) >> 7;
                    g = (color[j].g * bright) >> 7;
                    b = (color[j].b * bright) >> 7;
                    a = (color[j].a * alpha) >> 7;
                    prim->colors[j].r = r;
                    prim->colors[j].g = g;
                    prim->colors[j].b = b;
                    prim->colors[j].a = a;
                }
            }
        }

        /* background */
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[0]);
        prim->unk8 |= 1;
        prim->x[0] = prim->x[3] = work->x;
        prim->x[1] = prim->x[2] = prim->x[0] + work->w;
        prim->y[0] = prim->y[1] = work->y;
        prim->y[2] = prim->y[3] = prim->y[0] + work->h;

        /* left edge */
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[1]);
        prim->unk8 |= 1;
        prim->x[0] = prim->x[3] = work->x;
        prim->x[1] = prim->x[2] = prim->x[0] + 2;
        prim->y[0] = prim->y[1] = work->y;
        prim->y[2] = prim->y[3] = prim->y[0] + work->h;

        /* right edge */
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[2]);
        prim->unk8 |= 1;
        prim->x[0] = prim->x[3] = work->x + work->w - 2;
        prim->x[1] = prim->x[2] = prim->x[0] + 2;
        prim->y[0] = prim->y[1] = work->y;
        prim->y[2] = prim->y[3] = prim->y[0] + work->h;

        /* top edge */
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[3]);
        prim->unk8 |= 1;
        prim->x[0] = prim->x[3] = work->x + 2;
        prim->x[1] = prim->x[2] = prim->x[0] + work->w - 4;
        prim->y[0] = prim->y[1] = work->y;
        prim->y[2] = prim->y[3] = prim->y[0] + 2;

        /* bottom edge */
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[4]);
        prim->unk8 |= 1;
        prim->x[0] = prim->x[3] = work->x + 2;
        prim->x[1] = prim->x[2] = prim->x[0] + work->w - 4;
        prim->y[0] = prim->y[1] = work->y + work->h - 2;
        prim->y[2] = prim->y[3] = prim->y[0] + 2;

        if (work->noTitle == 0) {
            /* title bar */
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[5]);
            prim->unk8 |= 1;
            prim->x[0] = prim->x[3] = work->x + 6;
            prim->x[1] = prim->x[2] = prim->x[0] + work->w - 12;
            prim->y[0] = prim->y[1] = work->y + 6;
            prim->y[2] = prim->y[3] = prim->y[0] + 22;

            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[6]);
            prim->unk8 |= 1;
            prim->x[0] = prim->x[3] = work->x + 6;
            prim->x[1] = prim->x[2] = prim->x[0] + work->w - 12;
            prim->y[0] = prim->y[1] = work->y + 8;
            prim->y[2] = prim->y[3] = prim->y[0] + 18;

            /* footer bar */
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[7]);
            prim->unk8 |= 1;
            prim->x[0] = prim->x[3] = work->x + 6;
            prim->x[1] = prim->x[2] = prim->x[0] + work->w - 12;
            prim->y[0] = prim->y[1] = work->y + work->h - 10;
            prim->y[2] = prim->y[3] = prim->y[0] + 4;
        }

        if (work->hasScroll != 0) {
            if (work->scrollOn != 0) {
                /* scroll bar frame, groove and thumb */
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[8]);
                prim->unk8 |= 1;
                prim->x[0] = prim->x[3] = work->x + work->w - 16;
                prim->x[1] = prim->x[2] = prim->x[0] + 12;
                prim->y[0] = prim->y[1] = work->y + work->scrollY;
                prim->y[2] = prim->y[3] = prim->y[0] + work->scrollH;

                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[9]);
                prim->unk8 |= 1;
                prim->x[0] = prim->x[3] = work->x + work->w - 14;
                prim->x[1] = prim->x[2] = prim->x[0] + 8;
                prim->y[0] = prim->y[1] = work->y + work->scrollY + 2;
                prim->y[2] = prim->y[3] = prim->y[0] + work->scrollH - 4;

                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[10]);
                prim->unk8 |= 1;
                prim->x[0] = prim->x[3] = work->x + work->w - 12;
                prim->x[1] = prim->x[2] = prim->x[0] + 4;
                prim->y[0] = prim->y[1] = work->y + work->scrollY + 4 + work->scrollBarPos;
                prim->y[2] = prim->y[3] = prim->y[0] + work->scrollBarLen;
            } else {
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[8]);
                prim->unk8 &= ~1;
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[9]);
                prim->unk8 &= ~1;
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[10]);
                prim->unk8 &= ~1;
            }
        }

        if (work->hasCursor == 1) {
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[11]);
            if (work->cursorOn != 0) {
                prim->unk8 |= 1;
                prim->x[0] = prim->x[3] = work->x + work->cursorX;
                prim->x[1] = prim->x[2] = prim->x[0] + work->cursorW;
                prim->y[0] = prim->y[1] = work->y + work->cursorY;
                prim->y[2] = prim->y[3] = prim->y[0] + work->cursorH;
                bright = (work->cursorBright << 7) / 100;
                alpha = (work->alpha << 7) / 100;
                color = D_006ADEE0[D_006ADF50[11]];
                for (i = 0; i < 4; i++) {
                    r = (color[i].r * bright) >> 7;
                    g = (color[i].g * bright) >> 7;
                    b = (color[i].b * bright) >> 7;
                    a = (color[i].a * alpha) >> 7;
                    prim->colors[i].r = r;
                    prim->colors[i].g = g;
                    prim->colors[i].b = b;
                    prim->colors[i].a = a;
                }
            } else {
                prim->unk8 &= ~1;
            }
        }
    } else {
        for (i = 0; i < 12; i++) {
            if (work->prims[i] != -1) {
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[i]);
                prim->unk8 &= ~1;
            }
        }
    }
}
