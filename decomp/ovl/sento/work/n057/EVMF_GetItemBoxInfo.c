#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MrgArchive { u32 magic; u32 unk4; u32 count; u32 offsets[1]; } MrgArchive;
extern u8 D_005E1CB0[0x4000];
/* code */
/* Returns the item box table of the event message file (NULL if the file has none); *count gets its number of 12-byte entries. */
void *EVMF_GetItemBoxInfo(u32 *count)
{
    MrgArchive *archive = (MrgArchive *)D_005E1CB0;
    u32 start;
    u32 end;

    if (archive->count < 4) {
        return NULL;
    }
    start = archive->offsets[3];
    end = archive->offsets[4];
    if (archive->count < 5) {
        end = archive->unk4;
    }
    end -= start;
    if (count != NULL) {
        *count = end / 12;
    }
    return D_005E1CB0 + start;
}
