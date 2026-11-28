#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_005418F8(void);
extern void func_00542068(void);
extern s8 D_00630F64;
/* code */
/* Frees the field map's scenes, cameras and models. */
void GM_EndFGMap(void)
{
    s32 i;

    B3D_DelScene(4);
    B3D_DelScene(6);
    B3D_DelScene(5);
    B3D_DelCamera(0x13);
    B3D_DelCamera(0x15);
    B3D_DelCamera(0x14);
    B3D_DelCamera(0x16);
    if (D_00630F64 == 0) {
        func_005418F8();
    } else {
        func_00542068();
    }
    B3D_DelModel(0x52);
    B3D_DelModel(0x53);
    B3D_DelModel(0x54);
    for (i = 0; i < 4; i++) {
        B3D_DelModel(i + 0x4A);
    }
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0x4E);
    }
    B3D_DelModel(0x50);
    B3D_DelModel(0x51);
}
