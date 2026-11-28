#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfColor { u8 r; u8 g; u8 b; u8 a; } MsfColor;
typedef struct MsfFormPart { u8 pad0[0x15]; u8 alpha; u8 pad16[6]; } MsfFormPart;
typedef struct MsfSprite { u8 pad0[8]; u16 unk8; s16 unkA; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; MsfColor colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 texture; u8 pad9A[2]; } MsfSprite;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; u8 pad14[8]; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; MsfColor *colors; u32 flags; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 padA; s16 width; s16 height; } MsfForm;
typedef struct MsfMsgAnim { s8 type; u8 unk1; u8 pad2[2]; s32 unk4; MsfForm *form; MsfForm local; s16 unk1C; s16 unk1E; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurMesh { u8 pad0[0x60]; MsfColor *colors; } MsfPgcurMesh;
typedef struct MsfPgcurObj { MsfFormPart *parts; MsfPgcurMesh *mesh; } MsfPgcurObj;
typedef struct MsfPgcurAnim { s32 unk0; s8 type; u8 unk5; u8 pad6[2]; MsfColor color; s32 unkC; MsfPgcurObj *obj; MsfForm local; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgContext { s32 msg; s32 unk4; void *list[4]; s32 listCount; void *insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 pad34[8]; s16 x; s16 y; s16 w; s16 h; u8 pad44[2]; s16 lines; f32 unk48; u8 pad4C[0x20]; f32 unk6C; u8 pad70[0x16]; s16 lineGap; s16 unk88; s16 unk8A; u8 pad8C[0xA]; u16 fontW; u16 fontH; u16 fontWAS; u8 pad9C[8]; u8 *unkA4; u8 padA8[4]; s16 unkAC; u8 padAE[0x5A]; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; u8 pad114[4]; char colorTag[0x13]; u8 pad12B[0x38]; char colorTag2[0x10]; char colorTag3[0x11]; u32 attr; s16 unk188; s16 unk18A; u8 pad18C[0xC]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; u8 pad1AC[0x1C]; u8 font; u8 pad1C9[3]; u8 spaceX; u8 spaceY; u8 tabSize; u8 pad1CF; u8 unk1D0; u8 pad1D1[0x37]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
typedef s32 (*MsfInsertCallBack)(s32 msg, s32 text, s32 code, s32 index, u8 **out);
extern s32 func_00569710(MsfMsgContext *ctx, s32 code);
/* code */
/* Advances the column and pixel width counters past one character (or a tab); returns the character's width. */
s32 func_005687D0(MsfMsgContext *ctx, u8 *text, s32 printable, s32 len, s32 *column, s32 *width)
{
    s32 charWidth;
    s32 cells;

    charWidth = 0;
    if (printable != 0) {
        if (ctx->attr & 0x40000) {
            charWidth = func_00569710(ctx, (len == 1) ? text[0] : ((text[0] << 8) | text[1]));
        } else {
            if (len == 1 && printable == 1) {
                if (text[0] == ' ') {
                    charWidth = ctx->spaceX;
                }
                if (ctx->attr & 0x01000000) {
                    len = 2;
                    if (text[0] == ' ') {
                        charWidth = ctx->spaceY;
                    }
                }
            } else if (((text[0] << 8) | text[1]) == 0x8140) {
                charWidth = ctx->spaceY;
            }
            if (charWidth == 0) {
                charWidth = len * ctx->fontWAS;
            }
        }
        *width += charWidth;
        *column += len;
    } else if (text[0] == '\t') {
        if (ctx->attr & 0x40000) {
            cells = (s32)((f32)*width / (f32)ctx->spaceX + 0.5f);
            *width = ctx->spaceX * (cells + (ctx->tabSize - cells % ctx->tabSize));
        }
        *column = (*column / 4) * 4 + 4;
    }
    return charWidth;
}
