#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_00654DDC[][0x104];
/* code */
EvtSceneEffect *MEFFECT_EffectGetWork(s32 handle)
{
    return (EvtSceneEffect *)D_00654DDC[handle];
}
