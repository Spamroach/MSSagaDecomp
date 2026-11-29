#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Forced shutdown of the battle background: deletes its scene, texture dictionary and the three lights. */
void SEB_KyoseiEndBg(void)
{
    B3D_DelScene(0);
    B3D_DelTextureDictionary(0x42);
    B3D_DelLight(0);
    B3D_DelLight(1);
    B3D_DelLight(2);
}
