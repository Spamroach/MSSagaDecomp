#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_00587E60[];
extern u8 D_00630C70[16];
/* code */
/* Registers a model in a B3D model slot: the given slot, or (slot == -1) the first free one of the slot bitmap; marks the slot used and counts it. */
s32 func_005330B0(B3dChunkHeader *data, s32 texDicHandle, s32 slot)
{
    s16 i;
    s16 bit;

    if (slot == -1) {
        for (i = 0; i < 16; i++) {
            if (D_00630C70[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_00630C70[i] >> bit) & 1)) {
                        break;
                    }
                }
                if (bit < 8) {
                    slot = i * 8 + bit;
                    break;
                }
            }
        }
    } else {
        slot -= 0x1A;
    }
    D_00587E60[slot]++;
    D_00630C70[(s16)(slot / 8)] |= 1 << (slot % 8);
    return B3D_SetModel(data, texDicHandle, slot + 0x1A);
}
