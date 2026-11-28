#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 D_006591F8;
/* code */
void FMAP_setNomalCameraTarget(s16 bgNo)
{
    D_006591F8 = bgNo;
}
