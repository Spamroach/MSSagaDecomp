#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptUnit { u8 pad0[5]; u8 layout; u8 pad6[0xA]; s32 model; u8 pad14[4]; s32 unk18; s32 unk1C; u8 pad20[0x68]; } CptUnit;
typedef struct CptScreen { u8 slot[3]; u8 pad3; CptUnit unit[3]; } CptScreen;
typedef struct CptSystem { u8 pad0[4]; CptScreen *screen; } CptSystem;
typedef struct CptCamera { u8 pad0[0x11]; s8 raster; s16 rasterId; u8 pad14[0xC]; u16 flags; u8 pad22[0x1A]; f32 viewX; } CptCamera;
extern CptSystem *D_0063E248;
extern s32 D_005967C0[];
extern void CPT_StopEffectModelAnime(s32 slot);
/* code */
/* Closes every open cockpit view: frees its raster and frame quad, hides its camera and stops its effect model. */
void CPT_CloseCockpitGamen(void)
{
    CptScreen *screen;
    CptCamera *camera;
    s32 id;
    s32 j;

    screen = D_0063E248->screen;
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
