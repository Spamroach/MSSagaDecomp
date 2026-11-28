#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct TitleFadeWork { s16 unk0; u16 unk2; s32 texture; s32 camera; s32 unkC; s32 flag; s32 unk14; } TitleFadeWork;
extern Task *D_00602878;
/* code */
/* Frees the fade task: sub raster, camera, panel primitive and the task itself. */
void func_00589B38(void)
{
    TitleFadeWork *work;

    if (D_00602878 != NULL) {
        work = (TitleFadeWork *)D_00602878->state;
        B3D_DelTexture(work->texture);
        B3D_DelCamera(work->camera);
        B3D_UnLink2DDrawPrim(work->unk2);
        SYS_DelTask(D_00602878);
        D_00602878 = NULL;
    }
}
