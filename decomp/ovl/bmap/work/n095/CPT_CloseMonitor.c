#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptPart { u8 unk0; u8 unk1; u8 pad2[2]; u8 unk4; u8 unk5; u8 pad6[4]; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[2]; s16 unk16; s16 unk18; } CptPart;
typedef struct CptModelSlot { u8 state; u8 cameraKind; u8 pad2; u8 unk3; u8 unk4; u8 unk5; s16 unk6; s16 unk8; u8 padA[2]; s32 model; s32 subModel; s32 camParam0; s32 camParam1; u8 pad1C[4]; CptPart part[4]; } CptModelSlot;
typedef struct CptWork { u8 cameraOwner[8]; CptModelSlot slot[5]; } CptWork;
typedef struct CptCamera { u8 pad0[0x11]; s8 raster; s16 rasterId; u8 pad14[0xC]; u16 flags; u8 pad22[0x1A]; f32 viewX; } CptCamera;
extern Task *D_0063E248;
extern s32 D_005967C0[8];
extern void func_005596B0(CptPart *part, s32 instant);
/* code */
/* Closes the monitor window of cockpit slot `id`: frees its camera at once, or starts closing its four frame parts. */
void CPT_CloseMonitor(s32 id, s32 instant)
{
    CptWork *work;
    CptCamera *camera;
    s32 i;

    work = (CptWork *)D_0063E248->state;
    if (work->slot[id].state == 0) {
        for (i = 3; i < 8; i++) {
            if (id == work->cameraOwner[i]) {
                work->cameraOwner[i] = 0xFF;
                break;
            }
        }
    } else {
        for (i = 3; i < 8; i++) {
            if (id == work->cameraOwner[i]) {
                camera = B3D_GetCamera(D_005967C0[i]);
                camera->flags &= ~1;
                break;
            }
        }
        work->slot[id].state = 3;
        func_005596B0(&work->slot[id].part[0], instant);
        func_005596B0(&work->slot[id].part[1], instant);
        func_005596B0(&work->slot[id].part[2], instant);
        func_005596B0(&work->slot[id].part[3], instant);
        if (instant == 0) {
            work->slot[id].unk6 = 0;
        }
    }
}
