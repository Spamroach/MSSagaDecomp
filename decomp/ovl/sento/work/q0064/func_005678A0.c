#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfMsgAnim { s8 type; s8 unk1; s8 phase; u8 pad3; s32 (*unk4)(s32 msg, s32 phase, s32 result); MsfForm *form; MsfForm local; s16 unk1C; s16 unk1E; f32 fade; } MsfMsgAnim;
typedef struct MsfMsgContext { s32 msg; s32 unk4; void *list[4]; s32 listCount; void *insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 pad34[8]; s16 x; s16 y; s16 w; s16 h; u8 pad44[2]; s16 lines; f32 unk48; f32 speed; s16 unk50; u8 unk52; u8 unk53; f32 fade; s32 unk58[4]; s16 unk68; u8 pad6A[2]; f32 unk6C; f32 fadeIn; u8 pad74[4]; s32 unk78; u8 pad7C[8]; s16 unk84; s16 lineGap; s16 unk88; s16 unk8A; u8 unk8C; u8 pad8D[9]; u16 fontW; u16 fontH; u16 fontWAS; s16 unk9C; s16 unk9E; s16 unkA0; s16 unkA2; u8 *unkA4; s32 unkA8; s16 unkAC; u8 padAE[0x50]; s16 unkFE; s16 unk100; u8 pad102[6]; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; u8 pad114[4]; char colorTag[0x13]; u8 pad12B[0x38]; char colorTag2[0x10]; char colorTag3[0x11]; u32 attr; s16 unk188; s16 unk18A; u8 pad18C[0xC]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; s16 unk1AC; u8 pad1AE[0x1A]; u8 font; u8 pad1C9[3]; u8 spaceX; u8 spaceY; u8 tabSize; u8 pad1CF; u8 unk1D0; u8 pad1D1[0x37]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
extern s32 func_0056AC28(MsfMsgContext *ctx);
/* code */
/* Steps the open/close animation of a message window; returns 1 while its text may be output. */
s32 func_005678A0(MsfMsgContext *ctx)
{
    MsfMsgAnim *anim = &ctx->anim;
    s32 result = 1;

    if ((ctx->flags & 0x200) && anim->phase == 1) {
        anim->phase = 2;
    }
    if (anim->type != -1 && (s32)ctx->attr >= 0 && anim->unk1 == 0) {
        result = func_0056AC28(ctx);
    }
    if (anim->unk4 != NULL) {
        result = anim->unk4(ctx->msg, anim->phase, result);
    }
    if (anim->phase == 0) {
        anim->phase = 1;
    }
    if (result == 1 && (ctx->flags & 0x200)) {
        MSF_MsgOff(ctx->msg);
        result = 0;
    }
    return result;
}
