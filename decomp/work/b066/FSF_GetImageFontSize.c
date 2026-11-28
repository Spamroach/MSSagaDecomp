#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfImageInfo { u8 pad0[0x16]; u16 fontSize; } FsfImageInfo;
typedef struct FsfImage { u8 pad0[5]; u8 type; u8 pad6[2]; FsfImageInfo *info; } FsfImage;
typedef struct FsfDispArea { s16 x; s16 y; s16 w; s16 h; s16 unk8; u8 padA[2]; f32 focusX; f32 focusY; } FsfDispArea;
typedef struct FsfClip { f32 unk0; f32 unk4; f32 unk8; f32 unkC; s32 unk10; } FsfClip;
typedef struct FsfCurrent {
    f32 size;
    f32 scale;
    u8 pad8[4];
    FsfDispArea area;
    u8 pad20[4];
    s16 unk24;
    u8 pad26[4];
    u16 unk2A;
    u8 unk2C;
    u8 pad2D[3];
    u8 font;
    u8 pad31[5];
    u8 unk36;
    u8 unk37;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[2];
    f32 zoom;
    s16 offsetX;
    s16 offsetY;
    u32 color;
    u8 pad4C[0x4C];
    FsfClip clip;
} FsfCurrent;
typedef struct FsfWork { FsfImage *image; FsfCurrent cur; } FsfWork;
extern FsfWork D_004431E0;
extern FsfImage *FSF_GetCurrentImage(u8 font);
/* code */
/* Returns the base glyph size of a font's image (0 if the font has no image). */
u16 FSF_GetImageFontSize(u8 font)
{
    FsfImage *image = FSF_GetCurrentImage(font);

    if (image == NULL) {
        return 0;
    }
    return image->info->fontSize;
}
