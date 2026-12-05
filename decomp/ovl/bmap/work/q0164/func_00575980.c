#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* Shared message structs with the text-output state (phases, speed stack, reveal counters, marks) named. */
typedef struct MsfMsgAnim { s8 state; s8 unk1; s8 phase; u8 pad3; void *callback; MsfForm *form; MsfForm local; u8 pad1C[4]; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurAnim { u8 pad0[6]; s8 phase; u8 pad7[9]; MsfPgcurObj *obj; u8 pad14[0x10]; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgContext { s32 msg; s32 camera; void *list[4]; s32 listCount; void *insertCallBack; void (*selectCallBack)(s32 msg, s32 text, s32 index); void (*soundCallBack)(s32 msg, s32 text, u16 code, s32 on); void (*pakCallBack)(s32 msg, s32 text, u8 code); u32 flags; s32 text; u8 *textTop; u8 *textPtr; s16 baseX; s16 baseY; s16 offsetX; s16 offsetY; u8 pad44[2]; s16 unk46; f32 unk48; f32 speed; u16 unk50; s8 unk52; s8 unk53; f32 fade; f32 speedStack[4]; s16 unk68; u8 pad6A[2]; f32 curSpeed; f32 fadeIn; f32 fadeOut; f32 unk78; s16 autoTrigger[2][2]; s16 unk84; s16 lineGap; s16 unk88; s16 unk8A; s8 unk8C; s8 unk8D[9]; u8 pad96[2]; u16 lineHeight; u8 pad9A[2]; s16 unk9C; s16 unk9E; s16 unkA0; s16 unkA2; u8 *unkA4; u8 *unkA8; s16 unkAC; MsfMsgMark marks[20]; s16 markCount; s16 unk100; u8 pad102[2]; u8 *unk104; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; s32 unk114; union { char colorTag[0x10]; struct { char pad118[4]; char spkTag[8]; }; }; char savedText[0x3B]; char colorTag2[0x10]; u8 pad173[0x11]; u32 attr; s16 unk188; s16 unk18A; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u16 regionFlag; u8 pad196[0xE]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; s16 unk1AC; u8 pad1AE[0x1E]; s8 spaceX; s8 spaceY; u8 pad1CE[2]; union { u8 unk1D0; u16 priority; }; u8 pad1D2[2]; u16 unk1D4; u8 pad1D6[0xA]; MsfColor color; s32 trigger[9]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
extern void func_00575A50(MsfMsgContext *ctx);
extern void func_00577E58(MsfMsgContext *ctx);
extern s32 func_00575EB0(MsfMsgContext *ctx);
extern void func_00575F90(MsfMsgContext *ctx);
extern void func_00578BB0(MsfMsgContext *ctx);
/* code */
/* Message system task: starts pending texts and runs the window animation and text output of each window. */
void func_00575980(Task *task)
{
    MsfMsgContext *ctx = D_0059ABC8;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (ctx->msg >= 0) {
            if (ctx->flags & 0x80000000) {
                ctx->flags &= 0x7FFFFFFF;
                func_00575A50(ctx);
            }
            if ((ctx->flags & 0x40000000) && func_00575EB0(ctx) == 1) {
                func_00575F90(ctx);
                func_00578BB0(ctx);
                func_00577E58(ctx);
            }
            ctx->unk114 = 0;
        }
        ctx++;
    }
}
