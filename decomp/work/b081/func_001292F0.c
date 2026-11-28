#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdbChunkHeader { u8 pad0[0x20]; s32 magic; } LdbChunkHeader;
/* code */
/* Returns whether the header at data carries the 0x7512 magic. */
s32 func_001292F0(LdbChunkHeader *data)
{
    return data->magic == 0x7512;
}
