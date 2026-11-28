#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00596C7C;
extern s32 D_00596C78;
extern s32 D_0063EDF0;
typedef struct EncRadarFrame { f32 scale; f32 alpha; } EncRadarFrame;
extern EncRadarFrame *D_00596C80[];
extern B3dRGBA D_005A0A80[];
extern f32 D_005A0EC0[];
extern s32 D_005A0ED0[];
extern f32 D_005A0EE0[];
extern f32 FMAP_EncountRitsu(void);
/* code */
/* Radar task: animates the pulse and needle for the current encounter level. */
void func_0055AC80(Task *task)
{
    B3d2DDrawPrim *prim;
    f32 *rot;

    if (D_00596C7C != 0) {
        if (D_0063EDF0 >= D_005A0ED0[D_00596C78]) {
            D_0063EDF0 = D_005A0ED0[D_00596C78];
        }
        prim = B3D_Get2DDrawPrim(0x6BC);
        prim->color.r = D_005A0A80[D_00596C78].r;
        prim->color.g = D_005A0A80[D_00596C78].g;
        prim->color.b = D_005A0A80[D_00596C78].b;
        prim->unk38 = D_00596C80[D_00596C78][D_0063EDF0].scale;
        prim->color.a = D_00596C80[D_00596C78][D_0063EDF0].alpha;
        prim = B3D_Get2DDrawPrim(0x6BD);
        rot = (f32 *)&prim->unk3C;
        *rot = *rot + D_005A0EC0[D_00596C78];
        if (*rot >= 360.0f) {
            *rot = *rot - 360.0f;
        }
        D_0063EDF0++;
        if (D_0063EDF0 >= D_005A0ED0[D_00596C78]) {
            D_0063EDF0 = 0;
            D_00596C78 = 0;
            if (FMAP_EncountRitsu() > D_005A0EE0[0]) {
                D_00596C78++;
            }
            if (D_005A0EE0[1] <= FMAP_EncountRitsu()) {
                D_00596C78++;
            }
            if (D_005A0EE0[2] <= FMAP_EncountRitsu()) {
                D_00596C78++;
            }
        }
    } else {
        PS2_SysError2("ENCRADAR MainTask::error\n");
    }
}
