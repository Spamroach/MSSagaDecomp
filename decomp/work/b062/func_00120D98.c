#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dModel { struct B3dModel *next; B3dRwClump *clump; s8 unk8; u8 pad9; s16 parent; s16 jointNode; s16 unkE; B3dRwFrame *parentFrame; B3dRwMatrix *matrix; s32 hierarchyFlags; B3dHAnimHierarchy *hierarchy[3]; s16 unk28; s16 unk2A; u8 pad2C[0x18]; f32 dmorphTime; u8 pad48[4]; f32 unk4C; s16 dmorphAnim; s16 unk52; s32 unk54; s32 unk58; u8 pad5C[0x20]; } B3dModel;
typedef struct B3dDMorphAtomic { u8 pad0[0x18]; void *geometry; } B3dDMorphAtomic;
extern void *RpDMorphAtomicSetAnimation(B3dDMorphAtomic *atomic, void *animation);
extern void *RpDMorphAtomicAddTime(B3dDMorphAtomic *atomic, f32 time);
/* code */
/* Atomic iterator callback: applies model *modelId's delta-morph animation and time step to a delta-morph atomic. */
B3dDMorphAtomic *func_00120D98(B3dDMorphAtomic *atomic, s16 *modelId)
{
    B3dModel *model;
    void **animSlot;
    if (atomic->geometry != NULL && RpDMorphGeometryGetNumDMorphTargets(atomic->geometry) != 0) {
        model = &((B3dModel *)D_004430C4)[*modelId];
        animSlot = &D_004430CC[model->dmorphAnim].unk0;
        RpDMorphAtomicSetAnimation(atomic, *animSlot);
        RpDMorphAtomicAddTime(atomic, model->dmorphTime);
    }
    return atomic;
}
