#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Deletes all models of the field map grid (tiles, borders, markers). */
void func_005418F8(void)
{
    s32 i;

    for (i = 0; i < 0x39; i++) {
        B3D_DelModel(i + 0x80);
    }
    for (i = 0; i < 0x10; i++) {
        B3D_DelModel(i + 0xB9);
    }
    for (i = 0; i < 0xE; i++) {
        B3D_DelModel(i + 0x55);
    }
    for (i = 0; i < 0x1B; i++) {
        B3D_DelModel(i + 0x63);
    }
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0x7E);
    }
}
