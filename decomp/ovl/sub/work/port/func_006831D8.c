#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C3A00;
typedef struct TitleFadeWork { s16 unk0; u16 unk2; s32 texture; s32 camera; s32 unkC; s32 flag; s32 unk14; } TitleFadeWork;
/* code */
/* Frees the fade task: sub raster, camera, panel primitive and the task itself. */
void func_006831D8(void)
{
    TitleFadeWork *work;

    if (D_006C3A00 != NULL) {
        work = (TitleFadeWork *)D_006C3A00->state;
        B3D_DelTexture(work->texture);
        B3D_DelCamera(work->camera);
        B3D_UnLink2DDrawPrim(work->unk2);
        SYS_DelTask(D_006C3A00);
        D_006C3A00 = NULL;
    }
}
