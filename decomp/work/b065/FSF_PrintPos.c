#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfSystem { FsfFontSlot fonts[2]; FsfFontSlot *curSlot; FsfCurrent cur; u8 padC8[0x14]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfSystem;
extern FsfSystem D_004431C8;
extern f32 func_00124360(char *text, s32 mode);
extern s32 vsprintf(char *buf, const char *fmt, char *args);
extern char D_00443308[];
/* EE (EABI) va_start for a function with `named` register arguments: the remaining argument
 * registers ($a0-$t3, 8 bytes each) are saved just below the stack arguments. */
#define FSF_VA_START(ap, last, named) ((ap) = (char *)__builtin_next_arg(last) - (8 - (named)) * 8)
/* code */
/* printf-style text output at a position relative to the display area; returns the drawn width. */
f32 FSF_PrintPos(s16 x, s16 y, const char *fmt, ...)
{
    FsfCurrent *cur = &D_004431C8.cur;
    FsfDispArea *area = &cur->area;
    char *args;
    s16 originX;
    s16 originY;

    if (cur->font == 0xFF) {
        return 0.0f;
    }
    FSF_VA_START(args, fmt, 3);
    vsprintf(D_00443308, fmt, args);
    originX = area->x + cur->offsetX;
    originY = area->y + cur->offsetY;
    area->focusX = (f32)(area->x + x - originX) * cur->zoom + (f32)originX;
    area->focusY = (f32)(area->y + y - originY) * cur->zoom + (f32)originY;
    return func_00124360(D_00443308, 0);
}
