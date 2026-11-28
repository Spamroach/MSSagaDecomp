#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_00630C70[];
extern u8 D_00587E60[];
/* code */
/* Clones model id into a free (or the given) model handle from the 0x1A.. pool and returns the result. */
s32 func_005331F0(s32 id, s32 handle)
{
    s16 i;
    s16 bit;

    if (handle == -1) {
        for (i = 0; i < 16; i++) {
            if (D_00630C70[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_00630C70[i] >> bit) & 1)) {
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
        handle -= 0x1A;
    }
    D_00587E60[handle]++;
    D_00630C70[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    return B3D_CloneModel(id, handle + 0x1A);
}
