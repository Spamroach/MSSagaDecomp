#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern B3dChunkHeader *func_00553510(void *pack, s32 index);
/* code */
/* Returns the address of entry index of a packed file (offset table starts at word 3). */
B3dChunkHeader *func_00553510(void *pack, s32 index)
{
    return (B3dChunkHeader *)((u8 *)pack + ((s32 *)pack)[index + 3]);
}
