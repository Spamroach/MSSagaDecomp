#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntstwWork { u8 state; s8 msNum; s16 alpha; s16 fade; s8 msStatus[3][6]; s32 mode; s32 camera; } SntstwWork;
extern WincmnTexRect D_005C8A70[];
extern WincmnLinkFT4 D_005C8B38[];
/* code */
/* Creates and links the 3 x 6 status icon primitives of the status window. */
void func_00585730(void)
{
    s32 savedCam;
    s32 primId;
    s32 i;
    s32 j;
    s16 x;
    s32 y;
    WincmnLinkFT4 *param;
    WincmnTexRect *tex;
    B3d2DDrawPrim *prim;

    primId = 0x3FB;
    savedCam = win_camH;
    win_camH = ((SntstwWork *)sntstw_pTask->state)->camera;
    for (i = 0; i < 3; i++) {
        x = i * 167 + 86;
        y = 323;
        for (j = 0; j < 6; j++) {
            param = &D_005C8B38[j];
            tex = &D_005C8A70[param->unk4];
            prim = B3D_Get2DDrawPrim(primId);
            prim->unk8 = param->unkC;
            prim->unkC = win_camH;
            prim->unk28 = win_texHList[tex->texNo];
            prim->unk2A = tex->u;
            prim->unk2C = tex->v;
            prim->unk2E = tex->w;
            prim->unk30 = tex->h;
            prim->unk32 = -(param->x + -78);
            prim->unk34 = -(param->y + -12);
            prim->unk38 = 1.0f;
            prim->x = x;
            prim->y = y;
            prim->unk48 = 65535.0f;
            prim->unk3C = 0;
            prim->color.r = 0xFF;
            prim->color.g = 0xFF;
            prim->color.b = 0xFF;
            prim->color.a = 0xFF;
            prim->unkE = -param->unkA - 128;
            prim->unkF = param->unkF;
            prim->unkD = param->unkE;
            B3D_Link2DDrawPrim(primId);
            primId++;
        }
    }
    win_camH = savedCam;
}
