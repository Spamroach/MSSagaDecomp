#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct MSWinWork { u8 state; s8 fade; u8 pad2[2]; s32 closing; s32 scene; s32 texture; s32 model; s32 chara; u8 pad18[8]; f32 pos[3]; f32 rot[3]; } MSWinWork;
extern Task *D_006C43F0;
extern void func_006922C0(void);
extern void func_517AB8(void);
/* code */
/* Closes the mobile suit window: unlinks its prims, frees its sub raster and task. */
void SUBGAMEN_MSWinReset(void)
{
    MSWinWork *work;

    if (D_006C43F0 != NULL) {
        work = (MSWinWork *)D_006C43F0->state;
        if (work->state != 0) {
            func_006922C0();
        }
        if (work->texture != -1) {
            B3D_DelTexture(work->texture);
            work->texture = -1;
        }
        SYS_DelTask(D_006C43F0);
        D_006C43F0 = NULL;
        func_517AB8();
    }
}
