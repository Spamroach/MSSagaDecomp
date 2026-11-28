#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MrgArchive { u32 magic; u32 unk4; u32 count; u32 offsets[1]; } MrgArchive;
extern u8 D_0059D1B8[];
extern u8 D_005E1CB0[0x4000];
extern void *func_005557F8(MrgArchive *archive, s32 index);
/* code */
/* Returns the first message of the event message file; *sysMsg (if given) gets the first system message. */
void *EVMF_GetMsgAddr(void **sysMsg)
{
    if (sysMsg != NULL) {
        *sysMsg = func_005557F8((MrgArchive *)D_0059D1B8, 0);
    }
    return func_005557F8((MrgArchive *)D_005E1CB0, 0);
}
