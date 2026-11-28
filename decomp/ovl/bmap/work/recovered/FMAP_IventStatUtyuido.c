#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 func_00537E60(void);
extern s32 FMAP_statMoveModel(s16 model);
extern s16 D_00587F32;
/* code */
/* Event status check for the space-move event: returns 1 when the event may proceed. */
s32 FMAP_IventStatUtyuido(s16 model)
{
    if (model == -1) {
        model = func_00537E60();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        return FMAP_statMoveModel(model) == 0;
    case 0x81:
    case 0x82:
        return D_00587F32 != 5;
    }
    return 1;
}
