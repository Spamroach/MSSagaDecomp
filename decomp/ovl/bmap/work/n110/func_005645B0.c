#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptQuadPrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 unk98; } CptQuadPrim;
typedef struct MeffectSozai { u8 stat; u8 refCount; u8 pad2[2]; s32 handle; } MeffectSozai;
typedef struct MeffectPartWork { u8 stat; u8 prio; s16 prim[2]; u16 frame; } MeffectPartWork;
typedef struct MeffectSpriteHeader { u8 pad0[0xC]; s32 spriteOfs; s32 keyOfs; } MeffectSpriteHeader;
typedef struct MeffectSprite { u8 blend; u8 pad1[3]; s32 x; s32 y; s32 w; s32 h; } MeffectSprite;
typedef struct MeffectSpriteKey { s16 frame; s16 u; s16 v; u8 r; u8 g; u8 b; u8 a; u8 padA[2]; } MeffectSpriteKey;
extern u8 D_006562B0[10];
extern MeffectSozai D_006562C0[0x1B2];
extern s32 D_005A2A58[][6];
extern u16 D_005A2538[];
#define ARRAY_COUNT(a) (sizeof(a) / sizeof((a)[0]))
/* code */
/* Effect part: one screen sprite whose colour and texture window follow interpolated key frames. */
void func_005645B0(s32 part, MeffectPartWork *work)
{
    CptQuadPrim *quad;
    MeffectSprite *spr;
    MeffectSpriteKey *key;
    MeffectSpriteKey *next;
    s32 handle;
    s32 fifo;
    CptQuadPrim *prim;
    MeffectSprite *sprite;
    u8 *data;
    s32 i;
    u32 k;
    f32 t;

    if (work->stat == 0) {
        work->prim[0] = -1;
        for (i = 9; i >= 0; i--) {
            if (D_006562B0[i] == 0) {
                work->prim[0] = i + 0x6AA;
                D_006562B0[i] = 1;
                break;
            }
        }
        if (work->prim[0] >= 0) {
            quad = (CptQuadPrim *)B3D_Get2DDrawPrim(work->prim[0]);
            fifo = FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][1]]));
            data = FIFO_GetAddress(fifo);
            spr = (MeffectSprite *)(data + ((MeffectSpriteHeader *)FIFO_GetAddress(fifo))->spriteOfs);
            quad->unk8 = 0x4801;
            quad->unkC = work->prio;
            quad->unkD = spr->blend;
            quad->unkE = 0xFF;
            quad->unkF = 3;
            for (i = 0; i < ARRAY_COUNT(quad->colors); i++) {
                quad->colors[i].r = 0xFF;
                quad->colors[i].g = 0xFF;
                quad->colors[i].b = 0xFF;
                quad->colors[i].a = 0xFF;
            }
            quad->unk98 = D_006562C0[D_005A2A58[part][0]].handle;
            quad->x[0] = quad->x[3] = spr->x;
            quad->x[1] = quad->x[2] = spr->x + spr->w;
            quad->y[0] = quad->y[1] = spr->y;
            quad->y[2] = quad->y[3] = spr->y + spr->h;
            quad->z[0] = quad->z[1] = quad->z[2] = quad->z[3] = ourGlobals.zBufferNear;
            B3D_Link2DDrawPrim(work->prim[0]);
            work->stat = 1;
        }
    }
    if (work->stat == 1) {
        prim = (CptQuadPrim *)B3D_Get2DDrawPrim(work->prim[0]);
        handle = FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][1]]));
        key = FIFO_GetAddress(handle);
        sprite = (MeffectSprite *)((u8 *)key + ((MeffectSpriteHeader *)FIFO_GetAddress(handle))->spriteOfs);
        key = FIFO_GetAddress(handle);
        key = (MeffectSpriteKey *)((u8 *)key + ((MeffectSpriteHeader *)FIFO_GetAddress(handle))->keyOfs);
        for (;;) {
            next = key + 1;
            if (next->frame == -1) {
                for (k = 0; k < 4; k++) {
                    prim->colors[k].r = key->r;
                    prim->colors[k].g = key->g;
                    prim->colors[k].b = key->b;
                    prim->colors[k].a = key->a;
                }
                prim->u[0] = prim->u[3] = key->u;
                prim->u[1] = prim->u[2] = prim->u[0] + sprite->w;
                prim->v[0] = prim->v[1] = key->v;
                prim->v[2] = prim->v[3] = prim->v[0] + sprite->h;
                break;
            }
            if (next->frame >= work->frame) {
                t = (f32)(work->frame - key->frame) / (f32)(next->frame - key->frame);
                for (k = 0; k < 4; k++) {
                    prim->colors[k].r = key->r + (next->r - key->r) * t;
                    prim->colors[k].g = key->g + (next->g - key->g) * t;
                    prim->colors[k].b = key->b + (next->b - key->b) * t;
                    prim->colors[k].a = key->a + (next->a - key->a) * t;
                }
                prim->u[0] = prim->u[3] = key->u + (next->u - key->u) * t;
                prim->u[1] = prim->u[2] = prim->u[0] + sprite->w;
                prim->v[0] = prim->v[1] = key->v + (next->v - key->v) * t;
                prim->v[2] = prim->v[3] = prim->v[0] + sprite->h;
                break;
            }
            key = next;
        }
    }
    if (work->stat == 0xFE) {
        B3D_UnLink2DDrawPrim(work->prim[0]);
        D_006562B0[work->prim[0] - 0x6AA] = 0;
        work->stat = 0xFF;
    }
}
