#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern f32 D_0058F250[27][2];
/* code */
/* Shows or hides the small field map's models (scaled to the map size), dimmed or not. */
void func_00542100(s8 hide, s8 dim, B3dV3d *scale)
{
    s32 i;
    B3dModel *model;

    for (i = 0; i < 12; i++) {
        model = B3D_GetModel(i + 0x80);
        if (hide == 0) {
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(i + 0x80, -1, 3);
            if (dim == 0) {
                B3D_ModelSetMaterialAlpha(0xFF, i + 0x80, -1);
            } else {
                B3D_ModelSetMaterialAlpha(0x50, i + 0x80, -1);
            }
        } else {
            *(u16 *)&model->unkE &= 0xFFFE;
        }
    }
    if (dim == 1) {
        for (i = 0; i < 7; i++) {
            model = B3D_GetModel(i + 0x94);
            if (hide == 0) {
                model->unkE |= 1;
                B3D_ModelSetNodeBlend(i + 0x94, -1, 3);
                B3D_ModelSetMaterialAlpha(0x50, i + 0x94, -1);
            } else {
                *(u16 *)&model->unkE &= 0xFFFE;
            }
        }
    }
    for (i = 0; i < 27; i++) {
        model = B3D_GetModel(i + 0x63);
        B3D_ScaleObject((B3dMatrix *)model->matrix, scale, 0);
        if (hide == 0) {
            if (((*(s32 *)0x01FFFB30 >> i) & 1) && D_0058F250[i][0] != -1.0f) {
                model->unkE |= 1;
            }
        } else {
            *(u16 *)&model->unkE &= 0xFFFE;
        }
    }
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0x55);
        B3D_ScaleObject((B3dMatrix *)model->matrix, scale, 0);
        if (hide == 0) {
            model->unkE |= 1;
        } else {
            *(u16 *)&model->unkE &= 0xFFFE;
        }
    }
}
