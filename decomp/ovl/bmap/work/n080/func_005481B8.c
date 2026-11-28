#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapDgFadeWork { s32 fromModel; s32 toModel; s16 fromAlpha; s16 toAlpha; } BmapDgFadeWork;
extern Task *D_00630F5C;
extern s32 D_00630F60;
extern void func_00548390(Task *task);
/* code */
/* Starts (or reverses) the cross fade between two dungeon map models. */
void func_005481B8(s32 from, s32 to)
{
    BmapDgFadeWork *work;
    B3dModel *model;
    s16 alpha;

    if (D_00630F60 == from) {
        return;
    }
    if (D_00630F5C == NULL) {
        D_00630F5C = SYS_RgstTask(func_00548390, sizeof(BmapDgFadeWork), 0xFF);
        work = (BmapDgFadeWork *)D_00630F5C->state;
        work->toModel = to;
        work->fromModel = from;
        work->fromAlpha = 0;
        work->toAlpha = 0x50;
        model = B3D_GetModel(from);
        model->unkE |= 1;
        B3D_ModelSetNodeZMask(work->fromModel, -1, 3);
        B3D_ModelSetNodeBlend(work->fromModel, -1, 3);
        B3D_ModelSetMaterialAlpha(0, work->fromModel, -1);
        model = B3D_GetModel(work->toModel);
        model->unkE |= 1;
        B3D_ModelSetNodeZMask(work->toModel, -1, 3);
        B3D_ModelSetNodeBlend(work->toModel, -1, 3);
        B3D_ModelSetMaterialAlpha(0x50, work->toModel, -1);
    } else {
        work = (BmapDgFadeWork *)D_00630F5C->state;
        alpha = work->fromAlpha;
        work->toModel = to;
        work->fromModel = from;
        work->fromAlpha = work->toAlpha;
        work->toAlpha = alpha;
        model = B3D_GetModel(from);
        model->unkE |= 1;
        B3D_ModelSetNodeZMask(work->fromModel, -1, 3);
        B3D_ModelSetNodeBlend(work->fromModel, -1, 3);
        B3D_ModelSetMaterialAlpha(work->fromAlpha, work->fromModel, -1);
        model = B3D_GetModel(work->toModel);
        model->unkE |= 1;
        B3D_ModelSetNodeZMask(work->toModel, -1, 3);
        B3D_ModelSetNodeBlend(work->toModel, -1, 3);
        B3D_ModelSetMaterialAlpha(work->toAlpha, work->toModel, -1);
    }
    D_00630F60 = from;
}
