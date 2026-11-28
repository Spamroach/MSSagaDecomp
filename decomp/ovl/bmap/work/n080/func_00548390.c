#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapDgFadeWork { s32 fromModel; s32 toModel; s16 fromAlpha; s16 toAlpha; } BmapDgFadeWork;
extern Task *D_00630F5C;
/* code */
/* Task: fades one dungeon map model in and the other out, then hides the old one. */
void func_00548390(Task *task)
{
    BmapDgFadeWork *work = (BmapDgFadeWork *)task->state;
    B3dModel *model;

    work->fromAlpha += 10;
    work->toAlpha -= 10;
    if (work->fromAlpha >= 0x50) {
        work->fromAlpha = 0x50;
        B3D_ModelSetMaterialAlpha(work->fromAlpha, work->fromModel, -1);
        model = B3D_GetModel(work->toModel);
        model->unkE &= ~1;
        SYS_DelTask(D_00630F5C);
        D_00630F5C = NULL;
    } else {
        B3D_ModelSetMaterialAlpha(work->fromAlpha, work->fromModel, -1);
        B3D_ModelSetMaterialAlpha(work->toAlpha, work->toModel, -1);
    }
}
