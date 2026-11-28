#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct WincmnLinkG4 { B3dRGBA color[4]; s16 x; s16 y; u16 w; u16 h; s16 unk18; u16 unk1A; u8 unk1C; u8 unk1D; } WincmnLinkG4;
/* code */
/* Fills the prim definitions of a window title bar: the gradient bar and its upper and lower trim. */
void func_0058C440(WincmnLinkG4 *bar, s32 width, s32 height)
{
    bar->color[0].r = 0x27;
    bar->color[0].g = 0x44;
    bar->color[0].b = 0xA3;
    bar->color[0].a = 0xFF;
    bar->color[1].r = 0x27;
    bar->color[1].g = 0x44;
    bar->color[1].b = 0xA3;
    bar->color[1].a = 0xFF;
    bar->color[2].r = 0x4A;
    bar->color[2].g = 0x94;
    bar->color[2].b = 0xC6;
    bar->color[2].a = 0xFF;
    bar->color[3].r = 0x4A;
    bar->color[3].g = 0x94;
    bar->color[3].b = 0xC6;
    bar->color[3].a = 0xFF;
    bar->x = 6;
    bar->y = 6;
    bar->w = width - 12;
    bar->h = 0x16;
    bar->unk18 = -1;
    bar->unk1A = 0x4904;
    bar->unk1C = 1;
    bar->unk1D = 3;
    bar++;

    bar->color[0].r = 5;
    bar->color[0].g = 0x3D;
    bar->color[0].b = 0x86;
    bar->color[0].a = 0xFF;
    bar->color[1].r = 5;
    bar->color[1].g = 0x3D;
    bar->color[1].b = 0x86;
    bar->color[1].a = 0xFF;
    bar->color[2].r = 6;
    bar->color[2].g = 0x73;
    bar->color[2].b = 0xC1;
    bar->color[2].a = 0xFF;
    bar->color[3].r = 6;
    bar->color[3].g = 0x73;
    bar->color[3].b = 0xC1;
    bar->color[3].a = 0xFF;
    bar->x = 6;
    bar->y = 8;
    bar->w = width - 12;
    bar->h = 0x12;
    bar->unk18 = -2;
    bar->unk1A = 0x4904;
    bar->unk1C = 1;
    bar->unk1D = 3;
    bar++;

    bar->color[0].r = 5;
    bar->color[0].g = 0x3D;
    bar->color[0].b = 0x86;
    bar->color[0].a = 0xFF;
    bar->color[1].r = 5;
    bar->color[1].g = 0x3D;
    bar->color[1].b = 0x86;
    bar->color[1].a = 0xFF;
    bar->color[2].r = 6;
    bar->color[2].g = 0x73;
    bar->color[2].b = 0xC1;
    bar->color[2].a = 0xFF;
    bar->color[3].r = 6;
    bar->color[3].g = 0x73;
    bar->color[3].b = 0xC1;
    bar->color[3].a = 0xFF;
    bar->x = 6;
    bar->y = height - 10;
    bar->w = width - 12;
    bar->h = 4;
    bar->unk18 = -2;
    bar->unk1A = 0x4904;
    bar->unk1C = 1;
    bar->unk1D = 3;
}
