#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct WincmnLinkF4 { B3dRGBA color; s16 x; s16 y; u16 w; u16 h; s16 unkC; u16 unkE; u8 unk10; u8 unk11; } WincmnLinkF4;
/* code */
/* Fills the prim definitions of a window scroll bar: frame, trough and the thumb sized by shown/total. */
void func_00529448(WincmnLinkF4 *part, s32 y, s32 height, s32 shown, s32 total, s32 width)
{
    part->color.r = 0x82;
    part->color.g = 0x8C;
    part->color.b = 0x91;
    part->color.a = 0xFF;
    part->x = width - 16;
    part->y = y;
    part->w = 12;
    part->h = height;
    part->unkC = -1;
    part->unkE = 0x100;
    part->unk10 = 1;
    part->unk11 = 3;
    part++;

    part->color.r = 5;
    part->color.g = 5;
    part->color.b = 5;
    part->color.a = 0xFF;
    part->x = width - 14;
    part->y = y + 2;
    part->w = 8;
    part->h = height - 4;
    part->unkC = -2;
    part->unkE = 0x900;
    part->unk10 = 1;
    part->unk11 = 3;
    part++;

    part->color.r = 0x82;
    part->color.g = 0x8C;
    part->color.b = 0x91;
    part->color.a = 0xFF;
    part->x = width - 12;
    part->y = y + 4;
    part->w = 4;
    part->h = (height - 8) * shown / total;
    part->unkC = -3;
    part->unkE = 0x900;
    part->unk10 = 1;
    part->unk11 = 3;
}
