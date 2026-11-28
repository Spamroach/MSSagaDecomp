#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct GridPuzzleWork {
    u8 pad0[0x34];
    s16 unk34;
    u8 pad36[2];
    void *unk38;
    s16 unk3C;
    s16 state;
    s16 unk40;
    u8 pad42[4];
    s16 sound;
    u8 pad48[2];
    s16 soundStarted;
    u8 pad4C[8];
    B3dRGBA color;
    f32 blend;
    s16 posX[2];
    s16 posY[2];
    s16 moveX[2];
    s16 moveY[2];
    s16 unk6C[2];
    s16 unk70[48];
    s16 unkD0[48];
    u16 unk130[48];
    u8 pad190[0x60];
    s16 step;
    s16 unk1F2;
    s16 active;
    s16 unk1F6;
} GridPuzzleWork;
/* code */
/* Removes the slot's 2D draw prims (0x6C1 + slot, then three at 0x6C3 + slot*3); 1 if all were linked. */
s32 func_00103FE0(GridPuzzleWork *work, s32 slot)
{
    s32 i;
    s32 base;

    if (B3D_UnLink2DDrawPrim(slot + 0x6C1) != 1) {
        return 0;
    }
    base = slot * 3 + 0x6C3;
    for (i = 0; i < 3; i++) {
        if (B3D_UnLink2DDrawPrim(base + i) != 1) {
            return 0;
        }
    }
    return 1;
}
