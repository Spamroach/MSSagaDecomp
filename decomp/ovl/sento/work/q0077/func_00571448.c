#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecVibrationWork { B3dV3d basePos; B3dV3d amplitude; B3dV3d decay; s16 frames; s16 count; s8 signX; s8 signY; s8 signZ; u8 pad2B; } SecVibrationWork;
extern Task *D_005ED030;
extern void func_00571448(Task *task);
/* code */
/* Camera shake task: moves the camera around its remembered position with a decaying amplitude that flips every frame, then restores it and ends. */
void func_00571448(Task *task)
{
    SecVibrationWork *work = (SecVibrationWork *)task->state;
    SecCamera *camera;
    B3dV3d *pos;

    work->amplitude.x -= work->decay.x;
    work->amplitude.y -= work->decay.y;
    work->amplitude.z -= work->decay.z;
    camera = B3D_GetCamera(3);
    pos = &camera->matrix->pos;
    if (!(work->count & 1)) {
        if (work->signX == 0) {
            pos->x = work->basePos.x + work->amplitude.x;
        } else {
            pos->x = work->basePos.x - work->amplitude.x;
        }
        if (work->signY == 0) {
            pos->y = work->basePos.y + work->amplitude.y;
        } else {
            pos->y = work->basePos.y - work->amplitude.y;
        }
        if (work->signZ == 0) {
            pos->z = work->basePos.z + work->amplitude.z;
        } else {
            pos->z = work->basePos.z - work->amplitude.z;
        }
    } else {
        if (work->signX == 0) {
            pos->x = work->basePos.x - work->amplitude.x;
        } else {
            pos->x = work->basePos.x + work->amplitude.x;
        }
        if (work->signY == 0) {
            pos->y = work->basePos.y - work->amplitude.y;
        } else {
            pos->y = work->basePos.y + work->amplitude.y;
        }
        if (work->signZ == 0) {
            pos->z = work->basePos.z - work->amplitude.z;
        } else {
            pos->z = work->basePos.z + work->amplitude.z;
        }
    }
    work->count++;
    if (work->count >= work->frames) {
        pos = &camera->matrix->pos;
        pos->x = work->basePos.x;
        pos->y = work->basePos.y;
        pos->z = work->basePos.z;
        SYS_DelTask(task);
        D_005ED030 = NULL;
    }
}
