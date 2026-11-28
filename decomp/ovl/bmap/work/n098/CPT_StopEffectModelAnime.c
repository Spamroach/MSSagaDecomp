#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptPairEntry { s32 unk0; s32 unk4; } CptPairEntry;
extern CptPairEntry D_0063E250[6];
/* code */
/* Stops effect animation slot `anime`: removes the model's pre-render callback and clears the slot. */
void CPT_StopEffectModelAnime(s32 anime)
{
    if (D_0063E250[anime].unk0 != -1) {
        ((B3dModelParam *)B3D_GetModel(D_0063E250[anime].unk0))->preRender = 0;
        D_0063E250[anime].unk0 = -1;
        D_0063E250[anime].unk4 = 0;
    }
}
