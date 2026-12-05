#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Closes every open cockpit view: frees its raster and frame quad, hides its camera and stops its effect model. */
void CPT_CloseCockpitGamen(void)
{
    CptScreen *screen;
    CptCamera *camera;
    s32 id;
    s32 j;

    screen = (CptScreen *)D_0063E248->state;
    for (j = 0; j < 3; j++) {
        id = screen->slot[j];
        if (id != 0xFF) {
            B3D_DelTexture(id * 2 + 0x40);
            if (screen->unit[id].layout != 0) {
                B3D_UnLink2DDrawPrim(id + 0x261);
            }
            camera = B3D_GetCamera(D_005967C0[j]);
            camera->flags &= ~1;
            screen->slot[j] = 0xFF;
            CPT_StopEffectModelAnime(id);
        }
    }
    camera = B3D_GetCamera(3);
    camera->flags |= 4;
}
