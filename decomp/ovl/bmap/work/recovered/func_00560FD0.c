#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvmfMsgTable { u8 pad0[4]; u16 count; u16 keySize; u8 data[1]; } EvmfMsgTable;
typedef struct MrgArchive { u32 magic; u32 unk4; u32 count; u32 offsets[1]; } MrgArchive;
extern void *func_00561C70(MrgArchive *archive, s32 index);
extern MrgArchive *D_00598488[3];
/* code */
MrgArchive *func_00560FD0(s32 code, EvmfMsgTable **outTable)
{
    u32 i;

    for (i = 0; i < 3; i++) {
        MrgArchive *file = D_00598488[i];
        EvmfMsgTable *table = func_00561C70(file, 0);

        if (table != NULL && FSF_BSearchSJ_asm(code, (u8 *)table + (table->count * table->keySize + 8), table->count) >= 0) {
            if (outTable != NULL) {
                *outTable = table;
            }
            return file;
        }
    }
    return 0;
}
