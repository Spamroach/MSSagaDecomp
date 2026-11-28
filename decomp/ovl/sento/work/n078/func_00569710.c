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
typedef struct MsfMsgContext { s32 msg; s32 unk4; void *list[4]; s32 listCount; void *insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 pad34[8]; s16 x; s16 y; s16 w; s16 h; u8 pad44[2]; s16 lines; u8 pad48[0x24]; f32 unk6C; u8 pad70[0x16]; s16 lineGap; u8 pad88[0xE]; u16 fontW; u16 fontH; u16 fontWAS; u8 pad9C[0x10]; s16 unkAC; u8 padAE[0x6A]; char colorTag[0x13]; u8 pad12B[0x38]; char colorTag2[0x10]; char colorTag3[0x11]; u32 attr; s16 unk188; s16 unk18A; u8 pad18C[0xC]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; u8 pad1AC[0x1C]; u8 font; u8 pad1C9[3]; u8 spaceX; u8 spaceY; u8 pad1CE[2]; u8 unk1D0; u8 pad1D1[0x37]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
/* code */
/* Width in pixels of one character code (ASCII/kana or Shift-JIS) in the message's font, minus its kerning. */
s32 func_00569710(MsfMsgContext *ctx, s32 code)
{
    FsfFontInfo *font = FSF_GetCurrentImage(ctx->font)->info;
    u16 *table;
    u8 *kern;
    s32 width;

    if (!(code & 0xFF00)) {
        if (code < 0x80) {
            code -= 0x20;
        } else {
            code -= 0x40;
        }
        if (ctx->attr & 0x01000000) {
            code = FSA_as2sjtbl[code];
            goto shift_jis;
        }
        width = font->widthAS;
        if (code == 0x20) {
            width = ctx->spaceX;
        } else if (ctx->attr & 0x40000) {
            if (font->kernTableASOfs != 0) {
                kern = (u8 *)font + font->kernTableASOfs + code;
                width -= (*kern & 0xF) + (*kern >> 4);
            }
        }
    } else {
    shift_jis:
        width = font->widthSJ;
        if (code == 0x8140) {
            width = ctx->spaceY;
        } else if (ctx->attr & 0x40000) {
            if (font->kernTableSJOfs != 0) {
                table = (u16 *)((u8 *)font + font->kernTableSJOfs);
                code = FSF_BSearchSJ_asm(code, table + 1, table[0]);
                if (code >= 0) {
                    kern = (u8 *)table + (table[0] * 2 + 2) + code;
                    width -= (*kern & 0xF) + (*kern >> 4);
                }
            }
        }
    }
    return width;
}
