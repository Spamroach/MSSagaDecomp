#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecRgstCamera { s32 dataNo; s16 cameraNo; s8 kind; s8 unk7; s8 loaded; s8 unk9; u8 padA[2]; } SecRgstCamera;
typedef struct SecCameraData { s16 dataNo; s8 kind; s8 unk3; B3dV3d pos; f32 quatX; f32 quatY; f32 quatZ; f32 quatW; f32 fov; s16 nearClip; s16 farClip; s16 frames; u8 pad2A[2]; } SecCameraData;
extern SecCameraData D_0059EAB8[];
extern SecRgstCamera D_005ED040[20];
extern Task *D_005ED028;
extern void func_005701F0(Task *task);
/* code */
/* Registers a random battle-end camera of the given kind (8 or 9) in slot 0 and starts the camera-data loader task. */
void SEC_LoadSentoEndCamera(u8 kind)
{
    s32 cameraNo;
    u32 rnd;
    Task *task;

    switch (kind) {
    case 8:
        rnd = (RND_Godo0() >> 8) * 3 >> 24;
        cameraNo = rnd + 0x55;
        D_005ED040[0].kind = kind;
        D_005ED040[0].unk7 = -1;
        D_005ED040[0].dataNo = D_0059EAB8[cameraNo].dataNo;
        D_005ED040[0].cameraNo = cameraNo;
        D_005ED040[0].unk9 = 0;
        D_005ED040[0].loaded = 0;
        break;
    case 9:
        rnd = (RND_Godo0() >> 8) * 2 >> 24;
        cameraNo = rnd + 0x58;
        D_005ED040[0].kind = kind;
        D_005ED040[0].unk7 = -1;
        D_005ED040[0].dataNo = D_0059EAB8[cameraNo].dataNo;
        D_005ED040[0].cameraNo = cameraNo;
        D_005ED040[0].unk9 = 0;
        D_005ED040[0].loaded = 0;
        break;
    }
    if (D_005ED040[0].cameraNo != -1) {
        task = SYS_RgstTask(func_005701F0, 1, 0xFF);
        D_005ED028 = task;
        *task->state = 0;
    }
}
