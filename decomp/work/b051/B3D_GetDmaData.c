#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dDmaMovie { s16 texture; u8 pad2[2]; void *data; s16 x; s16 y; s16 w; s16 h; u8 pad10[0x10]; } B3dDmaMovie;
typedef struct B3dDmaLink { u16 unk0; u16 flags; u8 pad4[4]; struct B3dDmaLink *next; u8 padC[8]; s32 unk14; s32 unk18; B3dDmaMovie movie; } B3dDmaLink;
extern B3dDmaLink *D_004430E8;
extern s32 D_00443118;
extern B3dDmaLink *D_00285E88;
extern void func_00121FE8(const char *fmt, ...);
/* code */
/* Returns the DMA data entry for a handle, or NULL (with an error print) for an invalid handle. */
B3dDmaData *B3D_GetDmaData(s32 id)
{
    if (id < 0 || id >= D_00443118) {
        func_00121FE8("B3D_GetDmaData::handle error %d \n", id);
        return NULL;
    }
    return (B3dDmaData *)&D_004430E8[id];
}
