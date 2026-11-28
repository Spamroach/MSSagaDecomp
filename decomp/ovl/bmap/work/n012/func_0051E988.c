#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtSceneB3dLight { u8 pad0[8]; s8 unk8; u8 unk9; s16 unkA; f32 unkC; f32 unk10; B3dMatrix *matrix; u8 r; u8 g; u8 b; u8 a; void (*func)(); s32 unk20; s32 unk24; } EvtSceneB3dLight;
/* code */
/* Light update callback: copies the world matrix of the model node the light is attached to into the light's matrix. */
void func_0051E988(s32 handle)
{
    B3dAlignedMatrix ltm;
    EvtSceneB3dLight *light;

    light = (EvtSceneB3dLight *)B3D_GetLight((s8)handle);
    B3D_ModelGetLTM(light->unk20, light->unk24, &ltm);
    light->matrix->pos = ltm.m.pos;
    light->matrix->right = ltm.m.right;
    light->matrix->up = ltm.m.up;
    light->matrix->at = ltm.m.at;
}
