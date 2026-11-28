#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptQuadPrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 unk98; } CptQuadPrim;
typedef struct MeffectSozai { u8 stat; u8 refCount; u8 pad2[2]; s32 handle; } MeffectSozai;
typedef struct MeffectPartWork { u8 stat; u8 prio; s16 prim[2]; u16 frame; } MeffectPartWork;
extern u8 D_006562B0[10];
extern MeffectSozai D_006562C0[0x1B2];
extern s32 D_005A2A58[][6];
extern const s16 D_005A4AF0[2][4];
extern const s16 D_005A4B00[2][4];
extern const u16 D_005A4B10[2][4];
extern const u16 D_005A4B20[2][4];
extern void func_005674B8(const char *fmt, ...);
/* code */
/* Effect part: two full-screen quads whose texture coordinates scroll every frame. */
void func_005641D8(s32 part, MeffectPartWork *work)
{
    CptQuadPrim *prim;
    s32 i;
    s32 j;

    switch (work->stat) {
    case 0:
        j = 0; /* free prim slots found */
        for (i = 9; i >= 0; i--) {
            if (D_006562B0[i] == 0) {
                work->prim[j++] = i + 0x6AA;
                if (j == 2) {
                    break;
                }
            }
        }
        if (j == 2) {
            for (i = 0; i < 2; i++) {
                D_006562B0[work->prim[i] - 0x6AA] = 1;
            }
            for (i = 0; i < 2; i++) {
                prim = (CptQuadPrim *)B3D_Get2DDrawPrim(work->prim[i]);
                prim->unk8 = 0x4F01;
                prim->unkC = work->prio;
                prim->unkD = 3;
                prim->unkE = (i == 0);
                prim->unkF = 3;
                for (j = 0; j < 4; j++) {
                    prim->colors[j].r = 0xFF;
                    prim->colors[j].g = 0xFF;
                    prim->colors[j].b = 0xFF;
                    prim->colors[j].a = 0xFF;
                }
                prim->unk98 = D_006562C0[D_005A2A58[part][0]].handle;
                for (j = 0; j < 4; j++) {
                    prim->u[j] = D_005A4B10[i][j];
                    prim->v[j] = D_005A4B20[i][j];
                    prim->x[j] = D_005A4AF0[i][j];
                    prim->y[j] = D_005A4B00[i][j];
                    prim->z[j] = 0;
                }
                B3D_Link2DDrawPrim(work->prim[i]);
            }
            work->stat = 1;
        } else {
            func_005674B8("prim over \n");
        }
        break;
    case 1:
        for (i = 0; i < 2; i++) {
            prim = (CptQuadPrim *)B3D_Get2DDrawPrim(work->prim[i]);
            prim->unkC = work->prio;
            for (j = 0; j < 4; j++) {
                prim->u[j] += 0x4D;
                prim->v[j] += 0xB3;
            }
            if ((u16)prim->u[0] > 0x100) {
                for (j = 0; j < 4; j++) {
                    prim->u[j] -= 0x100;
                }
            }
            if ((u16)prim->v[0] > 0x100) {
                for (j = 0; j < 4; j++) {
                    prim->v[j] -= 0x100;
                }
            }
        }
        break;
    case 0xFE:
        for (i = 0; i < 2; i++) {
            B3D_UnLink2DDrawPrim(work->prim[i]);
            D_006562B0[work->prim[i] - 0x6AA] = 0;
        }
        work->stat = 0xFF;
        break;
    }
}
