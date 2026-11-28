#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesModelEntry { s32 modelID; u8 pad4[0x124]; } SesModelEntry;
extern SesModelEntry D_005DF058[11];
/* code */
/* Copies the world position of battle model slot `slot` into `out`. */
void SES_GetModelPosition(u8 slot, B3dV3d *out)
{
    B3dModel *model;
    B3dV3d *pos;

    model = B3D_GetModel(D_005DF058[slot].modelID);
    pos = &model->matrix->pos;
    out->x = pos->x;
    out->y = pos->y;
    out->z = pos->z;
}
