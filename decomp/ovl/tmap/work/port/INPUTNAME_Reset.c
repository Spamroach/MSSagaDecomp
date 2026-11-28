#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_0064FAB8;
extern void func_69C1B8(void);
typedef struct InputNameWork { u8 state; u8 suspend; u8 tab; u8 mode; u8 name[0x12]; s16 unk16; s16 cursorAnim; s16 cursor; s16 col; s16 row; s32 titleMsg; s32 readId; s32 texture[2]; s32 result; s32 primBase; s32 unk38; s32 unk3C; } InputNameWork;
/* code */
/* Removes the name input task with its draw prims, textures and pending disc read. */
void INPUTNAME_Reset(void)
{
    InputNameWork *work;
    s32 i;

    if (D_0064FAB8 != NULL) {
        work = (InputNameWork *)D_0064FAB8->state;
        if (work->state == 5 || work->state == 8) {
            func_69C1B8();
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
        SYS_DelTask(D_0064FAB8);
        D_0064FAB8 = NULL;
    }
}
