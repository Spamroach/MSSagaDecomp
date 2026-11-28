#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern f32 D_0058F078[][4];
/* code */
/* Shows or hides the large field map's models (scaled to the map size), dimmed or not. */
void func_005419B0(s8 hide, s8 dim, B3dV3d *scale)
{
    s32 i;
    s32 sub;
    B3dModel *model;

    for (i = 0; i < 57; i++) {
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
        for (i = 0; i < 16; i++) {
            model = B3D_GetModel(i + 0xB9);
            if (hide == 0) {
                model->unkE |= 1;
                B3D_ModelSetNodeBlend(i + 0xB9, -1, 3);
                B3D_ModelSetMaterialAlpha(0x50, i + 0xB9, -1);
            } else {
                *(u16 *)&model->unkE &= 0xFFFE;
            }
        }
    }
    for (i = 0; i < 14; i++) {
        model = B3D_GetModel(i + 0x55);
        B3D_ScaleObject((B3dMatrix *)model->matrix, scale, 0);
        if (hide == 0) {
            if ((*(s32 *)0x01FFFD28 >> i) & 1) {
                model->unkE |= 1;
            }
        } else {
            *(u16 *)&model->unkE &= 0xFFFE;
        }
    }
    sub = 0;
    for (i = 0; i < 27; i++) {
        model = B3D_GetModel(i + 0x63);
        B3D_ScaleObject((B3dMatrix *)model->matrix, scale, 0);
        if (hide == 0) {
            if (((*(s32 *)0x01FFFB30 >> i) & 1) && D_0058F078[i][0] != -1.0f) {
                model->unkE |= 1;
            }
        } else {
            *(u16 *)&model->unkE &= 0xFFFE;
        }
        if (D_0058F078[i][2] != -1.0f) {
            model = B3D_GetModel(sub + 0x7E);
            B3D_ScaleObject((B3dMatrix *)model->matrix, scale, 0);
            if (hide == 0) {
                if (((*(s32 *)0x01FFFB30 >> i) & 1) && D_0058F078[i][0] != -1.0f) {
                    model->unkE |= 1;
                }
            } else {
                *(u16 *)&model->unkE &= 0xFFFE;
            }
            sub++;
        }
    }
}
