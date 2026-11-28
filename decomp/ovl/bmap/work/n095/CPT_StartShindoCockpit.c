#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptPart { u8 unk0; u8 unk1; u8 pad2[2]; u8 unk4; u8 unk5; u8 pad6[4]; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[2]; s16 unk16; s16 unk18; } CptPart;
typedef struct CptModelSlot { u8 state; u8 cameraKind; u8 pad2; u8 unk3; u8 unk4; u8 unk5; s16 unk6; s16 unk8; u8 padA[2]; s32 model; s32 subModel; s32 camParam0; s32 camParam1; u8 pad1C[4]; CptPart part[4]; } CptModelSlot;
typedef struct CptWork { u8 cameraOwner[8]; CptModelSlot slot[5]; } CptWork;
extern Task *D_0063E248;
/* code */
/* Starts the shaking ("shindo") of the cockpit model in slot `id` with strength `power`. */
void CPT_StartShindoCockpit(s32 id, u8 power)
{
    CptWork *work;

    work = (CptWork *)D_0063E248->state;
    work->slot[id].unk5 = 1;
    work->slot[id].unk4 = 1;
    work->slot[id].unk8 = 0;
    work->slot[id].unk3 = power;
}
