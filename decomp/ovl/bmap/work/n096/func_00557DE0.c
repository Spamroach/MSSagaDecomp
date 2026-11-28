#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptPart { u8 unk0; u8 unk1; u8 pad2[2]; u8 unk4; u8 unk5; u8 pad6[4]; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[2]; s16 unk16; s16 unk18; } CptPart;
typedef struct CptModelSlot { u8 state; u8 cameraKind; u8 pad2; u8 unk3; s8 unk4; u8 unk5; s16 unk6; s16 unk8; u8 padA[2]; s32 model; s32 subModel; s32 camParam0; s32 camParam1; f32 unk1C; CptPart part[4]; } CptModelSlot;
typedef struct CptWork { u8 cameraOwner[8]; CptModelSlot slot[5]; } CptWork;
extern Task *D_0063E248;
extern s32 D_00596C14;
extern s32 D_00596C18;
extern s32 D_00596C1C;
extern void FMAP_setLocateModelXYZ(s16 id, f32 x, f32 y, f32 z);
/* code */
/* Random cockpit shake of model slot `id`: moves both models to a random offset, flipping the vertical sign each frame. */
void func_00557DE0(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    halfX = D_00596C14 / 200000.0f;
    halfZ = D_00596C1C / 200000.0f;
    work = (CptWork *)D_0063E248->state;
    x = (RND_Godo0() % D_00596C14) / 100000.0f - halfX;
    y = (RND_Godo0() % D_00596C18) / 100000.0f * work->slot[id].unk4;
    z = (RND_Godo0() % D_00596C1C) / 100000.0f - halfZ;
    FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
    work->slot[id].unk4 *= -1;
}
