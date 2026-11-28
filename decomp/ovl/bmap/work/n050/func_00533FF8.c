#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 mapNo);
/* code */
/* Resolves a list handle: a small number is a map number (looked up), anything else is already a pointer. */
void *func_00533FF8(s32 handle)
{
    if ((u32)(handle - 1) < 0xFFFFF) {
        return FMAP_maddress(handle);
    }
    return (void *)handle;
}
