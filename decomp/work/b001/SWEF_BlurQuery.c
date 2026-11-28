#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dDmaData { u16 unk0; u16 flags; u8 pad4[8]; s32 unkC; s32 unk10; } B3dDmaData;
extern Task *D_0028589C;
extern B3dDmaData *B3D_GetDmaData(s32 id);
/* code */
/* Returns whether the blur DMA packet is active. */
s32 SWEF_BlurQuery(void)
{
    if (D_0028589C == NULL) {
        return 0;
    }
    return B3D_GetDmaData(4)->flags & 1;
}
