#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecRgstCamera { s32 dataNo; s16 cameraNo; s8 kind; s8 unk7; s8 loaded; s8 unk9; u8 padA[2]; } SecRgstCamera;
extern s32 D_005ED038;
/* code */
/* Camera-data loader task: queues the data file of every registered camera, waits until all of them are read, then removes itself. */
void func_005701F0(Task *task)
{
    u8 *state;
    s32 i;
    s32 found;

    state = task->state;
    switch (*state) {
    case 0:
        for (i = 0; i < 20; i++) {
            if (D_005ED040[i].cameraNo != -1 && D_005ED040[i].dataNo != -1 && D_005ED040[i].unk7 == -1) {
                D_005ED040[i].unk7 = _DISC_RegistReadFile(D_005ED040[i].dataNo, 4, 0xFFFFFFFF);
            }
        }
        *state = 1;
        break;
    case 1:
        for (i = 0; i < 20; i++) {
            if (D_005ED040[i].cameraNo != -1 && D_005ED040[i].dataNo != -1 && D_005ED040[i].unk7 != -1 &&
                D_005ED040[i].loaded == 0) {
                if (DISC_ReadEndChk(D_005ED040[i].unk7) == 1) {
                    D_005ED040[i].loaded = 1;
                }
            }
        }
        found = 0;
        for (i = 0; i < 20; i++) {
            if (D_005ED040[i].cameraNo != -1 && D_005ED040[i].dataNo != -1 && D_005ED040[i].loaded == 0) {
                found = 1;
                break;
            }
        }
        if (found == 1) {
            break;
        }
        found = 0;
        for (i = 0; i < 20; i++) {
            if (D_005ED040[i].cameraNo != -1 && D_005ED040[i].dataNo != -1 && D_005ED040[i].unk7 == -1) {
                found = 1;
                break;
            }
        }
        if (found == 1) {
            *state = 0;
        } else {
            SYS_DelTask(task);
            D_005ED028 = NULL;
            D_005ED038 = 1;
        }
        break;
    }
}
