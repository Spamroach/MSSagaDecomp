#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsfPgcurAnim { s32 unk0; s8 type; u8 pad5[0xB]; MsfPgcurObj *obj; u8 pad14[0x10]; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgContext { s32 msg; s32 camera; void *list[4]; s32 listCount; void *insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 pad34[8]; s16 baseX; s16 baseY; s16 offsetX; s16 offsetY; u8 pad44[2]; s16 unk46; f32 unk48; f32 speed; u8 pad50[0x1C]; f32 curSpeed; f32 fadeIn; f32 fadeOut; u8 pad78[4]; s16 autoTrigger[2][2]; u8 pad84[2]; s16 lineGap; s16 unk88; s16 unk8A; u8 pad8C[0xC]; u16 lineHeight; u16 fontWAS; u8 pad9C[8]; u8 *unkA4; u8 padA8[4]; s16 unkAC; u8 padAE[0x5A]; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; u8 pad114[8]; char spkTag[8]; u8 pad124[0x60]; u32 attr; s16 unk188; s16 unk18A; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u16 regionFlag; u8 pad196[0xE]; s16 posX; s16 posY; u16 unk1A8; u8 pad1AA[0x1E]; u8 font; u8 pad1C9[3]; s8 spaceX; s8 spaceY; u8 tabSize; u8 pad1CF; union { u8 unk1D0; u16 priority; }; u8 pad1D2[2]; u16 unk1D4; u8 pad1D6[0xA]; MsfColor color; s32 trigger[9]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
/* code */
/* Width in pixels of one character code (ASCII/kana or Shift-JIS) in the message's font, minus its kerning. */
s32 func_00577D20(MsfMsgContext *ctx, s32 code)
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
            width = (u8)ctx->spaceX;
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
            width = (u8)ctx->spaceY;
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
