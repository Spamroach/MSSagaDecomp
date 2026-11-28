#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Deletes the battle background scene, its texture dictionary and its three lights. */
void SEB_EndBg(void)
{
    B3D_DelScene(0);
    B3D_DelTextureDictionary(0x42);
    B3D_DelLight(0);
    B3D_DelLight(1);
    B3D_DelLight(2);
}
