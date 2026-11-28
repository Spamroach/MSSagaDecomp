#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern B3dV3d D_005950C0[11];
/* code */
/* Copies the stand (home) position of battle model slot `slot` into `out`. */
void SES_GetModelStandPosition(u8 slot, B3dV3d *out)
{
    out->x = D_005950C0[slot].x;
    out->y = D_005950C0[slot].y;
    out->z = D_005950C0[slot].z;
}
