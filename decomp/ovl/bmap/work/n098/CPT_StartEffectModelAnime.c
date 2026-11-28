#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptEffectPoint { s16 node; u8 unk2; s8 kind; B3dV3d pos; s32 unk10; s32 unk14; } CptEffectPoint;
typedef struct EvtSceneCockpit { s32 model; s32 unk4; CptEffectPoint point[20]; } EvtSceneCockpit;
typedef struct CptPairEntry { s32 unk0; s32 unk4; } CptPairEntry;
extern CptPairEntry D_0063E250[6];
extern void func_00559228(s16 id);
/* code */
/* Starts effect animation slot `anime` on model `model`: installs the effect pre-render callback and remembers the model and its effect work. */
void CPT_StartEffectModelAnime(s32 anime, s32 model, EvtSceneCockpit *work)
{
    if (model != -1) {
        ((B3dModelParam *)B3D_GetModel(model))->preRender = func_00559228;
        D_0063E250[anime].unk0 = model;
        D_0063E250[anime].unk4 = (s32)work;
    }
}
