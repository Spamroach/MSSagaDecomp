#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Deletes a particle and returns its handle. */
s32 func_00533560(s32 handle)
{
    B3D_DelParticle(handle);
    return handle;
}
