#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpcFollow { s16 npcId; s16 targetId; s32 model; s8 state; u8 pad9[3]; f32 angle; s16 neckAnim; u8 pad12[2]; } FmapNpcFollow;
extern FmapNpcFollow D_00630C98[8];
typedef struct FmapRwFrame { u8 pad0[0x10]; B3dRwMatrix modelling; B3dAlignedMatrix ltm; } FmapRwFrame;
extern void sceVu0RotMatrixX(f32 m0[4][4], f32 m1[4][4], f32 rx);
extern void sceVu0MulMatrix(f32 m0[4][4], f32 m1[4][4], f32 m2[4][4]);
/* code */
/* Model callback of a following NPC: tilts its node 1 by the slot's angle and refreshes the skin matrices. */
void func_00539250(s32 handle)
{
    B3dModel *model;
    FmapNpcFollow *slot;
    FmapRwFrame *frame;
    B3dAlignedMatrix *mat;
    B3dHAnimNodeInfo *node;
    f32 m[4][4];
    f32 rot[4][4];
    s32 index;
    s16 i;

    model = B3D_GetModel(handle);
    model->unk54 = 0;
    for (i = 0; (u16)i < 8; i++) {
        if (D_00630C98[i].model == handle) {
            slot = &D_00630C98[i];
            break;
        }
    }
    if ((u16)i >= 8) {
        return;
    }
    frame = (FmapRwFrame *)B3D_ModelGetFrame(handle, 1);
    mat = (B3dAlignedMatrix *)&frame->modelling;
    sceVu0UnitMatrix(m);
    m[0][0] = mat->m.right.x;
    m[0][1] = mat->m.right.y;
    m[0][2] = mat->m.right.z;
    m[1][0] = mat->m.up.x;
    m[1][1] = mat->m.up.y;
    m[1][2] = mat->m.up.z;
    m[2][0] = mat->m.at.x;
    m[2][1] = mat->m.at.y;
    m[2][2] = mat->m.at.z;
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixX(rot, rot, slot->angle);
    sceVu0MulMatrix(m, m, rot);
    mat->m.right.x = m[0][0];
    mat->m.right.y = m[0][1];
    mat->m.right.z = m[0][2];
    mat->m.up.x = m[1][0];
    mat->m.up.y = m[1][1];
    mat->m.up.z = m[1][2];
    mat->m.at.x = m[2][0];
    mat->m.at.y = m[2][1];
    mat->m.at.z = m[2][2];
    B3D_MatrixUpdate((B3dMatrix *)mat);
    RwFrameGetLTM(model->clump->frame);
    node = ((B3dHAnimNodeTable *)model->hierarchy[0])->nodeInfo;
    for (i = 0; i < model->hierarchy[0]->numNodes; i++) {
        frame = node->frame;
        index = RpHAnimIDGetIndex(model->hierarchy[0], node->nodeID);
        node++;
        mat = &((B3dAlignedMatrix *)((B3dHAnimNodeTable *)model->hierarchy[0])->matrixArray)[index];
        *mat = frame->ltm;
    }
}
