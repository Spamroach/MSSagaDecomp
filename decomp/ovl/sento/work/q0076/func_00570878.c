#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Camera task: advances the battle camera animation, switches the field of view on two frames of camera 0x107 and ends at the last frame. */
void func_00570878(Task *task)
{
    SecCameraTaskWork *work;
    SecCamera *camera;

    work = (SecCameraTaskWork *)task->state;
    camera = B3D_GetCamera(3);
    *(f32 *)&camera->unk2C += camera->animSpeed;
    if (work->cameraNo == 0x107) {
        work->step++;
        if (work->step == 61) {
            camera->unk3C = tan(0.13254903373122215);
            camera->unk40 = camera->unk3C / 1.3333334f;
        } else if (work->step == 131) {
            camera->unk3C = tan(0.4750088224411011);
            camera->unk40 = camera->unk3C / 1.3333334f;
        }
    }
    if (*(f32 *)&camera->unk2C >= camera->animDuration) {
        *(f32 *)&camera->unk2C = camera->animDuration;
        D_005ED034 = 1;
        SYS_DelTask(task);
        D_005ED02C = NULL;
    }
}
