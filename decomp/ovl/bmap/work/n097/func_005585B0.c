#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptPart { u8 unk0; u8 unk1; u8 pad2[2]; u8 unk4; u8 unk5; u8 pad6[4]; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[2]; s16 unk16; s16 unk18; } CptPart;
typedef struct CptModelSlot { u8 state; u8 cameraKind; u8 pad2; u8 unk3; s8 unk4; u8 unk5; s16 unk6; s16 unk8; u8 padA[2]; s32 model; s32 subModel; s32 camParam0; s32 camParam1; u8 pad1C[4]; CptPart part[4]; } CptModelSlot;
typedef struct CptWork { u8 cameraOwner[8]; CptModelSlot slot[5]; } CptWork;
extern Task *D_0063E248;
extern s32 D_00596C44;
extern s32 D_00596C48;
extern s32 D_00596C4C;
extern void FMAP_setLocateModelXYZ(s16 id, f32 x, f32 y, f32 z);
/* code */
/* Shakes cockpit model slot `id` with a random offset whose range grows by 20% per frame for the first 16 frames. */
void func_005585B0(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    work = (CptWork *)D_0063E248->state;
    if (work->slot[id].unk8 == 0) {
        D_00596C44 = 100;
        D_00596C48 = 500;
        D_00596C4C = 100;
    }
    halfX = D_00596C44 / 200000.0f;
    halfZ = D_00596C4C / 200000.0f;
    x = (RND_Godo0() % D_00596C44) / 100000.0f - halfX;
    y = (RND_Godo0() % D_00596C48) / 100000.0f * work->slot[id].unk4;
    z = (RND_Godo0() % D_00596C4C) / 100000.0f - halfZ;
    FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
    work->slot[id].unk4 *= -1;
    if (work->slot[id].unk8 < 16) {
        D_00596C44 = D_00596C44 * 1.2f;
        D_00596C48 = D_00596C48 * 1.2f;
        D_00596C4C = D_00596C4C * 1.2f;
        work->slot[id].unk8++;
    }
}
