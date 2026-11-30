#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct GameoverLetter { u8 unk0; u8 pad1; s16 unk2; u8 pad4[4]; s16 frame; } GameoverLetter;
typedef struct GameoverWork { u8 step; u8 unk1; s16 unk2; GameoverLetter letter[8]; s32 camera; s32 readId; s32 texture; } GameoverWork;
typedef struct GameoverUvwh { s16 tex; s16 u; s16 v; s16 w; s16 h; } GameoverUvwh;
typedef struct GameoverLetterDef { B3dRGBA color; u8 pad4[0xC]; s16 uvwh; s16 x; s16 y; u8 prio; u8 pad17[5]; } GameoverLetterDef;
extern GameoverUvwh D_005C7030[];
extern WincmnF4Data D_005C7078[];
extern GameoverLetterDef D_005C7090[];
extern GameoverLetterDef D_005C7170[];
extern f32 func_0057B760(s32 frame);
extern f32 func_0057B790(s32 frame);
extern u8 func_0057B7C8(s32 frame);
extern u8 func_0057B7D8(s32 frame);
extern u8 func_0057B800(s32 frame);
/* code */
/* Animates the game-over letters (wait, zoom in, flash, zoom out) and fades in the backdrop; returns 1 when done. */
s32 func_0057B180(GameoverWork *work)
{
    WincmnF4Param f4;
    s16 baseX[8] = { 81, 128, 180, 228, 291, 336, 378, 420 };
    s16 offX[8] = { -18, -20, -25, -15, -19, -21, -15, -19 };
    GameoverLetter *letter;
    GameoverLetterDef *def;
    WinQuadPrim *prim;
    f32 scale;
    f32 inX;
    f32 outX;
    f32 inY;
    f32 outY;
    s32 inFade;
    s32 flash;
    s32 outFade;
    s32 alpha;
    s32 level;
    s32 outLevel;
    s32 i;

    if (work->letter[7].unk0 == 5) {
        return 1;
    }
    if (work->letter[7].unk0 == 3) {
        for (i = 0; i < 8; i++) {
            work->letter[i].unk0 = 4;
        }
    }
    for (i = 0; i < 8; i++) {
        letter = &work->letter[i];
        switch (letter->unk0) {
        case 0:
            if (letter->unk2 > 0) {
                letter->unk2--;
            }
            if (letter->unk2 == 0) {
                letter->frame = 0;
                letter->unk0 = 1;
            }
            break;
        case 1:
            scale = func_0057B760(letter->frame);
            inFade = func_0057B7C8(letter->frame);
            def = &D_005C7090[i];
            prim = (WinQuadPrim *)B3D_Get2DDrawPrim(i + 0x2B4);
            prim->unk8 |= 1;
            alpha = def->color.a * inFade / 255;
            prim->color[0].a = alpha;
            prim->color[1].a = alpha;
            prim->color[2].a = alpha;
            prim->color[3].a = alpha;
            inX = (f32)(def->x - 256) * scale + 256.0f;
            prim->x[0] = inX;
            inY = (f32)(def->y - 224) * scale + 224.0f;
            prim->y[0] = inY;
            prim->z[0] = 65535.0f;
            prim->x[2] = prim->x[1] = inX + (f32)D_005C7030[def->uvwh].w;
            prim->y[1] = inY;
            prim->z[1] = 65535.0f;
            prim->y[3] = prim->y[2] = inY + (f32)D_005C7030[def->uvwh].h * scale;
            prim->x[3] = inX;
            prim->z[2] = 65535.0f;
            prim->z[3] = 65535.0f;
            prim->unkE = -def->prio - 0x58;
            letter->frame++;
            if (letter->frame == 16) {
                letter->frame = 0;
                letter->unk0 = 2;
            }
            break;
        case 2:
            flash = func_0057B7D8(letter->frame);
            def = &D_005C7090[i];
            prim = (WinQuadPrim *)B3D_Get2DDrawPrim(i + 0x2B4);
            level = def->color.r * flash / 255;
            prim->color[0].r = level;
            prim->color[1].r = level;
            prim->color[2].r = level;
            prim->color[3].r = level;
            level = def->color.g * flash / 255;
            prim->color[0].g = level;
            prim->color[1].g = level;
            prim->color[2].g = level;
            prim->color[3].g = level;
            level = def->color.b * flash / 255;
            prim->color[0].b = level;
            prim->color[1].b = level;
            prim->color[2].b = level;
            prim->color[3].b = level;
            letter->frame++;
            if (letter->frame == 16) {
                letter->frame = 0;
                letter->unk0 = 3;
            }
            break;
        case 3:
        case 5:
            break;
        case 4:
            outFade = func_0057B800(letter->frame);
            scale = func_0057B790(letter->frame);
            def = &D_005C7170[i];
            prim = (WinQuadPrim *)B3D_Get2DDrawPrim(i + 0x2BC);
            prim->unk8 |= 1;
            outLevel = def->color.r * outFade / 255;
            prim->color[0].r = outLevel;
            prim->color[1].r = outLevel;
            prim->color[2].r = outLevel;
            prim->color[3].r = outLevel;
            outLevel = def->color.g * outFade / 255;
            prim->color[0].g = outLevel;
            prim->color[1].g = outLevel;
            prim->color[2].g = outLevel;
            prim->color[3].g = outLevel;
            outLevel = def->color.b * outFade / 255;
            prim->color[0].b = outLevel;
            prim->color[1].b = outLevel;
            prim->color[2].b = outLevel;
            prim->color[3].b = outLevel;
            outX = (f32)offX[i] * scale + (f32)baseX[i];
            outY = scale * -37.0f + 201.0f;
            prim->x[0] = outX;
            prim->y[0] = outY;
            prim->z[0] = 65535.0f;
            prim->x[2] = prim->x[1] = outX + (f32)D_005C7030[def->uvwh].w * scale;
            prim->y[1] = outY;
            prim->z[1] = 65535.0f;
            prim->y[3] = prim->y[2] = outY + (f32)D_005C7030[def->uvwh].h * scale;
            prim->x[3] = outX;
            prim->z[2] = 65535.0f;
            prim->z[3] = 65535.0f;
            prim->unkE = -def->prio - 0x58;
            letter->frame++;
            if (letter->frame == 16) {
                letter->frame = 0;
                letter->unk0 = 5;
            }
            break;
        }
    }
    if (work->unk2 < 0x80) {
        f4.bright = 0xFF;
        f4.unk1C = 1.0f;
        f4.alpha = work->unk2 * 240 / 127;
        f4.x = 0x100;
        f4.y = 0xE0;
        f4.prio = 0xA8;
        f4.data = D_005C7078;
        f4.primId = 0x2B3;
        WINCMN_DrawF4(&f4);
        work->unk2++;
    }
    return 0;
}
