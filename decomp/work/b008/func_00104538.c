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
/* Removes the slot's single 2D draw prim (id 0x6C9 + slot); returns whether it was linked. */
s32 func_00104538(GridPuzzleWork *work, s32 slot)
{
    return B3D_UnLink2DDrawPrim(slot + 0x6C9) == 1;
}
