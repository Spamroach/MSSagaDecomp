#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_00630C88[];
extern u8 D_00587E20[];
/* code */
/* Registers a texture dictionary under a free (or the given) handle from the 0x42.. pool. */
s32 func_00533588(B3dChunkHeader *data, s32 handle)
{
    s16 i;
    s16 bit;

    if (handle == -1) {
        for (i = 0; i < 5; i++) {
            if (D_00630C88[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_00630C88[i] >> bit) & 1)) {
                        break;
                    }
                }
                if (bit < 8) {
                    handle = i * 8 + bit;
                    break;
                }
            }
        }
    } else {
        handle -= 0x42;
    }
    D_00587E20[handle]++;
    D_00630C88[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    return B3D_SetTextureDictionary(data, handle + 0x42);
}
