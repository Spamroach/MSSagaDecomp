#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MrgArchive { u32 magic; u32 unk4; u32 count; u32 offsets[1]; } MrgArchive;
extern void *func_005557F8(MrgArchive *archive, s32 index);
/* code */
/* Returns the address of entry `index` of an "MRG" archive in memory, or 0 if the header or index is invalid. */
void *func_005557F8(MrgArchive *archive, s32 index)
{
    if (archive->magic != 0x47524D) {
        return 0;
    }
    if (index < 0 || (u32)index >= archive->count) {
        return 0;
    }
    return (u8 *)archive + archive->offsets[index];
}
