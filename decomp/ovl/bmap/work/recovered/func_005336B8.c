#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_00630C88[];
extern u8 D_00587E20[];
/* code */
s32 func_005336B8(s32 handle)
{
    handle -= 0x42;
    D_00630C88[(s16)(handle / 8)] &= ~(1 << (handle - handle / 8 * 8));
    D_00587E20[handle]--;
    return B3D_DelTextureDictionary(handle + 0x42);
}
