#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptPart { u8 unk0; u8 unk1; u8 pad2[2]; u8 unk4; u8 unk5; u8 pad6[4]; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[2]; s16 unk16; s16 unk18; } CptPart;
typedef struct CptModelSlot { u8 state; u8 cameraKind; u8 pad2; u8 unk3; u8 unk4; u8 unk5; s16 unk6; s16 unk8; u8 padA[2]; s32 model; s32 subModel; s32 camParam0; s32 camParam1; u8 pad1C[4]; CptPart part[4]; } CptModelSlot;
typedef struct CptWork { u8 cameraOwner[8]; CptModelSlot slot[5]; } CptWork;
extern Task *D_0063E248;
extern s32 D_005967E0[8];
extern void func_0055A4E0(CptPart *part, s32 kind);
/* code */
/* Opens monitor window `kind` for cockpit slot `id`: takes a free monitor camera and sets up its four frame parts. */
void CPT_OpenMonitor(s32 id, s32 kind, s32 instant)
{
    u8 partSide[4] = { 0, 1, 0, 1 };
    u8 partType[4] = { 3, 3, 2, 2 };
    CptWork *work;
    CptPart *part;
    s32 cam;
    s32 i;

    work = (CptWork *)D_0063E248->state;
    work->slot[id].state = 0;
    work->slot[id].cameraKind = kind + 0xD;
    if (work->slot[id].cameraKind != 0x11) {
        for (i = 3; i < 8; i++) {
            if (work->cameraOwner[i] == 0xFF) {
                work->cameraOwner[i] = id;
                cam = i;
                break;
            }
        }
    } else {
        work->cameraOwner[7] = id;
        cam = 7;
    }
    if (instant == 0) {
        work->slot[id].unk6 = 8;
    } else {
        work->slot[id].unk6 = 0;
    }
    for (i = 0; i < 4; i++) {
        part = &work->slot[id].part[i];
        part->unk18 = D_005967E0[cam];
        part->unk0 = 1;
        part->unk5 = instant;
        part->unk4 = partSide[i];
        part->unk1 = partType[i];
        part->unk16 = 0xFF;
        part->unk12 = id * 16 + 0x27A + i * 4;
        func_0055A4E0(part, kind);
    }
}
