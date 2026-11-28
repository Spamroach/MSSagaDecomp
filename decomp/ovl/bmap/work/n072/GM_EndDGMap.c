#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapDgGrid { f32 x0; f32 z0; s16 countX; s16 countZ; } BmapDgGrid;
extern s16 func_005473E0(s16 mapId);
extern s8 D_0058EEF8;
extern s32 D_0058F328[][36];
extern BmapDgGrid D_00591378[];
extern s32 D_006312C8;
/* code */
/* Frees the dungeon map's scenes, cameras and models. */
void GM_EndDGMap(void)
{
    s32 i;
    s32 floor;

    i = 0;
    floor = func_005473E0(D_006312C8);
    B3D_DelScene(4);
    B3D_DelScene(6);
    B3D_DelScene(5);
    B3D_DelCamera(0x13);
    B3D_DelCamera(0x15);
    B3D_DelCamera(0x14);
    B3D_DelCamera(0x16);
    for (; i < 36 && D_0058F328[floor][i] != -1; i++) {
        B3D_DelModel(i + 0xAC);
    }
    for (i = 0; i < 5; i++) {
        B3D_DelModel(i + 0xA7);
    }
    B3D_DelModel(0x9C);
    B3D_DelModel(0x9D);
    for (i = 0; i < 4; i++) {
        B3D_DelModel(i + 0x4A);
    }
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0x4E);
    }
    for (i = 0; i < (D_00591378 + floor)->countX; i++) {
        B3D_DelModel(i + 0x50);
    }
    for (i = 0; i < (D_00591378 + floor)->countZ; i++) {
        B3D_DelModel(i + 0x7D);
    }
    B3D_DelModel(0x9B);
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0x9E);
    }
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0xA5);
    }
    for (i = 0; i < 3; i++) {
        B3D_DelModel(i + 0xA0);
    }
    D_0058EEF8 = 0;
}
