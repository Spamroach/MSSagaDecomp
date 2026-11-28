#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CharFaceWork { u8 state; u8 pad1[3]; s32 unk4; s32 unk8; s32 readId; } CharFaceWork;
extern void CHARFACE_DelTexture(void);
extern void func_00516C20(Task *task);
extern Task *D_00586600;
/* code */
/* Starts (or restarts) loading of the character face textures: registers the loader task, cancels a pending read and resets the work. */
void CHARFACE_LoadStart(void)
{
    CharFaceWork *work;

    if (D_00586600 != NULL) {
        work = (CharFaceWork *)D_00586600->state;
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
        }
    } else {
        D_00586600 = SYS_RgstTask(func_00516C20, sizeof(CharFaceWork), 0xFF);
    }
    CHARFACE_DelTexture();
    work = (CharFaceWork *)D_00586600->state;
    work->unk4 = 0;
    work->state = 0;
    work->unk8 = -1;
    work->readId = -1;
}
