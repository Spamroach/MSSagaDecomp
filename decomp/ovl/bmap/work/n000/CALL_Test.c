#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 initMsModel(s16 count, s16 texture, f32 aspect);
/* code */
/* Test entry: sets up the MS model cameras and lights. */
void CALL_Test(s16 count, s16 texture, f32 aspect)
{
    initMsModel(count, texture, aspect);
}
