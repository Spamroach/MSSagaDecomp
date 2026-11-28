#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_00587F20;
extern u8 D_00587F21;
extern u8 D_00587F22;
/* code */
/* Sets the field camera's clear (background) color. */
void FMAP_CameraClearColor(u8 r, u8 g, u8 b)
{
    D_00587F20 = r;
    D_00587F21 = g;
    D_00587F22 = b;
}
