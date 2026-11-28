#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct PilotInfoWinWork { u8 state; u8 chara; u8 pad2[2]; s32 readId; s32 textures[3]; s32 prim; } PilotInfoWinWork;
extern Task *D_006C3AB0;
extern void func_0068A5C0(void);
/* code */
/* Closes the pilot info window: cancels the pending read, frees the textures and deletes the task. */
void SUBGAMEN_PilotInfoWinReset(void)
{
    PilotInfoWinWork *work;
    s32 i;

    if (D_006C3AB0 != NULL) {
        work = (PilotInfoWinWork *)D_006C3AB0->state;
        if (work->state != 0) {
            func_0068A5C0();
        }
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
            work->readId = -1;
        }
        for (i = 0; i < 3; i++) {
            if (work->textures[i] != -1) {
                B3D_DelTexture(work->textures[i]);
                work->textures[i] = -1;
            }
        }
        SYS_DelTask(D_006C3AB0);
        D_006C3AB0 = NULL;
    }
}
