#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 D_0058ECE2;
extern s16 D_0058ECE4;
/* code */
/* Starts the map MS fade: mode 1 fades in from alpha 0, mode 2 fades out from alpha 255. */
void FMAP_effect_woldMSalphaStart(s16 mode)
{
    D_0058ECE2 = mode;
    switch (D_0058ECE2) {
    case 1:
        D_0058ECE4 = 0;
        break;
    case 2:
        D_0058ECE4 = 0xFF;
        break;
    }
}
