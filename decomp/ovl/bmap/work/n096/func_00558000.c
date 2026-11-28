#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptPart { u8 unk0; u8 unk1; u8 pad2[2]; u8 unk4; u8 unk5; u8 pad6[4]; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[2]; s16 unk16; s16 unk18; } CptPart;
typedef struct CptModelSlot { u8 state; u8 cameraKind; u8 pad2; u8 unk3; s8 unk4; u8 unk5; s16 unk6; s16 unk8; u8 padA[2]; s32 model; s32 subModel; s32 camParam0; s32 camParam1; f32 unk1C; CptPart part[4]; } CptModelSlot;
typedef struct CptWork { u8 cameraOwner[8]; CptModelSlot slot[5]; } CptWork;
extern Task *D_0063E248;
extern f32 D_00596C20;
extern s32 D_00596C24;
extern f32 D_00596C28;
extern void FMAP_setLocateModelXYZ(s16 id, f32 x, f32 y, f32 z);
/* code */
/* Vertical cockpit shake of model slot `id`: a decaying up/down bounce that restarts every D_00596C24 frames. */
void func_00558000(s32 id)
{
    CptWork *work;
    f32 y;

    work = (CptWork *)D_0063E248->state;
    if (work->slot[id].unk8 == 0) {
        work->slot[id].unk1C = D_00596C20;
        SNDDRV_StartSound(0x10C);
    }
    y = work->slot[id].unk1C * work->slot[id].unk4;
    work->slot[id].unk1C = work->slot[id].unk1C / D_00596C28;
    FMAP_setLocateModelXYZ(work->slot[id].model, 0.0f, y, 0.0f);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, 0.0f, y, 0.0f);
    if (++work->slot[id].unk8 == D_00596C24) {
        work->slot[id].unk8 = 0;
    }
    work->slot[id].unk4 *= -1;
}
