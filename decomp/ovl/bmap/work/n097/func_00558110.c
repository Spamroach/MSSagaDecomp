#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptPart { u8 unk0; u8 unk1; u8 pad2[2]; u8 unk4; u8 unk5; u8 pad6[4]; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[2]; s16 unk16; s16 unk18; } CptPart;
typedef struct CptModelSlot { u8 state; u8 cameraKind; u8 pad2; u8 unk3; s8 unk4; u8 unk5; s16 unk6; s16 unk8; u8 padA[2]; s32 model; s32 subModel; s32 camParam0; s32 camParam1; u8 pad1C[4]; CptPart part[4]; } CptModelSlot;
typedef struct CptWork { u8 cameraOwner[8]; CptModelSlot slot[5]; } CptWork;
extern Task *D_0063E248;
extern s32 D_00596C2C;
extern s32 D_00596C30;
extern s32 D_00596C34;
extern s32 D_00596C38;
extern s32 D_00596C3C;
extern s32 D_00596C40;
extern void FMAP_setLocateModelXYZ(s16 id, f32 x, f32 y, f32 z);
/* code */
/* Shakes cockpit model slot `id`: a strong random shake while its counter is positive, a weaker one while it counts back up. */
void func_00558110(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    work = (CptWork *)D_0063E248->state;
    if (work->slot[id].unk8 == 0) {
        work->slot[id].unk8 = -12;
        D_00596C38 = 5000;
        D_00596C3C = 10000;
        D_00596C40 = 5000;
    }
    if (work->slot[id].unk8 > 0) {
        halfX = D_00596C2C / 200000.0f;
        halfZ = D_00596C34 / 200000.0f;
        x = (RND_Godo0() % D_00596C2C) / 100000.0f - halfX;
        y = (RND_Godo0() % D_00596C30) / 100000.0f * work->slot[id].unk4;
        z = (RND_Godo0() % D_00596C34) / 100000.0f - halfZ;
        FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
        FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
        work->slot[id].unk4 *= -1;
        if (--work->slot[id].unk8 == 0) {
            work->slot[id].unk8 = 0xFFFE - (RND_Godo0() & 7);
            D_00596C38 = 2500;
            D_00596C3C = 5000;
            D_00596C40 = 2500;
        }
    } else {
        halfX = D_00596C38 / 200000.0f;
        halfZ = D_00596C40 / 200000.0f;
        x = (RND_Godo0() % D_00596C38) / 100000.0f - halfX;
        y = (RND_Godo0() % D_00596C3C) / 100000.0f * work->slot[id].unk4;
        z = (RND_Godo0() % D_00596C40) / 100000.0f - halfZ;
        FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
        FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
        work->slot[id].unk4 *= -1;
        if (++work->slot[id].unk8 == 0) {
            work->slot[id].unk8 = (RND_Godo0() & 0x3F) + 60;
        }
    }
}
