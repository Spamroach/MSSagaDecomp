#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntstwWork { u8 state; s8 msNum; s16 alpha; s16 fade; s8 msStatus[3][6]; s32 mode; s32 camera; } SntstwWork;
extern WincmnTexRect D_005C8A70[];
/* code */
/* Shows one icon primitive per status entry of MS slot `id` (-1 = end, 6 = no icon). */
void SNTSTW_ShowStatus(s32 id)
{
    SntstwWork *work = (SntstwWork *)sntstw_pTask->state;
    s32 primId;
    s32 i;
    s32 st;
    WincmnTexRect *tex;
    B3d2DDrawPrim *prim;

    primId = id * 6 + 0x3FB;
    for (i = 0; i < 6; i++) {
        st = work->msStatus[id][i];
        if (st != -1 && st != 6) {
            tex = &D_005C8A70[st];
            prim = B3D_Get2DDrawPrim(primId);
            primId++;
            prim->unk28 = win_texHList[tex->texNo];
            prim->unk2A = tex->u;
            prim->unk2C = tex->v;
            prim->unk2E = tex->w;
            prim->unk30 = tex->h;
            prim->unk8 |= 1;
        }
    }
}
