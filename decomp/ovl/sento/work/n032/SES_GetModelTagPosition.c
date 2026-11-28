#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SES_GetModelID(u8 slot);
/* code */
/* Copies the world position of node `nodeID` of battle model slot `slot` into `out`. */
void SES_GetModelTagPosition(u8 slot, s32 nodeID, B3dV3d *out)
{
    B3dAlignedMatrix ltm;

    B3D_ModelGetLTM(SES_GetModelID(slot), nodeID, &ltm);
    out->x = ltm.m.pos.x;
    out->y = ltm.m.pos.y;
    out->z = ltm.m.pos.z;
}
