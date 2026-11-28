#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptEffectPoint { s16 node; u8 unk2; s8 kind; B3dV3d pos; s32 unk10; s32 unk14; } CptEffectPoint;
typedef struct EvtSceneCockpit { s32 model; s32 unk4; CptEffectPoint point[20]; } EvtSceneCockpit;
typedef struct CptEffectDef { u8 node; u8 kind; u8 pad2[2]; s32 unk4; s32 unk8; } CptEffectDef;
extern CptEffectDef D_00596A50[20];
extern CptEffectDef D_00596B40[20];
extern s32 D_00596BE0[4];
/* code */
/* Sets up the effect points of cockpit type `cockpit` for model `model`: node, kind and parameters from the type's table, start position from the node's matrix. */
void CPT_EffectInit(s32 model, s32 cockpit, EvtSceneCockpit *work)
{
    B3dAlignedMatrix mtx;
    B3dV3d *axis;
    s32 i;

    for (i = 0; i < D_00596BE0[cockpit]; i++) {
        switch (cockpit) {
        case 0:
        case 2:
            work->point[i].node = D_00596A50[i].node;
            work->point[i].kind = D_00596A50[i].kind;
            work->point[i].unk10 = D_00596A50[i].unk4;
            work->point[i].unk14 = D_00596A50[i].unk8;
            break;
        case 1:
        case 3:
            work->point[i].node = D_00596B40[i].node;
            work->point[i].kind = D_00596B40[i].kind;
            work->point[i].unk10 = D_00596B40[i].unk4;
            work->point[i].unk14 = D_00596B40[i].unk8;
            break;
        }
        switch (work->point[i].kind) {
        case 2:
        case 3:
        case 5:
            work->point[i].pos.x = 0;
            break;
        case 0:
            B3D_ModelGetMatrix(model, work->point[i].node, &mtx);
            axis = &mtx.m.up;
            work->point[i].pos.x = axis->x;
            work->point[i].pos.y = axis->y;
            work->point[i].pos.z = axis->z;
            break;
        case 1:
            B3D_ModelGetMatrix(model, work->point[i].node, &mtx);
            axis = &mtx.m.at;
            work->point[i].pos.x = axis->x;
            work->point[i].pos.y = axis->y;
            work->point[i].pos.z = axis->z;
            break;
        }
        work->point[i].unk2 = 0;
    }
    if (cockpit == 1 || cockpit == 3) {
        work->point[i].node = -1;
    }
    work->model = model;
    work->unk4 = 0;
}
