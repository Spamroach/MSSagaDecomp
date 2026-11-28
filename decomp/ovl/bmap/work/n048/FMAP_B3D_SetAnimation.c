#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_00630C90[];
extern u8 D_00587EE0[];
/* code */
/* Registers an animation under a free (or the given) handle from the 0x17.. pool. */
s32 FMAP_B3D_SetAnimation(B3dChunkHeader *chunk, s32 handle)
{
    s16 i;
    s16 bit;

    if (handle == -1) {
        for (i = 0; i < 8; i++) {
            if (D_00630C90[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_00630C90[i] >> bit) & 1)) {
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
        handle -= 0x17;
    }
    D_00587EE0[handle]++;
    D_00630C90[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    return B3D_SetAnimation(chunk, handle + 0x17);
}
