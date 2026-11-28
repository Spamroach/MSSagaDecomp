#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecRgstCamera { s32 dataNo; s16 cameraNo; s8 kind; s8 unk7; s8 loaded; s8 unk9; u8 padA[2]; } SecRgstCamera;
extern SecRgstCamera D_005ED040[20];
extern Task *D_005ED028;
extern void func_005701F0(Task *task);
/* code */
/* Starts the camera-data loader task if any registered slot has camera data to load. */
void SEC_StartLoadCameraData(void)
{
    s32 i;
    s32 found;
    Task *task;

    found = 0;
    for (i = 0; i < 20; i++) {
        if (D_005ED040[i].cameraNo != -1 && D_005ED040[i].dataNo != -1) {
            found = 1;
            break;
        }
    }
    if (found == 1) {
        task = SYS_RgstTask(func_005701F0, 1, 0xFF);
        D_005ED028 = task;
        *task->state = 0;
    }
}
