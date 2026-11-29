#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfMsgContext { s32 msg; s32 unk4; void *list[4]; s32 listCount; void *insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 *textTop; u8 *textPtr; s16 x; s16 y; s16 w; s16 h; u8 pad44[2]; s16 lines; f32 unk48; u8 pad4C[0x20]; f32 unk6C; f32 fadeIn; f32 fadeOut; u8 pad78[0xE]; s16 lineGap; s16 unk88; s16 unk8A; u8 pad8C[0xA]; u16 fontW; u16 fontH; u16 fontWAS; u8 pad9C[8]; u8 *unkA4; u8 padA8[4]; s16 unkAC; u8 padAE[0x5A]; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; s32 unk114; char colorTag[0x13]; u8 pad12B[0x38]; char colorTag2[0x10]; char colorTag3[0x11]; u32 attr; s16 unk188; s16 unk18A; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u16 regionFlag; u8 pad196[2]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; u8 pad1AC[0x1C]; u8 font; u8 pad1C9[3]; u8 spaceX; u8 spaceY; u8 tabSize; u8 pad1CF; u8 unk1D0; u8 pad1D1[0x37]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
/* code */
/* Sets the fade-in or fade-out time of message window `msg` (0 turns that fade off). */
s32 MSF_MsgSetFade(s32 msg, s32 fadeIn, f32 time)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);

    if (ctx == 0) {
        return 0;
    }
    if (fadeIn) {
        ctx->fadeIn = time;
        if (time != 0.0f) {
            ctx->attr |= 0x8000;
        } else {
            ctx->attr &= 0xFFFF7FFF;
        }
    } else {
        ctx->fadeOut = time;
        if (time != 0.0f) {
            ctx->attr |= 0x4000;
        } else {
            ctx->attr &= 0xFFFFBFFF;
        }
    }
    return 1;
}
