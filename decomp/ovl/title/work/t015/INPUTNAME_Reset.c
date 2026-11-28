#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct InputNameWork { u8 state; u8 suspend; u8 unk2; s8 mode; u8 name[0x12]; s16 unk16; u8 pad18[8]; s32 titleMsg; s32 readId; s32 texture[2]; s32 result; s32 primBase; s32 unk38; s32 unk3C; } InputNameWork;
extern Task *D_00543F40;
extern void FADE_Reset(void);
/* code */
/* Removes the name input task with its draw prims, textures and pending disc read. */
void INPUTNAME_Reset(void)
{
    InputNameWork *work;
    s32 i;

    if (D_00543F40 != NULL) {
        work = (InputNameWork *)D_00543F40->state;
        if (work->state == 5 || work->state == 8) {
            FADE_Reset();
        }
        if (work->state >= 5) {
            for (i = 0; i < 90; i++) {
                B3D_UnLink2DDrawPrim(work->primBase + i);
            }
        }
        if (work->texture[0] != -1) {
            B3D_DelTexture(work->texture[0]);
        }
        if (work->texture[1] != -1) {
            B3D_DelTexture(work->texture[1]);
        }
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
        }
        SYS_DelTask(D_00543F40);
        D_00543F40 = NULL;
    }
}
