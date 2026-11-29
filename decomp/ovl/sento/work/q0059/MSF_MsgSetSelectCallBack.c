#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfMsgContext { s32 msg; s32 unk4; void *list[4]; s32 listCount; void *insertCallBack; void *selectCallBack; void *soundCallBack; void *pakCallBack; u32 flags; s32 text; u8 pad34[8]; s16 x; s16 y; s16 w; s16 h; u8 pad44[2]; s16 lines; f32 unk48; u8 pad4C[0x20]; f32 unk6C; u8 pad70[0x16]; s16 lineGap; s16 unk88; s16 unk8A; u8 pad8C[0xA]; u16 fontW; u16 fontH; u16 fontWAS; u8 pad9C[8]; u8 *unkA4; u8 padA8[4]; s16 unkAC; u8 padAE[0x5A]; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; u8 pad114[4]; char colorTag[0x13]; u8 pad12B[0x38]; char colorTag2[0x10]; char colorTag3[0x11]; u32 attr; s16 unk188; s16 unk18A; u8 pad18C[0xC]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; u8 pad1AC[0x1C]; u8 font; u8 pad1C9[3]; u8 spaceX; u8 spaceY; u8 tabSize; u8 pad1CF; u8 unk1D0; u8 pad1D1[0x37]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
extern s32 MSF_MsgSetSelectCallBack(s32 id, void *func);
extern s32 MSF_MsgSetSoundCallBack(s32 id, void *func);
extern s32 MSF_MsgSetPakCallBack(s32 id, void *func);
/* code */
/* Sets the choice selection callback of a message window; returns 0 if the window does not exist. */
s32 MSF_MsgSetSelectCallBack(s32 id, void *func)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(id);
    if (ctx == NULL) {
        return 0;
    }
    ctx->selectCallBack = func;
    return 1;
}
