#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct GameoverLetter { u8 unk0; u8 pad1; s16 unk2; u8 pad4[4]; s16 frame; } GameoverLetter;
typedef struct GameoverWork { u8 step; u8 unk1; s16 unk2; GameoverLetter letter[8]; s32 camera; s32 readId; s32 texture; } GameoverWork;
/* code */
/* Cancels a pending game-over file read and frees the texture and the window prims. */
void func_0057B818(void)
{
    GameoverWork *work;
    s32 i;

    if (win_pTask != NULL) {
        work = (GameoverWork *)win_pTask->state;
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
            work->readId = -1;
        }
        if (work->texture != -1) {
            B3D_DelTexture(work->texture);
            work->texture = -1;
            for (i = 0; i < 17; i++) {
                B3D_UnLink2DDrawPrim(i + 0x2B3);
            }
        }
    }
}
