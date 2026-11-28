#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_00630C90[];
extern u8 D_00587EE0[];
/* code */
/* Frees an animation handle of the 0x17.. pool and deletes the animation. */
s32 FMAP_B3D_DelAnimation(s32 handle)
{
    handle &= 0x7FFF;
    handle -= 0x17;
    D_00630C90[(s16)(handle / 8)] &= ~(1 << (handle - handle / 8 * 8));
    D_00587EE0[handle]--;
    return B3D_DelAnimation(handle + 0x17);
}
