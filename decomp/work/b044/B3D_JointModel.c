#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dRwFrame { u8 pad0[4]; struct B3dRwFrame *parent; u8 pad8[8]; B3dRwMatrix modelling; } B3dRwFrame;
typedef struct B3dModel { struct B3dModel *next; B3dRwClump *clump; s8 unk8; u8 pad9; s16 parent; s16 jointNode; s16 unkE; B3dRwFrame *parentFrame; B3dRwMatrix *matrix; s32 hierarchyFlags; B3dHAnimHierarchy *hierarchy[3]; s16 unk28; s16 unk2A; u8 pad2C[0x18]; f32 dmorphTime; u8 pad48[4]; f32 unk4C; s16 dmorphAnim; s16 unk52; s32 unk54; s32 unk58; u8 pad5C[0x20]; } B3dModel;
/* code */
/* Attaches a child model's frame to a node of a parent model's hierarchy, resetting the child's transforms. */
s32 B3D_JointModel(s32 parentHandle, s32 childHandle, s32 parentNodeId, s32 childNodeId)
{
    B3dModel *parent;
    B3dModel *child;
    B3dRwFrame *parentFrame;
    B3dRwFrame *childFrame;
    s32 i;

    if (parentHandle >= D_004430F4 || parentHandle < 0 || childHandle >= D_004430F4 || childHandle < 0) {
        func_00121FE8("B3D_JointModel::handle error...\n");
        return 0;
    }
    parent = &((B3dModel *)D_004430C4)[parentHandle];
    child = &((B3dModel *)D_004430C4)[childHandle];
    if (parent->clump == NULL || child->clump == NULL) {
        func_00121FE8("B3D_JointModel::modelData no use error...\n");
        return 0;
    }
    if (child->parent != -1) {
        func_00121FE8("B3D_JointModel:: error...\n");
        return 0;
    }
    B3D_MATRIX_SET_IDENTITY(child->matrix);
    B3D_MATRIX_SET_IDENTITY(&child->clump->frame->modelling);
    RwFrameUpdateObjects(child->clump->frame);
    if (parentNodeId == -1 || parent->hierarchy[0] == NULL) {
        func_00121FE8("B3D_JointModel::parentsNodeID error\n");
        return 0;
    }
    parentFrame = func_0011C238(parent->hierarchy[0], parentNodeId);
    if (parentFrame == NULL) {
        func_00121FE8("B3D_JointModel::parentsNodeID error\n");
        return 0;
    }
    if (childNodeId == -1 || child->hierarchy[0] == NULL
        || (childFrame = func_0011C238(child->hierarchy[0], childNodeId)) == NULL) {
        func_00121FE8("B3D_JointModel::childNodeID error\n");
        return 0;
    }
    if (child->hierarchy[0] != NULL) {
        child->hierarchyFlags = child->hierarchy[0]->flags;
        for (i = 0; i < 3; i++) {
            child->hierarchy[i]->flags = 0x1000;
        }
    }
    child->parentFrame = childFrame->parent;
    child->parent = parentHandle;
    if (child->hierarchy[0] != NULL) {
        child->jointNode = childNodeId;
    } else {
        child->jointNode = -1;
    }
    RwFrameAddChild(parentFrame, childFrame);
    return 1;
}
