#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Frees the models of the large field map (unit, marker and icon model ranges). */
void func_00542068(void)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        B3D_DelModel(i + 0x80);
    }
    for (i = 0; i < 7; i++) {
        B3D_DelModel(i + 0x94);
    }
    for (i = 0; i < 27; i++) {
        B3D_DelModel(i + 0x63);
    }
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0x55);
    }
}
