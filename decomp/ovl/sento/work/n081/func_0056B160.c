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
typedef struct MsfPgcurAnim { s32 unk0; s8 type; s8 unk5; s8 phase; u8 pad7; MsfColor color; s32 unkC; MsfPgcurObj *obj; MsfForm local; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfFadeMark { s16 pos; s16 delay; } MsfFadeMark;
typedef struct MsfMsgContext { s32 msg; s32 unk4; void *list[4]; s32 listCount; void *insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 pad34[4]; s32 unk38; s16 x; s16 y; s16 w; s16 h; u8 pad44[2]; s16 lines; u8 pad48[4]; f32 speed; u16 unk50; s8 unk52; u8 pad53; f32 unk54; u8 pad58[0x14]; f32 unk6C; u8 pad70[0x14]; s16 unk84; s16 lineGap; u16 unk88; s16 unk8A; s8 unk8C; s8 unk8D[9]; u16 fontW; u16 fontH; u16 fontWAS; s16 unk9C; u8 pad9E[2]; s16 unkA0; s16 unkA2; s32 unkA4; s32 unkA8; s16 unkAC; MsfFadeMark fadeMark[20]; s16 fadeMarkNum; s16 unk100; u8 pad102[0x16]; char colorTag[0x13]; u8 pad12B[0x38]; char colorTag2[0x10]; char colorTag3[0x11]; u32 attr; s16 unk188; s16 unk18A; u8 pad18C[0xC]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; u8 pad1AC[0x1C]; u8 font; u8 pad1C9[3]; u8 spaceX; u8 spaceY; u8 pad1CE[2]; u8 unk1D0; u8 pad1D1[0x37]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
/* code */
/* Select cursor animation: pulses the alpha of the cursor form's vertex colors along a cosine wave. */
void func_0056B160(MsfMsgContext *ctx, B3d2DDrawPrim *prim)
{
    MsfPgcurAnim *cur = &ctx->slcur;
    MsfColor *colors;
    s32 alpha;
    s32 i;

    switch (cur->phase) {
    case 0:
        cur->amp = 0x60;
        cur->speed = 0.09817475f;
        cur->frame = 0;
    case 1:
        alpha = (s32)(cur->amp - cur->amp * cosf(cur->speed * cur->frame++)) + 0x3F;
        for (i = 0; i < 4; i++) {
            ((MsfForm *)cur->obj)->elems->colors[i].a = alpha;
        }
        break;
    case 2:
        break;
    }
}
