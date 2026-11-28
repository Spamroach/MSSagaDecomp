#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dModel { struct B3dModel *next; B3dRwClump *clump; s8 unk8; u8 pad9; s16 parent; s16 jointNode; s16 unkE; B3dRwFrame *parentFrame; B3dRwMatrix *matrix; s32 hierarchyFlags; B3dHAnimHierarchy *hierarchy[3]; s16 unk28; s16 unk2A; u8 pad2C[0x18]; f32 dmorphTime; u8 pad48[4]; f32 unk4C; s16 dmorphAnim; s16 unk52; s32 unk54; s32 unk58; u8 pad5C[0x20]; } B3dModel;
typedef struct B3dMorphLinkArg { s32 start; s32 end; } B3dMorphLinkArg;
/* code */
/* Resets the morph targets of every atomic in a model to the given range and re-collects its morph data. */
s32 B3D_ModelResetMorphLink(s32 start, s32 end, s32 handle)
{
    B3dModel *model;
    B3dMorphLinkArg arg;

    if (handle >= D_004430F4 || handle < 0) {
        func_00121FE8("B3D_ModelResetMorphLink::handle = %d \n", handle);
        return -1;
    }
    model = &((B3dModel *)D_004430C4)[handle];
    if (model->clump == NULL) {
        func_00121FE8("B3D_ModelResetMorphLink::modelData[%d] No Used\n", handle);
        return -1;
    }
    arg.start = start;
    arg.end = end;
    RpClumpForAllAtomics(model->clump, func_00120B48, &arg);
    RpClumpForAllAtomics(model->clump, func_00120D08, &model->unk4C);
    return 1;
}
