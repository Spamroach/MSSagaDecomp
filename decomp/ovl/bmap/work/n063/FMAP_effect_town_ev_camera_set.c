#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0058ECEC;
extern f32 D_00630D40[4];
/* code */
/* Starts a town-event camera shake: sets the shake mode and its initial vertical velocity. */
void FMAP_effect_town_ev_camera_set(s32 mode)
{
    switch (mode) {
    case 1:
        D_0058ECEC = mode;
        D_00630D40[0] = 0.0f;
        D_00630D40[1] = -0.01f;
        D_00630D40[2] = 0.0f;
        break;
    case 2:
        D_0058ECEC = 2;
        D_00630D40[0] = 0.0f;
        D_00630D40[1] = 0.002f;
        D_00630D40[2] = 0.0f;
        break;
    case 3:
        D_0058ECEC = mode;
        D_00630D40[0] = 0.0f;
        D_00630D40[1] = 0.01f;
        D_00630D40[2] = 0.0f;
        break;
    case 4:
        D_0058ECEC = 2;
        D_00630D40[0] = 0.0f;
        D_00630D40[1] = -0.002f;
        D_00630D40[2] = 0.0f;
        break;
    }
}
