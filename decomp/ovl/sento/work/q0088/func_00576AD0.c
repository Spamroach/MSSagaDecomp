#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern B3dV3d D_005C6950[];
/* code */
/* Adds the offset vector of entry `kind` to a position; side 6 and up adds z, the others subtract it. */
void func_00576AD0(u8 side, u8 kind, B3dV3d *pos)
{
    pos->x += D_005C6950[kind].x;
    pos->y += D_005C6950[kind].y;
    if (side < 6) {
        pos->z -= D_005C6950[kind].z;
    } else {
        pos->z += D_005C6950[kind].z;
    }
}
