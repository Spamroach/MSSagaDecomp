#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_00630C70[];
extern u8 D_00587E60[];
/* code */
/* Frees a model handle of the 0x1A.. pool (clears its bitmap bit, drops its use count) and deletes the model. */
s32 func_00533320(s32 handle)
{
    handle -= 0x1A;
    D_00630C70[(s16)(handle / 8)] &= ~(1 << (handle - handle / 8 * 8));
    D_00587E60[handle]--;
    return B3D_DelModel(handle + 0x1A);
}
