#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BigFGMapWork { u8 state; s8 isOtherMap; s8 unk2; u8 unk3; s32 texture; s32 unk8; } BigFGMapWork;
/* code */
/* Blinks the big field map's "other map" marker: visible for 10 of every 20 frames. */
void func_00543518(BigFGMapWork *work)
{
    B3dModel *model = B3D_GetModel(0x4B);

    if ((s8)work->unk3 < 10) {
        model->unkE |= 1;
    } else {
        *(u16 *)&model->unkE &= 0xFFFE;
    }
    if ((s8)++work->unk3 >= 20) {
        work->unk3 = 0;
    }
}
