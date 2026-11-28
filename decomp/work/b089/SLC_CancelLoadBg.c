#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SlcBgFile { u16 fileId; u16 unk2; } __attribute__((aligned(4))) SlcBgFile;
typedef struct SlcBgLoadState { SlcBgFile file; s8 step; s8 readId; s8 build; } SlcBgLoadState;
extern s32 DISC_ReadCancel(s8 readId);
extern Task *D_004EFB10;
/* code */
/* Cancels a background load in progress: aborts the disc read and deletes the loader task. */
void SLC_CancelLoadBg(void)
{
    if (D_004EFB10 != 0) {
        SlcBgLoadState *state = (SlcBgLoadState *)D_004EFB10->state;
        if (state->readId != -1) {
            DISC_ReadCancel(state->readId);
        }
        SYS_DelTask(D_004EFB10);
        D_004EFB10 = 0;
    }
}
