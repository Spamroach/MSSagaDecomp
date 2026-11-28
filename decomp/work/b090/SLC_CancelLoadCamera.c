#include "common.h"
#include "game_decls.h"
/* decls */
extern Task *D_004EFB20;
/* code */
/* Cancels a pending camera load: aborts the disc read and deletes the loader task. */
void SLC_CancelLoadCamera(void)
{
    if (D_004EFB20 != NULL) {
        SlcCameraLoadWork *work = (SlcCameraLoadWork *)D_004EFB20->state;
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
        }
        SYS_DelTask(D_004EFB20);
        D_004EFB20 = NULL;
    }
}
