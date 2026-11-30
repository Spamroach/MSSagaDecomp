#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_00601700;
/* code */
/* Unlinks the analyse window's 2D prims (0x267-0x296) and clears its open flag. */
void func_00579560(void)
{
    s32 i;

    for (i = 0x267; i < 0x297; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
    D_00601700 = NULL;
}
