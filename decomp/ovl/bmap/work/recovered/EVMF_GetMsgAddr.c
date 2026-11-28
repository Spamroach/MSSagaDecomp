#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MrgArchive { u32 magic; u32 unk4; u32 count; u32 offsets[1]; } MrgArchive;
extern u8 D_00597840[];
extern u8 D_0063EE48[0x4000];
extern void *func_00561C70(MrgArchive *archive, s32 index);
/* code */
void *EVMF_GetMsgAddr(void **sysMsg)
{
    if (sysMsg != NULL) {
        *sysMsg = func_00561C70((MrgArchive *)D_00597840, 0);
    }
    return func_00561C70((MrgArchive *)D_0063EE48, 0);
}
