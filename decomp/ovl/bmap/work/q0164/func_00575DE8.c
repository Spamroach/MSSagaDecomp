#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* Shared message structs with the text-output state (phases, speed stack, reveal counters, marks) named. */
typedef struct MsfMsgAnim { s8 state; s8 unk1; s8 phase; u8 pad3; void *callback; MsfForm *form; MsfForm local; u8 pad1C[4]; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurAnim { u8 pad0[6]; s8 phase; u8 pad7[9]; MsfPgcurObj *obj; u8 pad14[0x10]; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgContext { s32 msg; s32 camera; void *list[4]; s32 listCount; void *insertCallBack; void (*selectCallBack)(s32 msg, s32 text, s32 index); void (*soundCallBack)(s32 msg, s32 text, u16 code, s32 on); void (*pakCallBack)(s32 msg, s32 text, u8 code); u32 flags; s32 text; u8 *textTop; u8 *textPtr; s16 baseX; s16 baseY; s16 offsetX; s16 offsetY; u8 pad44[2]; s16 unk46; f32 unk48; f32 speed; u16 unk50; s8 unk52; s8 unk53; f32 fade; f32 speedStack[4]; s16 unk68; u8 pad6A[2]; f32 curSpeed; f32 fadeIn; f32 fadeOut; f32 unk78; s16 autoTrigger[2][2]; s16 unk84; s16 lineGap; s16 unk88; s16 unk8A; s8 unk8C; s8 unk8D[9]; u8 pad96[2]; u16 lineHeight; u8 pad9A[2]; s16 unk9C; s16 unk9E; s16 unkA0; s16 unkA2; u8 *unkA4; u8 *unkA8; s16 unkAC; MsfMsgMark marks[20]; s16 markCount; s16 unk100; u8 pad102[2]; u8 *unk104; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; s32 unk114; union { char colorTag[0x10]; struct { char pad118[4]; char spkTag[8]; }; }; char savedText[0x3B]; char colorTag2[0x10]; u8 pad173[0x11]; u32 attr; s16 unk188; s16 unk18A; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u16 regionFlag; u8 pad196[0xE]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; s16 unk1AC; u8 pad1AE[0x1E]; s8 spaceX; s8 spaceY; u8 pad1CE[2]; union { u8 unk1D0; u16 priority; }; u8 pad1D2[2]; u16 unk1D4; u8 pad1D6[0xA]; MsfColor color; s32 trigger[9]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
/* code */
/* Resets the text output state of a message context; `reset` also restarts speed, fade and timers. */
void func_00575DE8(MsfMsgContext *ctx, s32 reset)
{
    s32 i;

    ctx->unk1AC = 0;
    ctx->flags &= 0xC2000080;
    ctx->unk50 = 0;
    ctx->unk52 = 0;
    if (reset) {
        ctx->speed = ctx->curSpeed;
        ctx->flags &= ~0x80;
        ctx->fade = ctx->fadeIn;
        ctx->unk53 = 0;
        ctx->unk78 = 0;
        for (i = 3; i >= 0; i--) {
            ctx->speedStack[i] = 0;
        }
        ctx->unk68 = 0;
    }
    ctx->unk48 = 0;
    if (ctx->speed < 1.0f) {
        ctx->unk48 = 1.0f;
    }
    ctx->unk84 = -1;
    ctx->unk88 = 0;
    ctx->unk100 = 0;
    ctx->unk9C = 0;
    ctx->unk9E = 0;
    ctx->unkA0 = 0;
    ctx->unkA2 = 0;
    ctx->markCount = 0;
    ctx->unk8C = 0;
    ctx->unkA8 = 0;
}
